#include <Arduino.h>
#include <UWBTag.h>
#include <QuectelEC200U.h>
#include "ca_cert.h" // Include your CA certificate header file here

#define EC200U_RX_PIN 16
#define EC200U_TX_PIN 17
#define EC200U_PW_KEY_PIN 10
#define EC200U_STATUS_PIN 2

const String apn = "airtelgprs.com";
const String user = "";
const String pass = "";

const char* cert_path = "hivemq.pem"; // Path on the modem's filesystem

HardwareSerial &SerialAT = Serial2;
QuectelEC200U modem(SerialAT, 115200, EC200U_RX_PIN, EC200U_TX_PIN);

void EC200U_powerOn();
void EC200U_init();
void SEND_DATA_TO_HOST();
void setup()
{
    EC200U_init();
    SEND_DATA_TO_HOST();
}

void loop()
{
}
void EC200U_init()
{
    EC200U_powerOn();
    Serial.begin(115200);
    modem.begin();
    // modem.enableDebug(Serial);
    // if (modem.startGNSS())
    // {
    //     delay(2000); // wait briefly for a fix (demo)
    //     Serial.println("Reading GNSS location...");
    //     Serial.println(modem.getGNSSLocation());
    // }
    // else
    // {
    //     Serial.println("Failed to start GNSS");
    // }

    // if (modem.sslConfigure(1, cert_path))
    // {
    //     Serial.println("SSL context configured.");
    // }
    // else
    // {
    //     Serial.println("Failed to configure SSL context. HTTPS requests might fail.");
    // }


}

void EC200U_powerOn()
{
    pinMode(EC200U_PW_KEY_PIN, OUTPUT);
    pinMode(EC200U_STATUS_PIN, INPUT);

    // Check if the modem is already on
    if (digitalRead(EC200U_STATUS_PIN) == LOW)
    {
        // Power on the modem
        digitalWrite(EC200U_PW_KEY_PIN, LOW);
        delay(500);
        digitalWrite(EC200U_PW_KEY_PIN, HIGH);
        delay(3000);
    }

}

void SEND_DATA_TO_HOST()
{
    if (!modem.attachData(apn.c_str(), user.c_str(), pass.c_str()))
    {
       return;
    }
    Serial.println("Attached to data network.");

    Serial.println("Activating PDP context...");
    if (!modem.activatePDP(1))
    {
        return;
    }
    Serial.println("PDP context activated.");
    Serial.println("Connecting to MQTT...");
    if (modem.mqttConnect("x026a161.ala.dedicated.aws.emqxcloud.com", 1883))
    {
        if(modem.mqttPublish("/TAG1/location", "Hello from EC200U"))
        {
            Serial.println("MQTT message published");
        }
        else
        {
            Serial.println("Failed to publish MQTT message");
        }
    }
    else
    {
        Serial.println("MQTT connection failed");
    }
    Serial.println("Deactivating PDP context...");
    modem.deactivatePDP(1);
}