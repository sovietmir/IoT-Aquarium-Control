#ifndef COMMON_H
#define COMMON_H

constexpr const char* IoTclassName = "EnergyMonitor"; // Energy Monitor


//#define INDICATOR 14        // Green LED, to inticate modes 
//#define ERROR_INDICATOR 16  // Red LED, to inticate erros 


// By default I2C: scl D5, sda D4
#define SDA_PIN 4 
#define SCL_PIN 5 

#define TEMPERATURE_PIN 16 // 
#define RELAY1_PIN 14 // 
#define RELAY2_PIN 12 // 
#define RELAY3_PIN 13 // 
#define RELAY4_PIN 15 // 
#define SELECT_PIN 2 // 
#define FLUSH_PIN  0 // 

#endif