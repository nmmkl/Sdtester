#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

#define TFT_CS  5
#define TFT_DC  16
#define TFT_RST 17
#define SD_CS   4

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);
int y = 2;

void line(const String &s, uint16_t col = ST77XX_WHITE) {
  tft.setTextColor(col);
  tft.setCursor(2, y);
  tft.print(s);
  y += 10;
  Serial.println(s);
}

void setup() {
  Serial.begin(115200);
  pinMode(TFT_CS, OUTPUT); digitalWrite(TFT_CS, HIGH);
  pinMode(SD_CS, OUTPUT);  digitalWrite(SD_CS, HIGH);

  tft.initR(INITR_BLACKTAB);
  tft.setRotation(0);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(1);
  line("SD CARD TEST", ST77XX_YELLOW);

  if (!SD.begin(SD_CS, SPI, 4000000)) {
    line("SD init FAILED", ST77XX_RED);
    line("Check wiring,");
    line("power, FAT32");
    return;
  }
  line("SD init OK", ST77XX_GREEN);

  uint8_t t = SD.cardType();
  line(t == CARD_MMC ? "Type: MMC" : t == CARD_SD ? "Type: SDSC" : t == CARD_SDHC ? "Type: SDHC" : "Type: unknown");
  line("Size: " + String((uint32_t)(SD.cardSize() / (1024 * 1024))) + " MB");

  // write test
  SD.remove("/test.txt");
  File f = SD.open("/test.txt", FILE_WRITE);
  if (!f) {
    line("Write FAILED", ST77XX_RED);
  } else {
    f.print("hello esp32");
    f.close();
    line("Write OK", ST77XX_GREEN);
  }

  // read test
  f = SD.open("/test.txt");
  if (!f) {
    line("Read FAILED", ST77XX_RED);
  } else {
    String s = f.readString();
    f.close();
    line(s == "hello esp32" ? "Read OK" : "Read WRONG", s == "hello esp32" ? ST77XX_GREEN : ST77XX_RED);
  }

  // list first files in the root folder
  line("Files:", ST77XX_YELLOW);
  File root = SD.open("/");
  File e;
  int n = 0;
  while ((e = root.openNextFile()) && n < 8) {
    line(String(e.name()) + " " + String((uint32_t)e.size()));
    e.close();
    n++;
  }
  if (n == 0) line("(none)");
}

void loop() {}
