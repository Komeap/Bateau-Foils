#ifndef COM_H
#define COM_H

#include <Arduino.h>
#include <SoftwareSerial.h>


extern SoftwareSerial BluetoothSerial;
extern char cmd[];
extern char c[];
extern char cmdBluetooth[];

extern String sep_1, sep_2;

void testBluetooth();
void printMessFromPhone(char X[6]);
void separate(const String &str, String &str1, String &str2);

#endif