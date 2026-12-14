#include "QameleO_SHT35_HumidityTemp.h"

#include <Arduino.h>

#include "QameleO_hard_conf.h"

/**
 * Creates the driver instance used to communicate with the SHT sensor.
 */
QameleO_SHT35_HumidityTemp::QameleO_SHT35_HumidityTemp() {
  this->_sensor = new Adafruit_SHT31(Adafruit_SHT31());
}

/**
 * Reads temperature and humidity, updating stored values if both are valid.
 */
void QameleO_SHT35_HumidityTemp::runProcess() {
  //Serial.println(F("SHT35 is mesuring --->  "));

  float temperature, humidity;

  temperature = this->_sensor->readTemperature();
  humidity    = this->_sensor->readHumidity();

  if(!isnan(temperature) && !isnan(humidity)){
    this->temperature = temperature;
    this->humidity    = humidity;
    
    Serial.print(F("Humidity: "));
    Serial.print(this->humidity);
    Serial.println(F(" -- OK"));

    Serial.print(F("Temperature: "));
    Serial.print(this->temperature);
    Serial.println(F(" -- OK"));
  }else{
    Serial.println(F(" SHT 35 : Temperature and Humidity is NAN -- FAILED !"));
  }
}

/**
 * Starts communication with the sensor at the configured I2C address.
 */
void QameleO_SHT35_HumidityTemp::setupSensor() {
  Serial.print(F("Setup SHT 35 _sensor ---> "));
  if(!this->_sensor->begin(ADRESS_I2C_SHT35)){
    Serial.println(F(" FAILLED !!! "));
  }else{
    Serial.println(F("  OK "));
  }
}