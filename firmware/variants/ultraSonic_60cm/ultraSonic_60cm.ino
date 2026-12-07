
#include <Servo.h>

// Ultrasonic sensor
const int trigPin = 10;
const int echoPin = 11;

// Servo
const int servoPin = 5;
Servo lookServo;

// Configuration
const float toleratedDistance = 60.0; // cm

// Distance Map
byte distanceMap[30][30] = {};
const byte cell_size = 2; // cm

float checkArea(float toleratedDist) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Echo pulse duration in microseconds
  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);

  if (duration == 0) {
    return -1.0;
  }

  // Calculate distance in cm
  float distance = duration * 0.0343 / 2.0;

  if (distance > toleratedDist) {
    return -1.0;
  }

  return distance;
}

// Update an individual cell
void updateCell(int x, int y, bool occupied) {
  byte cell = distanceMap[x][y];

  bool oldOccupied = cell / 100;
  bool observed = (cell / 10) % 10;
  byte count = cell % 10;

  // First observation
  if (!observed) {
    oldOccupied = occupied;
    observed = true;
    count = 0;
  }

  // Measurement agrees with previous measurements
  else if (oldOccupied == occupied) {
    if (count < 9) {
      count++;
    }
  }

  // Measurement contradicts previous measurements
  else {
    if (count > 0) {
      count--;
    }
    else {
      oldOccupied = occupied;
    }
  }

  distanceMap[x][y] = oldOccupied * 100 + observed * 10 + count;
}

// Update all cells affected by the measurement
void updateDistanceMap(float angle, float distance) {
  float minAngle = angle - 7.5;
  float maxAngle = angle + 7.5;

  bool hit = distance >= 0;

  if (!hit) {
    distance = toleratedDistance;
  }

  for (int i = 0; i < 30; i++) {
    for (int j = 0; j < 30; j++) {

      // Coordinates relative to sensor
      float x = (i - 15) * cell_size;
      float y = j * cell_size;

      if (x == 0 && y == 0) {
        continue;
      }

      // Distance from sensor
      float r = sqrt(x*x + y*y);

      if (r > distance + (hit ? cell_size/2.0 : 0)) {
        continue;
      }

      // Angle relative to sensor
      float theta = degrees(atan2(y, x));

      if (theta >= minAngle && theta <= maxAngle) {

        // Occupied cells
        if (hit && r >= distance - cell_size/2.0) {
          updateCell(i, j, true);
        }

        // Unoccupied cells
        else {
          updateCell(i, j, false);
        }
      }
    }
  }
}

// Transmit the entire map
void printDistanceMap() {
  Serial.println("MAP_START");

  for (int y = 0; y < 30; y++) {
    for (int x = 0; x < 30; x++) {
      Serial.print(distanceMap[x][y]);

      if (x < 29) {
        Serial.print(",");
      }
    }

    Serial.println();
  }

  Serial.println("MAP_END");
}

// Scan an angle and update the map
void scanAngle(int pos) {
  lookServo.write(pos);
  delay(60);

  float result = checkArea(toleratedDistance);
  if (result == -1.0) {
    Serial.println("No object detected within tolerated distance.");
  }

  updateDistanceMap(pos, result);
  printDistanceMap();
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lookServo.attach(servoPin);

  Serial.begin(115200);
}

void loop() {
  // Forward sweep
  for (int pos = 30; pos < 150; pos+=1) {
    scanAngle(pos);
    lookServo.write(pos);
  }

  // Backward sweep
  for (int pos = 150; pos > 30; pos-=1) {
    scanAngle(pos);
    lookServo.write(pos);
  }
}
