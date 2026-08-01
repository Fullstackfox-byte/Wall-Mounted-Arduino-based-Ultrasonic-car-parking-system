#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
// Pins
const int trigPin = 9;
const int echoPin = 10;
const int greenLED = 2;
const int yellowLED = 3;
const int redLED = 4;
const int buzzer = 5;
const int button = 6;
bool systemOn = false;
bool lastButtonState = HIGH;
long duration;
float distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(button, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  Serial.begin(9600);

  lcd.setCursor(0,0);
  lcd.print("Parking Assist");
  lcd.setCursor(0,1);
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

void loop() {
  bool currentButton = digitalRead(button);

  if(lastButtonState == HIGH && currentButton == LOW){
    systemOn = !systemOn;
    delay(250);
  }
  lastButtonState = currentButton;

  if(!systemOn){
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);
    noTone(buzzer);

    lcd.setCursor(0,0);
    lcd.print("SYSTEM OFF     ");
    lcd.setCursor(0,1);
    lcd.print("Press Button   ");
    return;
  }

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  lcd.setCursor(0,0);
  lcd.print("Distance:");
  lcd.print(distance,1);
  lcd.print("cm   ");

  if(distance > 100){
    digitalWrite(greenLED,HIGH);
    digitalWrite(yellowLED,LOW);
    digitalWrite(redLED,LOW);
    noTone(buzzer);

    lcd.setCursor(0,1);
    lcd.print("Safe Distance ");
  }
  else if(distance > 50){
    digitalWrite(greenLED,LOW);
    digitalWrite(yellowLED,HIGH);
    digitalWrite(redLED,LOW);

    tone(buzzer,1500);
    delay(200);
    noTone(buzzer);
    delay(300);

    lcd.setCursor(0,1);
    lcd.print("Slow Down     ");
  }
  else if(distance > 20){
    digitalWrite(greenLED,LOW);
    digitalWrite(yellowLED,LOW);
    digitalWrite(redLED,HIGH);

    tone(buzzer,1800);
    delay(120);
    noTone(buzzer);
    delay(120);

    lcd.setCursor(0,1);
    lcd.print("Very Close    ");
  }
  else{
    digitalWrite(greenLED,LOW);
    digitalWrite(yellowLED,LOW);
    digitalWrite(redLED,HIGH);

    tone(buzzer,2500);

    lcd.setCursor(0,1);
    lcd.print("STOP !!       ");
  }

  delay(50);
}
