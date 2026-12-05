#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <TinyGPSPlus.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// =================================================
// PIN CONFIGURATION
// =================================================

// OLED
#define OLED_SDA 21
#define OLED_SCL 22
#define OLED_ADDR 0x3C

// GPS NEO-6M
#define GPS_RX 16
#define GPS_TX 17

// GSM SIM900A
#define GSM_RX 33   // ESP32 RX <- SIM900A TX
#define GSM_TX 32   // ESP32 TX -> SIM900A RX

// LoRa SX1278 RA-02
#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 26

#define LORA_FREQ 433E6

// =================================================
// CONFIGURATION
// =================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

const unsigned long TRANSMISSION_INTERVAL = 10000;

// Replace with your emergency contact number
const char EMERGENCY_NUMBER[] = "+91XXXXXXXXXX";

// =================================================
// OBJECTS
// =================================================

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

TinyGPSPlus gps;

HardwareSerial GPS(2);
HardwareSerial GSM(1);

// =================================================
// VARIABLES
// =================================================

bool gpsReady = false;
bool gsmReady = false;
bool loraReady = false;

unsigned long lastTransmission = 0;
unsigned long lastDisplayUpdate = 0;

unsigned long packetCount = 0;

// =================================================
// OLED FUNCTION
// =================================================

void showMessage(
  String line1,
  String line2,
  String line3
) {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 0);
  display.println("TX STATUS");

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

// =================================================
// GSM COMMAND FUNCTION
// =================================================

bool sendATCommand(
  String command,
  String expectedResponse,
  unsigned long timeout = 3000
) {

  while (GSM.available()) {
    GSM.read();
  }

  GSM.println(command);

  unsigned long startTime = millis();

  String response = "";

  while (millis() - startTime < timeout) {

    while (GSM.available()) {

      char c = GSM.read();

      response += c;
    }

    if (response.indexOf(expectedResponse) != -1) {

      Serial.println("GSM Response:");
      Serial.println(response);

      return true;
    }
  }

  Serial.println("GSM Command Failed:");
  Serial.println(command);

  Serial.println(response);

  return false;
}

// =================================================
// GSM INITIALIZATION
// =================================================

void initializeGSM() {

  Serial.println("Initializing GSM...");

  GSM.begin(
    9600,
    SERIAL_8N1,
    GSM_RX,
    GSM_TX
  );

  delay(3000);

  if (sendATCommand("AT", "OK")) {

    Serial.println("GSM Module Responding");

    sendATCommand("ATE0", "OK");

    sendATCommand("AT+CMGF=1", "OK");

    sendATCommand(
      "AT+CSCS=\"GSM\"",
      "OK"
    );

    gsmReady = true;

  } else {

    Serial.println("GSM Initialization Failed");

    gsmReady = false;
  }
}

// =================================================
// GSM SMS TRANSMISSION
// =================================================

bool sendSMS(String message) {

  if (!gsmReady) {

    Serial.println("GSM Not Ready");

    return false;
  }

  Serial.println("Sending SMS...");
  Serial.println(message);

  if (!sendATCommand("AT+CMGF=1", "OK")) {
    return false;
  }

  while (GSM.available()) {
    GSM.read();
  }

  GSM.print("AT+CMGS=\"");
  GSM.print(EMERGENCY_NUMBER);
  GSM.println("\"");

  unsigned long startTime = millis();

  String response = "";

  while (millis() - startTime < 5000) {

    while (GSM.available()) {

      char c = GSM.read();

      response += c;
    }

    if (response.indexOf(">") != -1) {
      break;
    }
  }

  if (response.indexOf(">") == -1) {

    Serial.println("SMS Prompt Failed");

    return false;
  }

  GSM.print(message);

  GSM.write(26); // CTRL+Z

  startTime = millis();

  response = "";

  while (millis() - startTime < 15000) {

    while (GSM.available()) {

      char c = GSM.read();

      response += c;
    }

    if (response.indexOf("+CMGS:") != -1) {

      Serial.println("SMS Sent Successfully");

      Serial.println(response);

      return true;
    }

    if (response.indexOf("ERROR") != -1) {

      Serial.println("SMS Sending Failed");

      return false;
    }
  }

  Serial.println("SMS Timeout");

  return false;
}

// =================================================
// SETUP
// =================================================

