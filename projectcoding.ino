#include "Arduino.h"
#include "HardwareSerial.h"
#include "HardwareSerial_private.h"

#define FRONTBACK_RED 22
#define FRONTBACK_GREEN 23
#define YELLOW 24
#define LEFTRIGHT_RED 25
#define LEFTRIGHT_GREEN 26
#define FRONTBACKPEDSTRAIN 27
#define LEFTRIGHTPEDSTRAIN 28
#define PEDSTRAINBUTTONFRONTBACK 3
#define PEDSTRAINBUTTONLEFTRIGHT 2
#define EMERGENCYBUTTONFRONTBACK 21
#define EMERGENCYBUTTONLEFTRIGHT 20

volatile bool flagpedstrainfrontback = false;                     //Pedstrain flags
volatile bool flagpedstrainleftright = false;

volatile bool flagemergencyfrontback = false;                     //Emergency flags
volatile bool flagemergencyleftright = false;   
int emergencyvehiclefunction = 100;

int RED_DURATION = 4000;
int YELLOW_DURATION = 2000;
int GREEN_DURATION = 4000;

unsigned long prvTime = 0;
int trafficLightState = 0;

int updatesignal = 100;
volatile bool flagupdatelight = false;

void updateduration()
{
  int choice, select1, select2;
 Serial.println("1. Change duration for front/back lights \n");
 Serial.println("2. Change duration for left/right lights \n");
 Serial.println("Enter your choice \n");
 while(Serial.available()==0){}
 choice = Serial.parseInt();
 switch(choice)
 {
  case 1:
  Serial.println("1. Change duration for Red light \n");
  Serial.println("2. Change duration for Yellow light \n");
  Serial.println("3. Change duration for Green light \n");
  Serial.println("4. Change duration for all lights \n");
  Serial.println("Enter your choice \n");
  while(Serial.available()==0){}
  select1 = Serial.parseInt();
  switch(select1)
  {
    case 1:
    Serial.println("Enter duration: \n");
    while(Serial.available()==0){}
    RED_DURATION = Serial.parseInt();
    break;
    case 2:
    Serial.println("Enter duration: \n");
    while(Serial.available()==0){}
    YELLOW_DURATION = Serial.parseInt();
    break;
    case 3:
    Serial.println("Enter duration: \n");
    while(Serial.available()==0){}
    GREEN_DURATION = Serial.parseInt();
    break;
    case 4:
    Serial.println("Enter duration for RED light \n");
    while(Serial.available()==0){}
    RED_DURATION = Serial.parseInt();
    Serial.println("Enter duration for YELLOW light \n");
    while(Serial.available()==0){}
    YELLOW_DURATION = Serial.parseInt();
    Serial.println("Enter duration for GREEN light \n");
    while(Serial.available()==0){}
    GREEN_DURATION = Serial.parseInt();
    break;
  }
  break;
  case 2:
  Serial.println("1. Change duration for Red light \n");
  Serial.println("2. Change duration for Yellow light \n");
  Serial.println("3. Change duration for Green light \n");
  Serial.println("4. Change duration for all lights \n");
  Serial.println("Enter your choice \n");
  while(Serial.available()==0){}
  select2 = Serial.parseInt();
  switch(select2)
  {
    case 1:
    Serial.println("Enter duration: \n");
    while(Serial.available()==0){}
    GREEN_DURATION = Serial.parseInt();
    break;
    case 2:
    Serial.println("Enter duration: \n");
    while(Serial.available()==0){}
    YELLOW_DURATION = Serial.parseInt();
    break;
    case 3:
    Serial.println("Enter duration: \n");
    while(Serial.available()==0){}
    RED_DURATION = Serial.parseInt();
    break;
    case 4:
    Serial.println("Enter duration for RED light \n");
    while(Serial.available()==0){}
    GREEN_DURATION = Serial.parseInt();
    Serial.println("Enter duration for YELLOW light \n");
    while(Serial.available()==0){}
    YELLOW_DURATION = Serial.parseInt();
    Serial.println("Enter duration for GREEN light \n");
    while(Serial.available()==0){}
    RED_DURATION = Serial.parseInt();
    break;
  }
  break;
  default:
  Serial.println("Please enter a valid choice \n");
 }
}

