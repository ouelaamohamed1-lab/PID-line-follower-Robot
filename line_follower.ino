#include <Arduino.h>

// ---------- Sensors (left to right) ----------
const int NUM_SENSORS = 8;
const int sensorPins[NUM_SENSORS] = {13, 14, 32, 33, 34, 35, 36, 39};
const int weights[NUM_SENSORS]    = {-7, -5, -3, -1, 1, 3, 5, 7};
const bool LINE_IS_HIGH = true;   // set to false if your sensor gives LOW values on the line

// ---------- TB6612FNG ----------
const int PWMA = 25, AIN1 = 26, AIN2 = 27;   // left motor
const int PWMB = 4,  BIN1 = 21, BIN2 = 22;   // right motor
const int STBY = 23;

// ---------- Encoders ----------
const int ENC_L_A = 16, ENC_L_B = 17;
const int ENC_R_A = 18, ENC_R_B = 19;
volatile long encL = 0, encR = 0;

void IRAM_ATTR isrLeft()  { if (digitalRead(ENC_L_B)) encL++; else encL--; }
void IRAM_ATTR isrRight() { if (digitalRead(ENC_R_B)) encR++; else encR--; }

// ---------- PID settings (start values, tune them later) ----------
float Kp = 10, Ki = 0, Kd = 8;
int baseSpeed = 150;

float lastError = 0, integral = 0, lastPosition = 0;
const uint32_t LOOP_US = 2000;   // control loop every 2 ms
uint32_t lastTick = 0, lastPrint = 0;

// Returns the line position from -7 (far left) to +7 (far right)
float readPosition() {
  float sum = 0, total = 0;
  for (int i = 0; i < NUM_SENSORS; i++) {
    int raw = analogRead(sensorPins[i]);              // 0 to 4095
    float v = LINE_IS_HIGH ? raw : (4095 - raw);
    v = v / 4095.0;                                   // 0.0 to 1.0
    if (v < 0.15) v = 0;                              // ignore small noise
    sum   += v * weights[i];
    total += v;
  }
  if (total < 0.3) {                                  // line lost: keep turning to the last side
    return (lastPosition >= 0) ? 9 : -9;
  }
  lastPosition = sum / total;
  return lastPosition;
}

void setMotor(int pwmPin, int in1, int in2, int speed) {
  speed = constrain(speed, -255, 255);
  digitalWrite(in1, speed >= 0);
  digitalWrite(in2, speed < 0);
  ledcWrite(pwmPin, abs(speed));
}

void setup() {
  Serial.begin(115200);

  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);

  ledcAttach(PWMA, 20000, 8);   // pin, frequency, resolution
  ledcAttach(PWMB, 20000, 8);

  pinMode(ENC_L_A, INPUT); pinMode(ENC_L_B, INPUT);
  pinMode(ENC_R_A, INPUT); pinMode(ENC_R_B, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENC_L_A), isrLeft,  RISING);
  attachInterrupt(digitalPinToInterrupt(ENC_R_A), isrRight, RISING);
}

void loop() {
  uint32_t now = micros();
  if (now - lastTick < LOOP_US) return;
  lastTick = now;

  float error = readPosition();
  integral = constrain(integral + error, -100, 100);
  float derivative = error - lastError;
  lastError = error;

  float correction = Kp * error + Ki * integral + Kd * derivative;

  int left  = baseSpeed + correction;
  int right = baseSpeed - correction;
  setMotor(PWMA, AIN1, AIN2, left);
  setMotor(PWMB, BIN1, BIN2, right);

  if (millis() - lastPrint > 200) {
    lastPrint = millis();
    Serial.printf("pos=%.2f  left=%d  right=%d  encL=%ld  encR=%ld\n",
                  error, left, right, encL, encR);
  }
}
