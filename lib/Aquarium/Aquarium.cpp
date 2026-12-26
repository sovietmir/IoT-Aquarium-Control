#include "Aquarium.h"

Aquarium::Aquarium(HTTPServerManager& serverManager, Logger* logger) 
    : _serverManager(serverManager),
      _logger(logger)
      {
        _relayMap = {
          {"light",     RELAY1_PIN}, //< RELAY1_PIN is GPIO 14
          {"pump",      RELAY2_PIN}, //< RELAY2_PIN is GPIO 12
          {"heater",    RELAY3_PIN}, //< RELAY3_PIN is GPIO 13
          {"backlight", RELAY4_PIN}  //< RELAY4_PIN is GPIO 15
        };

        // Setup pins
        for (const auto& pair : _relayMap) {
          pinMode(pair.second, OUTPUT);
        }

        setMode(MANUAL);
      }

void Aquarium::begin() {

  registerEndpoints();
  setMode(MANUAL);
}

void  Aquarium::loop(){
}

// Mode to string conversion
String Aquarium::modeToString(AquariumMode mode) {
    switch(mode) {
        case AquariumMode::MANUAL:      return "manual";
        case AquariumMode::AUTOMATIC:   return "automatic";
      //case AquariumMode::SEMIAUTOMATIC:   return "semi-automatic"
        default: return "unknown";
    }
}
// String to mode conversion
AquariumMode Aquarium::stringToMode(const String& modeName) {
    if (modeName == "manual" || modeName == "0")     return AquariumMode::MANUAL;
    if (modeName == "automatic" || modeName == "1")  return AquariumMode::AUTOMATIC;
    return AquariumMode::MANUAL;  // Default
}
void Aquarium::setMode(const AquariumMode mode){
  _mode = mode;
    
    // Execute mode-specific actions
  switch(_mode) {
        case AquariumMode::MANUAL:
            // Manual mode - user controls everything: all relays are HIGH (opened)
            for (const auto& pair : _relayMap) {
              digitalWrite(pair.second, HIGH);
            }
            break;
        case AquariumMode::AUTOMATIC:
            // Auto mode - system controls based on sensors
            break;        
  }

  reportMode(modeToString(mode));
};
AquariumMode Aquarium::getMode() const {
  return _mode;
};

// Error to string conversion
String Aquarium::errorToString(AquariumError error) {
    switch(error) {
        case ERROR_SUCCESS:                    return "success";
        case ERROR_RELAY_OPENED:               return "relay_already_opened";
        case ERROR_RELAY_CLOSED:               return "relay_already_closed";
        case ERROR_MODE_NOT_PERMITTED:         return "operation_not_permitted_in_current_mode";
        case ERROR_RELAY_NOT_FOUND:            return "relay_not_found";
        case ERROR_INVALID_RELAY:              return "invalid_relay";
        case ERROR_INVALID_MODE:               return "invalid_mode";
        default: return "unknown_error: "+String(error);
    }
}


//Get pin number by relay name (returns ERROR_INVALID_RELAY if not found)
int Aquarium::getPinByRelayId(const String& relayName) const {
    auto it = _relayMap.find(relayName);
    if (it != _relayMap.end()) {
        return it->second;
    }
    if (_logger != nullptr) _logger->logf("Aquarium::getPinByRelayId %s Invalid relay\n", relayName);
    return ERROR_INVALID_RELAY;  // Invalid relay
}
AquariumError Aquarium::getRelayState(const String& relayName) const {
  int pin = getPinByRelayId(relayName);
  if(pin==ERROR_INVALID_RELAY){
    return ERROR_RELAY_NOT_FOUND;  // Relay not found, by default return false;
  }
  return digitalRead(pin) == HIGH? ERROR_RELAY_OPENED : ERROR_RELAY_CLOSED; //  Read hardware
}
// Set relay state
AquariumError Aquarium::setRelayState(const String& relayName, bool state) {
  if(getMode()==AquariumMode::AUTOMATIC) {
    return forceSetRelayState(relayName, state);
  }
  if (_logger != nullptr) _logger->log("Aquarium::setRelayState() In mode "+modeToString(getMode())+" the relay state cannot be changed.\n");
  return ERROR_MODE_NOT_PERMITTED;
}
AquariumError Aquarium::forceSetRelayState(const String& relayName, bool state) {
  int pin = getPinByRelayId(relayName);
  if(pin==ERROR_INVALID_RELAY){
    if (_logger != nullptr) _logger->logf("Aquarium::setRelayState %s not found\n", relayName);
    return ERROR_RELAY_NOT_FOUND;  // Relay not found
  }
  _logger->logf("Aquarium::setRelayState %s is assigned to GPIO pin %d and is set %d\n", relayName, pin, state ? HIGH : LOW);
  digitalWrite(pin, state ? HIGH : LOW);
  return ERROR_SUCCESS;
}


