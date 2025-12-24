#include <SPI.h>
#include <mcp2515.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SPI_CS   PA4

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int Count = 0;

MCP2515* mcp2515;

struct can_frame canMsg;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Receiver");
  display.setTextSize(1);
  display.println("Starting...");
  display.display();

  SPI.begin();

  mcp2515 = new MCP2515(SPI_CS);
  mcp2515->reset();
  mcp2515->setBitrate(CAN_125KBPS, MCP_8MHZ);
  mcp2515->setNormalMode();
}

void loop() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  if (mcp2515->readMessage(&canMsg) == MCP2515::ERROR_OK) {
    int x = canMsg.data[0];
    int y = canMsg.data[1];
    if (x == 142 && y == 135) Count = Count + 1;

    display.print("Data 0: ");
    display.println(x);
    display.print("Data 1: ");
    display.println(y);
    display.print("Count: ");
    display.println(Count);
      
    delay(1000);
  } else {
    display.println("ERROR: No data");

    delay(1000);
  }
  display.display();
}
