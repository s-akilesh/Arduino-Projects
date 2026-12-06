
#include <Servo.h>

// L298N Motor Driver
#define ENA 5
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 7
#define ENB 6

// Ultrasonic Sensor
#define TRIG 11
#define ECHO 12

// Servo Motor
#define SERVO_PIN 9

Servo sensorServo;

// Adjustable Settings
int motorSpeed = 170;
int turnSpeed = 180;
int obstacleDistance = 25;
int turnTime = 450;
int reverseTime = 350;

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  sensorServo.attach(SERVO_PIN);
  sensorServo.write(90);

  stopCar();
  delay(1000);
}

void loop() {

  int distance = getDistance();

  Serial.print("Front Distance: ");
  Serial.println(distance);

  if (distance > obstacleDistance) {
    moveForward();
  }

  else {
    stopCar();
    delay(200);

    moveBackward();
    delay(reverseTime);

    stopCar();
    delay(200);

    int rightDistance = lookRight();
    int leftDistance = lookLeft();

    sensorServo.write(90);
    delay(300);

    Serial.print("Left: ");
    Serial.println(leftDistance);

    Serial.print("Right: ");
    Serial.println(rightDistance);

    // Both sides are blocked
    if (leftDistance <= obstacleDistance &&
        rightDistance <= obstacleDistance) {

      turnRight();
      delay(turnTime * 2);
    }

    // Left side has more space
    else if (leftDistance > rightDistance) {
      turnLeft();
      delay(turnTime);
    }

    // Right side has more space
    else {
      turnRight();
      delay(turnTime);
    }

    stopCar();
    delay(100);
  }

  delay(60);
}

// Measure Distance in CM
int getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  unsigned long duration =
    pulseIn(ECHO, HIGH, 25000UL);

  // No echo received: stop and scan
  if (duration == 0) {
    return 0;
  }

  int distance = duration * 0.0343 / 2;

  return distance;
}

// Scan Right Side
int lookRight() {
  sensorServo.write(30);
  delay(500);

  int distance = getDistance();
  delay(100);

  return distance;
}

// Scan Left Side
int lookLeft() {
  sensorServo.write(150);
  delay(500);

  int distance = getDistance();
  delay(100);

  return distance;
}

// Move Forward
void moveForward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Move Backward
void moveBackward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Turn Left
void turnLeft() {
  analogWrite(ENA, turnSpeed);
  analogWrite(ENB, turnSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Turn Right
void turnRight() {
  analogWrite(ENA, turnSpeed);
  analogWrite(ENB, turnSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Stop Car
void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
