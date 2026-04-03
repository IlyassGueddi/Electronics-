#include <Arduino.h>

// C++ code
//
// تعريف المنافذ (يجب أن تدعم PWM لتغيير شدة الإضاءة)
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
void showColor(int r, int g, int b);
void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  
  // ترحيب سريع (أبيض)
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, HIGH);
  delay(500);
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, LOW);
}

void loop() {
 
  showColor(255, 0, 0);  
  delay(1000);
  showColor(0, 255, 0);  
  delay(1000);
  showColor(0, 0, 255);   
  delay(1000);

  
  showColor(255, 255, 0); 
  delay(1000);
  showColor(0, 255, 255); 
  delay(1000);
  showColor(255, 0, 255); 
  delay(1000);

  for (int i = 0; i < 255; i++) {
    showColor(i, i/2, 255-i); 
    delay(10);
  }
}

void showColor(int r, int g, int b) {
  
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}