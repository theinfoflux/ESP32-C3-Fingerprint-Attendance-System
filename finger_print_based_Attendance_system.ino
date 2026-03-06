#include <Arduino.h>
#include <Adafruit_Fingerprint.h>
#include <HardwareSerial.h>
#include "WiFi.h"
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Set the LCD address to 0x27 or 0x3F depending on your module
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Define custom I2C pins
#define SDA_PIN D4
#define SCL_PIN D5
HardwareSerial finger_print(0);
Adafruit_Fingerprint finger(&finger_print);

#define RX_PIN D7
#define TX_PIN D6

bool flag1 = false;
uint8_t lastID = 0;

const char* ssid = "AndroidAP3DEC";         // change SSID
const char* password = "11122233";    // change password
// Google script ID and required credentials
String GOOGLE_SCRIPT_ID = "AKfycbzjbKLW65rSu13oz1Y4DZRGLevok2ZD9luUEmsyIA3OdvNSsYmUERMT7Y6K4hQ944f74A";    // change Gscript ID

String cardholder = "";
String idno = "";
String Status ="";

void setup() {
  Serial.begin(115200);
  // Initialize the I2C bus with custom SDA and SCL pins
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize the LCD
 lcd.begin();
lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(1500);
  finger_print.begin(57600, SERIAL_8N1, RX_PIN, TX_PIN);
  finger.begin(57600);

  if (!finger.verifyPassword()) {
    Serial.println("❌ Sensor not found");
    while (1);
  }

  Serial.println("✅ Sensor ready");
   Serial.println();
  Serial.print("Connecting to wifi: ");
  Serial.println(ssid);
  Serial.flush();
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

}
void showScanMessage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Place finger");
  lcd.setCursor(0, 1);
  lcd.print("to scan...");
}
uint8_t getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return 0;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return 0;

  p = finger.fingerSearch();
  if (p != FINGERPRINT_OK) return 0;

  return finger.fingerID;
}

void loop() {

  uint8_t id = getFingerprintID();

  // Only act on NEW detection
  if (id > 0 && id != lastID) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Fingerprint");
    lcd.setCursor(0, 1);
    lcd.print("Matched!");

    Serial.print("✅ Access Granted | ID: ");
    Serial.println(id);

    if (id == 1) {
      if (!flag1) {
         lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Granted");
        Serial.println("IN");
        cardholder="Salman";
      idno="EE123";
      Status="in";
      updatesheet(cardholder,idno, Status);
      delay(1000);
        flag1 = true;
      } else {
         lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Granted");
        Serial.println("OUT");
         Status="";
      cardholder="Salman";
      idno="EE123";
      Status="out";
             updatesheet(cardholder,idno, Status);
        flag1 = false;
      }
    }

    lastID = id;   // save last detected ID
  }

  // Reset when finger removed
  if (id == 0) {
    lastID = 0;
  }
    showScanMessage();   

  delay(300);
}
void updatesheet(String cardholder, String idno, String Status)
{


   String urlFinal = "https://script.google.com/macros/s/"+GOOGLE_SCRIPT_ID+"/exec?"+"cardholder="+ String(cardholder)+ "&idno=" + String(idno)+ "&Status=" + String(Status);
  //  Serial.print("POST data to spreadsheet:");
    //Serial.println(urlFinal);
    HTTPClient http;
    http.begin(urlFinal.c_str());
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    int httpCode = http.GET(); 
    //Serial.print("HTTP Status Code: ");
    //Serial.println(httpCode);
    //---------------------------------------------------------------------
    //getting response from google sheet
    String payload;
    if (httpCode > 0) {
        payload = http.getString();
        Serial.println("Payload: "+payload);    
    }
    //---------------------------------------------------------------------
    http.end();
  delay(1000);
  }
