#ifndef QAMELEO_SHT35_HUMIDITYTEMP_H
#define QAMELEO_SHT35_HUMIDITYTEMP_H

#include <Arduino.h>

#include "HumidityTempSensor.h"

#include "Adafruit_SHT31.h"

/**
 * Humidity/temperature sensor implementation using an I2C SHT35-compatible device.
 */
class QameleO_SHT35_HumidityTemp : public HumidityTempSensor 
{
  private:
    /** Adafruit driver instance used to communicate with the sensor. */
    Adafruit_SHT31 *_sensor;

  public:
    /** 
     * @brief Creates the SHT sensor driver instance. 
     */
    QameleO_SHT35_HumidityTemp();

    /**
     * @brief Reads temperature and humidity, updating stored values on valid readings.
     */
    void runProcess();

    /**
     * @brief Starts communication with the sensor at its configured I2C address.
     */
    void setupSensor();
};

#endif // QAMELEO_SHT35_HUMIDITYTEMP_H

