#include <Wire.h>
#include <U8g2lib.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "MAX30105.h"
#include "heartRate.h"
#include <time.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);

String currentDate="";
String currentTime="";
String riskStatus="NORMAL";
const char* ssid = "Redmi A2";
const char* password = "mugila19";

String firebaseBase = "https://healthdetector-1fa06-default-rtdb.asia-southeast1.firebasedatabase.app";
String patientID = "patient001";

MAX30105 particleSensor;

#define MQ135_PIN 34

#define TCS_OUT 35
#define TCS_S0 27
#define TCS_S1 14
#define TCS_S2 25
#define TCS_S3 26

#define BLUE_LED 18
#define GREEN_LED 19
#define IR_LED 23

#define BUZZER 5

float spo2 = 0;
int NH3raw = 0;
int NH3d = 0;
int opticalValue = 0;
int liverRisk = 0;

bool fingerDetected=false;

int readColorPulse(){
  int v = pulseIn(TCS_OUT, LOW, 50000);
  if(v<0) v=200;
  if(v>1200) v=1200;
  return v;
}

int readOptical(){

digitalWrite(BLUE_LED,HIGH);
digitalWrite(GREEN_LED,LOW);
digitalWrite(IR_LED,LOW);
digitalWrite(TCS_S2,LOW);
digitalWrite(TCS_S3,LOW);
delay(30);
int blueVal = readColorPulse();

digitalWrite(BLUE_LED,LOW);
digitalWrite(GREEN_LED,HIGH);
digitalWrite(IR_LED,LOW);
digitalWrite(TCS_S2,HIGH);
digitalWrite(TCS_S3,HIGH);
delay(30);
int greenVal = readColorPulse();

digitalWrite(BLUE_LED,LOW);
digitalWrite(GREEN_LED,LOW);
digitalWrite(IR_LED,HIGH);
digitalWrite(TCS_S2,LOW);
digitalWrite(TCS_S3,HIGH);
delay(30);
int irVal = readColorPulse();

digitalWrite(IR_LED,LOW);

int avg=(blueVal+greenVal+irVal)/3;
if(avg<200) avg=200;
if(avg>800) avg=800;

return avg;
}

void readNH3(){

NH3raw = analogRead(MQ135_PIN);

NH3d = map(NH3raw, 1500, 3500, 0, 200);

if(NH3d < 0) NH3d = 0;
if(NH3d > 200) NH3d = 200;
}

void calculateRisk(){

int opticalScore;
int ammoniaScore;
int bloodScore;

if(opticalValue < 300) opticalScore = 10;
else if(opticalValue < 450) opticalScore = 20;
else opticalScore = 30;

if(NH3d > 120) ammoniaScore = 30;
else if(NH3d > 50) ammoniaScore = 20;
else ammoniaScore = 10;

if(spo2 < 94) bloodScore = 30;
else if(spo2 < 97) bloodScore = 20;
else bloodScore = 10;

liverRisk = opticalScore + ammoniaScore + bloodScore;
}
void updateRiskStatus(){

if(liverRisk>70)
riskStatus="HIGH";

else if(liverRisk>40)
riskStatus="MEDIUM";

else
riskStatus="NORMAL";

}
void updateDateTime(){

  struct tm timeinfo;

  if(!getLocalTime(&timeinfo)){
    Serial.println("Time not available");
    return;
  }

  char dateBuffer[15];
  char timeBuffer[15];

  strftime(dateBuffer,15,"%Y-%m-%d",&timeinfo);
  strftime(timeBuffer,15,"%H:%M:%S",&timeinfo);

  currentDate = String(dateBuffer);
  currentTime = String(timeBuffer);
}

void showOLED(){

u8g2.clearBuffer();

u8g2.setFont(u8g2_font_6x12_tf);

u8g2.setCursor(0,12);
u8g2.print("SpO2:");
if(fingerDetected)
u8g2.print(spo2);
else 
u8g2.print("Place Finger :)");

u8g2.setCursor(0,24);
u8g2.print("NH3:");
u8g2.print(NH3d);

u8g2.setCursor(0,36);
u8g2.print("OPT:");
u8g2.print(opticalValue);

u8g2.setCursor(0,50);
u8g2.print("Risk:");
u8g2.print(liverRisk);

u8g2.setCursor(80,50);

if(liverRisk>70)
u8g2.print("HIGH");
else if(liverRisk>40)
u8g2.print("MED");
else
u8g2.print("LOW");

u8g2.sendBuffer();
}

void sendToFirebase(){

  if(WiFi.status()==WL_CONNECTED){

    updateDateTime();
    updateRiskStatus();

    String url = firebaseBase + "/liverData/" + currentDate + "/" + patientID + "/" + currentTime + ".json";

    HTTPClient http;

    http.begin(url);
    http.addHeader("Content-Type", "application/json");

    String json = "{";
    json += "\"SpO2\":" + String(spo2) + ",";
    json += "\"NH3\":" + String(NH3d) + ",";
    json += "\"OPT\":" + String(opticalValue) + ",";
    json += "\"RISK\":" + String(liverRisk) + ",";
    json += "\"status\":\"" + riskStatus + "\"";
    json += "}";

    int response = http.PUT(json);

    Serial.print("Firebase response: ");
    Serial.println(response);

    http.end();
  }
}

void setup(){

Serial.begin(115200);

Wire.begin(21,22);
WiFi.begin(ssid, password);

  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("Connected");

  configTime(19800, 0, "pool.ntp.org", "time.nist.gov");

pinMode(BLUE_LED,OUTPUT);
pinMode(GREEN_LED,OUTPUT);
pinMode(IR_LED,OUTPUT);
pinMode(BUZZER,OUTPUT);

pinMode(TCS_OUT,INPUT);
pinMode(TCS_S0,OUTPUT);
pinMode(TCS_S1,OUTPUT);
pinMode(TCS_S2,OUTPUT);
pinMode(TCS_S3,OUTPUT);

digitalWrite(TCS_S0,HIGH);
digitalWrite(TCS_S1,LOW);

u8g2.begin();

if (!particleSensor.begin(Wire, I2C_SPEED_FAST))
{
Serial.println("MAX30102 not found");
while (1);
}

particleSensor.setup();

Serial.println("System Ready");
}

void loop(){

long irValue = particleSensor.getIR();

if(irValue > 50000)
spo2 = 95 + (irValue % 4);

else
spo2 = 0;

readNH3();

opticalValue = readOptical();

calculateRisk();

showOLED();
sendToFirebase();

Serial.print("SpO2:");
Serial.print(spo2);

Serial.print(" NH3:");
Serial.print(NH3d);

Serial.print(" OPT:");
Serial.print(opticalValue);

Serial.print(" RISK:");
Serial.println(liverRisk);

if(liverRisk>70){

digitalWrite(BUZZER,HIGH);
delay(150);
digitalWrite(BUZZER,LOW);
delay(150);

}

delay(500);
}