#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================================================
// PIN CONFIGURATION
// ================================================

// OLED
#define OLED_SDA 21
#define OLED_SCL 22
#define OLED_ADDR 0x3C

// LoRa SX1278 RA-02
#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 26

#define LORA_FREQ 433E6

// ================================================
// OBJECTS
// ================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// ================================================
// VARIABLES
// ================================================

String receivedMessage = "";

unsigned long lastPacketTime = 0;

bool packetReceived = false;

// ================================================
// OLED FUNCTION
// ================================================

void showMessage(
  String line1,
  String line2,
  String line3
) {
  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 0);
  display.println("RX STATUS");

  display.drawLine(0, 20, 127, 20, SSD1306_WHITE);

  display.setTextSize(1);

  display.setCursor(0, 29);
  display.println(line1);

  display.setCursor(0, 41);
  display.println(line2);

  display.setCursor(0, 53);
  display.println(line3);

  display.display();
}

// ================================================
// SETUP
// ================================================

void setup() {

  Serial.begin(115200);

  // OLED Initialization
  Wire.begin(
    OLED_SDA,
    OLED_SCL
  );

  if (!display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDR
  )) {

    Serial.println("OLED FAILED!");

    while (true);
  }

  showMessage(
    "Initializing...",
    "Please wait",
    ""
  );

  // LoRa Initialization
  SPI.begin(
    18,
    19,
    23,
    LORA_SS
  );

  LoRa.setPins(
    LORA_SS,
    LORA_RST,
    LORA_DIO0
  );

  if (!LoRa.begin(LORA_FREQ)) {

    Serial.println("LoRa initialization failed!");

    showMessage(
      "LoRa ERROR!",
      "Check wiring",
      "Restart system"
    );

    while (true);
  }

  Serial.println("RX SYSTEM READY");

  showMessage(
    "LoRa: READY",
    "Waiting for TX",
    "No packet yet"
  );
}

// ================================================
// MAIN LOOP
// ================================================

void loop() {

  int packetSize = LoRa.parsePacket();

  if (packetSize) {

    receivedMessage = "";

    while (LoRa.available()) {

      receivedMessage +=
        (char)LoRa.read();
    }

    lastPacketTime = millis();

    packetReceived = true;

    Serial.println("======================");

    Serial.println("Packet Received:");

    Serial.println(receivedMessage);

    Serial.print("RSSI: ");

    Serial.println(LoRa.packetRssi());

    Serial.print("SNR: ");

    Serial.println(LoRa.packetSnr());

    // ============================================
    // PARSE TX STATUS
    // ============================================

    if (receivedMessage.startsWith("TX_STATUS")) {

      showMessage(
        "TX: ACTIVE",
        "Packet Received",
        "RSSI: " + String(LoRa.packetRssi())
      );

    } else {

      showMessage(
        "Unknown Packet",
        "Data Received",
        "Check TX Format"
      );
    }
  }

  // ==============================================
  // CHECK TX CONNECTION
  // ==============================================

  if (packetReceived &&
      millis() - lastPacketTime > 30000) {

    showMessage(
      "TX: OFFLINE",
      "No recent packets",
      "Check transmitter"
    );

    packetReceived = false;
  }
}
