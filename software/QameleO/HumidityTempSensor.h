#ifndef HUMIDITYTEMPSENSOR_H
#define HUMIDITYTEMPSENSOR_H

/**
 * Common interface and last-read values for humidity/temperature sensors.
 */
class HumidityTempSensor
{
  protected:
    /** 
     *  Last measured relative humidity, in percent.
     */
    float humidity;

    /**
     * Last measured temperature, in degrees Celsius.
     */
    float temperature;
    
  public:
    /**
     * @brief Initializes both measurements to zero.
     */
    HumidityTempSensor();

    /**
     * @brief Gets the most recently measured relative humidity.
     * @return Relative humidity in percent.
     */
    float getHumidity_() const;

    /**
     * @brief Gets the most recently measured temperature.
     * @return Temperature in degrees Celsius.
     */
    float getTemperature_() const;

    /**
     * @brief Reads the sensor and updates the stored measurements.
     */
    virtual void runProcess() = 0;

    /**
     * @brief Initializes the concrete humidity/temperature sensor.
     */
    virtual void setupSensor() = 0; 
  
};

#endif // HUMIDITYTEMPSENSOR_H
