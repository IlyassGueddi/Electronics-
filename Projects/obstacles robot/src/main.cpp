#include <Arduino.h>
#include <AFMotor.h> // مكتبة درايفر المحركات

// إعداد المحركات (تأكد من الأسلاك في M1 و M2)
AF_DCMotor motorR(1); 
AF_DCMotor motorL(2); 

// المنافذ التي نجحت معك في الاختبار (A3 و A4)
const int trigPin = A3; 
const int echoPin = A4; 

int safetyDistance = 20; // المسافة الآمنة بالسنتيمتر
int motorSpeed = 180;    // السرعة (0-255)

// دالة قراءة الحساس (التي أثبتت نجاحها)
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); 
  if (duration == 0) return 400; // إذا لم يجد صدى، نعتبر الطريق خالياً
  return duration * 0.034 / 2;
}

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // ضبط السرعة المبدئية
  motorL.setSpeed(motorSpeed); 
  motorR.setSpeed(motorSpeed);
  
  // التأكد من توقف المحركات عند التشغيل
  motorL.run(RELEASE);
  motorR.run(RELEASE);
  
  Serial.println("--- Full Robot Logic Started ---");
  delay(2000); // مهلة زمنية بسيطة قبل الانطلاق
}

void loop() {
  motorL.setSpeed(255); 
  motorR.setSpeed(255);
  int distance = getDistance();
  
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= safetyDistance) {
    // حالة اكتشاف عائق
    Serial.println("!!! OBSTACLE !!!");
    
    // 1. التوقف
    motorL.run(RELEASE);
    motorR.run(RELEASE);
    delay(500);
    
    // 2. الرجوع للخلف
    Serial.println("Moving Backward...");
    motorL.run(BACKWARD);
    motorR.run(BACKWARD);
    delay(800);
    
    // 3. الدوران لليمين للبحث عن مسار
    Serial.println("Turning Right...");
    motorL.run(FORWARD);
    motorR.run(BACKWARD);
    delay(600);
    
    // 4. التوقف مرة أخرى قبل الفحص التالي
    motorL.run(RELEASE);
    motorR.run(RELEASE);
    delay(200);
  } 
  else {
    // الطريق خالي - تقدم للأمام
    motorL.run(FORWARD);
    motorR.run(FORWARD);
  }

  delay(50); // سرعة تحديث الحلقة
}