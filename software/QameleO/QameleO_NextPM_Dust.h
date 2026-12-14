#ifndef QAMELEO_NEXTPM_DUST_H
#define QAMELEO_NEXTPM_DUST_H

#include <Arduino.h>

#include "NextPM.h"
#include "DustSensor.h"
#include "QameleO_struct.h"

/**
 * DustSensor implementation for the NextPM particulate-matter sensor.
 */
class QameleO_NextPM_Dust : public DustSensor
{
  private :

    /**
     * NextPM driver connected to the configured particulate-sensor serial port.
     */
    NextPM * pms;

    /** Last PM1.0 concentration reported in ppm. */
    float p1_ppm;
    /** Last PM10 concentration reported in ppm. */
    float p10_ppm;
    /** Last PM2.5 concentration reported in ppm. */
    float p25_ppm;

    /** Last temperature reported by the NextPM sensor, in degrees Celsius. */
    float temperature;
    /** Last relative humidity reported by the NextPM sensor, in percent. */
    float humidity;

  public :
    /**
     * @brief Creates the NextPM driver and initializes the base sensor.
     */
    QameleO_NextPM_Dust();

    /** @return Last PM1.0 concentration reported in ppm. */
    float getP1_ppm();
    
    /** @return Last PM10 concentration reported in ppm. */
    float getP10_ppm();
    
    /** @return Last PM2.5 concentration reported in ppm. */
    float getP25_ppm();

    /** @return Last relative humidity reported by the sensor, in percent. */
    float getHumidity();

    /** @return Last temperature reported by the sensor, in degrees Celsius. */
    float getTemperature();

    /**
     * @brief Closes the serial connection to the sensor.
     */
    void closeDustSensor();

    /**
     * @brief Reads particle, temperature, and humidity data into internal fields.
     */
    void runDustSensorData();

    /**
     * @brief Reads sensor data and copies measurements to the supplied structure.
     * @param measure Structure to receive particle, temperature, and humidity values.
     */
    void runDustSensorData(QameleO_measure &measure);

    /**
     * @brief Configures the sensor control pin and initializes the NextPM driver.
     */
    void setupDustSensor();

    /** @brief Powers on the NextPM sensor. */
    void wakeUp();

    /** @brief Requests the NextPM sensor to shut down. */
    void sleep();
};

#endif //QAMELEO_NEXTPM_DUST_H
