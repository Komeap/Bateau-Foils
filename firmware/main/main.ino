#include <SD.h>

#include <Arduino.h>

#define SD_FAT_TYPE 1
#define SD_SCK_MHZ 10

#include "com.h"

#include "servoControl.h"
//#include <cartesd.h>
#include "capteur_gyro.h"


#include <SPI.h>
#include <SD.h>

SD sd;
//File fichier;


bool sdOn = false;
int chipSelect = 10;

bool getAngle = false;
bool getPid = false;

int nbr = 0;


char input[6];
char entre[6];  

void setup() {
  //Initialisation des connections filaires et module bluetooth
  Wire.begin();
  Wire.setClock(400000); //400khz clock
  Serial.begin(115200); // 115200
  BluetoothSerial.begin(9600);
  Serial.print(F("D"));

  //sd.begin(10);
  delay(200);

  /*fichier = sd.open("val.txt", FILE_WRITE);
  if (!fichier) {
    Serial.println(F("N"));
  } else {
    fichier.println("a");
    fichier.close();
  }
  sd.end();*/

  calibration();
  Serial.println(F("Check 2"));

  rightServo.attach(9, 1000, 2000);
  leftServo.attach(6, 1000, 2000);

  // Initialisation du PID
  pidPitch.SetMode(AUTOMATIC);
  pidPitch.SetOutputLimits(0, 180);  
  pidRoll.SetMode(AUTOMATIC);
  pidRoll.SetOutputLimits(0, 180);

  Serial.println(F("Fin du setup"));
}


void loop(){
  if (getAngle == true){
    getAngleKalman(AccelX, AccelY, AccelZ, gyroX, gyroY, gyroZ, RateRoll, RatePitch, RateYaw, AngleRoll, AnglePitch, AngleYaw, KalmanAngleRoll, KalmanUncertainlyAngleRoll, KalmanAnglePitch, KalmanUncertainlyAnglePitch, KalmanAngleYaw, KalmanUncertainlyAngleYaw, Kalman1DOutput);
    
  }
  
  if (getPid == true and getAngle == true){
    pid(KalmanAnglePitch, KalmanAngleRoll, pidPitch, pidRoll, Alpha, Trim);
  }

  printMessFromPhone(cmdBluetooth);
  

  Serial.readBytesUntil('\n', entre, sizeof(entre) - 1);
  input[strlen(entre)] = '\0';

  if (strlen(cmdBluetooth) > 0){
    strcpy(input,cmdBluetooth);
  }else if (strlen(entre)> 0){
    strcpy(input, entre);
  }
  if (strlen(input) >0){
    switch (input[0]){
      case 'c':
        calibration();
        break;
      case 'a':
        getAngle = !getAngle;
        break;
      case 'p':
        getPid = !getPid;
        break;
      case 'u':
        setup();
        break;
    }
    separate(input, sep_1, sep_2);
    switch (sep_1.charAt(0)){
      case 's':
        nbr = sep_2.toInt();
        goServoto(nbr,nbr);
        break;
      case 'a':
        Alpha = sep_2.toInt();
        break;
      case 't':
        Trim = sep_2.toInt();
    }
    input[0] = '\0';
    sep_2 = "";
    sep_1 = "";
    cmdBluetooth[0] = '\0';
    entre[0] = '\0';
  }
}








