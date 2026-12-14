#include "QameleO_NextPM_Dust.h"
#include "QameleO_hard_conf.h"

/**
 * @brief Creates the base sensor and NextPM driver connected to SerialPMS.
 */
QameleO_NextPM_Dust::QameleO_NextPM_Dust():DustSensor(), humidity(0.0f), temperature(0.0f) {
  this->pms = new NextPM(SerialPMS);
}

/**
 * @brief Gets the last relative humidity returned by NextPM.
 * @return Relative humidity in percent.
 */
float QameleO_NextPM_Dust::getHumidity(){
  return this->humidity;
}

/**
 * @brief Gets the last temperature returned by NextPM.
 * @return Temperature in degrees Celsius.
 */
float QameleO_NextPM_Dust::getTemperature(){
  return this->temperature;
}

/**
 * @brief Gets the last PM1.0 concentration reported in ppm.
 * @return PM1.0 concentration in ppm.
 */
float QameleO_NextPM_Dust::getP1_ppm(){
  return this->p1_ppm;
}
    
/**
 * @brief Gets the last PM10 concentration reported in ppm.
 * @return PM10 concentration in ppm.
 */
float QameleO_NextPM_Dust::getP10_ppm(){
  return this->p10_ppm;
}
    
/**
 * @brief Gets the last PM2.5 concentration reported in ppm.
 * @return PM2.5 concentration in ppm.
 */
float QameleO_NextPM_Dust::getP25_ppm(){
  return this->p25_ppm;
}

/**
 * @brief Closes the serial connection used by the sensor.
 */
void QameleO_NextPM_Dust::closeDustSensor(){
  SerialPMS.end();
}

/**
 * @brief Requests that the sensor powers on.
 */
void QameleO_NextPM_Dust::wakeUp(){
  this->pms->powerOn();
}

/**
 * @brief Requests that the sensor shuts down.
 */
void QameleO_NextPM_Dust::sleep(){
  this->pms->shutdown();
}

/**
 * @brief Reads particle, temperature, and humidity data into internal fields.
 *
 * A successful particle reading updates the inherited concentration fields;
 * successful auxiliary readings update this class's temperature and humidity.
 */
void QameleO_NextPM_Dust::runDustSensorData(){
  //Serial.println(F("Next PM is mesuring --->  "));

  //Serial.println(F("(wake up and wait for stable readings) "));

  //Serial.println(F("(Send request read) "));

  if(this->pms->read_1min(this->data)){
    this->p1  = this->data.PM_UG_1_0;
    this->p10 = this->data.PM_UG_10_0;
    this->p25  = this->data.PM_UG_2_5;

    this->p1_ppm  = this->data.PM_PPM_1_0;
    this->p10_ppm = this->data.PM_PPM_10_0;
    this->p25_ppm  = this->data.PM_PPM_2_5;

    Serial.println(F("   -- OK!"));
    Serial.print(F("Data:"));

    Serial.println(F("PM 1.0 (ug/m3): "));
    Serial.print(this->p1);
    Serial.println(F(" -- PM 2.5 (ug/m3): "));
    Serial.print(this->p25);
    Serial.println(F(" -- PM 10.0 (ug/m3): "));
    Serial.print(this->p10);
    Serial.println(F(" -- OK!"));
  }else{
    Serial.println(F("  -- Failed!"));
  }

  if (this->pms->readTempHumi( temperature, humidity)){

    this->temperature = temperature;
    this->humidity = humidity;
    Serial.print("Measure Temperature nextPM : ");
    Serial.print(this->temperature);
    Serial.print(" -- ");
    Serial.print("Measure Humidity nextPM : ");
    Serial.print(this->humidity);
    Serial.println(" -- OK!");

  } else {
    Serial.println("-- QameleO_NextPM:readTempHumi() Failed!");
  }
}

/**
 * @brief Reads sensor data and stores measurements in the supplied structure.
 * @param measure Structure receiving particle, temperature, and humidity values.
 */
void QameleO_NextPM_Dust::runDustSensorData(QameleO_measure & measure){
  Serial.println(F("Next PM is mesuring --->  "));

  //Serial.println(F("(wake up and wait for stable readings) "));

  //Serial.println(F("(Send request read) "));

  if(this->pms->read_1min(this->data)){
    this->p1  = measure.pm1  = this->data.PM_UG_1_0;
    this->p10 = measure.pm10 = this->data.PM_UG_10_0;
    this->p25 = measure.pm25 = this->data.PM_UG_2_5;

    this->p1_ppm  = measure.pm1_ppm   = this->data.PM_PPM_1_0;
    this->p10_ppm = measure.pm10_ppm  = this->data.PM_PPM_10_0;
    this->p25_ppm = measure.pm25_ppm  = this->data.PM_PPM_2_5;
  
    //Serial.println(F("   -- OK!"));
    //Serial.print(F("Data:"));

    Serial.print(F(" -- PM 1.0 (ug/m3): "));
    Serial.println(this->p1);
    Serial.print(F(" -- PM 2.5 (ug/m3): "));
    Serial.println(this->p25);
    Serial.print(F(" -- PM 10.0 (ug/m3): "));
    Serial.println(this->p10);

    //Serial.print(F(" -- : "));
    //Serial.println(this->p1_ppm);
    //Serial.print(F(" -- : "));
    //Serial.println(this->p25_ppm);
    //Serial.print(F(" -- : "));
    //Serial.println(this->p10_ppm);

    Serial.println(F(" -- OK!"));
  } else {
    Serial.println(F("  -- Failed!"));
  }
    if (this->pms->readTempHumi( temperature, humidity)){

    measure.temperatureNextPM = temperature;
    measure.humidityNextPM = humidity;
    Serial.print(F("Measure Temperature nextPM : "));
    Serial.print(measure.temperatureNextPM);
    Serial.print(F(" -- "));
    Serial.print(F("Measure Humidity nextPM : "));
    Serial.print(measure.humidityNextPM);
    Serial.println(F(" -- OK!"));

  } else {
    Serial.println(F("-- QameleO_NextPM:readTempHumi() Failed!"));
  }
}

/**
 * @brief Configures the sensor power-control pin and initializes the driver.
 */
void QameleO_NextPM_Dust::setupDustSensor(){
  Serial.println(F("setup dust sensor... "));
  pinMode(PMS_CONTROL_PIN, OUTPUT);
  digitalWrite(PMS_CONTROL_PIN, LOW);

  //Configure control 
  this->pms->configure();
  delay(10);
  Serial.println(F(" (active mode actived) --OK!"));
}