#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

#define FAN_INA 26
#define FAN_INB 27

#define LED_BLUE 18
#define LED_RED 19

const char* ssid = "GOVINDA RnD";
const char* password = "bukanbudakai";

String apiKey = "71MJDE5ESM2IWYG5";
const char* server = "http://api.thingspeak.com/update";

float temperature = 0;
float humidity = 0;

String fanStatus = "OFF";

unsigned long lastTime = 0;

void fanON() {
  digitalWrite(FAN_INA, HIGH);
  digitalWrite(FAN_INB, LOW);
}

void fanOFF() {
  digitalWrite(FAN_INA, LOW);
  digitalWrite(FAN_INB, LOW);
}

void setup() {

  Serial.begin(115200);

  dht.begin();

  pinMode(FAN_INA, OUTPUT);
  pinMode(FAN_INB, OUTPUT);

  pinMode(LED_BLUE, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  fanOFF();

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while(true);
  }

  display.clearDisplay();
  display.display();

  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0,0);
  display.println("CONNECT WIFI");

  display.display();

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  display.clearDisplay();

  display.setCursor(0,0);
  display.println("WIFI CONNECTED");

  display.display();

  delay(2000);
}

void loop() {

  if (millis() - lastTime > 15000) {

    lastTime = millis();

    temperature = dht.readTemperature();
    humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {
      return;
    }

    if (temperature >= 28) {

      fanON();

      digitalWrite(LED_RED, HIGH);
      digitalWrite(LED_BLUE, LOW);

      fanStatus = "ON";

    } else {

      fanOFF();

      digitalWrite(LED_RED, LOW);
      digitalWrite(LED_BLUE, HIGH);

      fanStatus = "OFF";
    }

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(WHITE);

    display.setCursor(0,0);
    display.println("SMART ROOM IOT");

    display.setCursor(0,10);
    display.print("Temp : ");
    display.print(temperature);
    display.println(" C");

    display.setCursor(0,20);
    display.print("Hum  : ");
    display.print(humidity);
    display.println(" %");

    display.display();

    Serial.println("====================");

    Serial.print("Temperature : ");
    Serial.println(temperature);

    Serial.print("Humidity : ");
    Serial.println(humidity);

    Serial.print("Fan : ");
    Serial.println(fanStatus);

    if(WiFi.status() == WL_CONNECTED){

      HTTPClient http;

      String url = String(server) + "?api_key=" + apiKey +
                   "&field1=" + String(temperature) +
                   "&field2=" + String(humidity) +
                   "&field3=" + fanStatus;

      http.begin(url);

      int httpResponseCode = http.GET();

      Serial.print("ThingSpeak Response : ");
      Serial.println(httpResponseCode);

      http.end();
    }
  }
}