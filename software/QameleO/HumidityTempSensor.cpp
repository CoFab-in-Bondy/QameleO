#include "HumidityTempSensor.h"

/**
 * @brief Initializes both stored measurements to zero.
 */
HumidityTempSensor::HumidityTempSensor() : humidity(0.0f), temperature(0.0f) 
{}

/**
 * @brief Gets the last stored relative humidity.
 * @return Relative humidity in percent.
 */
float HumidityTempSensor::getHumidity_() const
{
  return this->humidity;
}
/**
 * @brief Gets the last stored temperature.
 * @return Temperature in degrees Celsius.
 */
float HumidityTempSensor::getTemperature_() const
{
  return this->temperature;
}
