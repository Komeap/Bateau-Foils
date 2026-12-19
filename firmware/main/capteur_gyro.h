#ifndef CAPTEUR_GYRO_H
#define CAPTEUR_GYRO_H

#include <Arduino.h>
#include <FastIMU.h>

extern MPU6500 IMU;
extern calData calib;
extern AccelData accelData;
extern GyroData gyroData;
extern float Kalman1DOutput[2];

extern float AccelX, AccelY, AccelZ;
extern float gyroX, gyroY, gyroZ;
extern float AngleRoll, AnglePitch, AngleYaw;
extern float RateRoll, RatePitch, RateYaw;
extern float RateCalibrationRoll, RateCalibrationPitch, RateCalibrationYaw;
extern int RateCalibrationNumber;

extern float KalmanAngleRoll, KalmanUncertainlyAngleRoll;
extern float KalmanAnglePitch, KalmanUncertainlyAnglePitch;
extern float KalmanAngleYaw, KalmanUncertainlyAngleYaw;



void kalman_1d(float KalmanState, float KalmanUncertainty, float KalmanInput, float KalmanMeasurment);
void getAccel(float &X, float &Y, float &Z);
void getGyro(float &X, float &Y,float &Z, float &RX, float &RY,float &RZ);
void getAngleAccel(float &X, float &Y, float &Z, float &AngleRoll, float &AnglePitch, float &AngleYaw);
void calibration();
void getAngleKalman(float &AX, float &AY, float &AZ, float &GX, float &GY,float &GZ ,float &RX, float &RY,float &RZ ,float &ARoll, float &APitch, float & AYaw, float&KARoll, float &KUARoll, float&KAPitch, float &KUAPitch, float&KAYaw, float &KUAYaw, float (&KalmanOutput)[2]);

#endif