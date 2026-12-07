#ifndef DATAMESSAGE_H
#define DATAMESSAGE_H

#include "QameleO_struct.h"

#include <Arduino.h>

class DataMessage 
{
  private :
    bool _dustSensor;                       // Indicates if the dust sensor is active
    bool _humTempSensor;                     // Indicates if the humidity and temperature sensor is active

    char _message [150];                      // Buffer to store the message being built    
    int _messageID;                           // Identifier for the message being built

    static unsigned long unixTime;           // Stores the current Unix time
    static uint32_t lastUpdateTimeClock;     // Stores the last update time of the clock

    /**
     * @brief Builds the sensor message
     * @param data The data to include in the message
     * @param nbReboot The number of reboots
     * @return The constructed message as a C-string
     */
    const char * _buildCapteurMessage(const char * data, int nbReboot);

  public :
    /**
     * @brief Constructs a new DataMessage object
     */
    DataMessage();

    /**
     * @brief Builds the sensor message
     * @param data The data to include in the message
     * @param nbReboot The number of reboots
     */
    void buildCapteurMessage(const char * data, int nbReboot);

    /**
     * @brief Creates a new message with the given data and reboot count
     * @param data The sensor data to include in the message
     * @param nbReboot The number of reboots
     * @return The constructed message as a C-string
     */
    const char * createMessage(QameleO_measure data, int nbReboot);

    /**
     * @brief Checks if the clock is negative and updates the message accordingly
     * @param msg The message to update
     * @param nbRebootMax The maximum number of reboots
     * @return The updated message as a C-string
     */
    const char * haveNegativeClock(char * msg, int nbRebootMax);

    /**
     * @brief Checks if the Unix time is set and updates the message accordingly
     * @param msg The message to update
     * @param capacity The capacity of the message buffer
     * @return The updated message as a C-string
     */
    const char * haveUnixTime(char * msg, size_t capacity);

    /**
     * @brief Sets the Unix time
     * @param n The Unix time to set
     */
    static void setUnixTime(unsigned long n);

    /**
     * @brief Checks if the Unix time is set
     * @return True if the Unix time is set, false otherwise
     */
    bool unixTimeIsSet();

    /**
     * @brief Gets the current Unix time
     * @return The current Unix time
     */
    static unsigned long getUnixTime();
};

#endif //DATAMESSAGE_H