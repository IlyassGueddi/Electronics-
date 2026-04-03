#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <Dabble.h>
#include <AFMotor.h>
#include <SoftwareSerial.h>

// إعداد المحركات على Motor Shield
AF_DCMotor motorR(1); 
AF_DCMotor motorL(2); 

// دالات الحركة
void goForward() { motorL.run(FORWARD); motorR.run(FORWARD); }
void goBackward() { motorL.run(BACKWARD); motorR.run(BACKWARD); }
void turnLeft() { motorL.run(BACKWARD); motorR.run(FORWARD); }
void turnRight() { motorL.run(FORWARD); motorR.run(BACKWARD); }
void fullStop() { motorL.run(RELEASE); motorR.run(RELEASE); }

void setup() {
  Serial.begin(9600);
  
  // Dabble يحتاج لمعرفة المنافذ التي تستخدمها للبلوتوث
  // سنستخدم A4 كـ RX و A5 كـ TX كما في كودك الأصلي
  // ملاحظة: مكتبة Dabble تبدأ الاتصال داخلياً بـ 9600
  Dabble.begin(9600, A4, A5); 
  
  motorL.setSpeed(180); 
  motorR.setSpeed(180);
  
  Serial.println("Dabble Connected via A4(RX) & A5(TX)");
}

void loop() {
  Dabble.processInput(); // تحديث البيانات من تطبيق Dabble

  // التحكم باستخدام واجهة GamePad في تطبيق Dabble
  if (GamePad.isUpPressed()) {
    goForward();
    Serial.println("Forward");
  }
  else if (GamePad.isDownPressed()) {
    goBackward();
    Serial.println("Backward");
  }
  else if (GamePad.isLeftPressed()) {
    turnLeft();
    Serial.println("Left");
  }
  else if (GamePad.isRightPressed()) {
    turnRight();
    Serial.println("Right");
  }
  else {
    fullStop();
  }
}