void emergencyvehicle()
{
  int choice , durationfrontback, durationleftright;
  Serial.println("1. Emergency from front or back \n");
  Serial.println("2. Emergency from left or right \n");
  Serial.println("Enter your choice \n");
  while(Serial.available() == 0){}
  choice = Serial.parseInt();
  switch(choice)
  {
    case 1:
    Serial.println("Enter duration for emergency \n");
    while(Serial.available() == 0){}
    durationfrontback = Serial.parseInt();
    flagemergencyfrontback = true;
    flagemergencyleftright = true;
    digitalWrite(FRONTBACK_GREEN,HIGH);
    digitalWrite(FRONTBACK_RED,LOW);
    digitalWrite(YELLOW,LOW);
    digitalWrite(LEFTRIGHT_RED,HIGH);
    digitalWrite(LEFTRIGHT_GREEN,LOW);
    trafficLightState = 0;
    delay(durationfrontback);
    flagemergencyfrontback = false;
    flagemergencyleftright = false; 
     break;
    case 2:
    Serial.println("Enter duration for emergency \n");
    while(Serial.available() == 0){}
    durationleftright = Serial.parseInt();
    flagemergencyfrontback = true;
    flagemergencyleftright = true;
    digitalWrite(FRONTBACK_GREEN,LOW);
    digitalWrite(FRONTBACK_RED,HIGH);
    digitalWrite(YELLOW,LOW);
    digitalWrite(LEFTRIGHT_RED,LOW);
    digitalWrite(LEFTRIGHT_GREEN,HIGH);
    trafficLightState = 1; 
    delay(durationleftright);
    flagemergencyfrontback = false;
    flagemergencyleftright = false; 
     break;
    default:
    Serial.println("Enter a valid choice \n");
    break;
  }
}

void updatelight()
{
  int choice1,choice2,choice3;
  int red1,yellow1,green1;
  int red2,yellow2,green2;
  if(updatesignal == 100);
  {
    Serial.println("1. Update lights in front/back \n");
    Serial.println("2. Update lights in left/right \n");
    Serial.println("Enter your choice \n");
    while(Serial.available()==0){}
    choice1 = Serial.parseInt();
    switch(choice1)
    {
      case 1:
      Serial.println("1. Update RED light \n");
      Serial.println("2. Update YELLOW light \n");
      Serial.println("3. Update GREEN light \n");
      Serial.println("Enter your choice \n");
      while(Serial.available()==0){}
      choice2 = Serial.parseInt();
      switch(choice2)
      {
        case 1:
        Serial.println("Enter duration for RED light: \n");
        while(Serial.available()==0){}
        red1 = Serial.parseInt();
        flagupdatelight = true;
        digitalWrite(FRONTBACK_GREEN,LOW);
        digitalWrite(FRONTBACK_RED,HIGH);
        digitalWrite(YELLOW,LOW);
        digitalWrite(LEFTRIGHT_RED,LOW);
        digitalWrite(LEFTRIGHT_GREEN,HIGH);
        trafficLightState = 1;
        delay(red1);
        flagupdatelight = false;
        break;
        case 2:
        Serial.println("Enter duration for YELLOW light: \n");
        while(Serial.available()==0){}
        yellow1 = Serial.parseInt();
        flagupdatelight = true;
        digitalWrite(FRONTBACK_GREEN,LOW);
        digitalWrite(FRONTBACK_RED,LOW);
        digitalWrite(YELLOW,HIGH);
        digitalWrite(LEFTRIGHT_RED,LOW);
        digitalWrite(LEFTRIGHT_GREEN,LOW);  
        trafficLightState = 2;
        delay(yellow1);      
        flagupdatelight = false;
        break;
        case 3:
        Serial.println("Enter duration for GREEN light: \n");
        while(Serial.available()==0){}
        green1 = Serial.parseInt();
        flagupdatelight = true;
        digitalWrite(FRONTBACK_GREEN,HIGH);
        digitalWrite(FRONTBACK_RED,LOW);
        digitalWrite(YELLOW,LOW);
        digitalWrite(LEFTRIGHT_RED,HIGH);
        digitalWrite(LEFTRIGHT_GREEN,LOW);
        trafficLightState = 0;
        delay(green1);
        flagupdatelight = false;
        break;
        default:
        Serial.println("Please enter a valid choice \n");
        break;
      }
      break;
      case 2:
      Serial.println("1. Update RED light \n");
      Serial.println("2. Update YELLOW light \n");
      Serial.println("3. Update GREEN light \n");
      Serial.println("Enter your choice \n");
      while(Serial.available()==0){}
      choice3 = Serial.parseInt();   
      switch(choice3)
      {
        case 1:
        Serial.println("Enter duration for RED light: \n");
        while(Serial.available()==0){}
        red2 = Serial.parseInt();
        flagupdatelight = true;
        digitalWrite(FRONTBACK_GREEN,HIGH);
        digitalWrite(FRONTBACK_RED,LOW);
        digitalWrite(YELLOW,LOW);
        digitalWrite(LEFTRIGHT_RED,HIGH);
        digitalWrite(LEFTRIGHT_GREEN,LOW);
        trafficLightState = 0;
        delay(red2);
        flagupdatelight = false;
        break;
        case 2:
        Serial.println("Enter duration for YELLOW light: \n");
        while(Serial.available()==0){}
        yellow2 = Serial.parseInt();
        flagupdatelight = true;
        digitalWrite(FRONTBACK_GREEN,LOW);
        digitalWrite(FRONTBACK_RED,LOW);
        digitalWrite(YELLOW,HIGH);
        digitalWrite(LEFTRIGHT_RED,LOW);
        digitalWrite(LEFTRIGHT_GREEN,LOW);
        trafficLightState = 2;
        delay(yellow2);
        flagupdatelight = false;
        break;
        case 3:
        Serial.println("Enter duration for GREEN light: \n");
        while(Serial.available()==0){}
        green2 = Serial.parseInt();
        flagupdatelight = true;
        digitalWrite(FRONTBACK_GREEN,LOW);
        digitalWrite(FRONTBACK_RED,HIGH);
        digitalWrite(YELLOW,LOW);
        digitalWrite(LEFTRIGHT_RED,LOW);
        digitalWrite(LEFTRIGHT_GREEN,HIGH);
        trafficLightState = 1;
        delay(green2);
        flagupdatelight = false;
        break;
        default:
        Serial.println("Please enter a valid choice \n");
        break;
      }
      break;   
      default:
      Serial.println("Please enter a valid choice \n");
      break;
    }
  }
}

