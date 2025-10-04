#include <ModbusMaster.h>
#include <SoftwareSerial.h>

// Define MAX485 control pins
#define MAX485_DE 2
#define MAX485_RE 2

// RS485 connected to pins 10 (RX) and 11 (TX)
SoftwareSerial rs485Serial(10, 11);
ModbusMaster node;

void preTransmission() {
  digitalWrite(MAX485_DE, HIGH);
  digitalWrite(MAX485_RE, HIGH);
}

void postTransmission() {
  digitalWrite(MAX485_DE, LOW);
  digitalWrite(MAX485_RE, LOW);
}

void setup() {
  Serial.begin(9600);
  rs485Serial.begin(9600);

  pinMode(MAX485_RE, OUTPUT);
  pinMode(MAX485_DE, OUTPUT);
  digitalWrite(MAX485_RE, LOW);
  digitalWrite(MAX485_DE, LOW);

  // Initialize Modbus communication with slave ID 1
  node.begin(1, rs485Serial);
  node.preTransmission(preTransmission);
  node.postTransmission(postTransmission);

  Serial.println("NPK Soil Sensor Reading Started...");
}

void loop() {
  uint8_t result;
  uint16_t data[6];

  // Read 3 registers starting from address 0x001E (30 decimal)
  result = node.readHoldingRegisters(0x001E, 3);

  if (result == node.ku8MBSuccess) {
    int nitrogen = node.getResponseBuffer(0);
    int phosphorus = node.getResponseBuffer(1);
    int potassium = node.getResponseBuffer(2);

    Serial.println("------ Soil NPK Values ------");
    Serial.print("Nitrogen (mg/kg): ");
    Serial.println(nitrogen);
    Serial.print("Phosphorus (mg/kg): ");
    Serial.println(phosphorus);
    Serial.print("Potassium (mg/kg): ");
    Serial.println(potassium);
    Serial.println("------------------------------");
  } 
  else {
    Serial.print("Modbus read failed. Error code: ");
    Serial.println(result);
  }

  delay(2000);
}
