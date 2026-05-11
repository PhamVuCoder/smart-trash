#include <Servo.h>

// --- KHAI BÁO CÁC CHÂN KẾT NỐI (Dựa trên sơ đồ) ---
const int trigPin = 10;   // Chân Trig của cảm biến siêu âm
const int echoPin = 9;    // Chân Echo của cảm biến siêu âm
const int servoPin = 3;   // Chân tín hiệu của động cơ Servo

// --- CẤU HÌNH THÔNG SỐ ---
const int distanceLimit = 20; // Khoảng cách nhận biết (cm) - Bạn có thể chỉnh lại
const int openAngle = 90;     // Góc mở nắp (thường là 90 độ)
const int closeAngle = 0;     // Góc đóng nắp (0 độ)
const int delayTime = 3000;   // Thời gian chờ nắp đóng lại (3 giây)

Servo myServo; 
long duration;
int distance;

void setup() {
  // Cấu hình chân cảm biến
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Khởi tạo Servo
  myServo.attach(servoPin);
  myServo.write(closeAngle); // Đảm bảo nắp đóng khi khởi động
  
  // Mở cổng Serial để theo dõi trên máy tính (nếu cần)
  Serial.begin(9600);
  Serial.println("He thong Smart Trash Can san sang!");
}

void loop() {
  // 1. Phát xung siêu âm để đo khoảng cách
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 2. Tính toán thời gian phản hồi và đổi sang cm
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  // In ra màn hình Serial để kiểm tra (Tools > Serial Monitor)
  Serial.print("Khoang cach: ");
  Serial.print(distance);
  Serial.println(" cm");

  // 3. Logic điều khiển nắp thùng rác
  // Kiểm tra nếu có vật cản trong phạm vi giới hạn
  if (distance > 0 && distance < distanceLimit) {
    Serial.println("=> Phat hien nguoi: MO NAP");
    myServo.write(openAngle);  // Quay Servo mở nắp
    delay(delayTime);          // Chờ người dùng bỏ rác vào
  } 
  else {
    myServo.write(closeAngle); // Đóng nắp khi không có người
  }

  delay(100); // Tạm dừng ngắn để hệ thống ổn định
}
