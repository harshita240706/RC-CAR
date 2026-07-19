

#include <SoftwareSerial.h>

SoftwareSerial BT(2, 3); // RX, TX


const int ENA = 5, IN1 = 7,  IN2 = 8;  
const int ENB = 6, IN3 = 12, IN4 = 13;  
const int MOTOR_SPEED = 200; 

const int R_PIN = 9, G_PIN = 10, B_PIN = 11;
bool ledOn = false;


const int BUZZER_PIN = 4;

void setup() {
  Serial.begin(9600);
  BT.begin(9600); 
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
    default: break; 
  }
}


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


void turnLeft() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);  
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);   
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);  
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);  
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}


void honk() {
  tone(BUZZER_PIN, 1000);  
  delay(300);
  noTone(BUZZER_PIN);
}


void toggleLED() {
  ledOn = !ledOn;
  setRGB(ledOn);
}

void setRGB(bool on) {
  if (on) {
    analogWrite(R_PIN, 255);
    analogWrite(G_PIN, 255);
    analogWrite(B_PIN, 255);
  } else {
    analogWrite(R_PIN, 0);
    analogWrite(G_PIN, 0);
    analogWrite(B_PIN, 0);
  }
}
