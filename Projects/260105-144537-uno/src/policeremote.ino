#include <Ticker.h>
#include <IRremote.hpp>
int RLV = LOW;
int BLV = HIGH;
#define IR_PIN 3
int speed = 100;

void switchLamp();

Ticker LampTimer(switchLamp, speed, 0, MILLIS);

void switchLamp(){
  RLV = !RLV;
  BLV = !BLV;

  digitalWrite(11, RLV);
  digitalWrite(10, BLV);
}

void setup() {
  // put your setup code here, to run once:
  IrReceiver.begin(IR_PIN, false);
  pinMode(11, OUTPUT);
  pinMode(10, OUTPUT);
  LampTimer.start();
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  LampTimer.update();
  if (IrReceiver.decode()) {
    uint32_t irCode = IrReceiver.decodedIRData.decodedRawData;


    if (irCode != 0) {
    Serial.println(irCode, HEX);
    if (irCode == 0xF708FF00){
      speed = speed + 100;
      if(speed > 1000 ) speed = 1000;
    }
    else if (irCode == 0xA55AFF00){
      speed = speed - 100;
      if(speed < 200) speed = 200;
    }
  
  
  LampTimer.interval(speed);
  }
  }
  IrReceiver.resume();
}




