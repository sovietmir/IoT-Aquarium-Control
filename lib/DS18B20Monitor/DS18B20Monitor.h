#ifndef DS18B20_MONITOR_H
#define DS18B20_MONITOR_H

// Библиотека для связи с термометром
#include <DallasTemperature.h>
#include "common.h"
#include <IoTesp8266Framework.h> ///< Only HTTPServerManager/HTTPServerManager.h, Logger/Logger.h and Sensor/Sensor.h are used 
#include <ArduinoJson.h>
#include <vector>


/**
 * @struct ds18b20Metrics
 * @brief Structure to hold DS18B20 sensor metrics such as temperature and humidity.
 */
struct ds18b20Metrics {
    String time;        ///< Time of the measurement  (format: YYYY-mm-dd HH:ii:ss).
    float temperature1 = NAN;  ///< Temperature in degrees Celsius.
    float temperature2 = NAN;  ///< Temperature in degrees Celsius.

    void toJson(JsonDocument& doc) const {
        doc["time"] = time;
        if(isValidTemperature1()){
          doc["temperature1"] = temperature1;
        }
        if(isValidTemperature2()){
          doc["temperature2"] = temperature2;
        }
    }
    bool isValidTemperature1() const {
        return !isnan(temperature1) && temperature1>-127;
    }
    bool isValidTemperature2() const {
        return !isnan(temperature2) && temperature2>-127;
    }
    bool isValid() const {
        return isValidTemperature1() && isValidTemperature2();
    }
};

/**
 * @class DS18B20Monitor
 * @brief Class to monitor temperature DS18B20 sensor.
 * 
 * This class provides methods to interact with sensor DS18B20. It supports periodic 
 * reading data from the sensor, thus monitoring it, as well as handling HTTP API calls 
 * for retriving last data read amd setting the periodicity of readings.  The
 * later is done by registering paths `/api/getLastMetricsDS18B20`, 
 * `/api/getPeriodicityDS18B20` and `/api/setPeriodicityDS18B20`,respectfully. 
 */
class DS18B20Monitor : public Sensor<ds18b20Metrics>  {
public:
    /**
     * @brief Constructor for DS18B20Monitor.
     * @param DATA_PIN Pin numner where the data signal of the sensor is connected.
     * @param serverManager Reference to the HTTPServerManager instance.
     * @param logger Pointer to the Logger instance.
     */
    DS18B20Monitor(uint8_t DATA_PIN, HTTPServerManager& serverManager, Logger* logger);

    /**
     * @brief Initializes the DS18B20 sensor.
     */
    void begin() override;

    /**
     * @brief Reads the current metrics from the DS18B20 sensor.
     * @return The read metrics.
     */
    ds18b20Metrics read() override;

    /**
     * @brief Logs the metrics to the logger.
     * @param metric The metrics to log.
     */
    void logMetrics(const ds18b20Metrics& metric) override;


    /**
     * @brief Registers endpoints for the HTTP server.
     */
    void registerEndpoints() override;

    String findDevices();
    String getAddressString(DeviceAddress deviceAddress);

    String testTimigns();
    uint32_t runTest(int runs);

private:
    OneWire _oneWire;      // OneWire must be declared before DallasTemperature
    DallasTemperature _DallasTemperature;       // DallasTemperature member (not a pointer)
};

#endif