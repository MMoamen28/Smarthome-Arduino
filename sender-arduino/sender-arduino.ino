#include <DHT.h>
#define DHTPIN 7        
#define DHTTYPE DHT11   
#define LDR_PIN A0      
#define TRIG_PIN 10
#define ECHO_PIN 13     
#define LIGHT_THRESHOLD 250 

DHT dht(DHTPIN, DHTTYPE);

float readTemperatureSafe() {
  float t = dht.readTemperature();
  if (isnan(t)) return 0;
  if (t > 120) t = 120;
  return t;
}

long readDistance() {
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long d = pulseIn(ECHO_PIN, HIGH, 30000);
  if (d == 0) return 0;
  return d * 0.034 / 2;
}

void setup() {
  Serial.begin(9600); 
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  dht.begin();
}

void loop() {
  int ldrValue = analogRead(LDR_PIN);
  bool isDark = (ldrValue < LIGHT_THRESHOLD);
  float temp = readTemperatureSafe();
  long dist = readDistance();

  String lampState = isDark ? "ON" : "OFF";
  String fanState = (temp >= 30) ? "ON" : "OFF";
  String buzState = (dist > 0 && dist < 20) ? "ON" : "OFF";

  String packet = "";
  packet += "TEMP:" + String((int)temp);
  packet += ",LDR:" + String(ldrValue);
  packet += ",LAMP:" + lampState;
  packet += ",FAN:" + fanState;
  packet += ",DIST:" + String(dist);
  packet += ",BUZ:" + buzState;

  Serial.println(packet);
  delay(500); 
}
