#include <Arduino.h>

/*
  robot_hardware_test.ino
  ------------------------
  First bring-up sketch for the self-balancing robot.

  PHASE 1 (always runs): reads raw accelerometer + gyro values from the
  MPU6050 over I2C and prints them to Serial. This confirms your I2C wiring
  and that the IMU is alive, using direct register access -- no external
  library required. This is deliberately written at the register level
  rather than using a library like Adafruit_MPU6050, both so you have zero
  dependency surprises on your first build and because writing your own
  minimal driver is a good habit to show in an embedded portfolio.

  PHASE 2 (opt-in, see MOTOR_TEST_ENABLED below): spins each motor briefly
  forward and reverse at low PWM, and prints encoder pulse counts. This
  confirms your motor driver wiring and motor polarity.

  SAFETY: keep the robot's wheels off the ground / desk before enabling
  Phase 2. A wiring mistake at this stage is just an inconvenience if the
  wheels are in the air -- it can send the robot off the table if they're
  not.

  Board:   ESP32 DevKitC (or any ESP32 dev board)
  Wiring:  see accompanying wiring diagram / pin table
*/

#include <Wire.h>

// ---------------------------------------------------------------------
// Pin definitions -- match these to your wiring diagram
// ---------------------------------------------------------------------

// I2C (MPU6050)
#define SDA_PIN 21
#define SCL_PIN 22

// TB6612FNG motor driver
#define PWMA_PIN 25   // left motor speed
#define AIN1_PIN 26   // left motor direction 1
#define AIN2_PIN 27   // left motor direction 2
#define PWMB_PIN 14   // right motor speed
#define BIN1_PIN 12   // right motor direction 1
#define BIN2_PIN 13   // right motor direction 2
#define STBY_PIN 33   // must be HIGH to take the driver out of standby

// Encoders (input-only pins on the ESP32 -- good for interrupts)
#define ENCODER_L_PIN 34
#define ENCODER_R_PIN 35

// ---------------------------------------------------------------------
// Set this to true only once Phase 1 has confirmed the IMU is working,
// AND the robot's wheels are off the ground.
// ---------------------------------------------------------------------
#define MOTOR_TEST_ENABLED false

// ---------------------------------------------------------------------
// MPU6050 register map (just the handful we need)
// ---------------------------------------------------------------------
#define MPU6050_ADDR       0x68
#define REG_PWR_MGMT_1     0x6B
#define REG_WHO_AM_I       0x75
#define REG_ACCEL_XOUT_H   0x3B

// ---------------------------------------------------------------------
// Encoder pulse counters (updated in ISR, so must be volatile)
// ---------------------------------------------------------------------
volatile long encoderCountLeft = 0;
volatile long encoderCountRight = 0;

void IRAM_ATTR onLeftEncoderPulse() {
  encoderCountLeft++;
}

void IRAM_ATTR onRightEncoderPulse() {
  encoderCountRight++;
}

// ---------------------------------------------------------------------
// MPU6050 helpers
// ---------------------------------------------------------------------

void mpuWriteRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

uint8_t mpuReadRegister(uint8_t reg) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, 1);
  return Wire.read();
}

// Reads the 14 bytes starting at ACCEL_XOUT_H: accel x/y/z, temp, gyro x/y/z
void mpuReadMotion(int16_t *ax, int16_t *ay, int16_t *az,
                    int16_t *gx, int16_t *gy, int16_t *gz) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(REG_ACCEL_XOUT_H);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, 14);

  *ax = (Wire.read() << 8) | Wire.read();
  *ay = (Wire.read() << 8) | Wire.read();
  *az = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read();  // skip temperature
  *gx = (Wire.read() << 8) | Wire.read();
  *gy = (Wire.read() << 8) | Wire.read();
  *gz = (Wire.read() << 8) | Wire.read();
}

bool mpuInit() {
  // Wake the MPU6050 up -- it boots in sleep mode
  mpuWriteRegister(REG_PWR_MGMT_1, 0x00);
  delay(100);

  uint8_t whoAmI = mpuReadRegister(REG_WHO_AM_I);
  return (whoAmI == 0x68);  // expected value for a genuine MPU6050
}

// ---------------------------------------------------------------------
// Motor helpers
// ---------------------------------------------------------------------

