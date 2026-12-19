#include "com.h"

SoftwareSerial BluetoothSerial(3,2); //11,10
//String cmd = "";
//String c = "";
//String cmdBluetooth = "";

char cmd[6];
char c[2];
char cmdBluetooth[6];

String sep_1, sep_2;


void testBluetooth(){
    BluetoothSerial.print(F("Test bluetooth !!!\n"));
  }
  
void printMessFromPhone(char X[6]){
    if (BluetoothSerial.available()){
      char c[2];
      c[0] = BluetoothSerial.read();
      c[1] = '\0';

      if (strcmp(c, ";") != 0) {
        strncat(cmd, c, sizeof(cmd) - strlen(cmd) - 1);
      } else {
        strncpy(X, cmd, 5);
        X[5] = '\0';
        cmd[0] = '\0';
      }
      /*char c = BluetoothSerial.read();
      if ((String) c != ";"){
        cmd += c;
      } else{
        cmd.trim();
        X = cmd;
        //Serial.print("Envoie bluetooth : " + cmd + "\n");
        cmd = "";
      }*/
    }
  }

void separate(const String &str, String &str1, String &str2){
    bool next = false;
  
    for (size_t i = 0; i < str.length(); i++){
      char c = str[i];
      if (c != 58 and !next){
        str1.concat(str[i]);
      } else if (next){
        str2.concat(str[i]);
      } else {next = true ;}
    }
    //Serial.print(sep_1);
    //Serial.print(sep_2);
  }
