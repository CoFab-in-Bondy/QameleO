#ifndef TEL0177_COMMAND_AT_H
#define TEL0177_COMMAND_AT_H

/**
 * @file TEL0177_Command_AT.h
 * @brief Centralise les commandes AT envoyées au module ainsi que les
 *        réponses/URC attendus en retour.
 *
 * Objectif : avoir un seul endroit à vérifier/mettre à jour si la syntaxe
 * AT du firmware Air780E change, plutôt que des littéraux éparpillés dans
 * TEL0177_Network.cpp / TEL0177_MQTT.cpp / TEL0177_AT_Core.cpp.
 *
 * Les macros suffixées `_FMT` sont des gabarits destinés à
 * `snprintf()`/`sscanf()` : la logique d'appel (arguments, ordre, traitement
 * du résultat) reste dans les fichiers .cpp correspondants.
 */

// ============================================================================
// COMMANDES ENVOYÉES AU MODEM
// ============================================================================

// --- Modem ---
#define TEL_CMD_AT                  "AT"

#ifndef TEL_CMD_RESET
#define TEL_CMD_RESET               "AT+RESET"
#endif

// --- SIM ---
#define TEL_CMD_CPIN_QUERY          "AT+CPIN?"
#define TEL_CMD_CPIN_UNLOCK_FMT     "AT+CPIN=\"%s\""               // %s = pin

// --- Réseau ---
#define TEL_CMD_CREG_QUERY          "AT+CREG?"
#define TEL_CMD_CGREG_QUERY         "AT+CGREG?"
#define TEL_CMD_CEREG_QUERY         "AT+CEREG?"
#define TEL_CMD_CSQ                 "AT+CSQ"
#define TEL_CMD_COPS_QUERY          "AT+COPS?"

// --- Data / PDP ---
#define TEL_CMD_CGATT_QUERY         "AT+CGATT?"
#define TEL_CMD_CGATT_ON            "AT+CGATT=1"
#define TEL_CMD_CGATT_OFF           "AT+CGATT=0"
#define TEL_CMD_CGACT_QUERY         "AT+CGACT?"
#define TEL_CMD_CGACT_ON_FMT        "AT+CGACT=1,%d"                // %d = contextId
#define TEL_CMD_CGACT_OFF_FMT       "AT+CGACT=0,%d"                // %d = contextId
#define TEL_CMD_CGDCONT_FMT         "AT+CGDCONT=%d,\"%s\",\"%s\""  // %d = contextId, %s = pdpType, %s = apn
#define TEL_CMD_CGAUTH_ON_FMT       "AT+CGAUTH=%d,1,\"%s\",\"%s\"" // %d = contextId, %s = user, %s = pass
#define TEL_CMD_CGAUTH_OFF_FMT      "AT+CGAUTH=%d,0,\"\",\"\""     // %d = contextId
#define TEL_CMD_CGPADDR_FMT         "AT+CGPADDR=%d"                // %d = contextId

// --- Informations module / SIM ---
#define TEL_CMD_CGSN                "AT+CGSN"
#define TEL_CMD_CCID                "AT+CCID"
#define TEL_CMD_CIMI                "AT+CIMI"
#define TEL_CMD_CGMI                "AT+CGMI"
#define TEL_CMD_CGMM                "AT+CGMM"
#define TEL_CMD_CGMR                "AT+CGMR"

// --- MQTT ---
#define TEL_CMD_MCONFIG_FMT         "AT+MCONFIG=\"%s\",\"%s\",\"%s\"" // %s = clientId, %s = user, %s = pass
#define TEL_CMD_MIPSTART_FMT        "AT+MIPSTART=\"%s\",\"%u\""       // %s = host, %u = port
#define TEL_CMD_MIPCLOSE            "AT+MIPCLOSE"
#define TEL_CMD_MCONNECT_FMT        "AT+MCONNECT=%d,%d"               // %d = cleanSession, %d = keepAlive
#define TEL_CMD_MDISCONNECT         "AT+MDISCONNECT"
#define TEL_CMD_MQTTSTATU           "AT+MQTTSTATU"
#define TEL_CMD_MPUB_FMT            "AT+MPUB=\"%s\",%d,%d,\"%s\""     // %s = topic, %d = qos, %d = retain, %s = payload
#define TEL_CMD_MSUB_FMT            "AT+MSUB=\"%s\",%d"               // %s = topic, %d = qos
#define TEL_CMD_MUNSUB_FMT          "AT+MUNSUB=\"%s\""                // %s = topic


// ============================================================================
// RÉPONSES / URC ATTENDUS DU MODEM
// ============================================================================

#define TEL_RESP_OK                 "OK"
#define TEL_RESP_ERROR               "ERROR"
#define TEL_RESP_CME_ERROR          "+CME ERROR"
#define TEL_RESP_CMS_ERROR          "+CMS ERROR"

#define TEL_RESP_CPIN_READY         "+CPIN: READY"
#define TEL_RESP_SIM_PIN            "SIM PIN"
#define TEL_RESP_SIM_PUK            "SIM PUK"
#define TEL_RESP_NOT_READY          "NOT READY"
#define TEL_RESP_BUSY               "BUSY"

#define TEL_RESP_CREG_PREFIX        "+CREG:"
#define TEL_RESP_CGREG_PREFIX       "+CGREG:"
#define TEL_RESP_CEREG_PREFIX       "+CEREG:"
#define TEL_RESP_CSQ_PREFIX         "+CSQ:"
#define TEL_RESP_COPS_PREFIX        "+COPS:"
#define TEL_RESP_CGPADDR_PREFIX     "+CGPADDR:"

#define TEL_RESP_CGATT_ATTACHED_SP      "+CGATT: 1"
#define TEL_RESP_CGATT_ATTACHED_NOSP    "+CGATT:1"
#define TEL_RESP_CGATT_DETACHED_SP      "+CGATT: 0"
#define TEL_RESP_CGATT_DETACHED_NOSP    "+CGATT:0"

#define TEL_RESP_CGACT_ACTIVE_SP_FMT    "+CGACT: %d,1"   // %d = contextId
#define TEL_RESP_CGACT_ACTIVE_NOSP_FMT  "+CGACT:%d,1"    // %d = contextId

#define TEL_RESP_MQTTSTATU_TOKEN    "MQTTSTATU"
#define TEL_URC_MQTT_CONNECT_OK     "CONNECT OK"
#define TEL_URC_MQTT_CONNACK_OK     "CONNACK OK"
#define TEL_URC_MQTT_SUBACK         "SUBACK"
#define TEL_URC_MQTT_UNSUBACK       "UNSUBACK"
#define TEL_URC_MQTT_MSUB_PREFIX    "+MSUB:"
#define TEL_URC_MQTT_DISCONN        "+MQTTDISCONN:"
#define TEL_URC_MQTT_CLOSED         "CLOSED"

#endif // TEL0177_COMMAND_AT_H