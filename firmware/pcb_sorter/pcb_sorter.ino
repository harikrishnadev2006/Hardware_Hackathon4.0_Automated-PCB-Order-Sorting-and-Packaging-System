#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

#define LDR1_PIN 13
#define LDR2_PIN 1

#define IN1 15
#define IN2 16
#define IN3 17
#define IN4 18

#define SERVO_PIN 8

#define OLED_SDA 4
#define OLED_SCL 5
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

#define BLOCKED_LEVEL HIGH   // LDR module gives HIGH when the beam is blocked

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Servo sortingServo;

const int motorPins[4] = {IN1, IN2, IN3, IN4};

// half step
const int stepSequence[8][4] = {
  {1,0,0,0},
  {1,1,0,0},
  {0,1,0,0},
  {0,1,1,0},
  {0,0,1,0},
  {0,0,1,1},
  {0,0,0,1},
  {1,0,0,1}
};

const int STEP_DELAY = 1500;   // us
int phaseIndex = 0;

// steps from box A, about 4096 for a full turn
const int A_STEPS = 0;
const int B_STEPS = 1024;
const int C_STEPS = 2048;

const int SERVO_HOME = 0;
const int SERVO_A = 30;
const int SERVO_B = 90;
const int SERVO_C = 150;

void showDisplay(String line1, String line2) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.println("ARTYX PCB SORTER");
  display.drawLine(0, 23, 127, 23, SSD1306_WHITE);
  display.setCursor(0, 32);
  display.println(line1);
  display.setCursor(0, 46);
  display.println(line2);
  display.display();
}

void moveStepper(int steps, bool acw) {
  for (int i = 0; i < steps; i++) {
    if (acw) phaseIndex = (phaseIndex + 1) % 8;
    else     phaseIndex = (phaseIndex + 7) % 8;

    for (int p = 0; p < 4; p++) {
      digitalWrite(motorPins[p], stepSequence[phaseIndex][p]);
    }
    delayMicroseconds(STEP_DELAY);
  }

  // coils off so the motor doesn't heat up
  for (int p = 0; p < 4; p++) {
    digitalWrite(motorPins[p], LOW);
  }
}

// reads both LDRs 20 times, 14 or more blocked readings counts as blocked
char detectPCBClass() {
  int ldr1Count = 0;
  int ldr2Count = 0;

  for (int i = 0; i < 20; i++) {
    if (digitalRead(LDR1_PIN) == BLOCKED_LEVEL) ldr1Count++;
    if (digitalRead(LDR2_PIN) == BLOCKED_LEVEL) ldr2Count++;
    delay(10);
  }

  bool ldr1Blocked = (ldr1Count >= 14);
  bool ldr2Blocked = (ldr2Count >= 14);

  if (ldr1Blocked && ldr2Blocked)  return 'N';
  if (ldr1Blocked && !ldr2Blocked) return 'B';
  if (!ldr1Blocked && ldr2Blocked) return 'C';
  return 'A';
}

void sortBox(char boxClass, int steps, int servoAngle) {
  Serial.print("Selecting class: ");
  Serial.println(boxClass);
  showDisplay("CLASS: " + String(boxClass), "Rotating turntable");

  if (steps > 0) moveStepper(steps, true);

  Serial.println("Box positioned.");
  showDisplay("CLASS: " + String(boxClass), "Box selected");
  delay(500);

  sortingServo.write(servoAngle);
  Serial.print("Servo angle: ");
  Serial.println(servoAngle);
  showDisplay("CLASS: " + String(boxClass), "Servo activated");
  delay(1000);

  sortingServo.write(SERVO_HOME);
  delay(500);

  // go back to box A
  if (steps > 0) moveStepper(steps, false);

  Serial.println("Returned to A.");
  showDisplay("SORTING COMPLETE", "Returned to A");
  delay(1000);
}

void setup() {
  Serial.begin(115200);

  pinMode(LDR1_PIN, INPUT);
  pinMode(LDR2_PIN, INPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(motorPins[i], OUTPUT);
    digitalWrite(motorPins[i], LOW);
  }

  sortingServo.setPeriodHertz(50);
  sortingServo.attach(SERVO_PIN, 500, 2500);
  sortingServo.write(SERVO_HOME);

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED initialization failed!");
  } else {
    showDisplay("SYSTEM READY", "Waiting for PCB");
  }

  Serial.println("ARTYX PCB SORTER READY");
}

void loop() {
  char pcbClass = detectPCBClass();
  Serial.print("Detected class: ");
  Serial.println(pcbClass);

  if (pcbClass == 'N') {
    showDisplay("NO LIGHT", "Motor stationary");
    delay(500);
    return;
  }

  if (pcbClass == 'A')      sortBox('A', A_STEPS, SERVO_A);
  else if (pcbClass == 'B') sortBox('B', B_STEPS, SERVO_B);
  else if (pcbClass == 'C') sortBox('C', C_STEPS, SERVO_C);

  delay(500);
}
