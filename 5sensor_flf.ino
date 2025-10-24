#include <SparkFun_TB6612.h>

// ===== SENSOR CONFIGURATION =====
#define NUM_SENSORS 5
// Connect your analog IR sensors to these pins
const int sensorPins[NUM_SENSORS] = {14, 27, 26, 25, 33}; // Adjust to your actual pins
int sensorValues[NUM_SENSORS];

// Threshold - Values BELOW this = white line detected
#define WHITE_THRESHOLD 3800 // Your white reads ~3426, black reads 4095

// ===== MOTOR CONFIGURATION =====
#define AIN1 16
#define AIN2 17
#define PWMA 4
#define BIN1 5
#define BIN2 18
#define PWMB 19

Motor motorLeft = Motor(BIN1, BIN2, PWMB, -1, 99);
Motor motorRight = Motor(AIN1, AIN2, PWMA, -1, 99);

// ===== PID TUNING =====
float Kp = 0.0989;   // Proportional gain
float Ki = 0.0005;    // Integral gain
float Kd = 1.43;    // Derivative gain
//loat Kd = 1.23
// //good too
// float Kp = 0.0899;   // Proportional gain
// float Ki = 0.0005;    // Integral gain
// float Kd = 1.18;    

// // ===== PID TUNING --good =====
// float Kp = 0.0895;   // Proportional gain
// float Ki = 0.0003;    // Integral gain
// float Kd = 1.16;
// ===== SPEED SETTINGS =====
int baseSpeed = 245;
int maxSpeed = 250;

// ===== PID VARIABLES =====
int lastError = 0;
float integral = 0;

void setup() {
  Serial.begin(115200);
  
  // Setup sensor pins
  for (int i = 0; i < NUM_SENSORS; i++) {
    pinMode(sensorPins[i], INPUT);
  }
  
  // Setup motor pins
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);
  
  // Serial.println("========================================");
  // Serial.println("Analog IR Line Follower - WHITE LINE");
  // Serial.println("========================================");
  //+++++delay(2000);
}

void loop() {
  // Read all sensors
  readSensors();
  
  // Print sensor values
  printSensors();
  
  // Calculate line position
  int position = getLinePosition();
  
  // Calculate error (negative = left, positive = right)
  int error = position - 2000;  // 2000 is center for 5 sensors (0-4000 range)
  
  // PID calculation
  float P = error;
  integral += error;
  integral = constrain(integral, -1000, 1000);
  float I = integral;
  float D = error - lastError;
  lastError = error;
  
  float correction = (Kp * P) + (Ki * I) + (Kd * D);
  
  // Calculate motor speeds
  int leftSpeed = baseSpeed - correction;
  int rightSpeed = baseSpeed + correction;
  
  // Constrain speeds
  leftSpeed = constrain(leftSpeed, -maxSpeed, maxSpeed);
  rightSpeed = constrain(rightSpeed, -maxSpeed, maxSpeed);
  
  // Debug output
  Serial.print(" | Pos: ");
  Serial.print(position);
  Serial.print(" | Err: ");
  Serial.print(error);
  Serial.print(" | Corr: ");
  Serial.print(correction, 1);
  Serial.print(" | L: ");
  Serial.print(leftSpeed);
  Serial.print(" | R: ");
  Serial.println(rightSpeed);
  
  // Drive motors
  motorLeft.drive(leftSpeed);
  motorRight.drive(rightSpeed);
  
  delay(10);
}

// Read all sensor values
void readSensors() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    sensorValues[i] = analogRead(sensorPins[i]);
  }
}

// Calculate weighted position (0 = far left, 2000 = center, 4000 = far right)
int getLinePosition() {
  unsigned long weightedSum = 0;
  unsigned long totalWeight = 0;
  
  for (int i = 0; i < NUM_SENSORS; i++) {
    int weight = 0;
    
    // Lower values = white line, so invert the weight
    if (sensorValues[i] < WHITE_THRESHOLD) {
      weight = 4095 - sensorValues[i];  // Invert: lower reading = higher weight
    }
    
    weightedSum += (unsigned long)weight * i * 1000;
    totalWeight += weight;
  }
  
  // If no line detected, maintain last direction
  if (totalWeight == 0) {
    return (lastError > 0) ? 4000 : 0;
  }
  
  return weightedSum / totalWeight;
}

// Print sensor values
void printSensors() {
  Serial.print("S: ");
  for (int i = 0; i < NUM_SENSORS; i++) {
    Serial.print(sensorValues[i]);
    if (i < NUM_SENSORS - 1) Serial.print(", ");
  }
}