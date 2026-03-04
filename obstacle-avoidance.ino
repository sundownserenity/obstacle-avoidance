// Motor control pins
const int IN1 = 12; // Motor A direction
const int IN2 = 11;
const int IN3 = 13; // Motor B direction
const int IN4 = 8;
const int ENA = 9;  // Motor A PWM speed
const int ENB = 10; // Motor B PWM speed

// Ultrasonic sensor pins
const int trigLeft = 2;
const int echoLeft = 3;
const int trigRight = 6;
const int echoRight = 7;
const int trigFront = 5;
const int echoFront = 4;

int motorSpeed = 100;  


bool invertMotorA = false; 
bool invertMotorB = true;

void setup() {

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);


  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);
  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);

  Serial.begin(9600);
}

long readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  return pulseIn(echoPin, HIGH) * 0.034 / 2;
}


void setMotorA(bool forward) {
  if (invertMotorA) forward = !forward;
  digitalWrite(IN1, forward ? HIGH : LOW);
  digitalWrite(IN2, forward ? LOW : HIGH);
}


void setMotorB(bool forward) {
  if (invertMotorB) forward = !forward;
  digitalWrite(IN3, forward ? HIGH : LOW);
  digitalWrite(IN4, forward ? LOW : HIGH);
}

void moveForward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  setMotorA(true);
  setMotorB(true);
}

void moveBackward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  setMotorA(false);
  setMotorB(false);
}

void turnLeft() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  setMotorA(false);  
  setMotorB(true);   
}

void turnRight() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  setMotorA(true);   
  setMotorB(false);  
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void loop() {
  long frontDist = readDistance(trigFront, echoFront);
  long leftDist = readDistance(trigLeft, echoLeft);
  long rightDist = readDistance(trigRight, echoRight);

  Serial.print("Front: ");
  Serial.print(frontDist);
  Serial.print(" cm | Left: ");
  Serial.print(leftDist);
  Serial.print(" cm | Right: ");
  Serial.println(rightDist);

  if (frontDist > 25) {
    moveForward();
  } else {
    stopMotors();
    delay(200);

    if (leftDist > rightDist && leftDist > 20) {
      turnLeft();
      delay(400);
    } else if (rightDist > 20) {
      turnRight();
      delay(400);
    } else {
      moveBackward();
      delay(500);
      turnRight();
      delay(400);
    }
  }

  delay(20);  
}

