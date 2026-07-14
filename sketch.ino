#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// WiFi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT
const char* mqtt_server = "broker.hivemq.com";
const char* topic = "arman/security";

WiFiClient espClient;
PubSubClient client(espClient);

// Pins
const int pirPin = 15;
const int ledPin = 2;
const int buzzerPin = 4;

bool motionSent = false;

void showSafe() {
  display.clearDisplay();
  display.setCursor(0, 10);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.println("SYSTEM SAFE");
  display.display();
}

void showAlert() {
  display.clearDisplay();
  display.setCursor(0, 10);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.println("INTRUDER");
  display.println("DETECTED!");
  display.display();
}

void reconnect() {
  while (!client.connected()) {
    String clientId = "ESP32-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str())) {
      Serial.println("MQTT Connected");
    } else {
      delay(1000);
    }
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Wire.begin(21,22);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)){
    Serial.println("OLED Failed");
    while(true);
  }

  showSafe();

  WiFi.begin(ssid,password);

  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");

  client.setServer(mqtt_server,1883);
}

void loop() {

  if(!client.connected()){
    reconnect();
  }

  client.loop();

  int motion = digitalRead(pirPin);

  if(motion==HIGH){

    digitalWrite(ledPin,HIGH);
    digitalWrite(buzzerPin,HIGH);

    showAlert();

    if(!motionSent){
      client.publish(topic,"MOTION_DETECTED");
      Serial.println("Motion Detected");
      motionSent=true;
    }

  }else{

    digitalWrite(ledPin,LOW);
    digitalWrite(buzzerPin,LOW);

    showSafe();

    motionSent=false;
  }

  delay(100);
}
