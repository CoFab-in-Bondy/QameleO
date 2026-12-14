#include "QameleO_Fan.h"

#include <Arduino.h>
#include "QameleO_hard_conf.h"


/**
 * @brief Creates the fan controller.
 */
QameleO_Fan::QameleO_Fan()
{
}

/**
 * @brief Runs the fan for FAN_DELAY milliseconds and then switches it off.
 */
void QameleO_Fan::runFanProcess()
{
  digitalWrite(FAN_CONTROL_PIN, HIGH);
  Serial.print("Fan... (running) ");
  delay(FAN_DELAY);
  digitalWrite(FAN_CONTROL_PIN, LOW);
  Serial.println("(stopped) -- OK!");
}

/**
 * @brief Configures the fan control pin as an output and turns the fan off.
 */
void QameleO_Fan::setupFan()
{
  Serial.print("setup Fan... ");
  pinMode(FAN_CONTROL_PIN, OUTPUT);
  digitalWrite(FAN_CONTROL_PIN, LOW);
  Serial.println(" -- OK!");
}
