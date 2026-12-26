#include "Display.h"

Display::Display(Logger* logger) 
    : _u8g2(U8G2_R0, /* clock=*/ SCL_PIN, /* data=*/ SDA_PIN, /* reset=*/ U8X8_PIN_NONE), 
      _logger(logger) 
      {}

void Display::begin() {
  _u8g2.begin();
  _u8g2.setFlipMode(1); //< 180 degree rotation of the internal frame buffer.

  _u8g2.clearBuffer();					        // Очистка буфера (внутренняя память)
  _u8g2.setFont(u8g2_font_6x13_t_cyrillic);	// Выбор шрифта
  _u8g2.drawUTF8(16,64,"Инициализация...");	// Запись текста
  _u8g2.sendBuffer();
}

void  Display::cleanDisplay(){
  if(_cleanDisplay){
    //Display dimensions 128X64
    _u8g2.setDrawColor(0);
    _u8g2.drawBox(0, 0, 128, 48); // Очистить основную (голубого цвета) область экрана 
    _u8g2.setDrawColor(1);

    _u8g2.setDrawColor(0);
    _u8g2.drawBox(0, 48, 128, 16); // Очистить жёлтого цвета область экрана 
    _u8g2.setDrawColor(1);
    _cleanDisplay = false;
  }
}

void Display::showMain(){
   if(!_cleanDisplay && _previousData.temperature1==data.temperature1){
    return;
   }
   
   String waterTemperature = String(data.temperature1, 0);   
   cleanDisplay();

  _u8g2.setDrawColor(0);
  _u8g2.drawBox(0, 0, 90, 48); // Очистить область temperatury 
  _u8g2.setDrawColor(1);

  _u8g2.setFont(u8g2_font_logisoso42_tf );  // макс. ширина 50; макс. высота 62; capital A 42  
  _u8g2.drawUTF8(28, 46, waterTemperature.c_str());

  _u8g2.setFont(u8g2_font_logisoso20_tf); //
  _u8g2.drawUTF8(90, 30, String(String("°C")).c_str());


  _u8g2.setFont(u8g2_font_6x13_t_cyrillic);	// Выбор шрифта
  _u8g2.drawUTF8(16, 62, "Температура воды");

  
  _u8g2.sendBuffer();

  _previousData.temperature1 = data.temperature1;
}

void Display::showInfo(){
  String waterTemperature = String(data.temperature1, 0);
  String airTemperature = String(data.temperature2, 0);
  String envTemperature = String(data.temperatureΑΗΤ10, 0);
  String humidity = String(data.humidity, 0);
  String IP = data.IP;
  String aquariumMode = data.aquariumMode;

  cleanDisplay();
/*
  _u8g2.setFont(u8g2_font_6x13_t_cyrillic);	// Выбор шрифта
  _u8g2.drawUTF8(16, 62, "Окружающая среда");

  _u8g2.setFont(u8g2_font_6x12_t_cyrillic );	// Выбор шрифта
  _u8g2.drawUTF8(0, 12, "Температура");
  _u8g2.drawUTF8(70, 12, "Влажность");

  //Окружающая среда
  //Температура воздуха 
  //Влажность воздуха

  _u8g2.setFont(u8g2_font_courR24_tf);  // https://github.com/olikraus/u8g2/wiki/fntgrpadobex11#courr24
  _u8g2.drawUTF8(0, 48, waterTemperature.c_str());

  _u8g2.setFont(u8g2_font_ncenR18_tf);
  _u8g2.drawUTF8(38, 42, "°C");


  _u8g2.setFont(u8g2_font_ncenR24_tn);  // макс. ширина 19, макс. высота 31
  _u8g2.drawUTF8(70, 48, humidity.c_str());

  _u8g2.setFont(u8g2_font_ncenR18_tf);
  _u8g2.drawUTF8(108, 42, "%");
  */

  _u8g2.clearBuffer();              // Очистка буфера
  _u8g2.setFont(u8g2_font_5x7_tf);  // Загрузка шрифта (латиница)
  _u8g2.drawUTF8(0, 64, String("IP: " + IP).c_str());
  
  _u8g2.setFont(u8g2_font_6x13_t_cyrillic);	// Выбор шрифта
  _u8g2.drawUTF8(2, 13, "Режим: ");
  String modeRu = "Неизвестный ";
  if(aquariumMode == "manual")         modeRu = "Ручной";
  if(aquariumMode == "automatic")      modeRu = "Автомат";
  if(aquariumMode == "semi-automatic") modeRu = "Полуавтомат";
  _u8g2.drawUTF8(40, 13, modeRu.c_str());
  //Ручной 
  //Автомат
  //Полуавтомат
  //Неизвестный
  //

  _u8g2.setFont(u8g2_font_6x13_t_cyrillic);	// Выбор шрифта
  _u8g2.drawUTF8(2,  26, "Log level: ");
  _u8g2.drawUTF8(60, 26, _logger->levelToString(_logger->getVerbosity()).c_str());

  _u8g2.sendBuffer();
}


