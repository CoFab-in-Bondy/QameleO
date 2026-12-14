#ifndef QAMELEO_DGT22_HUMIDITYTEMP_H
#define QAMELEO_DGT22_HUMIDITYTEMP_H

#include "HumidityTempSensor.h"
#include "QameleO_hard_conf.h"

#include <Arduino.h>
#include <DHT.h>

/**
 * Humidity/temperature sensor implementation using the DHT library.
 */
class QameleO_DHT22_HumidityTemp : public HumidityTempSensor
{
  private:

    /**
     * DHT library instance connected to the configured sensor pin.
     */
    DHT * dht;

  public:
    /**
     * @brief Creates the DHT sensor instance using the hardware configuration.
     */
    QameleO_DHT22_HumidityTemp();

    /**
     * @brief Powers the sensor, reads humidity and temperature, then powers it down.
     */
    void runProcess();

    /**
     * @brief Initializes the DHT sensor and leaves its power control low.
     */
    void setupSensor();
};

#endif //QAMELEO_DGT22_HUMIDITYTEMP_H
