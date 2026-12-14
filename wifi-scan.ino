
#include <WiFi.h>
#include <PubSubClient.h>

#define PIR_PIN 13
#define LED_PIN 25

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic = "ece/motion_security_light/level3/readings";

WiFiClient espClient;
PubSubClient mqtt(espClient);

unsigned long lastWiFi = 0;
unsigned long lastMQTT = 0;
unsigned long lastRead = 0;

const int BUFFER_SIZE = 20;
String buffer[BUFFER_SIZE];
int head = 0, tail = 0, count = 0;
int readingID = 0;

void saveReading(String msg) {
  if (count == BUFFER_SIZE) {
    head = (head + 1) % BUFFER_SIZE;
    count--;
  }

  buffer[tail] = msg;
  tail = (tail + 1) % BUFFER_SIZE;
  count++;

  Serial.println("Reading saved offline.");
}

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  if (millis() - lastWiFi >= 10000) {
    lastWiFi = millis();
    Serial.println("Connecting to WiFi...");
    WiFi.begin(ssid, password, 6);
  }
}

void connectMQTT() {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;

  if (millis() - lastMQTT >= 5000) {
    lastMQTT = millis();

    Serial.println("Connecting to MQTT...");

    String clientID = "ESP32-Motion-" +
                      String((uint32_t)ESP.getEfuseMac(), HEX);

    if (mqtt.connect(clientID.c_str())) {
      Serial.println("MQTT connected!");
    } else {
      Serial.println("MQTT connection failed.");
    }
  }
}

void sendReading(String msg) {
  if (mqtt.connected() &&
      mqtt.publish(topic, msg.c_str())) {
    Serial.println("MQTT published: " + msg);
  } else {
    saveReading(msg);
  }
}

void flushBuffer() {
  while (mqtt.connected() && count > 0) {
    if (mqtt.publish(topic, buffer[head].c_str())) {
      Serial.println("Buffered reading sent: " + buffer[head]);
      head = (head + 1) % BUFFER_SIZE;
      count--;
    } else {
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  mqtt.setServer(mqtt_server, mqtt_port);
  mqtt.setBufferSize(256);

  lastWiFi = millis() - 10000;
  lastMQTT = millis() - 5000;

  Serial.println("ESP32 Motion Security Light Started!");
}

void loop() {
  connectWiFi();
  connectMQTT();

  if (mqtt.connected()) {
    mqtt.loop();
    flushBuffer();
  }

  if (millis() - lastRead >= 2000) {
    lastRead = millis();

    int motion = digitalRead(PIR_PIN);

    digitalWrite(LED_PIN, motion ? HIGH : LOW);

    String ledStatus = motion ? "ON" : "OFF";

    String msg = "{\"id\":" + String(++readingID) +
                 ",\"motion\":" + String(motion) +
                 ",\"led\":\"" + ledStatus +
                 "\",\"time_ms\":" + String(millis()) + "}";

    Serial.println("Sensor reading: " + msg);

    if (motion == HIGH) {
      Serial.println("Motion detected! LED ON");
    } else {
      Serial.println("No motion! LED OFF");
    }

    sendReading(msg);
  }
}
