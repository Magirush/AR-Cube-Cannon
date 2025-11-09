#ifndef ORIENTATION
#define ORIENTATION

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

#define BNO055_SAMPLERATE_DELAY_MS 100 // ms between IMU samples

class Vec3f {
public:
  float x, y, z;
  Vec3f() : x(0), y(0), z(0) {}


  Vec3f(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
  }

  Vec3f add(Vec3f other) {
    return Vec3f(x + other.x, y + other.y, z + other.z);
  }

  Vec3f subtract(Vec3f other) {
    return Vec3f(x - other.x, y - other.y, z - other.z);
  }

  Vec3f multiply(float scalar) {
    float newX = x * scalar;
    float newY = y * scalar;
    float newZ = z * scalar;

    return Vec3f(newX, newY, newZ);
  }

  Vec3f cross(Vec3f other) {
    float newX = y * other.z - z * other.y;
    float newY = z * other.x - x * other.z;
    float newZ = x * other.y - y * other.x;

    return Vec3f(newX, newY, newZ);
  }

  float dot(Vec3f other) {
    return x * other.x + y * other.y + z * other.z;
  }

  Vec3f normalize() {
    float magnitude = sqrt(x * x + y * y + z * z);

    // Check for division by zero
    if (magnitude == 0) {
      // Handle the error as needed
    }

    float newX = x / magnitude;
    float newY = y / magnitude;
    float newZ = z / magnitude;

    return Vec3f(newX, newY, newZ);
  }

  float length() {
    return sqrt(x * x + y * y + z * z);
  }

  float lengthSquared() {
    return x * x + y * y + z * z;
  }

  Vec3f project(Vec3f other) {
    float dotProduct = this->dot(other);
    float uMagnitudeSquared = other.lengthSquared();

    // Check for division by zero
    if (uMagnitudeSquared == 0) {
      // Handle the error as needed
      return Vec3f(0,0,0);
    }

    float scalar = dotProduct / uMagnitudeSquared;

    return other.multiply(scalar);
  }

  Vec3f applyEWMA(float alpha, Vec3f ewma){
    return Vec3f(x*alpha + (1-alpha)*ewma.x,y*alpha + (1-alpha)*ewma.y,z*alpha + (1-alpha)*ewma.z);
  }

  Vec3f applyCircAvg(Vec3f data2){
    // Proper circular averaging for Euler angles
    // X (Yaw/Heading): 0-360 degrees
    // Y (Pitch): -90 to +90 degrees (no wraparound needed)
    // Z (Roll): -180 to +180 degrees
    
    float x_val = circularAverage(x, data2.x, 360.0);
    float y_val = (y + data2.y) / 2.0; // Pitch doesn't wrap around
    float z_val = circularAverage(z, data2.z, 360.0); // Roll can wrap at ±180
    
    return Vec3f(x_val, y_val, z_val);
  }
  
  // Helper function for proper circular averaging
  float circularAverage(float angle1, float angle2, float range) {
    float diff = abs(angle1 - angle2);
    
    if (diff > range / 2.0) {
      // Angles are on opposite sides of the wraparound point
      // Add range to the smaller angle to bring them to the same "side"
      if (angle1 < angle2) {
        angle1 += range;
      } else {
        angle2 += range;
      }
    }
    
    float avg = (angle1 + angle2) / 2.0;
    
    // Normalize result back to proper range
    if (range == 360.0) {
      // For 0-360 range
      while (avg < 0) avg += range;
      while (avg >= range) avg -= range;
    } else {
      // For ±180 range
      while (avg > range/2.0) avg -= range;
      while (avg <= -range/2.0) avg += range;
    }
    
    return avg;
  }

  String toString() {
    return "(" + String(x) + ", " + String(y) + ", " + String(z) + ")";
  }

  bool operator!=(const Vec3f &other) const {
    return x != other.x || y != other.y || z != other.z;
  }
};

// Global Variables
Adafruit_BNO055 bno = Adafruit_BNO055(55,0x28, &Wire);                                                    // initialize IMU 1 class
Adafruit_BNO055 bno2 = Adafruit_BNO055(55,0x29, &Wire);                                                    // initialize IMU 1 class
// Smoothing and timing
float alpha = 0.35;
unsigned long last_sensor_check = 0;

// Orientation (Euler) from both sensors
Vec3f ori1 = {0,0,0};
Vec3f ori2 = {0,0,0};

// Sensor fusion variables
Vec3f fusedOrientation = {0,0,0};
Vec3f previousFusedOrientation = {0,0,0};
float fusionWeight1 = 0.5;  // Weight for IMU1 (0-1)
float fusionWeight2 = 0.5;  // Weight for IMU2 (0-1)
float adaptiveAlpha = 0.2;  // EWMA smoothing for fused result
bool firstReading = true;

// Sensor reliability tracking
float reliability1 = 1.0;
float reliability2 = 1.0;
unsigned long lastReliabilityUpdate = 0;
#define RELIABILITY_UPDATE_INTERVAL 1000  // Update reliability every 1 second

void orientationSetup() {
  Wire.setSDA(20);
  Wire.setSCL(21);
  Wire.begin();



  if (!bno.begin()){
    Serial.print("Oops, BNO055 #1 hasn't been detected. ... Check your wiring or I2C ADDR!");
    while (1);
  } 

  if (!bno2.begin()){
    Serial.print("Oops, BNO055 #2 hasn't been detected. ... Check your wiring or I2C ADDR!");
    while (1);
  }   

  bno.setExtCrystalUse(true);
  bno2.setExtCrystalUse(true);

  last_sensor_check = millis();
  Serial.println(F("Peripherals Loaded"));
}


