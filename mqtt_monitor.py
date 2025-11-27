import paho.mqtt.client as mqtt
import time

BROKER = "test.mosquitto.org"
TOPIC_SENSOR = "esp32/sensor"
TOPIC_LED = "esp32/led"
TOPIC_LED_STATUS = "esp32/led/status"

def on_connect(client, userdata, flags, rc):
    print("Kết nối MQTT, mã trạng thái:", rc)
    client.subscribe(TOPIC_SENSOR)
    client.subscribe(TOPIC_LED_STATUS)

def on_message(client, userdata, msg):
    if msg.topic == TOPIC_SENSOR:
        print("Dữ liệu cảm biến nhận được:", msg.payload.decode())
    elif msg.topic == TOPIC_LED_STATUS:
        print("Trạng thái LED nhận được:", msg.payload.decode())

def send_led_command(client, command):
    if command in ["on", "off"]:
        client.publish(TOPIC_LED, command)
        print(f"Đã gửi lệnh LED: {command}")

client = mqtt.Client()
client.on_connect = on_connect
client.on_message = on_message

client.connect(BROKER, 1883, 60)
client.loop_start()

try:
    led_state = False
    while True:
        command = "on" if not led_state else "off"
        send_led_command(client, command)
        led_state = not led_state
        time.sleep(5)
except KeyboardInterrupt:
    print("Dừng chương trình.")
    client.loop_stop()
    client.disconnect()
