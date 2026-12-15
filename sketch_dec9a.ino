
#include <RH_ASK.h>
#include <SPI.h>
#include <string.h>

#define RELAY_PIN 4

// Active-LOW relay
#define RELAY_ON LOW
#define RELAY_OFF HIGH

RH_ASK driver(1000, 11, 12, 10);

unsigned long lastValidCommand = 0;

const unsigned long RF_TIMEOUT = 3000;

void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  if (!driver.init()) {
    Serial.println("RX INIT FAILED");
    while (1);
  }

  Serial.println("RX READY - RELAY OFF");
}

void loop() {
  uint8_t buffer[RH_ASK_MAX_MESSAGE_LEN];
  uint8_t length = sizeof(buffer);

  if (driver.recv(buffer, &length)) {

    char message[RH_ASK_MAX_MESSAGE_LEN + 1];

    memcpy(message, buffer, length);
    message[length] = '\0';

    Serial.print("Received: ");
    Serial.println(message);

    if (strcmp(message, "PUMP_ON") == 0) {
      digitalWrite(RELAY_PIN, RELAY_ON);
      lastValidCommand = millis();
      Serial.println("RELAY ON");
    }
    else if (strcmp(message, "PUMP_OFF") == 0) {
      digitalWrite(RELAY_PIN, RELAY_OFF);
      lastValidCommand = millis();
      Serial.println("RELAY OFF");
    }
  }

  // Safety: switch relay OFF if valid RF commands stop
  if (lastValidCommand == 0 ||
      millis() - lastValidCommand > RF_TIMEOUT) {

    digitalWrite(RELAY_PIN, RELAY_OFF);
  }
}
