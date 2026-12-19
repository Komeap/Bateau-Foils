#include "capteur_gyro.h"

MPU6500 IMU;
#define IMU_ADDRESS 0x68 
calData calib = { 0 };
AccelData accelData;
GyroData gyroData;

float AccelX, AccelY, AccelZ;
float gyroX, gyroY, gyroZ;
float AngleRoll, AnglePitch, AngleYaw;
float RateRoll, RatePitch, RateYaw;
float RateCalibrationRoll, RateCalibrationPitch, RateCalibrationYaw;
int RateCalibrationNumber;

float KalmanAngleRoll = 0, KalmanUncertainlyAngleRoll = 2*2;
float KalmanAnglePitch = 0, KalmanUncertainlyAnglePitch = 2*2;
float KalmanAngleYaw = 0, KalmanUncertainlyAngleYaw = 2*2 ;

float Kalman1DOutput[2] = {0,0};



void kalman_1d(float KalmanState, float KalmanUncertainty, float KalmanInput, float KalmanMeasurment){
    KalmanState = KalmanState + 0.004*KalmanInput;
    KalmanUncertainty = KalmanUncertainty + 0.004 * 0.004 * 4 * 4;
    float KalmanGain = KalmanUncertainty * 1/(1*KalmanUncertainty +3 * 3);
    KalmanState = KalmanState + KalmanGain * (KalmanMeasurment - KalmanState);
    KalmanUncertainty = (1-KalmanGain) * KalmanUncertainty;
  
    Kalman1DOutput[0] = KalmanState;
    Kalman1DOutput[1] = KalmanUncertainty;
}
  
void getAccel(float &X, float &Y, float &Z){
    IMU.update();
    IMU.getAccel(&accelData);
    X = accelData.accelX;
    Y = accelData.accelY;
    Z = accelData.accelZ;
}
  
void getGyro(float &X, float &Y,float &Z, float &RX, float &RY,float &RZ){
    IMU.update();
    IMU.getGyro(&gyroData);
    X = gyroData.gyroX / 131.0;
    Y = gyroData.gyroY / 131.0;
    Z = gyroData.gyroZ / 131.0;
  
    RX =X*65.5; // Pas convaicu que ca soit ca !!!!
    RY =Y*65.5;
    RZ =Z*65.5;
  
    /*RX -= RateCalibrationRoll;
    RY -= RateCalibrationPitch;
    RZ -= RateCalibrationYaw;*/
  
}
  
void getAngleAccel(float &X, float &Y, float &Z, float &AngleRoll, float &AnglePitch, float &AngleYaw){
    AngleRoll = atan(Y/sqrt(X*X + Z*Z))* 1/(3.142/180);
    AnglePitch = - atan(X/sqrt(Y*Y + Z*Z))* 1/(3.142/180);
}
  
void calibration(){
    int err = IMU.init(calib, IMU_ADDRESS);
    delay(1000);
    IMU.calibrateAccelGyro(&calib);
    Serial.print(calib.accelBias[0]);
    Serial.print(calib.accelBias[1]);
    Serial.println(calib.accelBias[2]);
    Serial.print(calib.gyroBias[0]);
    Serial.print(calib.gyroBias[1]);
    Serial.println(calib.gyroBias[2]);
    delay(1000);
    IMU.init(calib, IMU_ADDRESS);
    if (err != 0) {
      Serial.print(F("Error setting range: "));
      Serial.println(err);
    }
    Serial.print(F("Calibration done !!!"));
}
  
void getAngleKalman(float &AX, float &AY, float &AZ, float &GX, float &GY,float &GZ ,float &RX, float &RY,float &RZ ,float &ARoll, float &APitch, float & AYaw, float&KARoll, float &KUARoll, float&KAPitch, float &KUAPitch, float&KAYaw, float &KUAYaw, float (&KalmanOutput)[2]){
    getAccel(AX, AY, AZ);
    getAngleAccel(AX, AY, AZ, ARoll, APitch, AYaw);
    getGyro(GX, GY, GZ, RX, RY, RZ);
    kalman_1d(KARoll, KUARoll, RX, ARoll);
    KARoll = KalmanOutput[0];
    KUARoll = KalmanOutput[1];
    kalman_1d(KAPitch, KUAPitch, RY, APitch);
    KAPitch = KalmanOutput[0];
    KUAPitch = KalmanOutput[1];
  
    Serial.print(F("<"));
    Serial.print(KARoll);
    Serial.print(F(","));
    Serial.print(KAPitch);
    Serial.print(F(">"));
    Serial.print(F("\n"));
}
  