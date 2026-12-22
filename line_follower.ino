#include <Arduino.h>

const int NUM_SENSORS = 8;
const int sensorPins[NUM_SENSORS] = {13, 14, 32, 33, 34, 35, 36, 39};
const int weights[NUM_SENSORS] = {-7, -5, -3, -1, 1, 3, 5, 7};
const bool LINE_IS_HIGH = true;

const int PWMA = 25, AIN1 = 26, AIN2 = 27;
const int PWMB = 4, BIN1 = 21, BIN2 = 22;
const int STBY = 23;

const int ENC_L_A = 16, ENC_L_B = 17;
const int ENC_R_A = 18, ENC_R_B = 19;

volatile long encL = 0, encR = 0;

void IRAM_ATTR isrLeft() {
  if (digitalRead(ENC_L_B)) encL++;
  else encL--;
}

void IRAM_ATTR isrRight() {
  if (digitalRead(ENC_R_B)) encR++;
  else encR--;
}

float Kp = 10;
float Ki = 0;
float Kd = 8;

int baseSpeed = 180;

float lastError = 0;
float integral = 0;
float lastPosition = 0;

const uint32_t LOOP_US = 2000;
uint32_t lastTick = 0, lastPrint = 0;

float readPosition() {
  float sum = 0, total = 0;

  for (int i = 0; i < NUM_SENSORS; i++) {
    int raw = analogRead(sensorPins[i]);
    float v = LINE_IS_HIGH ? raw : (4095 - raw);
    v = v / 4095.0;

    if (v < 0.15) v = 0;

    sum += v * weights[i];
    total += v;
  }

  if (total < 0.3) {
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

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);

  digitalWrite(STBY, HIGH);

  ledcAttach(PWMA, 20000, 8);
  ledcAttach(PWMB, 20000, 8);

  pinMode(ENC_L_A, INPUT);
  pinMode(ENC_L_B, INPUT);
  pinMode(ENC_R_A, INPUT);
  pinMode(ENC_R_B, INPUT);

  attachInterrupt(digitalPinToInterrupt(ENC_L_A), isrLeft, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC_R_A), isrRight, RISING);
}

void loop() {
  uint32_t now = micros();

  if (now - lastTick < LOOP_US) return;
  lastTick = now;

  float error = readPosition();

  float pTerm = Kp * error;

  integral = constrain(integral + error, -100, 100);
  float iTerm = Ki * integral;

  float derivative = error - lastError;
  float dTerm = Kd * derivative;

  lastError = error;

  float correction = pTerm + iTerm + dTerm;

  int left = baseSpeed + correction;
  int right = baseSpeed - correction;

  setMotor(PWMA, AIN1, AIN2, left);
  setMotor(PWMB, BIN1, BIN2, right);

  if (millis() - lastPrint > 200) {
    lastPrint = millis();

    Serial.printf(
      "err=%.2f P=%.1f I=%.1f D=%.1f | left=%d right=%d | encL=%ld encR=%ld\n",
      error, pTerm, iTerm, dTerm, left, right, encL, encR
    );
  }
}