void Aquarium::registerEndpoints() {

    _serverManager.registerPage("/api/getAllRelaysStatus", HTTP_GET, [this](ESP8266WebServer& server) {
      server.send(200, "application/json", getAllRelaysStatus());      
    });

    _serverManager.registerPage("/api/getRelayStatus", HTTP_GET, [this](ESP8266WebServer& server) {
      // Check if parameter exists
      if (!server.hasArg("relayName")) {
        server.send(400, "application/json", "{\"status\": -1, \"error\":\"Bad Request\"}");
        return;
      }
      String relayName = String(server.arg("relayName"));
      AquariumError status = getRelayState(relayName);
      if(status==ERROR_RELAY_OPENED || status==ERROR_RELAY_CLOSED) {
        server.send(200, "application/json", getRelayStatus(relayName));      
      }    
      else {
        server.send(400, "application/json", "{\"status\": "+String(status)+", \"error\": \""+String(errorToString(status))+"\". Relay with name '"+relayName+"' not registered\"}");
      }
    });

    _serverManager.registerPage("/api/openRelay", HTTP_GET, [this](ESP8266WebServer& server) {
      if (!server.hasArg("relayName")) {
        server.send(400, "application/json", "{\"status\": -1, \"error\":\"Bad Request: missing parameter 'relayName'\"}");
        return;
      }
      String relayName = server.arg("relayName");

      AquariumError status = openRelay(relayName);
      if(status==ERROR_SUCCESS){
        if (_logger != nullptr) _logger->logf("/api/openRelay %s OK\n", relayName);
        server.send(200, "application/json", "{\"status\": 1, \"message\":\"Relay "+relayName+" opened\"}");
      }
      else {
        if (_logger != nullptr) _logger->logf("/api/openRelay %s NOK\n", relayName);
        server.send(500, "application/json", "{\"status\":  "+String(status)+", \"error\":\"Failed to open relay "+relayName+". "+String(errorToString(status))+"\"}");
      }   
    });

    _serverManager.registerPage("/api/closeRelay", HTTP_GET, [this](ESP8266WebServer& server) {
      if (!server.hasArg("relayName")) {
        server.send(400, "application/json", "{\"status\": -1, \"error\":\"Bad Request: missing parameter 'relayName'\"}");
        return;
      }
      String relayName = server.arg("relayName");
      AquariumError status = closeRelay(relayName);
      if(status==ERROR_SUCCESS){
        if (_logger != nullptr) _logger->logf("/api/closeRelay %s OK\n", relayName);
        server.send(200, "application/json", "{\"status\": 1, \"message\":\"Relay "+String(relayName)+" closed\"}");
      }
      else {
        if (_logger != nullptr) _logger->logf("/api/closeRelay %s NOK\n", relayName);
        server.send(500, "application/json", "{\"status\":  "+String(status)+", \"error\":\"Failed to close relay "+relayName+". "+String(errorToString(status))+"\"}");
      }   
    });

    _serverManager.registerPage("/api/getMode", HTTP_GET, [this](ESP8266WebServer& server) {
      server.send(200, "application/json", "{\"status\": 1, \"mode\":\""+modeToString(getMode())+"\", \"modeValue\":"+getMode()+"}");
    });
    
    _serverManager.registerPage("/api/setMode", HTTP_GET, [this](ESP8266WebServer& server) {
      if (!server.hasArg("mode")) {
        server.send(400, "application/json", "{\"status\": -1, \"error\":\"Bad Request: missing parameter 'mode'\"}");
        return;
      }
      String modeParam = server.arg("mode");
      AquariumMode mode = stringToMode(modeParam);
      setMode(mode);
      server.send(200, "application/json", "{\"status\": 1, \"mode\":\""+modeToString(getMode())+"\", \"modeValue\":"+getMode()+"}");
    });

    _serverManager.registerPage("/api/getLogLevel", HTTP_GET, [this](ESP8266WebServer& server) {
      server.send(200, "application/json", "{\"status\": 1, \"LogLevel\":\""+_logger->levelToString(_logger->getVerbosity())+"\"}");
    });
    
    _serverManager.registerPage("/api/setLogLevel", HTTP_GET, [this](ESP8266WebServer& server) {
      if (!server.hasArg("level")) {
        server.send(400, "application/json", "{\"status\": -1, \"error\":\"Bad Request: missing parameter 'level'\"}");
        return;
      }
      String level = server.arg("level");
      _logger->setVerbosity(_logger->stringToLevel(level));
      server.send(200, "application/json", "{\"status\": 1, \"LogLevel\":\""+_logger->levelToString(_logger->getVerbosity())+"\"}");
    });    

}

// Function to get all relays status
String Aquarium::getAllRelaysStatus() const {
    String json = "[";
    bool first = true;
    for (const auto& pair : _relayMap) {
        if (!first) json += ",";
        json += getRelayStatus(pair.first);
        first = false;
    }
    json += "]";
    return json;
}

String Aquarium::getRelayStatus(const String& relayName) const {
  JsonDocument doc;

  doc["name"] = relayName;
  doc["pin"] = getPinByRelayId(relayName);
  AquariumError status = getRelayState(relayName);
  doc["status"] = status==ERROR_RELAY_OPENED?"ON":(status==ERROR_RELAY_CLOSED)? "OFF": errorToString(status);
  
  String jsonString;
  serializeJson(doc, jsonString);
  return jsonString;
}

AquariumError Aquarium::openRelay(const String& relayName) {
  // Do open relay
  return setRelayState(relayName, true);
}

// Mockup: Review
AquariumError Aquarium::closeRelay(const String& relayName) {
  // Do close relay
  return setRelayState(relayName, false);
}


void Aquarium::reportMode(const String& modeName){
  for (auto& hook : _reportModeHooks) {
    if (hook) {
        hook(modeName);
    }
  }
}
