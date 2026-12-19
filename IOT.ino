#include <Arduino.h>
#include <U8x8lib.h>
#include "DHT.h"

// Pines integrados en el Grove Beginner Kit (no hace falta cablear nada)
#define DHTPIN 3
#define DHTTYPE DHT11
#define LED_PIN 4
#define BUZZER_PIN 5
#define BUTTON_PIN 6
#define SOUND_PIN A2
#define LIGHT_PIN A6

DHT dht(DHTPIN, DHTTYPE);
U8X8_SSD1306_128X64_NONAME_HW_I2C u8x8(/* reset=*/ U8X8_PIN_NONE);

// Umbrales para la detección local (Edge Anomaly Detection)
const float TEMP_LIMIT = 28.0;   // °C
const int NOISE_LIMIT = 550;     // Valor analógico (0-1023)

void setup() {
  Serial.begin(9600);
  dht.begin();
  u8x8.begin();
  u8x8.setFlipMode(1);
  u8x8.setFont(u8x8_font_chroma48medium8_r);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int noise = analogRead(SOUND_PIN);
  int light = analogRead(LIGHT_PIN);
  int buttonState = digitalRead(BUTTON_PIN);

  if (isnan(temp) || isnan(hum)) {
    temp = 0.0;
    hum = 0.0;
  }

  // Lógica de alerta en el borde (Edge)
  bool alert = (temp >= TEMP_LIMIT || noise >= NOISE_LIMIT);

  if (alert && buttonState == LOW) {
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000, 150);
  } else {
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }

  // Mostrar datos en la pantalla OLED integrada
  u8x8.setCursor(0, 0);
  u8x8.print("Temp:  "); u8x8.print(temp, 1); u8x8.print(" C   ");
  u8x8.setCursor(0, 2);
  u8x8.print("Hum:   "); u8x8.print(hum, 1);  u8x8.print(" %   ");
  u8x8.setCursor(0, 4);
  u8x8.print("Noise: "); u8x8.print(noise);   u8x8.print("     ");
  u8x8.setCursor(0, 6);
  u8x8.print("Light: "); u8x8.print(light);   u8x8.print("     ");

  // Enviar datos en formato JSON por USB al script de Python
  Serial.print("{\"temp\":");  Serial.print(temp, 1);
  Serial.print(",\"hum\":");   Serial.print(hum, 1);
  Serial.print(",\"noise\":"); Serial.print(noise);
  Serial.print(",\"light\":"); Serial.print(light);
  Serial.println("}");

  delay(2000); // Lee y envía cada 2 segundos
}