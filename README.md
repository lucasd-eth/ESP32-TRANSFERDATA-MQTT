# ESP32-TRANSFER-DATA-MQTT

![Sơ đồ ESP32 MQTT](esp32-transferdata-mqtt.png)

## Tổng quan
Dự án này sử dụng ESP32 để thu thập dữ liệu từ cảm biến DHT22 (nhiệt độ, độ ẩm), hiển thị lên LCD I2C, đồng thời truyền dữ liệu lên MQTT broker. Thiết bị có thể nhận lệnh điều khiển LED từ xa qua MQTT.

- Code ESP32: `src/main.cpp` (chạy trên Wokwi hoặc ESP32 thật)
- Chương trình giám sát/điều khiển: `mqtt_monitor.py` (Python, chạy trên PC)
- Sơ đồ kết nối: xem ảnh trên hoặc file `diagram.json`
- Tài liệu chi tiết: [Google Docs](https://docs.google.com/document/d/1N6ETR17CIpbKqd-RrU21Uw94ugEkZSCS/edit?usp=sharing&ouid=116797801623684713381&rtpof=true&sd=true)

## Chức năng chính
- ESP32 gửi dữ liệu cảm biến lên topic MQTT `esp32/sensor` (dạng JSON)
- ESP32 nhận lệnh bật/tắt LED qua topic `esp32/led` và phản hồi trạng thái lên `esp32/led/status`
- Python script (`mqtt_monitor.py`) có thể:
  - Theo dõi dữ liệu cảm biến và trạng thái LED
  - Gửi lệnh điều khiển LED (on/off) định kỳ hoặc theo ý muốn

## Cấu hình MQTT
- Broker: `test.mosquitto.org`
- Topic gửi dữ liệu: `esp32/sensor`
- Topic nhận lệnh LED: `esp32/led` (payload: `on`/`off`)
- Topic trạng thái LED: `esp32/led/status`

## Hướng dẫn sử dụng
### 1. ESP32 (main.cpp)
- Nạp code cho ESP32 trên Wokwi hoặc thiết bị thật
- Kết nối WiFi (mặc định: Wokwi-GUEST)
- Tự động gửi dữ liệu cảm biến và nhận lệnh LED qua MQTT

### 2. PC (mqtt_monitor.py)
- Cài Python và thư viện paho-mqtt: `pip install paho-mqtt`
- Chạy script: `python mqtt_monitor.py`
- Script sẽ:
  - Theo dõi dữ liệu cảm biến và trạng thái LED
  - Gửi lệnh bật/tắt LED luân phiên mỗi 5 giây

## Sơ đồ kết nối phần cứng
- DHT22: GPIO 13
- PIR: GPIO 15
- LED: GPIO 32
- LCD I2C: SDA/SCL mặc định

## Tham khảo
- [Tài liệu chi tiết, hướng dẫn cấu hình, giải thích code, lưu ý sử dụng](https://docs.google.com/document/d/1N6ETR17CIpbKqd-RrU21Uw94ugEkZSCS/edit?usp=sharing&ouid=116797801623684713381&rtpof=true&sd=true)

---
Dự án mẫu IoT ESP32 truyền nhận dữ liệu cảm biến qua MQTT, giám sát và điều khiển từ xa bằng Python.

