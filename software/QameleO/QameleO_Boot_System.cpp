#include "QameleO_Boot_System.h"


#include "QameleO_SD.h"
#include <Arduino.h>
#include <MsTimer2.h>
#include <avr/wdt.h>

QameleO_Boot_System syst;

/**
 * Timer callback that advances the watchdog and forces a reboot at its limit.
 */
void processRebootWatchdog()
{
    syst.addOne();
    Serial.println("watchdog courant got up\n");
    if ((syst.getTheCurrentWatchdog() ) >= syst.getWatchdogMax())
    {
      Serial.println("reboot via watchdog");
      syst.saveTimeSpent();
      MsTimer2::stop();
      wdt_enable(WDTO_500MS);
      delay(500);
   }
}

/**
 * Creates the SD-card interface used for reboot tracking.
 */
QameleO_Boot_System::QameleO_Boot_System()
{
  sd = new QameleO_SD();
}

long QameleO_Boot_System::watchdog_courant = 0;
int QameleO_Boot_System::nbReboot = 0;

/**
 * Increments the elapsed watchdog tick count.
 */
void QameleO_Boot_System::addOne()
{
  watchdog_courant++;
}

/**
 * Gets the number of reboots loaded from the SD-card backup.
 */
int QameleO_Boot_System::getNbReboot()
{
  return this->nbReboot;
}

/**
 * Loads the reboot count from the SD-card backup.
 */
void QameleO_Boot_System::setNbReboot()
{
  this->nbReboot=sd->readNbReboot();
}

/**
 * Gets the current elapsed watchdog tick count.
 */
long QameleO_Boot_System::getTheCurrentWatchdog()
{
  return watchdog_courant;
}

/**
 * Gets the number of ticks after which a reboot is triggered.
 * @return Watchdog reboot threshold.
 */
long QameleO_Boot_System::getWatchdogMax()
{
  return this->watchdog_max;
}

/**
 * Resets the elapsed watchdog tick count to zero.
 */
void QameleO_Boot_System::razWatchdog()
{
  watchdog_courant=0;
}

/**
 * Schedules a watchdog reboot by setting the counter to its threshold.
 */
void QameleO_Boot_System::reboot_now()
{
  MsTimer2::stop();
  watchdog_courant = watchdog_max;
  Serial.println(F("rebooting via reboot_now\n"));
  MsTimer2::set(10, processRebootWatchdog);
  MsTimer2::start();
}

/**
 * Persists elapsed time for the next reboot in the SD-card backup.
 */
void QameleO_Boot_System::saveTimeSpent()
{
  sd->saveOnBackup(this->nbReboot+1);
}

/**
 * Resets and starts the periodic watchdog timer.
 */
void QameleO_Boot_System::startMyWatchdog()
{
  this->razWatchdog();
  MsTimer2::set(watchdog_delay, processRebootWatchdog);
  MsTimer2::start();
  Serial.println(F("start watchdog"));
}

/**
 * Stops the periodic watchdog timer.
 */
void QameleO_Boot_System::stopMyWatchdog()
{
  MsTimer2::stop();
}
