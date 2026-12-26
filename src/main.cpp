
#include <Arduino.h>
#include "common.h"
#include <IoTesp8266Framework.h>
extern "C" {
#include "user_interface.h"
}
//#include <Wire.h>

#include "ADS1115Monitor.h"
#include "AHT10Monitor.h"
#include "DS18B20Monitor.h"
#include "Display.h"
#include "Aquarium.h"


//ConsoleLogger      logger;
TelnetLogger         logger;
HTTPServerManager    httpServerManager(&logger);
WiFiManager          wifiManager(httpServerManager, &logger);
OTA                  otaManager(httpServerManager, &logger);
MqttManager          mqttManager(&logger);
ConfigurationManager configManager("config", httpServerManager, &logger);

ADS1115Monitor       adsMonitor(httpServerManager, &logger);
AHT10Monitor         aht10Monitor(httpServerManager, &logger);
DS18B20Monitor       ds18b20Monitor(TEMPERATURE_PIN, httpServerManager, &logger);

Display              display(&logger);
Aquarium             aquarium(httpServerManager, &logger);


DisplayMode currentMode;


String floatToString(float input, int decimals){
  String toret = String(input, decimals);
  toret.replace('.', ','); // Replace dot with comma
  return toret;
}
  

volatile bool buttonSelectPressed = false;
unsigned long lastDebounceTime = 0;  // Last time the button was pressed
const unsigned long debounceDelay = 200;  // Debounce time in milliseconds
/**
 * This is  interrupt service routine (ISR). It should not use delay() or other
 * non  interrupt-safe functions. 
*/
void IRAM_ATTR handleButtonSelect() {
    unsigned long currentTime = millis();    
    // Check if enough time has passed since the last press
    if (currentTime - lastDebounceTime > debounceDelay) {
      buttonSelectPressed = true;
      lastDebounceTime = currentTime;  // Update the last press time
      logger.logf("handleButtonMode\n");
      
      currentMode = static_cast<DisplayMode>((currentMode + 1) % 4); 
      display.setMode(currentMode);
      display.showMode();
    }
}



void setup(void) {

  pinMode(SELECT_PIN, INPUT_PULLUP);
  pinMode(FLUSH_PIN, INPUT_PULLUP);

      // Attach interrupt to the button press (change RISING to FALLING if needed)
    attachInterrupt(digitalPinToInterrupt(SELECT_PIN), handleButtonSelect, FALLING);

  
 
  adsMonitor.addReportMetricsHook([&](adsMetrics& metrics){
    if(metrics.isValid()){
      mqttManager.publish("adc0", String(metrics.adc0).c_str());
      mqttManager.publish("adc1", String(metrics.adc1).c_str());
      mqttManager.publish("adc2", String(metrics.adc2).c_str());
      mqttManager.publish("adc3", String(metrics.adc3).c_str());
    }
  });  
  aht10Monitor.addReportMetricsHook([&](aht10Metrics& metrics){
    if(metrics.isValid()){
      mqttManager.publish("temperatureΑΗΤ10", String(metrics.temperature, 2).c_str());
      mqttManager.publish("humidity", String(metrics.humidity, 2).c_str());    
      display.data.temperatureΑΗΤ10 = metrics.temperature;
      display.data.humidity = metrics.humidity;
    }
  }); 
  ds18b20Monitor.addReportMetricsHook([&](ds18b20Metrics& metrics){
    if(metrics.isValid()){
      mqttManager.publish("temperature1", String(metrics.temperature1, 2).c_str());
      mqttManager.publish("temperature2", String(metrics.temperature2, 2).c_str()); 
      display.data.temperature1 = metrics.temperature1;
      display.data.temperature2 = metrics.temperature2;
    }
  });
  
  
  aquarium.addModeHook([&](const String& modeName){
    mqttManager.publish("aquariumMode", modeName);
    display.data.aquariumMode = modeName;
  });
  
 

  logger.begin();        ///< Essential as `Serial.begin(115200);`
  display.begin();
  
  logger.enableSystemLoggingToFS(true);
  logger.logSizeThreshold(50*1024);
  //logger.log("Start\n"); 
  //logger.checkAndRotate();
  logger.logSystem("Start");
  
    
  if (!configManager.loadConfig()) {
    logger.log("Failed to load configuration.\n");
    configManager.resetConfig();
  }
  wifiManager.setSSID(configManager.getValue("wifi.ssid", ""));
  wifiManager.setPassword(configManager.getValue("wifi.password", ""));
  wifiManager.setHostname(configManager.getValue("wifi.hostname", ""));
  wifiManager.setTimeServer(configManager.getValue("time.server", "pool.ntp.org"));
  wifiManager.setTimeZone(configManager.getValue("time.zone", ""));
  
  wifiManager.setAPSSID(configManager.getValue("wifiAP.ssid", "Aquarium_IoT"));
  wifiManager.setAPPassword(configManager.getValue("wifiAP.password", ""));

  mqttManager.setTopicPrefix("Aquarium", configManager.getValue("device.name", ""));
  mqttManager.setServer(configManager.getValue("mqtt.broker", ""));
  mqttManager.setPort(configManager.getValue("mqtt.port", 1883));
  mqttManager.setClientId(configManager.getValue("mqtt.clientId", "Aquarium"));
  mqttManager.setUsername(configManager.getValue("mqtt.username", ""));
  mqttManager.setPassword(configManager.getValue("mqtt.password", ""));

  configManager.begin();  // i.e., registerEndpoints()
  wifiManager.begin();    // i.e.: try to connect to defined (in config.json) AP, if successfull then set current datetime, registerEndpoints()
  otaManager.begin();     // i.e., registerEndpoints()
  httpServerManager.begin();
  mqttManager.begin();

  
  WiFi.localIP(); 
  display.data.IP = WiFi.localIP().toString(); 
  


  int periodicity = configManager.getValue("device.periodicity", 10000);
  adsMonitor.begin();     adsMonitor.setPeriodicity(periodicity);
  aht10Monitor.begin();   aht10Monitor.setPeriodicity(periodicity);
  ds18b20Monitor.begin(); ds18b20Monitor.setPeriodicity(periodicity);

  aquarium.begin();
  

}
 

void loop(void) {

  
  logger.loop();
  wifiManager.loop();
  httpServerManager.loop();
  mqttManager.loop();

  adsMonitor.loop();
  aht10Monitor.loop();
  ds18b20Monitor.loop();

  display.loop();
  aquarium.loop();
  
}