// Calculate sensor reliability based on calibration status and data consistency
void updateSensorReliability() {
  if (millis() - lastReliabilityUpdate < RELIABILITY_UPDATE_INTERVAL) {
    return;
  }
  
  lastReliabilityUpdate = millis();
  
  // Get calibration status for both sensors
  uint8_t system1, gyro1, accel1, mag1;
  uint8_t system2, gyro2, accel2, mag2;
  
  bno.getCalibration(&system1, &gyro1, &accel1, &mag1);
  bno2.getCalibration(&system2, &gyro2, &accel2, &mag2);
  
  // Calculate reliability based on calibration (0-3 scale, normalize to 0-1)
  float calib1 = (system1 + gyro1 + accel1 + mag1) / 12.0;
  float calib2 = (system2 + gyro2 + accel2 + mag2) / 12.0;
  
  // Update reliability with EWMA to smooth changes
  reliability1 = 0.8 * reliability1 + 0.2 * calib1;
  reliability2 = 0.8 * reliability2 + 0.2 * calib2;
  
  // Ensure minimum reliability threshold
  reliability1 = max(0.1, reliability1);
  reliability2 = max(0.1, reliability2);
}





// Weighted circular averaging for a single angle
float weightedCircularAverage_single(float angle1, float angle2, float w1, float w2, float range) {
  // Convert angles to unit vectors on the circle
  float rad1 = angle1 * PI / 180.0;
  float rad2 = angle2 * PI / 180.0;
  
  // Convert to cartesian coordinates
  float x1 = cos(rad1) * w1;
  float y1 = sin(rad1) * w1;
  float x2 = cos(rad2) * w2;
  float y2 = sin(rad2) * w2;
  
  // Sum the weighted vectors
  float x_sum = x1 + x2;
  float y_sum = y1 + y2;
  
  // Convert back to angle
  float result_rad = atan2(y_sum, x_sum);
  float result_deg = result_rad * 180.0 / PI;
  
  // Normalize to proper range
  if (range == 360.0) {
    // For 0-360 range
    while (result_deg < 0) result_deg += range;
    while (result_deg >= range) result_deg -= range;
  } else {
    // For ±180 range
    while (result_deg > range/2.0) result_deg -= range;
    while (result_deg <= -range/2.0) result_deg += range;
  }
  
  return result_deg;
}


// Weighted circular averaging function
Vec3f weightedCircularAverage(Vec3f ori1, Vec3f ori2, float w1, float w2) {
  float x_val = weightedCircularAverage_single(ori1.x, ori2.x, w1, w2, 360.0);
  float y_val = ori1.y * w1 + ori2.y * w2; // Pitch doesn't wrap around
  float z_val = weightedCircularAverage_single(ori1.z, ori2.z, w1, w2, 360.0);
  
  return Vec3f(x_val, y_val, z_val);
}

// Adaptive weighted sensor fusion
void fuseSensorData() {
  // Calculate adaptive weights based on reliability
  float totalReliability = reliability1 + reliability2;
  if (totalReliability > 0) {
    fusionWeight1 = reliability1 / totalReliability;
    fusionWeight2 = reliability2 / totalReliability;
  } else {
    fusionWeight1 = 0.5;
    fusionWeight2 = 0.5;
  }
  
  // Use proper weighted circular averaging for each axis
  Vec3f circularFusion = weightedCircularAverage(ori1, ori2, fusionWeight1, fusionWeight2);
  
  if (firstReading) {
    fusedOrientation = circularFusion;
    firstReading = false;
  } else {
    // Apply EWMA smoothing to the fused result using circular averaging
    fusedOrientation = weightedCircularAverage(circularFusion, fusedOrientation, adaptiveAlpha, 1.0 - adaptiveAlpha);
  }
  
  previousFusedOrientation = fusedOrientation;
}

void readSensors(){
  // Time step from micros for better precision
  unsigned long now_us = micros();

  sensors_event_t e1, e2;
  bno.getEvent(&e1);
  bno2.getEvent(&e2);
  ori1 = Vec3f((float)e1.orientation.x, -(float)e1.orientation.y, (float)e1.orientation.z);
  ori2 = Vec3f((float)e2.orientation.x, -(float)e2.orientation.y, (float)e2.orientation.z);

}

void printDebug(){
  Serial.print("IMU1 Euler(deg) "); Serial.print(ori1.toString()); 
  Serial.print(" [Rel: "); Serial.print(reliability1, 2); Serial.print("] | ");
  
  Serial.print("IMU2 Euler(deg) "); Serial.print(ori2.toString());
  Serial.print(" [Rel: "); Serial.print(reliability2, 2); Serial.print("] | ");
  
  Serial.print("FUSED Euler(deg) "); Serial.print(fusedOrientation.toString());
  Serial.print(" [W1: "); Serial.print(fusionWeight1, 2); 
  Serial.print(", W2: "); Serial.print(fusionWeight2, 2); Serial.println("]");

  Serial.println();
}

Vec3f getFusedOrientation() {
  return fusedOrientation;
}


#endif