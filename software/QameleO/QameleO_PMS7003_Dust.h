#ifndef QAMELEO_PMS7003_DUST_H
#define QAMELEO_PMS7003_DUST_H

#include <Arduino.h>
#include "PMS7003.h"

#include "DustSensor.h"
#include "QameleO_struct.h"
#include "QameleO_hard_conf.h"

/**
 * DustSensor implementation for the PMS7003 particulate-matter sensor.
 */
class QameleO_PMS7003_Dust : public DustSensor
{
  private:
    /**
     * PMS7003 driver connected to the configured sensor serial port and control pin.
     */
    PMS7003 *pms;

  public:
    /**
     * @brief Creates the PMS7003 driver instance.
     */
    QameleO_PMS7003_Dust();

    /**
     * @brief Closes the serial connection to the sensor.
     */
    void closeDustSensor();

    /**
     * @brief Reads particle concentrations into the sensor's internal fields.
     */
    void runDustSensorData();

    /**
     * @brief Reads particle concentrations into the supplied measurement structure.
     * @param measure Structure to receive PM1.0, PM2.5, and PM10 values.
     */
    void runDustSensorData(QameleO_measure &measure);

    /**
     * @brief Configures the sensor control pin and initializes the PMS7003 driver.
     */
    void setupDustSensor();
};

#endif //QAMELEO_PMS7003_DUST_H
