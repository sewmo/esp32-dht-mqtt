#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include "secrets.h"

const int mqtt_port = 8883;

const char* topic_temperature = "sensors/esp32_01/temperature";
const char* topic_humidity = "sensors/esp32_01/humidity";
const char* topic_status = "sensors/esp32_01/status";

#define DHTPIN 27
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

#define I2C_SDA 21
#define I2C_SCL 22

WiFiClientSecure espClient;
PubSubClient client(espClient);

unsigned long lastPublish = 0;
const unsigned long publishInterval = 2000;

void setup_wifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Conectare WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectat");
  Serial.print("IP ESP32: ");
  Serial.println(WiFi.localIP());
}

void reconnect_mqtt() {
  while (!client.connected()) {
    Serial.print("Conectare MQTT TLS-PSK... ");

    String clientId = "esp32_01_";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    bool ok = client.connect(
      clientId.c_str(),
      topic_status,
      0,
      true,
      "offline"
    );

    if (ok) {
      Serial.println("conectat");
      client.publish(topic_status, "online", true);
    } else {
      Serial.print("eroare rc=");
      Serial.println(client.state());
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  Wire.begin(I2C_SDA, I2C_SCL);
  dht.begin();

  setup_wifi();

  espClient.setPreSharedKey(mqtt_psk_identity, mqtt_psk_key);
  espClient.setHandshakeTimeout(30);

  client.setServer(mqtt_server, mqtt_port);
  client.setKeepAlive(30);
  client.setSocketTimeout(15);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    setup_wifi();
  }

  if (!client.connected()) {
    reconnect_mqtt();
  }

  client.loop();

  if (millis() - lastPublish > publishInterval) {
    lastPublish = millis();

    float hum = dht.readHumidity();
    float temp = dht.readTemperature();

    if (isnan(hum) || isnan(temp)) {
      Serial.println("Eroare citire DHT11");
      return;
    }

    char tempString[12];
    char humString[12];

    dtostrf(temp, 1, 1, tempString);
    dtostrf(hum, 1, 1, humString);

    Serial.print("Temp: ");
    Serial.print(tempString);
    Serial.print(" C | Umid: ");
    Serial.println(humString);

    client.publish(topic_temperature, tempString, true);
    client.publish(topic_humidity, humString, true);
  }
}
