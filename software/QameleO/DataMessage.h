#ifndef DATAMESSAGE_H
#define DATAMESSAGE_H

#include "QameleO_struct.h"

#include <Arduino.h>

/**
 * Builds and updates the semicolon-delimited messages sent by the station.
 */
class DataMessage 
{
  private :
    bool _dustSensor;                        // Indicates if a dust sensor is enabled
    bool _humTempSensor;                     // Indicates if a humidity/temperature sensor is enabled

    char _message [150];                     // Buffer containing the most recently built message
    int _messageID;                          // Identifier of the most recently built message

    static unsigned long unixTime;           // Unix time recorded at lastUpdateTimeClock
    static uint32_t lastUpdateTimeClock;      // Millis value at which unixTime was recorded

    /**
     * @brief Prefixes sensor data with the station and message metadata.
     * @param data Sensor measurements formatted as a C-string.
     * @param nbReboot Number of station reboots.
     * @return The message stored in the internal buffer.
     */
    const char * _buildCapteurMessage(const char * data, int nbReboot);

  public :
    /**
     * @brief Constructs a message builder and detects enabled sensor types.
     */
    DataMessage();

    /**
     * @brief Advances the message identifier.
     * @param data Reserved for sensor data; currently unused.
     * @param nbReboot Reserved for the reboot count; currently unused.
     */
    void buildCapteurMessage(const char * data, int nbReboot);

    /**
     * @brief Formats enabled measurements and builds a complete station message.
     * @param data Sensor measurements to format.
     * @param nbReboot Number of station reboots.
     * @return The constructed message, or nullptr if formatting fails.
     */
    const char * createMessage(QameleO_measure data, int nbReboot);

    /**
     * @brief Replaces "millis;reboot" by the negative time elapsed since the measure,
     *        including the boots that happened since (see the backup file)
     * @param msg Mutable message whose first fields are timestamp and reboot count
     * @param nbRebootMax Current reboot count, used when reading the stored backup
     * @param capacity Capacity of the writable message buffer
     * @return The updated message, or nullptr (message unchanged) if it cannot be processed
     */
    const char * haveNegativeClock(char * msg, int nbRebootMax, size_t capacity);

    /**
     * @brief Replaces the negative elapsed time at the start of the message by the Unix time
     *        (or -1 if the Unix time is unknown). Expects the output of haveNegativeClock().
     * @param msg Mutable message starting with the negative elapsed time in milliseconds
     * @param capacity Capacity of the writable message buffer
     * @return The updated message, or nullptr if parsing or capacity checks fail
     */
    const char * haveUnixTime(char * msg, size_t capacity);

    /**
     * @brief Sets the Unix clock base and records the current millis value.
     * @param n Unix timestamp in seconds.
     */
    static void setUnixTime(unsigned long n);

    /**
     * @brief Checks whether a nonzero Unix clock base has been set.
     * @return true if Unix time is set, false otherwise.
     */
    bool unixTimeIsSet();

    /**
     * @brief Gets the estimated current Unix time, accounting for elapsed millis.
     * @return Current Unix timestamp in seconds.
     */
    static unsigned long getUnixTime();
};

#endif //DATAMESSAGE_H