void Display::showAquarium(){
   String waterTemperature = String(data.temperature1, 0);
   String airTemperature   = String(data.temperature2, 0);
  
   cleanDisplay();

  _u8g2.setFont(u8g2_font_6x13_t_cyrillic);	// Выбор шрифта
  _u8g2.drawUTF8(32, 62, "Аквариум");

  _u8g2.setFont(u8g2_font_6x12_t_cyrillic );	// Выбор шрифта
  _u8g2.drawUTF8(0, 12,  "Вода");
  _u8g2.drawUTF8(70, 12, "Воздух");

  //Аквариум
  //Вода
  //Воздух

  _u8g2.setFont(u8g2_font_timR24_tf);  // https://github.com/olikraus/u8g2/wiki/fntgrpadobex11#courr24
  _u8g2.drawUTF8(0, 48, waterTemperature.c_str());

  _u8g2.setFont(u8g2_font_courR12_tf);  // https://github.com/olikraus/u8g2/wiki/fntgrpadobex11#courr12
  _u8g2.drawUTF8(38, 42, "°C");


  _u8g2.setFont(u8g2_font_timR24_tn);  // макс. ширина 19, макс. высота 31
  _u8g2.drawUTF8(70, 48, airTemperature.c_str());

  _u8g2.setFont(u8g2_font_courR12_tf);
  _u8g2.drawUTF8(108, 42, "°C");
  
  _u8g2.sendBuffer();
}

void Display::showEnviroment(){
   String temperature = String(data.temperatureΑΗΤ10, 0);
   String humidity = String(data.humidity, 0);
  
   cleanDisplay();
  _u8g2.setFont(u8g2_font_6x13_t_cyrillic);	// Выбор шрифта
  _u8g2.drawUTF8(16, 62, "Окружающая среда");

  _u8g2.setFont(u8g2_font_6x12_t_cyrillic );	// Выбор шрифта
  _u8g2.drawUTF8(0, 12, "Температура");
  _u8g2.drawUTF8(70, 12, "Влажность");

  //Окружающая среда
  //Температура воздуха 
  //Влажность воздуха

  _u8g2.setFont(u8g2_font_ncenR24_tn);  // макс. ширина 19, макс. высота 31
  _u8g2.drawUTF8(0, 48, temperature.c_str());

  _u8g2.setFont(u8g2_font_ncenR18_tf);
  _u8g2.drawUTF8(38, 42, "°C");


  _u8g2.setFont(u8g2_font_ncenR24_tn);  // макс. ширина 19, макс. высота 31
  _u8g2.drawUTF8(70, 48, humidity.c_str());

  _u8g2.setFont(u8g2_font_ncenR18_tf);
  _u8g2.drawUTF8(108, 42, "%");
  
  _u8g2.sendBuffer();
}

void Display::showMode(){
  switch (_mode) {
    case MAIN:
      showMain();
      break;
    case AQUARIUM:
      showAquarium();
      break;
    case ENV:
      showEnviroment();
      break;      
    case INFO:
      showInfo();
      break;
  }
}
void Display::setMode(DisplayMode mode) {
    _mode = mode;
    _cleanDisplay = true;
}

void Display::loop(){
  showMode();
}
