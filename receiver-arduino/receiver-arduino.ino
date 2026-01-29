#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2); 
SoftwareSerial myLink(10, 7); // RX=10

#define LAMP_PIN 6
#define FAN_PIN 9
#define BUZZER_PIN 8

int tempVal = 0;
String lampState = "OFF";
String fanState = "OFF";
long distVal = 0;

void setup() {
  Serial.begin(9600);   
  myLink.begin(9600);   
  pinMode(LAMP_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  lcd.begin(16, 2);
  lcd.print("WAITING FOR DATA");
}

void loop() {
  if (myLink.available()) {
    String data = myLink.readStringUntil('\n'); 
    data.trim(); 
    Serial.println(data); // Forward to Python

    parseAndControl(data);
    updateLCD();
  }
}

void parseAndControl(String data) {
  int tIdx = data.indexOf("TEMP:");
  if (tIdx != -1) {
    int comma = data.indexOf(',', tIdx);
    tempVal = data.substring(tIdx + 5, comma).toInt();
  }
  
  int dIdx = data.indexOf("DIST:");
  if (dIdx != -1) {
    int comma = data.indexOf(',', dIdx);
    distVal = data.substring(dIdx + 5, comma).toInt();
  }

  if (data.indexOf("LAMP:ON") != -1) { digitalWrite(LAMP_PIN, HIGH); lampState = "ON "; }
  else { digitalWrite(LAMP_PIN, LOW); lampState = "OFF"; }

  if (data.indexOf("FAN:ON") != -1) { digitalWrite(FAN_PIN, HIGH); fanState = "ON "; }
  else { digitalWrite(FAN_PIN, LOW); fanState = "OFF"; }

  if (data.indexOf("BUZ:ON") != -1) digitalWrite(BUZZER_PIN, HIGH);
  else digitalWrite(BUZZER_PIN, LOW);
}

void updateLCD() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("T:"); lcd.print(tempVal); lcd.print("C L:"); lcd.print(lampState);
  lcd.setCursor(0, 1); lcd.print("F:"); lcd.print(fanState); lcd.print(" D:"); lcd.print(distVal);
}






