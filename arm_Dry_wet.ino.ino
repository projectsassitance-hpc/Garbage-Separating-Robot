 #include <Servo.h>

// Define pins
const int trigPin = 2;
const int echoPin = 3;
const int moisturePin = A0;
const int threshold = 1000; // Moisture level threshold for dry/wet waste

Servo joint1;  // Servo for base movement
Servo joint2;  // Servo for arm joint
Servo gripper; // Servo for gripper

// Function to measure distance using ultrasonic sensor
long measureDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2; // Distance in cm
  return distance;
}

// Function to move the servo slowly to the target angle
void moveServoSlowly(Servo &servo, int targetAngle, int stepDelay = 20, int stepSize = 1) {
  int currentAngle = servo.read();
  if (currentAngle < targetAngle) {
    for (int angle = currentAngle; angle <= targetAngle; angle += stepSize) {
      servo.write(angle);
      delay(stepDelay);
    }
  } else {
    for (int angle = currentAngle; angle >= targetAngle; angle -= stepSize) {
      servo.write(angle);
      delay(stepDelay);
    }
  }
}

void setup() {
  Serial.begin(9600);
  
  // Initialize sensors and servos
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  joint1.attach(9); // Rotate
  joint2.attach(10); // Lift the arm
  gripper.attach(11); // Gripper

  // Initial positions for the servos
  joint1.write(90);
  joint2.write(90);
  gripper.write(0);
}

void loop() {
  long distance = measureDistance();
  Serial.println("distance");
  Serial.println(distance);

  Serial.println("moisture");
  Serial.println(analogRead(moisturePin));
  if (distance < 10) { // If an object is detected within 10 cm
    Serial.println("Object detected!");
    delay(1000); // Wait to stabilize reading

    int moisture = analogRead(moisturePin);
    Serial.println("moisture");
    Serial.println(moisture);
    if (moisture > threshold) {
      Serial.println("Dry waste detected!");
      moveToBox(1); // Move to Box 1
    } else {
      Serial.println("Wet waste detected!");
      moveToBox(3); // Move to Box 3
    }
  }
  delay(500);
}

void moveToBox(int box) {
  // Grab the object
  moveServoSlowly(gripper, 90); // Close the gripper slowly
  delay(1000);

  // Lift the arm
  moveServoSlowly(joint2, 30);
  delay(1000);

  // Move to the correct box
  if (box == 1) {
    moveServoSlowly(joint1, 175); // Rotate right for dry waste
  } else if (box == 3) {
    moveServoSlowly(joint1, 5);  // Rotate left for wet waste
  }
  delay(1000);

  // Drop the waste
  moveServoSlowly(gripper, 0); // Open the gripper slowly
  delay(1000);

  // Return to initial position
  moveServoSlowly(joint1, 90);
  moveServoSlowly(joint2, 90);
}