void setLeftMotor(int speed) {
  // speed: -255..255, negative = reverse
  digitalWrite(AIN1_PIN, speed >= 0 ? HIGH : LOW);
  digitalWrite(AIN2_PIN, speed >= 0 ? LOW : HIGH);
  analogWrite(PWMA_PIN, abs(speed));
}

void setRightMotor(int speed) {
  digitalWrite(BIN1_PIN, speed >= 0 ? HIGH : LOW);
  digitalWrite(BIN2_PIN, speed >= 0 ? LOW : HIGH);
  analogWrite(PWMB_PIN, abs(speed));
}

void stopMotors() {
  setLeftMotor(0);
  setRightMotor(0);
}

void runMotorTest() {
  Serial.println("=== MOTOR TEST -- wheels should be OFF THE GROUND ===");
  digitalWrite(STBY_PIN, HIGH);

  const int TEST_SPEED = 120;   // low PWM, roughly half speed
  const int TEST_DURATION_MS = 1500;

  Serial.println("Left motor forward...");
  encoderCountLeft = 0;
  setLeftMotor(TEST_SPEED);
  delay(TEST_DURATION_MS);
  setLeftMotor(0);
  Serial.print("  Left encoder pulses: "); Serial.println(encoderCountLeft);
  delay(500);

  Serial.println("Left motor reverse...");
  encoderCountLeft = 0;
  setLeftMotor(-TEST_SPEED);
  delay(TEST_DURATION_MS);
  setLeftMotor(0);
  Serial.print("  Left encoder pulses: "); Serial.println(encoderCountLeft);
  delay(500);

  Serial.println("Right motor forward...");
  encoderCountRight = 0;
  setRightMotor(TEST_SPEED);
  delay(TEST_DURATION_MS);
  setRightMotor(0);
  Serial.print("  Right encoder pulses: "); Serial.println(encoderCountRight);
  delay(500);

  Serial.println("Right motor reverse...");
  encoderCountRight = 0;
  setRightMotor(-TEST_SPEED);
  delay(TEST_DURATION_MS);
  setRightMotor(0);
  Serial.print("  Right encoder pulses: "); Serial.println(encoderCountRight);

  stopMotors();
  digitalWrite(STBY_PIN, LOW);
  Serial.println("=== MOTOR TEST COMPLETE ===");
  Serial.println("If a motor spun the 'wrong' direction, swap its two");
  Serial.println("output wires at the TB6612 terminal (don't rewire code).");
  Serial.println("If encoder pulses read 0, check the encoder VCC/GND/signal wiring.");
}

// ---------------------------------------------------------------------
// Setup / loop
// ---------------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("Robot hardware bring-up test starting...");

  Wire.begin(SDA_PIN, SCL_PIN);

  if (mpuInit()) {
    Serial.println("MPU6050 detected OK (WHO_AM_I = 0x68).");
  } else {
    Serial.println("MPU6050 NOT detected. Check SDA/SCL wiring, power, and I2C address.");
  }

  pinMode(AIN1_PIN, OUTPUT);
  pinMode(AIN2_PIN, OUTPUT);
  pinMode(PWMA_PIN, OUTPUT);
  pinMode(BIN1_PIN, OUTPUT);
  pinMode(BIN2_PIN, OUTPUT);
  pinMode(PWMB_PIN, OUTPUT);
  pinMode(STBY_PIN, OUTPUT);
  stopMotors();
  digitalWrite(STBY_PIN, LOW);  // driver stays in standby until the test runs

  pinMode(ENCODER_L_PIN, INPUT);
  pinMode(ENCODER_R_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENCODER_L_PIN), onLeftEncoderPulse, RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODER_R_PIN), onRightEncoderPulse, RISING);

  if (MOTOR_TEST_ENABLED) {
    delay(2000);  // grace period to move hands away / lift wheels
    runMotorTest();
  }
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;
  mpuReadMotion(&ax, &ay, &az, &gx, &gy, &gz);

  Serial.print("accel(x,y,z): ");
  Serial.print(ax); Serial.print(", ");
  Serial.print(ay); Serial.print(", ");
  Serial.print(az); Serial.print("   ");

  Serial.print("gyro(x,y,z): ");
  Serial.print(gx); Serial.print(", ");
  Serial.print(gy); Serial.print(", ");
  Serial.println(gz);

  delay(200);
}
