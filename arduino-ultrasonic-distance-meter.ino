#include <Adafruit_LiquidCrystal.h>

Adafruit_LiquidCrystal lcd(0);
//0.0343
const int trigPin = 9;
const int echoPin = 13;
const int buzzer = 8;
float duration, distance;

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
  lcd.begin(16,2);
  lcd.setBacklight(HIGH);
  lcd.setCursor(0,0);
  lcd.print("Getting Started.");
  delay(100);
  lcd.clear();
  lcd.print("Distance: ");
}

void loop()
{
  duration = 0;
  distance = 0;
  
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);
  distance = (duration*0.0343)/2;
  if(distance>0&&distance<334.75)
  {
    int wait = map(distance, 2, 330, 100, 500);
    tone(buzzer, 1200);
    lcd.setCursor(0,1);
    lcd.print(distance);
    lcd.print("cm");
    lcd.print("       ");
    noTone(buzzer);
    delay(wait);
  }
  else
  {
    lcd.setCursor(0,1);
    lcd.print("Out of Range.");
  }
  delay(150);
}