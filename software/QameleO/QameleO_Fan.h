#ifndef QAMELEO_FAN_H
#define QAMELEO_FAN_H

/**
 * Controls the station fan through its configured digital output.
 */
class QameleO_Fan
{
  public :
    /**
     * @brief Creates the fan controller.
     */
    QameleO_Fan();

    /**
     * @brief Runs the fan for the configured duration, then switches it off.
     */
    void runFanProcess();

    /**
     * @brief Configures the fan control pin as an output and turns the fan off.
     */
    void setupFan();
};
#endif //QAMELEO_FAN_H
