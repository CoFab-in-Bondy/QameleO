#include "QameleO_GSM_Tel.h"

#include "QameleO_conf.h"
#include "QameleO_hard_conf.h"

char QameleO_GSM_Tel::_unix_time [11] = "";
unsigned long QameleO_GSM_Tel::_nbUnixTimeReceive = 0;

QameleO_GSM_Tel::QameleO_GSM_Tel() {}

/**
 * 
 */
bool QameleO_GSM_Tel::begin() {
  if (!this->_modem.begin(SerialGSM)) {
    return false;
  }

  if(!this->_modem.mqttsetClient(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASS)) {
    return false;
  }

  if(!this->_modem.mqttsetCallback(QameleO_GSM_Tel::_mqttCallbackRouter)) {
    return false;
  }
  
  return true;
}

// Minimum delay between two modem restarts, to limit PIN attempts and wasted time
static const unsigned long MODEM_RESET_MIN_INTERVAL_MS = 600000UL;

bool QameleO_GSM_Tel::_ensureSim() {
  if(this->_modem.isSIMReady()) {
    return true;
  }

  if(this->_modem.simUnlock(GSM_PIN_CODE)) {
    return true;
  }

  bool resetAllowed = !this->_modemResetDone ||
                      (millis() - this->_lastModemReset >= MODEM_RESET_MIN_INTERVAL_MS);
  if(!resetAllowed) {
    return false;
  }
  this->_modemResetDone = true;
  this->_lastModemReset = millis();

  Serial.println(F("SIM non detectee : redemarrage du modem ..."));
  if(!this->_modem.reset()) {
    return false;
  }

  // Waits for the SIM to be detected before sending the PIN again
  for(uint8_t i = 0; i < 15; i++) {
    if(this->_modem.isSIMReady()) {
      return true;
    }
    delay(2000);
  }

  return this->_modem.simUnlock(GSM_PIN_CODE);
}

bool QameleO_GSM_Tel::_ensureData() {
  if(this->_modem.isDataConnected()) {
    return true;
  }

  if(!this->_ensureSim()) {
    return false;
  }
  delay(2000);

  for(uint8_t i = 0; i < 3; i++) {
    if(this->_modem.networkConnect(GSM_APN)) {
      return true;
    } 
    delay(3000);
  } 

  return false;
}


bool QameleO_GSM_Tel::_ensureMqtt() {

  if(this->_modem.mqttisConnected()) {
    return true;
  }

  if(!this->_ensureData()) {
    return false;
  }

  return this->_modem.mqttconnect(MQTT_HOST, MQTT_PORT);
}


bool QameleO_GSM_Tel::sendData(const char * msg) {
  if(msg == nullptr || msg[0] == '\0') {
    return false;
  }

  if(!this->_ensureMqtt()) {
    return false;
  }

  if(!this->_modem.mqttpublish(MQTT_TOPIC, msg)) {
    return false;
  }

  //addOneSendMeasure();

  return true;
}

bool QameleO_GSM_Tel::_subscribeTimer() {
  if(!this->_ensureMqtt()) {
    return false;
  }

  return this->_modem.mqttsubscribe(MQTT_TOPIC_TIME);
}


void QameleO_GSM_Tel::_mqttCallbackRouter(const char* topic, const char* payload, uint16_t length) {
  //Serial.println("=============================================================");
  //Serial.print("Topic   = "); Serial.println(topic);
  //Serial.print("Contenu = "); Serial.println(payload);
  //Serial.print("Taille  = "); Serial.println(length);
  //Serial.println("=============================================================");

  if(topic != nullptr && strcmp(topic, MQTT_TOPIC_TIME) == 0) {
    _saveUnixTime(payload, length);
  }
}

bool QameleO_GSM_Tel::_saveUnixTime(const char * payload, uint16_t length) {
  if(payload == nullptr || length != 10) {
    return false;
  }

  memcpy(_unix_time, payload, length);
  _unix_time[length] = '\0';

  addOneReceiveTime();

  return true;
}

const char * QameleO_GSM_Tel::getUnixTime() const {
  return this->_unix_time; 
}

unsigned long QameleO_GSM_Tel::getNbUnixTimeReceive() const {
  return this->_nbUnixTimeReceive; 
}

unsigned long QameleO_GSM_Tel::getNbSendMeasure() const {
  return this->_nbSendMeasure;
}


bool QameleO_GSM_Tel::requestUnixTime() {
  return this->_subscribeTimer();
}

void QameleO_GSM_Tel::loop() {
  this->_modem.loop();
}

void QameleO_GSM_Tel::loopFor(int timer) {
  this->_modem.loopFor(timer);
}


void QameleO_GSM_Tel::addOneSendMeasure() {
  this->_nbSendMeasure++;
}

void QameleO_GSM_Tel::addOneReceiveTime() {
  _nbUnixTimeReceive++;
}
