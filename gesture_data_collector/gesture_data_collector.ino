/*
 * Gesture Data Collector for ML Training
 *
 * Hardware:
 * - Arduino Nano RP2040 Connect
 * - 3x Bend Sensors on analog pins A0, A1, A2
 * - 1x Thumb Switch on digital pin 2
 *
 * Usage:
 * 1. Open Serial Monitor at 115200 baud
 * 2. Send gesture number (0-49) to select current gesture
 * 3. Perform the gesture and hold
 * 4. Data will automatically stream with labels
 * 5. Copy serial output to CSV file for training
 */

// Pin definitions
const int BEND_SENSOR_1 = A0;  // Index finger
const int BEND_SENSOR_2 = A1;  // Middle finger
const int BEND_SENSOR_3 = A2;  // Ring finger
const int THUMB_SWITCH = 2;    // Digital pin for thumb switch

// Sampling configuration
const int SAMPLE_RATE_MS = 50;  // 20Hz sampling
const int SAMPLES_PER_GESTURE = 100;  // Collect 100 samples per gesture hold

// Gesture enumeration - matches your gesture list
enum Gesture {
  SINGLE_FINGER_SALUTE = 0,
  TWO_FINGER_POINT,
  ONE_FINGER_PALM_UP,
  TWO_FINGER_PALM_UP,
  THREE_FINGER_PALM_UP,
  THREE_FINGER_PALM_UP_GRIP,
  SINGLE_FLICK,
  DOUBLE_FLICK,
  TRIPLE_FLICK,
  HAND_FLIP_W_PINCH,
  INWARD_HAND_FLIP_W_PINCH,
  TWO_FINGER_HAND_FLIP_PINCH,
  SINGLE_FINGER_POINT,
  SINGLE_FINGER_HAND_FLIP_PINCH,
  MOVE_ALONG,
  HALT_PINCH,
  FIST_ROLL,
  FIST_ROLL_INWARD,
  TWO_FINGER_SALUTE_PINCH,
  CALM_DOWN,
  FIST_CHOP,
  NAV_PINCH,
  NAV_PINCH_SINGLE_FINGER,
  NAV_PINCH_TWO_FINGER,
  NAV_PINCH_FIST,
  PALM_DOWN_SIDE_SWIPE_PINCH,
  TWO_FINGER_SIDE_SWIPE_PINCH,
  FIST_POINT,
  SINGLE_FINGER_SIDE_SWIPE_PINCH,
  HAND_SWEEP_PINCH,
  INWARD_SINGLE_FINGER_HAND_FLIP_PINCH,
  INWARD_TWO_FINGER_HAND_FLIP_PINCH,
  DOWNWARD_SINGLE_FINGER,
  DOWNWARD_TWO_FINGER,
  RAISED_FIST,
  RAISED_FIST_HOLD,
  HAND_CHOP_PINCH,
  FIST_ROLL_1_FINGER_PINCH,
  FIST_ROLL_2_FINGER_PINCH,
  FIST_ROLL_INWARD_1_FINGER_PINCH,
  FIST_ROLL_INWARD_2_FINGER_PINCH,
  RAISED_SINGLE_FINGER,
  RAISED_TWO_FINGER,
  NONE
};

// Gesture names for display
const char* gestureNames[] = {
  "SINGLE_FINGER_SALUTE",
  "TWO_FINGER_POINT",
  "ONE_FINGER_PALM_UP",
  "TWO_FINGER_PALM_UP",
  "THREE_FINGER_PALM_UP",
  "THREE_FINGER_PALM_UP_GRIP",
  "SINGLE_FLICK",
  "DOUBLE_FLICK",
  "TRIPLE_FLICK",
  "HAND_FLIP_W_PINCH",
  "INWARD_HAND_FLIP_W_PINCH",
  "TWO_FINGER_HAND_FLIP_PINCH",
  "SINGLE_FINGER_POINT",
  "SINGLE_FINGER_HAND_FLIP_PINCH",
  "MOVE_ALONG",
  "HALT_PINCH",
  "FIST_ROLL",
  "FIST_ROLL_INWARD",
  "TWO_FINGER_SALUTE_PINCH",
  "CALM_DOWN",
  "FIST_CHOP",
  "NAV_PINCH",
  "NAV_PINCH_SINGLE_FINGER",
  "NAV_PINCH_TWO_FINGER",
  "NAV_PINCH_FIST",
  "PALM_DOWN_SIDE_SWIPE_PINCH",
  "TWO_FINGER_SIDE_SWIPE_PINCH",
  "FIST_POINT",
  "SINGLE_FINGER_SIDE_SWIPE_PINCH",
  "HAND_SWEEP_PINCH",
  "INWARD_SINGLE_FINGER_HAND_FLIP_PINCH",
  "INWARD_TWO_FINGER_HAND_FLIP_PINCH",
  "DOWNWARD_SINGLE_FINGER",
  "DOWNWARD_TWO_FINGER",
  "RAISED_FIST",
  "RAISED_FIST_HOLD",
  "HAND_CHOP_PINCH",
  "FIST_ROLL_1_FINGER_PINCH",
  "FIST_ROLL_2_FINGER_PINCH",
  "FIST_ROLL_INWARD_1_FINGER_PINCH",
  "FIST_ROLL_INWARD_2_FINGER_PINCH",
  "RAISED_SINGLE_FINGER",
  "RAISED_TWO_FINGER",
  "NONE"
};

