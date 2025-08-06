#include <ESP32Servo.h>
#include <Stepper.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ========== PINOUT ==========
#define SIGNAL_PIN 15        // WL
#define SERVO_PIN 4          // MS
#define RELAY_PIN 23         // RL
#define IN1 19               // STEPPER
#define IN2 18
#define IN3 5
#define IN4 17
#define STEPS_PER_REV 2048

// ========== OBJEK ==========
Servo valveServo;
Stepper agitatorStepper(STEPS_PER_REV, IN1, IN3, IN2, IN4);

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ========== VARIABEL ==========
int adcValue = 0;
bool valveOpen = true;
int agitatorSpeed = 0;

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_11db);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // OFF DRIVER

  valveServo.attach(SERVO_PIN);

  // OLED SETUP
  Wire.begin(21, 22); // SDA, SCL
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED failed"));
    while (true);
  }
  display.clearDisplay();
  display.display();
}

void loop() {
  // ==== BACA SENSOR WATER LEVEL ====
  adcValue = analogRead(SIGNAL_PIN);

  // ==== KONDISI LEVEL AIR ====
  if (adcValue < 800) {
    valveServo.write(90);     // Valve buka
    valveOpen = true;
    agitatorSpeed = 0;
    digitalWrite(RELAY_PIN, LOW);
  } 
  else if (adcValue < 3000) {
    valveServo.write(90);
    valveOpen = true;
    agitatorSpeed = 5;
    digitalWrite(RELAY_PIN, HIGH);
    agitatorStepper.setSpeed(agitatorSpeed);
    if (agitatorSpeed > 0) {
      agitatorStepper.step(STEPS_PER_REV / 16);
    }
  } 
  else {
    valveServo.write(0);      // Valve tutup
    valveOpen = false;
    agitatorSpeed = 10;
    digitalWrite(RELAY_PIN, HIGH);
    agitatorStepper.setSpeed(agitatorSpeed);
    if (agitatorSpeed > 0) {
      agitatorStepper.step(STEPS_PER_REV / 8);
    }
  }

  // ==== OLED DISPLAY ====
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.print("Level: "); display.println(adcValue);
  display.print("Valve: "); display.println(valveOpen ? "OPEN" : "CLOSE");
  display.print("Speed: "); display.print(agitatorSpeed); display.println(" RPM");
  display.print("Relay: "); display.println(digitalRead(RELAY_PIN) ? "ON" : "OFF");
  display.display();

  // ====   TERMINAL   ====
  Serial.println("===== STATUS SISTEM =====");
  Serial.print("Water Level ADC : "); Serial.println(adcValue);
  Serial.print("Valve Status    : "); Serial.println(valveOpen ? "OPEN" : "CLOSE");
  Serial.print("Agitator Speed  : "); Serial.print(agitatorSpeed); Serial.println(" RPM");
  Serial.print("Relay Status    : "); Serial.println(digitalRead(RELAY_PIN) ? "ON (STEP ON)" : "OFF (STEP OFF)");
  Serial.println("==========================\n");

  delay(800);
}
