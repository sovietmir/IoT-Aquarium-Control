#include "DS18B20Monitor.h"

DS18B20Monitor::DS18B20Monitor(uint8_t DATA_PIN, HTTPServerManager& serverManager, Logger* logger) 
        : Sensor<ds18b20Metrics>("DS18B20", serverManager, logger), 
        _oneWire(DATA_PIN), 
        _DallasTemperature(&_oneWire)
          {}

void DS18B20Monitor::begin() {
    Sensor::begin(); // call parent to register endpoints
    _DallasTemperature.begin();
    _DallasTemperature.setResolution(10);
    _DallasTemperature.requestTemperatures();
    this->_lastTime = -1000000;
}

ds18b20Metrics DS18B20Monitor::read(){
    _logger->logDebug("DS18B20Monitor::read() \n");
    ds18b20Metrics toret;

    _DallasTemperature.requestTemperatures();

    float temperature1 = _DallasTemperature.getTempCByIndex(0);
    float temperature2 = _DallasTemperature.getTempCByIndex(1);
      
    if(temperature1 == DEVICE_DISCONNECTED_C) {
       if (_logger != nullptr) _logger->logInfo("Ошибка: термометр 1 не подключён.\n");
       //toret.temperature1 = -127;
    }
    else {
      toret.temperature1 = temperature1;
    }
    if(temperature2 == DEVICE_DISCONNECTED_C) {
       if (_logger != nullptr) _logger->logInfo("Ошибка: термометр 2 не подключён.\n");
       //toret.temperature2 = -127;
    }
    else {
      toret.temperature2 = temperature2;
    }

    toret.time = Logger::timeToString();
    // for the next time
    return toret;
}

void DS18B20Monitor::logMetrics(const ds18b20Metrics& metrics){
    if (_logger != nullptr) {
      _logger->logVerbose("Sensor: "+_sensorName+". Time: "+  metrics.time+"\n");
      _logger->logVerbose("\tTemperature 1: "+  String(metrics.temperature1, 2)+" ±0.5°C\n");
      _logger->logVerbose("\tTemperature 2: "+  String(metrics.temperature2, 2)+" ±0.5°C\n");
    }
}

void DS18B20Monitor::registerEndpoints() {
  
  Sensor::registerEndpoints(); // call parent to register endpoints

  _serverManager.registerPage("/api/findDS18B20Devices", HTTP_GET, [this](ESP8266WebServer& server) {
    server.send(200, "application/json", findDevices());
  });

  _serverManager.registerPage("/api/testTimigns", HTTP_GET, [this](ESP8266WebServer& server) {
    server.send(200, "application/json", testTimigns());
  });
}

String DS18B20Monitor::findDevices() {
  JsonDocument doc;

  // Create a JsonArray for devices
  JsonArray tempsArray = doc["devices"].to<JsonArray>();

  uint8_t numberOfSensors = _DallasTemperature.getDeviceCount(); 

  _DallasTemperature.requestTemperatures();
   delay(1000);

  for(uint8_t i=0; i <= numberOfSensors; i++){
    DeviceAddress address;
    JsonObject device = tempsArray.add<JsonObject>();
    device["index"] = i;
    device["temperature"] = _DallasTemperature.getTempCByIndex(i);
    device["resolution"]  = _DallasTemperature.getResolution();
    device["userdata"]    = _DallasTemperature.getUserDataByIndex(i);
    if (!_DallasTemperature.getAddress(address, i)) {
      if (_logger != nullptr) _logger->logInfo("DS18B20Monitor: Unable to find address for Device "+String(i)+"\n");
      device["address"] = "Unable to find address";
    }
    else {
      device["resolution"]  = _DallasTemperature.getResolution(address);
      device["powersupply"] = _DallasTemperature.readPowerSupply(address);
      device["address"] = getAddressString(address);
    }
  }
  String jsonString;
  serializeJson(doc, jsonString);
  return jsonString;
}


String DS18B20Monitor::getAddressString(DeviceAddress deviceAddress){
  String address = "";
  for (uint8_t i = 0; i < 8; i++)
  {
    // zero pad the address if necessary
    if (deviceAddress[i] < 16) address += "0";
    address += String(deviceAddress[i], HEX);
  }
  return address;
}



String DS18B20Monitor::testTimigns(){
  float ti[4] = { 94, 188, 375, 750 };
  uint32_t start, stop;

  _logger->logDebug("\n");
  _logger->logDebug("Test takes about 30 seconds for 4 resolutions\n");
  _logger->logDebug("RES\tTIME\tACTUAL\tGAIN\n");
  for (int r = 9; r < 13; r++)
  {
    start = micros();
    _DallasTemperature.setResolution(r);
    _logger->logDebug(String(micros() - start)+"\n");

    start = micros();
    _DallasTemperature.setResolution(r);
    _logger->logDebug(String(micros() - start)+"\n");

    uint32_t duration = runTest(20);
    float avgDuration = duration / 20.0;

    _logger->logDebug(String(r));
    _logger->logDebug("\t");
    _logger->logDebug(String(ti[r - 9]));
    _logger->logDebug("\t");
    _logger->logDebug(String(avgDuration, 2));
    _logger->logDebug("\t");
    _logger->logDebug(String(avgDuration * 100 / ti[r - 9], 1));
    _logger->logDebug("%\n");
  }
  delay(1000);
  return "{}";
}


uint32_t DS18B20Monitor::runTest(int runs)
{
  float t1, t2;
  uint32_t start, stop;

  start = millis();
  for (int i = 0; i < runs; i++)
  {
    _DallasTemperature.requestTemperatures();
    t1 = _DallasTemperature.getTempCByIndex(0);
    t2 = _DallasTemperature.getTempCByIndex(1);
    _logger->logDebug(String(t1, 2)+"\t"+String(t2, 2)+"\n");
  }
  stop = millis();
  return stop - start;
}
