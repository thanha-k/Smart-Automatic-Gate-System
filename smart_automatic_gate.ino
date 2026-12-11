#include <Servo.h>

// Pin connections
const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;
const int greenLED = 4;
const int redLED = 5;

// Distance threshold
const int detectionDistance = 15;

// Gate open duration
const unsigned long gateOpenTime = 5000;

Servo gateServo;

bool gateOpen = false;
unsigned long gateOpenedAt = 0;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  gateServo.attach(servoPin);

  // Initially gate is closed
  gateServo.write(0);
  digitalWrite(redLED, HIGH);
  digitalWrite(greenLED, LOW);

  Serial.begin(9600);
}

void loop() {

  // Measure distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration > 0) {
    float distance = duration * 0.0343 / 2;

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Detect approaching car
    if (distance <= detectionDistance && !gateOpen) {

      gateServo.write(90);

      digitalWrite(greenLED, HIGH);
      digitalWrite(redLED, LOW);

      gateOpen = true;
      gateOpenedAt = millis();

      Serial.println("Gate OPEN");
    }
  }

  // Close gate after the specified delay
  if (gateOpen &&
      millis() - gateOpenedAt >= gateOpenTime) {

    gateServo.write(0);

    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);

    gateOpen = false;

    Serial.println("Gate CLOSED");
  }

  delay(100);
}