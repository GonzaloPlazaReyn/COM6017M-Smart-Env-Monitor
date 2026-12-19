import serial
import json
import time
import requests

SERIAL_PORT = 'COM4'  
BAUD_RATE = 9600
API_KEY = 'GZVZ1L3H5NNNX629'
THINGSPEAK_URL = 'https://api.thingspeak.com/update'

ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=2)
time.sleep(2)
print(f"Conectado a {SERIAL_PORT}. Enviando datos a ThingSpeak...")

last_upload = 0

while True:
    try:
        line = ser.readline().decode('utf-8').strip()
        if not line.startswith('{'):
            continue

        data = json.loads(line)
        print("Lectura:", data)

        # ThingSpeak gratis exige esperar al menos 15 segundos entre envíos
        if time.time() - last_upload >= 16:
            payload = {
                'api_key': API_KEY,
                'field1': data['temp'],
                'field2': data['hum'],
                'field3': data['noise'],
                'field4': data['light']
            }
            r = requests.get(THINGSPEAK_URL, params=payload, timeout=5)
            print(f"-> Subido a ThingSpeak (HTTP {r.status_code}, Entry ID: {r.text})")
            last_upload = time.time()

    except Exception as e:
        print("Aviso:", e)