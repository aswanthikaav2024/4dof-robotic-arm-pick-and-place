/*
  4-DOF Robotic Arm for Pick-and-Place Operations
  ESP32 + 4 servo motors (base, shoulder, elbow, gripper)

  Reconstructed starter code, not the original lost source.
  Verify GPIO pins and calibrate angles for your actual hardware.
  Use an external servo power supply and connect its GND to ESP32 GND.
  Never power four servos from the ESP32 3.3V pin.
  Requires the ESP32Servo library.
*/
#include <ESP32Servo.h>

Servo baseServo, shoulderServo, elbowServo, gripperServo;

// Example pins only: change to match your wiring.
const int BASE_PIN = 13;
const int SHOULDER_PIN = 14;
const int ELBOW_PIN = 25;
const int GRIPPER_PIN = 26;

const int SERVO_MIN_US = 500;
const int SERVO_MAX_US = 2400;
const int STEP_DELAY_MS = 15;

// Example home angles; calibrate safely.
int baseAngle = 90;
int shoulderAngle = 90;
int elbowAngle = 90;
int gripperAngle = 70; // Example open position

int safeAngle(int a) { return constrain(a, 0, 180); }

void writeServos(int b, int s, int e, int g) {
  baseAngle = safeAngle(b);
  shoulderAngle = safeAngle(s);
  elbowAngle = safeAngle(e);
  gripperAngle = safeAngle(g);
  baseServo.write(baseAngle);
  shoulderServo.write(shoulderAngle);
  elbowServo.write(elbowAngle);
  gripperServo.write(gripperAngle);
}

// Smooth trajectory: s(u) = 3u^2 - 2u^3
float smoothStep(float u) { return 3.0f*u*u - 2.0f*u*u*u; }

void moveSmoothly(int tb, int ts, int te, int tg, int durationMs) {
  int sb = baseAngle, ss = shoulderAngle;
  int se = elbowAngle, sg = gripperAngle;
  int steps = max(1, durationMs / STEP_DELAY_MS);

  for (int i = 0; i <= steps; i++) {
    float u = (float)i / steps;
    float k = smoothStep(u);
    writeServos(
      sb + (int)((tb - sb) * k),
      ss + (int)((ts - ss) * k),
      se + (int)((te - se) * k),
      sg + (int)((tg - sg) * k)
    );
    delay(STEP_DELAY_MS);
  }
  writeServos(tb, ts, te, tg);
}

void openGripper() {
  moveSmoothly(baseAngle, shoulderAngle, elbowAngle, 70, 500);
}
void closeGripper() {
  moveSmoothly(baseAngle, shoulderAngle, elbowAngle, 110, 500);
}

// Example angles only. Test without an object and calibrate before use.
void pickAndPlaceDemo() {
  moveSmoothly(90, 90, 90, 70, 1000);    // 1. Home
  moveSmoothly(65, 75, 105, 70, 1200);   // 2. Above object
  moveSmoothly(65, 105, 125, 70, 900);  // 3. Lower
  closeGripper();                         // 4. Grip
  moveSmoothly(65, 75, 105, 110, 900);  // 5. Lift
  moveSmoothly(125, 75, 105, 110, 1200);// 6. Transfer
  moveSmoothly(125, 105, 125, 110, 900);// 7. Lower
  openGripper();                          // 8. Release
  moveSmoothly(90, 90, 90, 70, 1200);   // 9. Return home
}

void setup() {
  Serial.begin(115200);

  baseServo.setPeriodHertz(50);
  shoulderServo.setPeriodHertz(50);
  elbowServo.setPeriodHertz(50);
  gripperServo.setPeriodHertz(50);

  baseServo.attach(BASE_PIN, SERVO_MIN_US, SERVO_MAX_US);
  shoulderServo.attach(SHOULDER_PIN, SERVO_MIN_US, SERVO_MAX_US);
  elbowServo.attach(ELBOW_PIN, SERVO_MIN_US, SERVO_MAX_US);
  gripperServo.attach(GRIPPER_PIN, SERVO_MIN_US, SERVO_MAX_US);

  delay(500);
  writeServos(90, 90, 90, 70);
  Serial.println("4-DOF Robotic Arm ready.");
  Serial.println("Commands: p=pick/place, h=home, o=open, c=close");
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'p' || cmd == 'P') {
      pickAndPlaceDemo();
      Serial.println("Sequence complete.");
    } else if (cmd == 'h' || cmd == 'H') {
      moveSmoothly(90, 90, 90, 70, 1000);
    } else if (cmd == 'o' || cmd == 'O') {
      openGripper();
    } else if (cmd == 'c' || cmd == 'C') {
      closeGripper();
    }
  }
}