void setup()
{
  Serial.begin(9600);
  pinMode(FRONTBACK_RED,OUTPUT);
  pinMode(FRONTBACK_GREEN,OUTPUT);
  pinMode(YELLOW,OUTPUT);
  pinMode(LEFTRIGHT_RED,OUTPUT);
  pinMode(LEFTRIGHT_GREEN,OUTPUT);
  pinMode(PEDSTRAINBUTTONFRONTBACK,INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PEDSTRAINBUTTONFRONTBACK),pedstraininterruptfrontback,CHANGE);
  attachInterrupt(digitalPinToInterrupt(PEDSTRAINBUTTONLEFTRIGHT),pedstraininterruptleftright,CHANGE);

  attachInterrupt(digitalPinToInterrupt(EMERGENCYBUTTONFRONTBACK),emergencyinterruptfrontback,CHANGE);
  attachInterrupt(digitalPinToInterrupt(EMERGENCYBUTTONLEFTRIGHT),emergencyinterruptleftright,CHANGE);
}

void loop()
{
  if(!flagpedstrainfrontback && !flagpedstrainleftright && !flagemergencyfrontback && !flagemergencyleftright && !flagupdatelight){
  changecolour();
  }
  if(Serial.available()>0){
  admin();
  }
}
 
void changecolour()
{
  unsigned long currentTime = millis();
  switch (trafficLightState) {
    case 0:
      if (currentTime - prvTime >= GREEN_DURATION) {
        prvTime = currentTime;
        trafficLightState = 1;
        digitalWrite(FRONTBACK_GREEN, LOW);
        digitalWrite(LEFTRIGHT_RED, LOW);
        digitalWrite(YELLOW, LOW);
        digitalWrite(FRONTBACK_RED, HIGH);
        digitalWrite(LEFTRIGHT_GREEN, HIGH);
      }
      break;

    case 1:
      if (currentTime - prvTime >=RED_DURATION ) {
        prvTime = currentTime;
        trafficLightState = 2;
        digitalWrite(FRONTBACK_RED, LOW);
        digitalWrite(LEFTRIGHT_GREEN, LOW);
        digitalWrite(YELLOW, HIGH);
        digitalWrite(FRONTBACK_GREEN, LOW);
        digitalWrite(LEFTRIGHT_RED, LOW);
      }
      break;

    case 2:
      if (currentTime - prvTime >= YELLOW_DURATION) {
        prvTime = currentTime;
        trafficLightState = 0;
        digitalWrite(FRONTBACK_GREEN, HIGH);
        digitalWrite(LEFTRIGHT_RED, HIGH);
        digitalWrite(YELLOW, LOW);
        digitalWrite(FRONTBACK_RED, LOW);
        digitalWrite(LEFTRIGHT_GREEN, LOW);
      }
      break;
  }
}

 void pedstraininterruptfrontback()                               //Interrupt padestrain for front and back
 {
   int status=digitalRead(PEDSTRAINBUTTONFRONTBACK);
   if(status == LOW)
   {
    digitalWrite(FRONTBACK_RED,HIGH);
    digitalWrite(LEFTRIGHT_GREEN,HIGH);
    digitalWrite(LEFTRIGHT_RED,LOW);
    digitalWrite(FRONTBACK_GREEN,LOW);
    digitalWrite(YELLOW,LOW);
    Serial.println("Interrupt trigered \n");
     flagpedstrainfrontback=true;
    delay(2000);
   }
   else
   {
     flagpedstrainfrontback=false;
   }
 }
 
  void pedstraininterruptleftright()                                     //Interrupt for padestrain left and right
 {
   int status=digitalRead(PEDSTRAINBUTTONLEFTRIGHT);
   if(status == LOW)
   {
    digitalWrite(FRONTBACK_RED,LOW);
    digitalWrite(LEFTRIGHT_GREEN,LOW);
    digitalWrite(LEFTRIGHT_RED,HIGH);
    digitalWrite(FRONTBACK_GREEN,HIGH);
    digitalWrite(YELLOW,LOW);
    Serial.println("Interrupt trigered \n");
     flagpedstrainleftright=true;
    delay(2000);
   }
   else
   {
     flagpedstrainleftright=false;
   }
 }

