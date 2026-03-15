/*
 * ============================================================
 *  Project   : LED Distance-Wise Lighting
 *  Author    : Kiran (github.com/kiran2025-student)
 *  Board     : Arduino Uno / Nano
 *  Sensor    : HC-SR04 Ultrasonic Sensor
 *  Version   : 2.0
 * ============================================================
 *
 *  DESCRIPTION:
 *  This sketch reads distance from an HC-SR04 ultrasonic sensor
 *  and lights up LEDs based on how close an object is:
 *
 *    > 30 cm  →  All LEDs OFF
 *    20–30 cm →  Green LED ON
 *    10–20 cm →  Green + Yellow LEDs ON
 *    < 10 cm  →  All LEDs ON (Green + Yellow + Red)
 *
 *  WIRING:
 *    HC-SR04 VCC  → Arduino 5V
 *    HC-SR04 GND  → Arduino GND
 *    HC-SR04 TRIG → Arduino Pin 9
 *    HC-SR04 ECHO → Arduino Pin 10
 *
 *    Green  LED → Arduino Pin 2 (with 220Ω resistor)
 *    Yellow LED → Arduino Pin 3 (with 220Ω resistor)
 *    Red    LED → Arduino Pin 4 (with 220Ω resistor)
 *
 * ============================================================
 */

// --------------- PIN DEFINITIONS ---------------

const int TRIG_PIN   = 9;   // Ultrasonic sensor TRIG pin
const int ECHO_PIN   = 10;  // Ultrasonic sensor ECHO pin

const int LED_GREEN  = 2;   // Green  LED (far distance)
const int LED_YELLOW = 3;   // Yellow LED (medium distance)
const int LED_RED    = 4;   // Red    LED (close distance)

// --------------- DISTANCE THRESHOLDS (cm) -------

const int DIST_FAR    = 30;  // Above this → all LEDs off
const int DIST_MEDIUM = 20;  // Green LED turns on
const int DIST_CLOSE  = 10;  // Yellow LED turns on (red below this)

// --------------- SETUP -------------------------

void setup() {
  // Configure ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Configure LED pins as output
  pinMode(LED_GREEN,  OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED,    OUTPUT);

  // Start Serial Monitor for debugging (9600 baud)
  Serial.begin(9600);
  Serial.println("=== Ultrasonic LED Distance Indicator ===");
  Serial.println("Waiting for measurements...");
  Serial.println();
}

// --------------- MAIN LOOP ----------------------

void loop() {
  // Step 1: Measure the distance
  long distance = measureDistance();

  // Step 2: Print distance to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Step 3: Control LEDs based on distance
  updateLEDs(distance);

  // Step 4: Short delay before next reading
  delay(200);
}

// --------------- FUNCTIONS ----------------------

/**
 * measureDistance()
 *
 * Sends an ultrasonic pulse and measures the time it takes
 * to bounce back. Converts the time to distance in cm.
 *
 * Formula: distance (cm) = echo duration (µs) / 58
 *
 * Returns: distance in centimeters (long)
 */
long measureDistance() {
  // Clear the TRIG pin before sending pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // Send a 10µs HIGH pulse to trigger the sensor
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read the ECHO pin — pulseIn returns duration in microseconds
  long duration = pulseIn(ECHO_PIN, HIGH);

  // Convert duration to distance in centimeters
  // Speed of sound = 343 m/s → 0.0343 cm/µs → divide by 2 for round trip
  long distance = duration / 58;

  return distance;
}

/**
 * updateLEDs(distance)
 *
 * Turns LEDs ON or OFF based on measured distance.
 *
 * > 30 cm  → All OFF
 * 20-30 cm → Green ON
 * 10-20 cm → Green + Yellow ON
 * < 10 cm  → Green + Yellow + Red ON (all on)
 *
 * @param distance - distance in cm from measureDistance()
 */
void updateLEDs(long distance) {
  if (distance > DIST_FAR) {
    // Object is far away — turn all LEDs off
    setLEDs(LOW, LOW, LOW);
    Serial.println("Status: [FAR]  — All LEDs OFF");

  } else if (distance > DIST_MEDIUM) {
    // Object is at medium-far range — green only
    setLEDs(HIGH, LOW, LOW);
    Serial.println("Status: [MED]  — Green ON");

  } else if (distance > DIST_CLOSE) {
    // Object is getting close — green + yellow
    setLEDs(HIGH, HIGH, LOW);
    Serial.println("Status: [NEAR] — Green + Yellow ON");

  } else {
    // Object is very close — all LEDs on (alert!)
    setLEDs(HIGH, HIGH, HIGH);
    Serial.println("Status: [CLOSE]— All LEDs ON ⚠️");
  }
}

/**
 * setLEDs(green, yellow, red)
 *
 * Helper function to set all 3 LED states at once.
 *
 * @param green  - HIGH or LOW
 * @param yellow - HIGH or LOW
 * @param red    - HIGH or LOW
 */
void setLEDs(int green, int yellow, int red) {
  digitalWrite(LED_GREEN,  green);
  digitalWrite(LED_YELLOW, yellow);
  digitalWrite(LED_RED,    red);
}
