struct SensorData {
  char header;
  float temp;
  int hum;
  int deviceId;
};

SensorData receivedData;

void setup() {
  Serial.begin(9600); // Must match ESP8266
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  if (Serial.available() >= sizeof(receivedData)) {
    // Check if the first byte is our header '$'
    if (Serial.peek() == '$') {
      Serial.readBytes((byte*)&receivedData, sizeof(receivedData));

      // Print received data
      Serial.print("Temp: "); Serial.println(receivedData.temp);
      Serial.print("Hum: ");  Serial.println(receivedData.hum);
      Serial.println("---");
      
      digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); // Blink on success
    } else {
      Serial.read(); // Discard garbage byte and keep looking for '$'
    }
  }
}