void emergencyinterruptfrontback()                                         //Interrupt for emergency vehicles front back
{
  int status=digitalRead(EMERGENCYBUTTONFRONTBACK);
  if(status == LOW)
  {
    digitalWrite(FRONTBACK_RED,LOW);
    digitalWrite(LEFTRIGHT_GREEN,LOW);
    digitalWrite(LEFTRIGHT_RED,HIGH);
    digitalWrite(FRONTBACK_GREEN,HIGH);
    digitalWrite(YELLOW,LOW);
    Serial.println("Interrupt trigered \n");
    flagemergencyfrontback=true;
    delay(2000);
   }
   else
   {
     flagemergencyfrontback=false;
   }
}

void emergencyinterruptleftright()                                         //Interrupt for emergency vehicles left right
 {
   int status=digitalRead(EMERGENCYBUTTONLEFTRIGHT);
   if(status == LOW)
   {
    digitalWrite(FRONTBACK_RED,HIGH);
    digitalWrite(LEFTRIGHT_GREEN,HIGH);
    digitalWrite(LEFTRIGHT_RED,LOW);
    digitalWrite(FRONTBACK_GREEN,LOW);
    digitalWrite(YELLOW,LOW);
    Serial.println("Interrupt trigered \n");
    flagemergencyleftright = true;
    delay(2000);
   }
   else
   {
    flagemergencyleftright=false;
   }
 }

void admin()
{
  int choice;
    Serial.println("1. Update duration \n");
    Serial.println("2. Emergency vehicles \n");
    Serial.println("3. Update light \n");
    Serial.println("4. Terminate \n");
    Serial.println("Enter your choice \n");
    while(Serial.available()==0){}
    choice = Serial.parseInt();
    switch(choice)
    {
      case 1:
      updateduration();
      changecolour();
      break;
      case 2:
      emergencyvehicle();
      changecolour();
      break;
      case 3:
      updatesignal =100;
      updatelight();
      changecolour();
      break;
      case 4:
      Serial.println("Terminating \n");
      default:
      Serial.println("Please enter a valid choice \n");
      break;
    }
}