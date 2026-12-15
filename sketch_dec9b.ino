
#include <RH_ASK.h>
#include <SPI.h>
#include <string.h>

#define LOWER_SENSOR A0
#define UPPER_SENSOR A1

#define LOWER_THRESHOLD 250
#define UPPER_THRESHOLD 250

RH_ASK driver(1000, 11, 12, 10);

unsigned long lastSendTime = 0;
const unsigned long SEND_INTERVAL = 500;

int readSensor(int pin) {
  long total = 0;

  for (int i = 0; i < 5; i++) {
    total += analogRead(pin);
    delay(10);
  }

  return total / 5;
}

void setup() {
  Serial.begin(9600);

  Serial.println("WATER LEVEL TX STARTING");

  if (!driver.init()) {
    Serial.println("TX INIT FAILED");
    while (1);
  }

  Serial.println("TX READY");
}

void loop() {
  if (millis() - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = millis();

    int lowerValue = readSensor(LOWER_SENSOR);
    int upperValue = readSensor(UPPER_SENSOR);

    bool lowerWet = lowerValue >= LOWER_THRESHOLD;
    bool upperWet = upperValue >= UPPER_THRESHOLD;

    const char* command;

    if (!lowerWet && !upperWet) {
      command = "PUMP_ON";
    }
    else if (lowerWet && !upperWet) {
      command = "PUMP_ON";
    }
    else if (lowerWet && upperWet) {
      command = "PUMP_OFF";
    }
    else {
      command = "PUMP_OFF"; // Invalid combination
    }

    driver.send((uint8_t*)command, strlen(command));
    driver.waitPacketSent();

    Serial.print("Lower: ");
    Serial.print(lowerValue);

    Serial.print(" | Upper: ");
    Serial.print(upperValue);

    Serial.print(" | Command: ");
    Serial.println(command);
  }
}
