/**
 * @file Aquarium.h
 * @brief Aquarium control of relays.
 * 
 * This class controls aquarium's relays
 */
#ifndef AQUARIUM_H
#define AQUARIUM_H

#include <ArduinoJson.h>
#include <vector>
#include <map>

#include "common.h"
#include <IoTesp8266Framework.h> ///< Only HTTPServerManager/HTTPServerManager.h and Logger/Logger.h are used 

#include <functional>
#include <stdint.h> 

enum AquariumMode {
    MANUAL,     //< In this mode, all relays are open, and the user controls the equipment using switches. One case is still automatic: the heater relay is closed if the water temperature is above a threshold.
    AUTOMATIC   //< In this mode, the relays are controlled either by internal logic (inside the microcontroller) or by a program that uses the API.
};

enum AquariumError {
    ERROR_SUCCESS = 1,
    ERROR_RELAY_OPENED = 2,
    ERROR_RELAY_CLOSED = 3,
    ERROR_MODE_NOT_PERMITTED = -1,
    ERROR_RELAY_NOT_FOUND = -2,
    ERROR_INVALID_RELAY = -3,
    ERROR_INVALID_MODE = -4
};
/**
 * @class Aquarium
 * @brief 
 */
class Aquarium {
public:
    /**
     * @brief Constructs an Aquarium object.
     * @param serverManager Reference to the HTTPServerManager instance.
     * @param logger Pointer to the Logger instance.
     */
    Aquarium(HTTPServerManager& serverManager, Logger* logger);

    /**
     * @brief Initializes
     */
    void begin();

    /**
     * @brief Updates the LED state, should be called periodically.
     */
    void loop();

    static String errorToString(AquariumError error);
    // Relay management methods
    int getPinByRelayId(const String& relayName) const;
    AquariumError getRelayState(const String& relayName) const;
    AquariumError setRelayState(const String& relayName, bool state);
    AquariumError forceSetRelayState(const String& relayName, bool state);
    String getRelayStatus(const String& relayName) const;
    String getAllRelaysStatus() const;
    AquariumError openRelay(const String& relayName);
    AquariumError closeRelay(const String& relayName);
    /**
     * @brief Registers endpoints for the HTTP server.
     */
    void registerEndpoints();

    static AquariumMode stringToMode(const String& modeName);
    static String modeToString(AquariumMode mode);    
    void setMode(const AquariumMode mode);
    AquariumMode getMode() const;

    void addModeHook(std::function<void(const String&)> func) {
      _reportModeHooks.push_back(func);
    }

    void reportMode(const String& modeName);
private:
    HTTPServerManager& _serverManager; ///< Reference to the HTTPServerManager instance.
    Logger* _logger; ///< Pointer to the Logger instance.
    
    std::map<String, int> _relayMap;
   
    AquariumMode _mode;

    std::vector<std::function<void(const String&)>> _reportModeHooks; ///< List of report mode hooks.

};

#endif // AQUARIUM_H
