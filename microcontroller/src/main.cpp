// #include <Arduino.h>
// #include <WiFi.h>
// #include <SPI.h>
// #include <Adafruit_MAX31865.h>


// // Use software SPI: CS, DI, DO, CLK
// #define CS 4
// #define SDI 23
// #define SDO 19
// #define CLK 18

// double resistance;
// uint8_t reg1, reg2;
// uint16_t fullreg;
// double temperature;

// double z1, z2, z3, z4, Rt;
// double RTDa = 3.903e-3;
// double RTDb = -5.775e-7;
// double rpoly = Rt;  

// // The value of the Rref resistor. Use 430.0 for PT100 and 4300.0 for PT1000
// // Common values: 400.0, 430.0 (PT100), 4300.0 (PT1000)
// #define RREF      430.0
// // The 'nominal' 0-degrees-C resistance of the sensor
// // 100.0 for PT100, 1000.0 for PT1000
// #define RNOMINAL  100.0

// // Forward declarations
// void readFaultRegister();
// void readRegister();
// void convertToTemperature();
// void logTemp();

// void setup() {
//   delay(100);
//   SPI.begin(CLK, SDO, SDI, CS);
//   pinMode(CS, OUTPUT);
//   // Initialize serial communication
//   Serial.begin(115200);
//   delay(200);


// }

// void loop() {
//   readFaultRegister();
//   readRegister();
//   convertToTemperature();
//   logTemp();
//   delay(700);
// }

// void logTemp() {
// }

// void convertToTemperature() {
//   Rt = resistance;
//   Rt /= 32768;
//   Rt = 430;
//   Serial.print("Resistance: ");
//   Serial.println (Rt);

//   z1 = -RTDa;
//   z2 = RTDa * RTDa - (4 * RTDb);
//   z3 = (4 * RTDb) / 100;
//   z4 = 2 * RTDb;

//   temperature = z2 + z3 * Rt;
//   temperature = (sqrt(temperature) + z1) / z4;

//   if(temperature >= 0) {
//     Serial.print("Temperature: ");
//     Serial.println(temperature);
//   }
// }

// void readRegister() {
//   SPI.beginTransaction(SPISettings(500000, MSBFIRST, SPI_MODE1));

//   digitalWrite(CS, LOW);
//   /**
//    * The hex integer 80h = 128 identifies the config register of the MAX31865.
//    * The hex integer 0xB0 = 10110000 selects the 8 binary settings of the config register.
//    * e.g. digit 4 = 1 means we are working with a 3-wire RTD.
//    */
//   SPI.transfer(0x80); 
//   SPI.transfer(0xB0); 
//   digitalWrite(CS, HIGH);

//   digitalWrite(CS, LOW);
//   SPI.transfer(1);
//   reg1 = SPI.transfer(0xFF); // 0xFF is just dummy data. We care about recieving the registers here.
//   reg2 = SPI.transfer(0xFF);
//   digitalWrite(CS, HIGH);

//   fullreg = reg1;
//   fullreg <<= 8;
//   fullreg |= reg2;
//   fullreg >>= 1;
//   resistance = fullreg;

//   digitalWrite(CS, LOW);
//   SPI.transfer(0x80); 
//   SPI.transfer(144); // 144 is 10010000; 
//   SPI.endTransaction();
// }

// void readFaultRegister() {
//   SPI.beginTransaction(SPISettings(500000, MSBFIRST, SPI_MODE1));
//   digitalWrite(CS, LOW);
//   u_int8_t faultStatusReg = SPI.transfer(0x07);
//   digitalWrite(CS, HIGH);
//   SPI.endTransaction();
//   Serial.print("Fault Register: ");
//   Serial.println(faultStatusReg);
// }

#include <WiFi.h>
#include <Adafruit_MAX31865.h>

// Use software SPI: CS, DI, DO, CLK
Adafruit_MAX31865 thermo = Adafruit_MAX31865(4, 23, 19, 18);

// The value of the Rref resistor. Use 430.0 for PT100 and 4300.0 for PT1000
#define RREF      430.0   //meassured: 429Ohm
// The 'nominal' 0-degrees-C resistance of the sensor
// 100.0 for PT100, 1000.0 for PT1000
#define RNOMINAL  100.0

void connectWiFi();
void readRTD();

void setup() {
  Serial.begin(115200);
  Serial.println(WIFI_SSID);
  connectWiFi();
  thermo.begin(MAX31865_3WIRE);  // 3 wire RTD.
}


void loop() {
  readRTD();
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connection Successful!");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void readRTD() {
  uint16_t rtd = thermo.readRTD();

  Serial.print("RTD value: "); Serial.println(rtd);
  float ratio = rtd;
  ratio /= 32768;
  Serial.print("Ratio = "); Serial.println(ratio,8);
  Serial.print("Resistance = "); Serial.println(RREF*ratio,8);
  Serial.print("Temperature = "); Serial.println(thermo.temperature(RNOMINAL, RREF));

  // Check and print any faults
  uint8_t fault = thermo.readFault();
  if (fault) {
    Serial.print("Fault 0x"); Serial.println(fault, HEX);
    if (fault & MAX31865_FAULT_HIGHTHRESH) {
      Serial.println("RTD High Threshold"); 
    }
    if (fault & MAX31865_FAULT_LOWTHRESH) {
      Serial.println("RTD Low Threshold"); 
    }
    if (fault & MAX31865_FAULT_REFINLOW) {
      Serial.println("REFIN- > 0.85 x Bias"); 
    }
    if (fault & MAX31865_FAULT_REFINHIGH) {
      Serial.println("REFIN- < 0.85 x Bias - FORCE- open"); 
    }
    if (fault & MAX31865_FAULT_RTDINLOW) {
      Serial.println("RTDIN- < 0.85 x Bias - FORCE- open"); 
    }
    if (fault & MAX31865_FAULT_OVUV) {
      Serial.println("Under/Over voltage"); 
    }
    thermo.clearFault();
  }
  Serial.println();
  delay(1000);
}
