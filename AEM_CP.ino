#include <AFMotor.h>

// ---------------- MOTOR ----------------
AF_DCMotor motor(1);

// ---------------- ULTRASONIC ----------------
#define TRIG A3
#define ECHO A4

// ---------------- BUTTONS ----------------
#define BTN1 A0
#define BTN2 A1
#define BTN3 A2

// ---------------- FLOOR VALUES ----------------
int floor1 = 38;
int floor2 = 24;
int floor3 = 6;

// ---------------- SETTINGS ----------------
int tolerance = 2;
int deadZone = 1;

// ---------------- READ DISTANCE ----------------
long readDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 15000);

  if (duration == 0) return -1;

  return duration * 0.034 / 2;
}

// ---------------- STABLE DISTANCE ----------------
long getStableDistance() {

  long total = 0;
  int count = 0;

  for (int i = 0; i < 5; i++) {

    long d = readDistance();

    if (d > 0 && d < 100) {
      total += d;
      count++;
    }

    delay(10);
  }

  if (count == 0) return -1;

  return total / count;
}

// ---------------- MOVE TO FLOOR (FIXED DYNAMIC DIRECTION) ----------------
void moveToFloor(int target) {

  Serial.println("MOVE START");

  motor.setSpeed(180);

  while (true) {

    long current = getStableDistance();

    Serial.print("Distance: ");
    Serial.println(current);

    if (current == -1) continue;

    // ---------------- STOP CONDITION ----------------
    if (abs(current - target) <= tolerance) {

      motor.run(RELEASE);

      Serial.println("REACHED FLOOR");

      break;
    }

    // ---------------- DYNAMIC DIRECTION CONTROL ----------------
    if (current > target + deadZone) {

      // Lift is below target → go UP
      motor.run(FORWARD);
    }

    else if (current < target - deadZone) {

      // Lift is above target → go DOWN
      motor.run(BACKWARD);
    }

    else {

      // within dead zone → stop small jitter
      motor.run(RELEASE);
    }

    delay(50);
  }

  motor.run(RELEASE);
}

// ---------------- SETUP ----------------
void setup() {

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);

  motor.setSpeed(180);
  motor.run(RELEASE);

  Serial.begin(9600);

  Serial.println("SYSTEM READY");
}

// ---------------- LOOP ----------------
void loop() {

  if (digitalRead(BTN1) == LOW) {

    delay(200);

    Serial.println("GO TO FLOOR 1");

    moveToFloor(floor1);
  }

  if (digitalRead(BTN2) == LOW) {

    delay(200);

    Serial.println("GO TO FLOOR 2");

    moveToFloor(floor2);
  }

  if (digitalRead(BTN3) == LOW) {

    delay(200);

    Serial.println("GO TO FLOOR 3");

    moveToFloor(floor3);
  }

  delay(100);
}