// Step 1: check the steering angle potentiometer.
// Wiring: outer pins to 5V and GND, middle pin to A0.

const int ANGLE_PIN = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.println(analogRead(ANGLE_PIN));
  delay(100);
}
