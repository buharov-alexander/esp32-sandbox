#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// Пины из вашей diagram.json
#define TFT_CS   41
#define TFT_RST  45
#define TFT_DC   40
#define TFT_MOSI 47
#define TFT_SCK  21
#define TFT_LED  42

#define MIC_PIN  6
#define BUZ_PIN  7

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);

void setup() {
  Serial.begin(115200);
  Serial.println("=== WOKWI SIMULATION START ===");

  // 1. Включаем экран ILI9341
  pinMode(TFT_LED, OUTPUT);
  digitalWrite(TFT_LED, HIGH);

  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLUE);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(3);
  tft.setCursor(20, 20);
  tft.println("LCD: OK!");

  // 2. Писк зуммером
  tft.setCursor(20, 60);
  tft.println("SPK: BEEP...");
  tone(BUZ_PIN, 440, 800);
  delay(900);

  tft.fillRect(20, 60, 250, 30, ILI9341_BLUE);
  tft.setCursor(20, 60);
  tft.println("SPK: DONE");
}

void loop() {
  // Читаем уровень сигнала с wokwi-microphone (GPIO 6)
  int raw = analogRead(MIC_PIN);
  int level = abs(raw - 2048); // Отклонение от середины диапазона АЦП

  Serial.print("Mic level: ");
  Serial.println(level);

  // Рисуем полоску громкости на экране
  int barWidth = constrain(map(level, 0, 2048, 0, 260), 0, 260);
  tft.fillRect(20, 120, 260, 25, ILI9341_BLACK);
  tft.fillRect(20, 120, barWidth, 25, ILI9341_GREEN);

  delay(80);
}
