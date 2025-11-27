#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHTesp.h>
#include <LiquidCrystal_I2C.h>

// ------------------- PIN CONFIG -------------------
#define DHT_PIN     13
#define PIR_PIN     15
#define LED_PIR     32

// ------------------- SENSOR OBJECTS -------------------
DHTesp dht;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ------------------- MQTT CONFIG -------------------
// Dùng broker ổn định nhất cho Wokwi
const char* mqtt_server = "test.mosquitto.org"; 
const int mqtt_port = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMsgTime = 0;
const long intervalSend = 2000;  // 2 giây

// ---------------------------------------------------------
void setup_wifi() {
  Serial.println("\nConnecting to WiFi...");
  WiFi.begin("Wokwi-GUEST", "");  // Giữ nguyên cho Wokwi

  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

// ---------------------------------------------------------
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("[MQTT] Received on topic: ");
  Serial.println(topic);

  String cmd = "";
  for (int i = 0; i < length; i++) cmd += (char)payload[i];
  Serial.println("[MQTT] Payload: " + cmd);

  // Điều khiển LED chỉ qua MQTT
  if (strcmp(topic, "esp32/led") == 0) {
    if (cmd == "on") {
      digitalWrite(LED_PIR, HIGH);
      Serial.println("[LED] ON via MQTT");
      client.publish("esp32/led/status", "on");
    } else if (cmd == "off") {
      digitalWrite(LED_PIR, LOW);
      Serial.println("[LED] OFF via MQTT");
      client.publish("esp32/led/status", "off");
    }
  }
}

// ---------------------------------------------------------
void reconnect() {
  static unsigned long lastReconnectAttempt = 0;
  unsigned long now = millis();

  if (now - lastReconnectAttempt < 8000) return;  // tránh spam
  lastReconnectAttempt = now;

  Serial.println("Connecting MQTT...");

  // ClientId random để tránh trùng → fix rc=5
  String clientId = "ESP32-" + String(random(0xffff), HEX);

  if (client.connect(clientId.c_str())) {
    Serial.println("[MQTT] Connected!");
    client.subscribe("esp32/led");
    Serial.println("Subscribed: esp32/led");
  } else {
    Serial.print("[MQTT] Failed, rc=");
    Serial.println(client.state());
  }
}

// ---------------------------------------------------------
void setup() {
  Serial.begin(115200);
  randomSeed(micros()); // tránh clientId trùng

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIR, OUTPUT);

  dht.setup(DHT_PIN, DHTesp::DHT22);

  lcd.init();
  lcd.backlight();
  lcd.print("ESP32 Starting...");
  delay(1500);
  lcd.clear();

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(mqttCallback);

  Serial.println("ESP32 MQTT SENSOR READY");
}

// ---------------------------------------------------------
void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  unsigned long currentTime = millis();

  // Gửi dữ liệu DHT22 qua MQTT
  if (currentTime - lastMsgTime >= intervalSend) {
    lastMsgTime = currentTime;
    TempAndHumidity data = dht.getTempAndHumidity();
    if (isnan(data.temperature) || isnan(data.humidity)) {
      Serial.println("[ERROR] DHT22 read failed!");
      return;
    }
    // LCD
    lcd.setCursor(0, 0);
    lcd.print("Temp:");
    lcd.print(data.temperature, 1);
    lcd.print("C   ");
    lcd.setCursor(0, 1);
    lcd.print("Hum:");
    lcd.print(data.humidity, 1);
    lcd.print("%   ");
    // MQTT JSON payload
    String payload = "{\"temp\":";
    payload += data.temperature;
    payload += ",\"hum\":";
    payload += data.humidity;
    payload += "}";
    client.publish("esp32/sensor", payload.c_str());
    Serial.println("[MQTT] Publish: " + payload);
  }

  // Không còn log PIR, không điều khiển LED theo PIR
  delay(200);
}
