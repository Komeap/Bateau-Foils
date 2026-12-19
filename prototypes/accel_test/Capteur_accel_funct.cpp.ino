#include "FastIMU.h"
#include <Wire.h>
#include <math.h>

#define IMU_ADDRESS 0x68    //Change to the address of the IMU
#define PERFORM_CALIBRATION //Comment to disable startup calibration
MPU6500 IMU;               //Change to the name of any supported IMU! 

// Currently supported IMUS: MPU9255 MPU9250 MPU6886 MPU6500 MPU6050 ICM20689 ICM20690 BMI055 BMX055 BMI160 LSM6DS3 LSM6DSL QMI8658

calData calib = { 0 };  //Calibration data
AccelData accelData;    //Sensor data
GyroData gyroData;


void calculAccel(float &AccelX, float &AccelY, float &AccelZ){
  IMU.update();
  IMU.getAccel(&accelData);
  AccelX = accelData.accelX;
  AccelY = accelData.accelY;
  AccelZ = accelData.accelZ;
  //Serial.print(AccelX);Serial.print("\t");
  //Serial.print(AccelY);Serial.print("\t");
  //Serial.print(AccelZ);Serial.print("\t");Serial.print("\n");
}

void calculAccelSansGravite(float &AccelXNoG, float &AccelYNoG, float &AccelZNoG){
  calculAccel(AccelXNoG, AccelYNoG, AccelZNoG);

  float magnitude = sqrt(AccelXNoG * AccelXNoG + AccelYNoG * AccelYNoG + AccelZNoG * AccelZNoG);
  AccelXNoG = AccelXNoG - (AccelXNoG / magnitude);
  AccelYNoG = AccelYNoG - (AccelYNoG / magnitude);
  AccelZNoG = AccelZNoG - (AccelZNoG / magnitude);

  AccelXNoG *= 9.81;
  AccelYNoG *= 9.81;
  AccelZNoG *= 9.81;

  //Serial.print(AccelXNoG);Serial.print("\t");
  //Serial.print(AccelYNoG);Serial.print("\t");
  //Serial.print(AccelZNoG);Serial.print("\t");Serial.print("\n");
}

void gyro(float &gyroX, float &gyroY,float &gyroZ){

  IMU.update();
  IMU.getGyro(&gyroData);
  gyroX = gyroData.gyroX / 131.0;
  gyroY = gyroData.gyroY / 131.0;
  gyroZ = gyroData.gyroZ / 131.0;

  //Serial.print(gyroX);Serial.print("\t");
  //Serial.print(gyroY);Serial.print("\t");
  //Serial.print(gyroZ);Serial.print("\t");Serial.print("\n");

}

void calculAngleNoGyro(float &pitch, float &roll, float &AccelXNoG, float &AccelYNoG, float &AccelZNoG){
  calculAccelSansGravite(AccelXNoG, AccelYNoG, AccelZNoG);

  roll = atan2(AccelYNoG, sqrt(AccelXNoG * AccelXNoG + AccelZNoG * AccelZNoG)) * 180 / M_PI;
  pitch = atan2(-AccelXNoG, sqrt(AccelYNoG * AccelYNoG + AccelZNoG * AccelZNoG)) * 180 / M_PI;
 
  //Serial.print("Roll X: "); Serial.print(roll); Serial.print(" °, ");
  //Serial.print("Pitch Y: "); Serial.println(pitch); Serial.print(" °");Serial.print("\n");
}

void calculAngleWithGyro(float &pitchG, float &rollG, float &pitch, float &roll, float &AccelXNoG, float &AccelYNoG, float &AccelZNoG, float &alpha, float &deltaTime, float &previousRoll, float &previousPitch, float &rollGyro, float &pitchGyro, float &gyroX, float &gyroY, float &gyroZ ){
  // methode pas fou ca prend du tps a stabilisé la valeur, revoir le alpha
  calculAngleNoGyro(pitch, roll, AccelXNoG, AccelYNoG, AccelZNoG);
  gyro(gyroX, gyroY, gyroZ);

  rollGyro += gyroX * deltaTime;
  pitchGyro += gyroY * deltaTime;

  rollG = alpha * (previousRoll + gyroX * deltaTime) + (1 - alpha) * roll;
  pitchG = alpha * (previousPitch + gyroY * deltaTime) + (1 - alpha) * pitch;

  previousRoll = rollG;
  previousPitch = pitchG;


  // Affichage des angles
  Serial.print("Roll X: "); Serial.print(rollG); Serial.print(" °, ");
  Serial.print("Pitch Y: "); Serial.println(pitchG); Serial.print(" °");

}

void setup() {
  Wire.begin();
  Wire.setClock(400000); //400khz clock
  Serial.begin(115200);
  while (!Serial) {
    ;
  }

  int err = IMU.init(calib, IMU_ADDRESS);
  if (err != 0) {
    Serial.print("Error initializing IMU: ");
    Serial.println(err);
    while (true) {
      ;
    }
  }
  
#ifdef PERFORM_CALIBRATION
  Serial.println("FastIMU calibration & data example");

  delay(5000);
  Serial.println("Keep IMU level.");
  delay(5000);
  IMU.calibrateAccelGyro(&calib);
  Serial.println("Calibration done!");
  Serial.println("Accel biases X/Y/Z: ");
  Serial.print(calib.accelBias[0]);
  Serial.print(", ");
  Serial.print(calib.accelBias[1]);
  Serial.print(", ");
  Serial.println(calib.accelBias[2]);
  Serial.println("Gyro biases X/Y/Z: ");
  Serial.print(calib.gyroBias[0]);
  Serial.print(", ");
  Serial.print(calib.gyroBias[1]);
  Serial.print(", ");
  Serial.println(calib.gyroBias[2]);
  delay(5000);
  IMU.init(calib, IMU_ADDRESS);
#endif

  //err = IMU.setGyroRange(500);      //USE THESE TO SET THE RANGE, IF AN INVALID RANGE IS SET IT WILL RETURN -1
  //err = IMU.setAccelRange(2);       //THESE TWO SET THE GYRO RANGE TO ±500 DPS AND THE ACCELEROMETER RANGE TO ±2g
  
  if (err != 0) {
    Serial.print("Error Setting range: ");
    Serial.println(err);
    while (true) {
      ;
    }
  }
}
float sensitivity = 16384.0;
float AccelX, AccelY, AccelZ;
float AccelXNoG, AccelYNoG, AccelZNoG;
float gyroX, gyroY, gyroZ;
float pitch, roll;

float alpha = 0.98;
float deltaTime = 0.01;
float previousRoll;
float previousPitch;
float rollGyro;
float pitchGyro;
float pitchG, rollG;

void loop() {
  //calculAccel(AccelX, AccelY, AccelZ);
  //calculAccelSansGravite(AccelXNoG, AccelYNoG, AccelZNoG);
  //calculAngleNoGyro(pitch, roll, AccelXNoG, AccelYNoG, AccelZNoG);
  calculAngleWithGyro(pitchG, rollG, pitch, roll, AccelXNoG, AccelYNoG, AccelZNoG, alpha, deltaTime, previousRoll, previousPitch, rollGyro, pitchGyro, gyroX, gyroY, gyroZ);
}


