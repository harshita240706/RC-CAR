/*
  BLUETOOTH RC CAR — HC-05 + L298N + RGB LED + Buzzer
  ----------------------------------------------------
  Matches the MIT App Inventor app "RC CAR CONTROL":
    FORWARD  -> sends 'F' (TouchDown) / 'S' (TouchUp)
    BACKWARD -> sends 'B' (TouchDown) / 'S' (TouchUp)
    LEFT     -> sends 'L' (TouchDown) / 'S' (TouchUp)
    RIGHT    -> sends 'R' (TouchDown) / 'S' (TouchUp)
    STOP     -> sends 'S'
    HORN     -> sends 'H'  (momentary buzz)
    LED      -> sends 'T'  (toggles RGB light on/off)

  WIRING
  ------
  L298N:
    ENA -> D5 (PWM)     IN1 -> D7     IN2 -> D8      (Left motor)
    ENB -> D6 (PWM)     IN3 -> D12    IN4 -> D13     (Right motor)
    12V -> battery(+)   GND -> battery(-) AND Arduino GND

  HC-05:
    VCC -> 5V   GND -> GND
    TXD -> Arduino D2 (RX)
    RXD -> Arduino D3 (TX) -- through a voltage divider (1k + 2k) to drop 5V to ~3.3V

  RGB LED (common cathode):
    R -> D9 (PWM, 220ohm)   G -> D10 (PWM, 220ohm)   B -> D11 (PWM, 220ohm)
    Cathode -> GND

  Buzzer:
    Signal -> D4 (direct if small 5V buzzer; use an NPN transistor driver if it draws >40mA)
*/

#include <SoftwareSerial.h>

// ---------- Bluetooth ----------
SoftwareSerial BT(2, 3); // RX, TX

// ---------- Motor pins ----------
const int ENA = 5, IN1 = 7,  IN2 = 8;   // Left motor
const int ENB = 6, IN3 = 12, IN4 = 13;  // Right motor
const int MOTOR_SPEED = 200; // 0-255, adjust to taste

// ---------- RGB LED pins ----------
const int R_PIN = 9, G_PIN = 10, B_PIN = 11;
bool ledOn = false;

// ---------- Buzzer ----------
const int BUZZER_PIN = 4;

void setup() {
  Serial.begin(9600);
  BT.begin(9600); // HC-05 default baud rate

  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  pinMode(R_PIN, OUTPUT); pinMode(G_PIN, OUTPUT); pinMode(B_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  stopMotors();
  setRGB(false);
}

void loop() {
  if (BT.available()) {
    char cmd = BT.read();
    handleCommand(cmd);
  }
}

void handleCommand(char cmd) {
  switch (cmd) {
    case 'F': moveForward();  break;
    case 'B': moveBackward(); break;
    case 'L': turnLeft();     break;
    case 'R': turnRight();    break;
    case 'S': stopMotors();   break;
    case 'H': honk();         break;
    case 'T': toggleLED();    break;
    default: break; // ignore unknown bytes
  }
}

// ---------- Motor control ----------
void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void moveBackward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

// Pivot turns (spins in place). Swap to "one side stops" style if you prefer
// gentler turns while still moving forward.
void turnLeft() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);  // left motor reverse
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);   // right motor forward
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);   // left motor forward
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);  // right motor reverse
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

// ---------- Horn ----------
void honk() {
  tone(BUZZER_PIN, 1000);   // 1kHz beep
  delay(300);
  noTone(BUZZER_PIN);
}

// ---------- RGB LED ----------
void toggleLED() {
  ledOn = !ledOn;
  setRGB(ledOn);
}

void setRGB(bool on) {
  if (on) {
    analogWrite(R_PIN, 255);
    analogWrite(G_PIN, 255);
    analogWrite(B_PIN, 255); // white; change values for a specific color
  } else {
    analogWrite(R_PIN, 0);
    analogWrite(G_PIN, 0);
    analogWrite(B_PIN, 0);
  }
}