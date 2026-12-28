// Step 2: steer the servo with the joystick and log the measured position.
//
// Wiring:
//   Potentiometer middle pin -> A0 (outer pins to 5V and GND)
//   Joystick VRx             -> A1 (+5V to 5V, GND to GND)
//   Servo signal (orange)    -> D9
//   Servo red / brown        -> battery pack + / -
//   Battery pack -           -> Arduino GND (shared ground)
//
// Do NOT connect the battery pack + to the Arduino 5V pin.

#include <Servo.h>

const int ANGLE_PIN = A0;
const int JOYSTICK_PIN = A1;
const int SERVO_PIN = 9;

const int CENTRE_DEG = 90;       // straight ahead
const int MAX_STEER_DEG = 30;    // steering limit on each side
const int DEADBAND = 25;         // ignore small joystick noise near centre
const unsigned long SAMPLE_MS = 50;

Servo steering;
int joystickCentre = 512;
unsigned long lastSample = 0;

// Convert a joystick reading to a steering angle from -30 to +30 degrees.
int steeringCommand(int reading) {
  int offset = reading - joystickCentre;
  if (abs(offset) < DEADBAND) return 0;

  long span = (offset > 0) ? (1023L - joystickCentre) : joystickCentre;
  if (span < 1) return 0;

  long angle = (long)offset * MAX_STEER_DEG / span;
  return constrain(angle, -MAX_STEER_DEG, MAX_STEER_DEG);
}

void setup() {
  Serial.begin(9600);

  steering.write(CENTRE_DEG);    // set the position before the servo starts
  steering.attach(SERVO_PIN);

  // Hold still for 3 seconds. Leave the joystick alone during this time.
  delay(3000);
  joystickCentre = analogRead(JOYSTICK_PIN);

  Serial.println(F("time_ms,command_deg,angle_raw"));
}

void loop() {
  unsigned long now = millis();
  if (now - lastSample < SAMPLE_MS) return;
  lastSample = now;

  int command = steeringCommand(analogRead(JOYSTICK_PIN));
  steering.write(CENTRE_DEG + command);

  Serial.print(now);
  Serial.print(',');
  Serial.print(command);
  Serial.print(',');
  Serial.println(analogRead(ANGLE_PIN));
}
