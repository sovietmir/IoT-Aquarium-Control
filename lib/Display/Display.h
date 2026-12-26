/**
 * @file Display.h
 * @brief Display handler to show different views.
 * 
 * This class manages an OLED display's views.
 */
#ifndef DISPLAY_H
#define DISPLAY_H


#include "common.h"
#include <IoTesp8266Framework.h> ///< Only Logger/Logger.h is used 

// Библиотека для связи с экраном OLED ssd1306
#include <U8g2lib.h>
//U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, /* clock=*/ SCL_PIN, /* data=*/ SDA_PIN, /* reset=*/ U8X8_PIN_NONE); 

/**
 * @enum DisplayMode
 * @brief Defines different displays that can be shown.
 */
enum DisplayMode {
    MAIN, //< Aquarium's water temperature
    AQUARIUM, //< Aquarium's water temperature and nearby air temperature
    ENV,  ///< Eviroment temperature and humidity
    INFO, ///< 
};


struct DisplayData {
    String time;        ///< Time of the measurement  (format: YYYY-mm-dd HH:ii:ss).
    float temperature1 = NAN;     ///< Temperature in degrees Celsius.
    float temperature2 = NAN;     ///< Temperature in degrees Celsius.
    float temperatureΑΗΤ10 = NAN; ///< Temperature in degrees Celsius.
    float humidity = NAN;         ///< Humidity in percentage.
    String IP = "";               ///< Device IP address.
    String aquariumMode = "";     ///< The mode of the main logic.
};

/**
 * @class Display
 * @brief Handles LED operations and blinking modes.
 */
class Display {
public:
    /**
     * @brief Constructs an Display object.
     * @param logger Pointer to a Logger instance for debugging.
     */
    Display( Logger* logger);

    /**
     * @brief Initializes the LED on a specified GPIO pin.
     */
    void begin();

    /**
     * @brief Updates the LED state, should be called periodically.
     */
    void loop();

    /**
     * @brief 
     * @param mode The desired DisplayMode.
     */
    void setMode(DisplayMode mode);

    void cleanDisplay();
    void showMain();
    void showAquarium();
    void showEnviroment();
    void showInfo();

    void showMode();
    
   DisplayData data;

private:
    U8G2_SSD1306_128X64_NONAME_F_SW_I2C _u8g2;
    Logger* _logger;     ///< Pointer to the logger instance.
    
    DisplayMode _mode;
    bool _cleanDisplay = true;
    DisplayData _previousData;

};

#endif // DISPLAY_H
