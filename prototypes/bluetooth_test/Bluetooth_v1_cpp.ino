#include <SoftwareSerial.h>
SoftwareSerial BluetoothSerial(11,10);

String cmd="";
int led_rouge = 5;
int led_vert = 6;
void setup() {

  pinMode(6, OUTPUT);
  pinMode(5, OUTPUT);

  pinMode(11, INPUT);
  pinMode(10, OUTPUT);
  Serial.begin(9600);
  BluetoothSerial.begin(9600);


}

void loop() {
  //recepMessFromPhone();
  sendMessToPhone();
  controlLedWithPhone();
}

void recepMessFromPhone(){
  char var = "";
  if (BluetoothSerial.available()){
    var = (char) BluetoothSerial.read();
    Serial.println(var);
  }
}

void sendMessToPhone(){
  if (Serial.available()){
    char var = (char)Serial.read();
    BluetoothSerial.print("Envoyé via Bluetooth : ");
    BluetoothSerial.println(var);
  }
}

void controlLedWithPhone() {
  while (BluetoothSerial.available() > 0) {
    char incomingChar = (char)BluetoothSerial.read();
    if (incomingChar == '#') {
      Serial.println("Commande reçue : " + cmd);
      if (cmd == "red_on") {
        digitalWrite(5, HIGH);
      } else if (cmd == "red_off") {
        digitalWrite(5, LOW);
      } else if (cmd == "green_on") {
        digitalWrite(6, HIGH);
      } else if (cmd == "green_off") {
        digitalWrite(6, LOW);
      } else {
        Serial.println("Commande inconnue : " + cmd);
      }
      cmd = "";
    } else {
      cmd += incomingChar;
      cmd.trim();
    }
  }
}





