#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
#define RELAY_PIN 7

MFRC522 rfid(SS_PIN, RST_PIN);

String authorizedUID = "";
bool relayOn = false;

String getUID()
{
    String uid = "";
    for (byte i = 0; i < rfid.uid.size; i++)
    {
        if (rfid.uid.uidByte[i] < 0x10)
            uid += "0";
        uid += String(rfid.uid.uidByte[i], HEX);
    }
    return uid;
}

void setup()
{
    Serial.begin(9600);
    SPI.begin();
    rfid.PCD_Init();
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, HIGH); // relay module is active-LOW: HIGH = off
    Serial.println("Scan your card to register it...");
}

void loop()
{
    if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
        return;

    String uid = getUID();
    Serial.print("Card UID: ");
    Serial.println(uid);

    if (authorizedUID == "")
    {
        authorizedUID = uid;
        Serial.println("Card registered! Scan again to toggle relay.");
    }
    else if (uid == authorizedUID)
    {
        relayOn = !relayOn;
        digitalWrite(RELAY_PIN, relayOn ? LOW : HIGH);
        Serial.println(relayOn ? "Relay ON" : "Relay OFF");
    }
    else
    {
        Serial.println("Wrong card!");
    }

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    delay(1000);
}
