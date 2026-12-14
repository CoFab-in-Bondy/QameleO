#ifndef QAMELEO_BOOT_SYSTEM_H
#define QAMELEO_BOOT_SYSTEM_H

#include "QameleO_conf.h"
#include "QameleO_SD.h"

void processRebootWatchdog();

/**
 * Manages the reboot watchdog and persists reboot timing information.
 */
class QameleO_Boot_System
{
  private :
    /** Number of watchdog timer ticks since the last reset. */
    static long watchdog_courant;
    
    /** Tick count at which the watchdog initiates a reboot. */
    const long watchdog_max = REBOOT_DELAY;
    /** Interval between watchdog ticks, in milliseconds. */
    const long watchdog_delay = 60000;

    /** SD-card interface used to read and persist reboot data. */
    QameleO_SD *sd;

    /**
     * Number of reboots loaded from the SD-card backup.
     */
    static int nbReboot;
    
    /**
     * Resets the elapsed watchdog tick count to zero.
     */
    void razWatchdog();

  public :
  
    /**
     * Creates the watchdog manager and its SD-card interface.
     */
    QameleO_Boot_System();

    /**
     * Increments the elapsed watchdog tick count.
     */
    void addOne();
        
    /**
     * Gets the reboot count loaded from the SD card.
     * @return Number of recorded reboots.
     */
    int getNbReboot();
    
    /**
     * Gets the current elapsed watchdog tick count.
     * @return Current tick count.
     */
    long getTheCurrentWatchdog();

    /**
     * Gets the tick threshold that triggers a watchdog reboot.
     * @return Watchdog reboot threshold.
     */
    long getWatchdogMax();
     
    /**
     * Schedules a watchdog reboot by setting the counter to its threshold.
     */
    void reboot_now();

    /**
     * Saves the elapsed time for the next reboot to the SD-card backup.
     */
    void saveTimeSpent();

    /**
     * Loads the reboot count from the SD-card backup.
     */
    void setNbReboot();
    
    /**
     * Resets and starts the periodic watchdog timer.
     */
    void startMyWatchdog();

    /**
     * Stops the periodic watchdog timer.
     */
    void stopMyWatchdog();

};

#endif //QAMELEO_BOOT_SYSTEM_H
