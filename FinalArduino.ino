#include <Wire.h>
#include <Adafruit_CAP1188.h>

Adafruit_CAP1188 cap;

int gyroPin = A1;
long baseline = 0;
int threshold = 30;
int direction = 0;

void setup() {
  Serial.begin(9600);

  //starting the touch sensor
  if (!cap.begin(0x29)) {
    Serial.println("CAP1188 not found");
    while (true) {}
  }

  //adjusting the sensitivity of cap1188
  cap.writeRegister(0x1F, 0x50);
  cap.writeRegister(0x2A, 0x00);

  //the resting value of gyroscope
  for (int i = 0; i < 100; i++) {
    baseline = baseline + analogRead(gyroPin);
    delay(10);
  }

  //avg value
  baseline = baseline / 100;
}

void loop() {
  int touched = cap.touched();
  int fret1 = 0;
  int fret2 = 0;

  //fret strings touching check
  for (int i = 0; i < 4; i++) {
    if (touched & (1 << i)) {
      fret1 = i + 1;
    }

    if (touched & (1 << (i + 4))) {
      fret2 = i + 1;
    }
  }

  //compare gyro reading to baseline
  int gyroValue = analogRead(gyroPin);
  int movement = gyroValue - baseline;

  //detect strum direction
  int newDirection = 0;

  if (movement > threshold) {
    newDirection = 1;
  } else if (movement < -threshold) {
    newDirection = -1;
  }

  //reset when the wrist stops moving
  if (movement > -15 && movement < 15) {
    direction = 0;
  }

  //send fret and strum data
  if (newDirection != 0 && newDirection != direction) {
    Serial.print(fret1);
    Serial.print(",");
    Serial.print(fret2);
    Serial.print(",");
    Serial.println(newDirection);

    direction = newDirection;
  }
}