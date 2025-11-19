#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// WiFi credentials
const char* ssid = "gtron";
const char* password = "jiahui17";

// MQTT Broker settings
const char* mqtt_server = "192.168.100.95";

WiFiClient espClient;
PubSubClient client(espClient);

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

// ESP32-C3 Test Code
// This code will print to the Serial Monitor, connect to WiFi, and attempt to blink the onboard LED.

void setup() {
  // Initialize Serial communication for debugging
  Serial.begin(115200);
  
  // Give some time for the serial connection to establish (especially for native USB)
  delay(2000);
  
  Serial.println("-----------------------------------");
  Serial.println("ESP32-C3 Firmware Started");
  Serial.println("-----------------------------------");

  // Connect to WiFi
  Serial.printf("Connecting to %s ", ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" CONNECTED");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.printf("Signal Strength (RSSI): %ld dBm\n", WiFi.RSSI());

  // Configure MQTT Client
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  // Check if LED_BUILTIN is defined by the board variant
  #ifdef LED_BUILTIN
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.printf("LED_BUILTIN configured on GPIO %d\n", LED_BUILTIN);
  #else
    Serial.println("Note: LED_BUILTIN is not defined for this board variant.");
    Serial.println("If this board uses an addressable RGB LED (WS2812),");
    Serial.println("you may need a library like Adafruit_NeoPixel to control it.");
  #endif
}

void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Create a random client ID
    String clientId = "ESP32C3Client-";
    clientId += String(random(0xffff), HEX);
    // Attempt to connect
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      // Once connected, publish an announcement...
      client.publish("matrix01", "hello world");
      // ... and subscribe
      client.subscribe("matrix01");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  Serial.printf("Looping: Hello from ESP32-C3! RSSI: %ld dBm\n", WiFi.RSSI());
  
  // Publish a message
  char msg[50];
  snprintf(msg, 50, "RSSI: %ld dBm", WiFi.RSSI());
  client.publish("matrix01", msg);

  #ifdef LED_BUILTIN
    digitalWrite(LED_BUILTIN, HIGH); // Turn LED on (or off depending on logic)
    delay(10000);                     // Wait for a second
    digitalWrite(LED_BUILTIN, LOW);  // Turn LED off (or on depending on logic)
    delay(10000);                     // Wait for a second
  #else
    delay(2000);                     // Just wait if no LED
  #endif
}