void setup() {

  Serial.begin(115200);

  // OLED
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

  // GPS
  GPS.begin(
    9600,
    SERIAL_8N1,
    GPS_RX,
    GPS_TX
  );

  // LoRa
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

  if (LoRa.begin(LORA_FREQ)) {

    Serial.println("LoRa Initialized");

    loraReady = true;

  } else {

    Serial.println("LoRa Initialization Failed");

    loraReady = false;
  }

  // GSM
  initializeGSM();

  Serial.println("--------------------------");
  Serial.println("TX SYSTEM READY");
  Serial.println("--------------------------");

  showMessage(
    "GPS Searching",
    "LoRa: READY",
    "GSM Initialized"
  );

  lastTransmission = millis();
}

// =================================================
// MAIN LOOP
// =================================================

void loop() {

  // -----------------------------------------------
  // GPS DATA PROCESSING
  // -----------------------------------------------

  while (GPS.available()) {

    gps.encode(
      GPS.read()
    );
  }

  gpsReady =
    gps.location.isValid() &&
    gps.location.age() < 3000;

  // -----------------------------------------------
  // OLED UPDATE
  // -----------------------------------------------

  if (millis() - lastDisplayUpdate >= 500) {

    lastDisplayUpdate = millis();

    display.clearDisplay();

    display.setTextColor(SSD1306_WHITE);

    display.setTextSize(2);

    display.setCursor(10, 0);

    display.println("TX STATUS");

    display.drawLine(
      0,
      20,
      127,
      20,
      SSD1306_WHITE
    );

    display.setTextSize(1);

    display.setCursor(0, 24);

    display.print("GPS:");

    display.println(
      gpsReady ? "READY" : "SEARCHING"
    );

    display.setCursor(0, 35);

    display.print("SAT:");

    if (gps.satellites.isValid()) {

      display.println(
        gps.satellites.value()
      );

    } else {

      display.println("--");
    }

    display.setCursor(0, 45);

    display.print("LAT:");

    if (gpsReady) {

      display.println(
        gps.location.lat(),
        5
      );

    } else {

      display.println("--");
    }

    display.setCursor(0, 55);

    display.print("LON:");

    if (gpsReady) {

      display.println(
        gps.location.lng(),
        5
      );

    } else {

      display.println("--");
    }

    display.display();
  }

  // -----------------------------------------------
  // PERIODIC TRANSMISSION EVERY 10 SECONDS
  // -----------------------------------------------

  if (millis() - lastTransmission >=
      TRANSMISSION_INTERVAL) {

    lastTransmission = millis();

    packetCount++;

    String message;

    // ---------------------------------------------
    // CREATE STATUS MESSAGE
    // ---------------------------------------------

    if (gpsReady) {

      message = "TX_STATUS,ACTIVE,";

      message += String(packetCount);

      message += ",";

      message += String(
        gps.location.lat(),
        6
      );

      message += ",";

      message += String(
        gps.location.lng(),
        6
      );

      message += ",";

      message += String(
        gps.satellites.value()
      );

    } else {

      message = "TX_STATUS,ACTIVE,";

      message += String(packetCount);

      message += ",NO_GPS,";

      message += String(
        gps.satellites.value()
      );
    }

    Serial.println("==========================");

    Serial.println("TX STATUS TRANSMISSION");

    Serial.println(message);

    // ---------------------------------------------
    // LORA TRANSMISSION
    // ---------------------------------------------

    if (loraReady) {

      LoRa.beginPacket();

      LoRa.print(message);

      int result = LoRa.endPacket();

      if (result == 1) {

        Serial.println(
          "LoRa Transmission Successful"
        );

      } else {

        Serial.println(
          "LoRa Transmission Failed"
        );
      }
    }

    // ---------------------------------------------
    // GSM SMS TRANSMISSION
    // ---------------------------------------------

    bool smsResult = sendSMS(message);

    if (smsResult) {

      Serial.println(
        "GSM SMS Transmission Successful"
      );

    } else {

      Serial.println(
        "GSM SMS Transmission Failed"
      );
    }

    // ---------------------------------------------
    // OLED STATUS
    // ---------------------------------------------

    showMessage(
      "TX ACTIVE",
      "LoRa: Sent",
      smsResult ? "GSM: SMS Sent" : "GSM: Failed"
    );
  }
}
