#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <NewPing.h>
#include <SoftwareSerial.h>
// ------------------ Pin Definitions ------------------
#define TRIG_PIN 10
#define ECHO_PIN 11
#define MAX_DISTANCE 200
#define SERVO_PIN 12
// ------------------ Objects ------------------
Servo myServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);
NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);
SoftwareSerial gsm(7, 8);   // RX, TX for GSM SIM900A
SoftwareSerial gps(4, 5);   // RX, TX for GPS NEO-6M
// ------------------ Variables ------------------
int distance;
String latitude = "";
String longitude = "";
bool gpsFixed = false;
// ------------------ Setup ------------------
void setup() {
  Serial.begin(9600);
  gsm.begin(9600);
  gps.begin(9600);
  myServo.attach(SERVO_PIN);
  lcd.begin(16, 2);
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Radar System Init");
  delay(2000);
  lcd.clear();
  // GSM test
  gsm.println("AT");
  delay(1000);
  gsm.println("AT+CMGF=1"); // SMS text mode
  delay(1000);
  Serial.println("System Ready!");
}
// ------------------ Functions ------------------
// Read GPS coordinates from NEO-6M
void readGPS() {
  while (gps.available()) {
    String data = gps.readStringUntil('\n');
    if (data.startsWith("$GPGGA")) {
      int comma1 = data.indexOf(','); // skip header
      int comma2 = data.indexOf(',', comma1 + 1);
      int comma3 = data.indexOf(',', comma2 + 1);
      int comma4 = data.indexOf(',', comma3 + 1);
      int comma5 = data.indexOf(',', comma4 + 1);
      String lat = data.substring(comma3 + 1, comma4);
      String ns = data.substring(comma4 + 1, comma5);
      int comma6 = data.indexOf(',', comma5 + 1);
      String lon = data.substring(comma5 + 1, comma6);
      String ew = data.substring(comma6 + 1, comma6 + 2);
      if (lat.length() > 0 && lon.length() > 0) {
        latitude = lat + " " + ns;
        longitude = lon + " " + ew;
        gpsFixed = true;
      }
    }
  }
}
// Send SMS alert with coordinates
void sendSMS(String msg) {
  gsm.println("AT+CMGS=\"+91XXXXXXXXXX\"");  // ⚠️ Replace with your mobile number
  delay(1000);
  gsm.println(msg);
  delay(500);
  gsm.write(26); // Ctrl+Z to send
  delay(3000);
}
// ------------------ Main Loop ------------------
void loop() {
  // Sweep from 15° to 165° (left to right)
  for (int angle = 15; angle <= 165; angle++) {
    myServo.write(angle);
    delay(30);
    distance = sonar.ping_cm();
    if (distance == 0) distance = MAX_DISTANCE;
    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);
    lcd.setCursor(0, 0);
    lcd.print("Deg:");
    lcd.print(angle);
    lcd.print(" Dist:");
    lcd.print(distance);
    lcd.print("cm  ");
    if (distance < 30) { // threshold for obstacle detection
      readGPS();
      lcd.setCursor(0, 1);
      if (gpsFixed) {
        lcd.print("Lat:");
        lcd.print(latitude.substring(0, 6));
        lcd.print(" ");
        delay(500);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Lon:");
        lcd.print(longitude.substring(0, 6));
        delay(2000);
        String alertMsg = "Obstacle detected! Dist: " + String(distance) + 
                          "cm. Location: Lat " + latitude + ", Lon " + longitude;
        sendSMS(alertMsg);
      } else {
        lcd.print("GPS Fixing...");
      }
    }
  }
  // Sweep back from 165° to 15° (right to left)
  for (int angle = 165; angle >= 15; angle--) {
    myServo.write(angle);
    delay(30);
    distance = sonar.ping_cm();
    if (distance == 0) distance = MAX_DISTANCE;
    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);
    lcd.setCursor(0, 0);
    lcd.print("Deg:");
    lcd.print(angle);
    lcd.print(" Dist:");
    lcd.print(distance);
    lcd.print("cm  ");
  }
}