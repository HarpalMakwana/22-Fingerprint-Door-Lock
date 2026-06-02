/*
=========================================================
              Future Science Hub
---------------------------------------------------------
 Project Name : Smart Fingerprint Door Lock
 Version      : V2.0

 Developer    : Harpal Makwana
 Company      : Future Science Hub

 YouTube      : Future Science Hub
 Instagram    : @future_science_Hub
 WhatsApp     : +91 9313758130

---------------------------------------------------------
 Description:
 Biometric Smart Door Lock System using
 Arduino UNO, Fingerprint Sensor and Relay.

 Features:
 ✓ Fingerprint Authentication
 ✓ Smart Door Access Control
 ✓ Fast Finger Recognition
 ✓ Automatic Door Unlock
 ✓ High Security Protection
 ✓ Relay Controlled Lock System
 ✓ Unauthorized Access Prevention

 Components Used:
 ✓ Arduino UNO
 ✓ R307 / AS608 Fingerprint Sensor
 ✓ Relay Module
 ✓ Solenoid Lock / Door Lock
 ✓ Power Supply

 Applications:
 ✓ Home Security
 ✓ Office Security
 ✓ Laboratory Access
 ✓ Smart Locker System
 ✓ Attendance & Authentication

---------------------------------------------------------
       Future Science Hub
 Arduino | IoT | Robotics | Automation
=========================================================
*/

#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>

SoftwareSerial mySerial(2, 3);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

#define RELAY_PIN     4
#define ACCESS_DELAY  3000

void setup()
{
  Serial.begin(9600);

  Serial.println("================================");
  Serial.println("     Future Science Hub");
  Serial.println(" SMART FINGERPRINT DOOR LOCK");
  Serial.println("================================");
  Serial.println("Developer : Harpal Makwana");
  Serial.println("System Initializing...");
  Serial.println("================================");

  finger.begin(57600);
  delay(5);

  if (finger.verifyPassword())
  {
    Serial.println("✓ Fingerprint Sensor Connected");
    Serial.println("✓ System Ready");
  }
  else
  {
    Serial.println("✗ Fingerprint Sensor Not Found");
    Serial.println("✗ Check Connections");

    while (1)
    {
      delay(1);
    }
  }

  pinMode(RELAY_PIN, OUTPUT);

  // Relay OFF Initially
  digitalWrite(RELAY_PIN, HIGH);

  Serial.println("--------------------------------");
  Serial.println("Waiting For Authorized Finger...");
  Serial.println("--------------------------------");
}

void loop()
{
  int fingerID = getFingerPrint();

  if (fingerID != -1)
  {
    Serial.println("");
    Serial.println("================================");
    Serial.print("Access Granted | ID : ");
    Serial.println(fingerID);
    Serial.println("Door Unlocked");
    Serial.println("================================");

    digitalWrite(RELAY_PIN, LOW);

    delay(ACCESS_DELAY);

    digitalWrite(RELAY_PIN, HIGH);

    Serial.println("Door Locked");
    Serial.println("--------------------------------");
    Serial.println("Waiting For Next User...");
    Serial.println("--------------------------------");
  }

  delay(50);
}

int getFingerPrint()
{
  int p = finger.getImage();

  if (p != FINGERPRINT_OK)
    return -1;

  Serial.println("Finger Detected");

  p = finger.image2Tz();

  if (p != FINGERPRINT_OK)
  {
    Serial.println("Fingerprint Processing Failed");
    return -1;
  }

  p = finger.fingerFastSearch();

  if (p != FINGERPRINT_OK)
  {
    Serial.println("Access Denied");
    Serial.println("Unknown Fingerprint");
    return -1;
  }

  Serial.println("Fingerprint Verified");

  return finger.fingerID;
}