int currentGesture = NONE;
bool collecting = false;
int sampleCount = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }

  // Configure pins
  pinMode(BEND_SENSOR_1, INPUT);
  pinMode(BEND_SENSOR_2, INPUT);
  pinMode(BEND_SENSOR_3, INPUT);
  pinMode(THUMB_SWITCH, INPUT_PULLUP);  // Using internal pullup

  // Print CSV header
  Serial.println("\n\n=== Gesture Data Collector ===");
  Serial.println("Send gesture number (0-43) to select gesture");
  Serial.println("Send 's' to start collection");
  Serial.println("Send 'x' to stop collection");
  Serial.println("Send 'h' for help\n");

  printHelp();
}

void loop() {
  // Check for serial commands
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input == "s") {
      if (currentGesture != NONE) {
        startCollection();
      } else {
        Serial.println("ERROR: Select a gesture first (send number 0-43)");
      }
    } else if (input == "x") {
      stopCollection();
    } else if (input == "h") {
      printHelp();
    } else if (input == "c") {
      printCSVHeader();
    } else {
      int gestureNum = input.toInt();
      if (gestureNum >= 0 && gestureNum < NONE) {
        currentGesture = gestureNum;
        Serial.print("Selected: ");
        Serial.print(gestureNum);
        Serial.print(" - ");
        Serial.println(gestureNames[gestureNum]);
      } else {
        Serial.println("ERROR: Invalid gesture number (0-43)");
      }
    }
  }

  // Collect data if active
  if (collecting) {
    collectSample();
    delay(SAMPLE_RATE_MS);
  }
}

void startCollection() {
  collecting = true;
  sampleCount = 0;
  Serial.println("\n--- START COLLECTION ---");
  Serial.println("timestamp_ms,bend_sensor_1,bend_sensor_2,bend_sensor_3,thumb_switch,gesture_id,gesture_name");
}

void stopCollection() {
  collecting = false;
  Serial.println("--- STOP COLLECTION ---");
  Serial.print("Collected ");
  Serial.print(sampleCount);
  Serial.println(" samples\n");
}

void collectSample() {
  // Read sensors
  int bend1 = analogRead(BEND_SENSOR_1);
  int bend2 = analogRead(BEND_SENSOR_2);
  int bend3 = analogRead(BEND_SENSOR_3);
  int thumb = digitalRead(THUMB_SWITCH);

  // Output CSV row
  Serial.print(millis());
  Serial.print(",");
  Serial.print(bend1);
  Serial.print(",");
  Serial.print(bend2);
  Serial.print(",");
  Serial.print(bend3);
  Serial.print(",");
  Serial.print(thumb);
  Serial.print(",");
  Serial.print(currentGesture);
  Serial.print(",");
  Serial.println(gestureNames[currentGesture]);

  sampleCount++;
}

void printHelp() {
  Serial.println("\n=== GESTURE LIST ===");
  for (int i = 0; i < NONE; i++) {
    Serial.print(i);
    Serial.print(": ");
    Serial.println(gestureNames[i]);
  }
  Serial.println("\n=== COMMANDS ===");
  Serial.println("0-43 : Select gesture");
  Serial.println("s    : Start data collection");
  Serial.println("x    : Stop data collection");
  Serial.println("c    : Print CSV header only");
  Serial.println("h    : Show this help");
  Serial.println();
}

void printCSVHeader() {
  Serial.println("timestamp_ms,bend_sensor_1,bend_sensor_2,bend_sensor_3,thumb_switch,gesture_id,gesture_name");
}
