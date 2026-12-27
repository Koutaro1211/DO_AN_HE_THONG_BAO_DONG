# HỆ THỐNG BÁO ĐỘNG KHẨN CẤP

## 1. Giới thiệu
Đồ án xây dựng hệ thống báo động khẩn cấp hỗ trợ người cao tuổi. Khi người dùng nhấn nút khẩn cấp, hệ thống gửi tín hiệu thông qua Wi-Fi và Blynk để thông báo đến khối tiếp nhận, đồng thời kích hoạt đèn LED và còi báo động.

## 2. Cấu trúc thư mục

- **Atmega328p-khoinut:** Code ATmega328P của khối nút nhấn.
- **Atmega328p-khoibaodong:** Code ATmega328P điều khiển LED và còi báo động.
- **Esp32s3-khoinut:** Code ESP32-S3 của khối phát tín hiệu.
- **Esp32s3-khoibaodong:** Code ESP32-S3 của khối tiếp nhận tín hiệu.

## 3. Phần cứng sử dụng
- ATmega328P
- ESP32-S3 Super Mini
- Nút nhấn khẩn cấp
- LED đỏ
- Còi báo động

## 4. Công nghệ sử dụng
- Ngôn ngữ lập trình C
- ESP-IDF
- Giao tiếp UART
- Wi-Fi
- Blynk Cloud

## 5. Mục đích
Repository lưu trữ mã nguồn và các thành phần phần mềm phục vụ quá trình thực hiện đồ án hệ thống báo động khẩn cấp.
