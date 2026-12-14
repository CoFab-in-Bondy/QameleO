#ifndef DUSTSENSOR_H
#define DUSTSENSOR_H

#include "PM_Sensor.h"
#include "QameleO_struct.h"

/**
 * Common measurement storage and interface for particulate-matter sensors.
 */
class DustSensor
{
  protected :

    /**
    * PM1.0 concentration from the most recent successful reading, in µg/m³.
    */
    float p1;

    /**
     * PM10 concentration from the most recent successful reading, in µg/m³.
     */
    float p10;

    /**
     * PM2.5 concentration from the most recent successful reading, in µg/m³.
     */
    float p25;
    
    /**
     * Raw particle data returned by the concrete sensor driver.
     */
    PM_DATA data; 
  
  public : 
    /**
     * @brief Initializes the stored particle concentrations.
     */
    DustSensor();

    /**
     * @brief Closes the sensor's serial or communication interface.
     */
    virtual void closeDustSensor() = 0;

    /**
     * @brief Gets the most recently measured PM1.0 concentration.
     * @return PM1.0 concentration in µg/m³.
     */
    float getP1() const;

    /**
     * @brief Gets the most recently measured PM10 concentration.
     * @return PM10 concentration in µg/m³.
     */
    float getP10() const;

    /**
     * @brief Gets the most recently measured PM2.5 concentration.
     * @return PM2.5 concentration in µg/m³.
     */
    float getP25() const;

    /**
     * @brief Reads sensor data into the sensor's internal measurement fields.
     */
    virtual void runDustSensorData() = 0;

    /**
     * @brief Reads sensor data and stores it in the supplied measurement structure.
     * 
     * @param measure Structure in which to store the measurement values.
     */
    virtual void runDustSensorData(QameleO_measure &measure) = 0;

    /**
     * @brief Configures and initializes the concrete particulate-matter sensor.
     */
    virtual void setupDustSensor() = 0;
  
  
};

#endif // DUSTSENSOR_H