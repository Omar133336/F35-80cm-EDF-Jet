#include <Wire.h>
#include <ESP32Servo.h>

// I2C pins for MPU-6050 on ESP32-S3
#define SDA_PIN 8
#define SCL_PIN 9
#define MPU_ADDR 0x68

// Example PWM pins for SG90 servos & EDF ESC (adjust to your final wiring)
#define PIN_EDF_ESC     4
#define PIN_LEFT_AIL    5
#define PIN_RIGHT_AIL   6
#define PIN_ELEVATOR    7
#define PIN_GEAR        15
#define PIN_PAYLOAD_BAY 16

Servo edfEsc;
Servo leftAil;
Servo rightAil;
Servo elevator;
Servo gearServo;
Servo bayServo;

int16_t rawAccX, rawAccY, rawAccZ;
int16_t rawGyroX, rawGyroY, rawGyroZ;

void readMPU6050() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 14, true);

  rawAccX = (Wire.read() << 8) | Wire.read();
  rawAccY = (Wire.read() << 8) | Wire.read();
  rawAccZ = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read(); // temperature
  rawGyroX = (Wire.read() << 8) | Wire.read();
  rawGyroY = (Wire.read() << 8) | Wire.read();
  rawGyroZ = (Wire.read() << 8) | Wire.read();
}

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  // Wake up MPU-6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  edfEsc.attach(PIN_EDF_ESC, 1000, 2000);
  leftAil.attach(PIN_LEFT_AIL, 500, 2500);
  rightAil.attach(PIN_RIGHT_AIL, 500, 2500);
  elevator.attach(PIN_ELEVATOR, 500, 2500);
  gearServo.attach(PIN_GEAR, 500, 2500);
  bayServo.attach(PIN_PAYLOAD_BAY, 500, 2500);

  // Safe startup positions
  edfEsc.writeMicroseconds(1000);
  leftAil.write(90);
  rightAil.write(90);
  elevator.write(90);
  gearServo.write(0);
  bayServo.write(0);
}

void loop() {
  readMPU6050();

  // Basic stabilization placeholder (tune PID/gains during bench testing)
  float pitchOffset = (rawAccY / 16384.0) * 15.0;
  int elevAngle = constrain((int)(90 + pitchOffset), 45, 135);
  elevator.write(elevAngle);

  delay(20);
}
