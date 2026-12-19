#include "servoControl.h"

Servo rightServo;
Servo leftServo;


double pitchInput, rollInput;
double pitchOutput, rollOutput;
double pitchSetpoint = 0;
double rollSetpoint = 0; 

double Kp_pitch = 2.0, Ki_pitch = 5.0, Kd_pitch = 1.0;

double Kp_roll = 2.0, Ki_roll = 5.0, Kd_roll = 1.0;

PID pidPitch(&pitchInput, &pitchOutput, &pitchSetpoint, Kp_pitch, Ki_pitch, Kd_pitch, DIRECT);
PID pidRoll(&rollInput, &rollOutput, &rollSetpoint, Kp_roll, Ki_roll, Kd_roll, DIRECT);

float Alpha = 1;
float Trim = 0;

int angleRightServo;
int angleLeftServo;

void goServoto(int &angleL, int &angleR){
    leftServo.write(angleL);
    rightServo.write(angleR);
  }
  
void pid(float &pitchInput,float &rollInput, PID &pidPitch, PID &pidRoll, float &alpha, float &trim){
    pidPitch.Compute();
    pidRoll.Compute();
  
    int angleLeftServo = map(alpha*(pitchInput - trim + rollInput), -90, 90, 0, 180);
    int angleRightServo = map(alpha*(pitchInput - trim - rollInput), -90, 90, 0, 180);
    
    Serial.print(F("Servo Angle "));
    Serial.print(angleRightServo);
    Serial.print(F(","));
    Serial.print(angleLeftServo);
    Serial.print(F("\n"));
  
    leftServo.write(angleLeftServo);
    rightServo.write(angleRightServo);
  }
  
