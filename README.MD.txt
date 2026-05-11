🗑️ Dự Án Thùng Rác Thông Minh (Smart Trash Can)

Dự án này sử dụng **Arduino Nano** kết hợp với cảm biến siêu âm và động cơ Servo để tạo ra một thùng rác tự động mở nắp khi có người đến gần. Đây là giải pháp vệ sinh, hiện đại và cực kỳ dễ thực hiện cho người mới bắt đầu với Arduino.

## 🌟 Tính năng
* **Tự động nhận diện:** Cảm biến siêu âm phát hiện vật cản/tay người trong khoảng cách cài đặt.
* **Điều khiển chính xác:** Động cơ Servo điều khiển cơ chế mở/đóng nắp mượt mà.
* **Dễ dàng lắp đặt:** Sử dụng Shield mở rộng giúp hạn chế việc hàn mạch và dây cắm lằng nhằng.

## 🛠️ Linh kiện thiết bị
| Linh kiện | Số lượng | Chức năng |
| :--- | :---: | :--- |
| **Arduino Nano** | 01 | Bộ não điều khiển chính |
| **Shield mở rộng Arduino Nano** | 01 | Kết nối linh kiện dễ dàng |
| **Cảm biến siêu âm SRF04** | 01 | Đo khoảng cách để nhận biết đối tượng |
| **Động cơ Micro Servo SG90** | 01 | Cơ cấu chấp hành đóng/mở nắp |
| **Dây cắm, Thùng rác, Pin/Adapter** | - | Phụ kiện lắp đặt |

---

## 📐 Sơ đồ đấu nối (Wiring Diagram)

Dựa theo cấu hình chuẩn từ BanLinhKien, các chân được kết nối như sau:

### 1. Cảm biến siêu âm SRF04
* **VCC** ➔ Chân 5V trên Shield
* **Trig** ➔ Chân Digital **D10** (Theo code mẫu)
* **Echo** ➔ Chân Digital **D9** (Theo code mẫu)
* **GND** ➔ Chân GND trên Shield

### 2. Động cơ Servo SG90
* **Dây đỏ (+5V)** ➔ Chân 5V trên Shield
* **Dây nâu (GND)** ➔ Chân GND trên Shield
* **Dây cam (Signal)** ➔ Chân Digital **D3**

---

## 💻 Mã nguồn (Arduino Code)

```cpp
#include <Servo.h>

const int trigPin = 10; 
const int echoPin = 9;
const int servoPin = 3;

Servo myServo;
long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  myServo.attach(servoPin);
  myServo.write(0); 
  Serial.begin(9600);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  if (distance < 20 && distance > 0) {
    myServo.write(90); 
    delay(3000);       
  } else {
    myServo.write(0);  
  }
  delay(100);
}

//
👤 Tác giả: Phạm Tuấn Vũ

📅 Ngày hoàn thành: 2/05/2026

🚀 GitHub: github.com/phamvucoder
