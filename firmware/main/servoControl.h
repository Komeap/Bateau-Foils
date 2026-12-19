#ifndef SERVOCONTROL_H
#define SERVOCONTROL_H

#include <Arduino.h>
#include <Servo.h>
#include <PID_v1.h>

extern Servo rightServo;
extern Servo leftServo;

extern PID pidPitch;
extern PID pidRoll;

extern double pitchInput, rollInput;
extern double pitchOutput, rollOutput;
extern double pitchSetpoint;
extern double rollSetpoint; 

extern double Kp_pitch, Ki_pitch, Kd_pitch;
extern double Kp_roll, Ki_roll, Kd_roll;

extern float Alpha;
extern float Trim;

extern int angleRightServo;
extern int angleLeftServo;


void goServoto(int &angleL, int &angleR);
void pid(float &pitchInput,float &rollInput, PID &pidPitch, PID &pidRoll, float &alpha, float &trim);


#endif