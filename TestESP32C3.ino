#include <SPI.h>
#include <mcp2515.h>

#define SPI_SCK  6
#define SPI_MOSI 7
#define SPI_MISO 2
#define SPI_CS   10

SPIClass *spiAcc = nullptr;
#undef SPI
#define SPI (*spiAcc)
struct can_frame canMsg;

MCP2515 mcp2515(SPI_CS);

void setup() {
  Serial.begin(115200);
  delay(1000);

  spiAcc = new SPIClass(FSPI);
  spiAcc->begin(SPI_SCK, SPI_MISO, SPI_MOSI, SPI_CS);
  
  mcp2515.reset();
  mcp2515.setBitrate(CAN_125KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();
}

void loop() {
  canMsg.can_id = 0x036;
  canMsg.can_dlc = 8;
  canMsg.data[0] = 0x8E;
  canMsg.data[1] = 0x87;
  canMsg.data[2] = 0x00;
  canMsg.data[3] = 0x00;
  canMsg.data[4] = 0x00;
  canMsg.data[5] = 0x00;
  canMsg.data[6] = 0x00;
  canMsg.data[7] = 0x00;

  if (mcp2515.sendMessage(&canMsg) == MCP2515::ERROR_OK) {
    Serial.println("Send data 0: 142 Successful");
    Serial.println("Send data 1: 135 Successful");

    delay(1000);
  }
}
