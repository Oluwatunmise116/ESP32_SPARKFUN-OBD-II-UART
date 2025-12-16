#include <Wire.h>
#include <SparkfunOBD2UART.h>

// Use Serial2 (UART2) for OBD adapter - RX2=GPIO16, TX2=GPIO17 by default
// Note: Serial (UART0) is used for USB/Serial Monitor output
// If you specifically need UART0 for OBD, you won't be able to use Serial Monitor
#define OBD_SERIAL Serial2

COBD obd;

void testATcommands()
{
    static const char cmds[][6] = {"AT Z", "AT I", "AT H0", "AT RV", "AT DP", "0100", "010C", "0902"};
    char buf[128];

    for (byte i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++) {
        const char *cmd = cmds[i];
        Serial.print("Sending ");
        Serial.println(cmd);
        if (obd.sendCommand(cmd, buf, sizeof(buf))) {
            char *p = strstr(buf, cmd);
            if (p)
                p += strlen(cmd);
            else
                p = buf;
            while (*p == '\r') p++;
            while (*p) {
                Serial.write(*p);
                if (*p == '\r' && *(p + 1) != '\r')
                    Serial.write('\n');
                p++;
            }
        } else {
            Serial.println("Timed out!");
        }
        delay(1000);
    }
}

void checkPIDs()
{  
  static const char cmds[][6] = {"0100", "0120", "0140", "0160", "0180", "01A0"};
    char buf[128];

    for (byte i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++) {
        const char *cmd = cmds[i];
        Serial.print("Sending ");
        Serial.println(cmd);
        if (obd.sendCommand(cmd, buf, sizeof(buf))) {
            char *p = strstr(buf, cmd);
            if (p)
                p += strlen(cmd);
            else
                p = buf;
            while (*p == '\r') p++;
            while (*p) {
                Serial.write(*p);
                if (*p == '\r' && *(p + 1) != '\r')
                    Serial.write('\n');
                p++;
            }
        } else {
            Serial.println("Timed out!");
        }
        delay(1000);
    }
}

void setup() {
  // Serial Monitor output (UART0 - USB)
  Serial.begin(115200);
  while (!Serial);
  
  // OBD Serial (UART2 - Hardware Serial)
  OBD_SERIAL.begin(115200, SERIAL_8N1, 16, 17); // RX=16, TX=17
  while (!OBD_SERIAL);

  delay(500);
  
  Serial.println("Connecting...");
  
  for (;;) {
    delay(10000);
    byte version = obd.begin();
    Serial.print("Sparkfun OBD-II Adapter ");
    if (version > 0 && version < 254) {
      Serial.println("detected");
      Serial.print("OBD firmware version ");
      Serial.print(version / 10);
      Serial.print('.');
      Serial.println(version % 10);
      break;
    } else {
      Serial.print("not detected... ");
      Serial.print(version / 10);
      Serial.print('.');
      Serial.println(version % 10);
    }
  }

  testATcommands();
  
  Serial.println("Initializing...");
  int up = obd.init(PROTO_SAE_VPW);
  Serial.print("Sent initialize command. Waiting 5 seconds... ");
  delay(5000);
  Serial.print("passed. Stage: ");
  Serial.println(up);

  char buf[64];
  if (obd.getVIN(buf, sizeof(buf))) {
      Serial.print("VIN:");
      Serial.println(buf);
  } else {
      Serial.println("No VIN");
  }
  
  uint16_t codes[6];
  byte dtcCount = obd.readDTC(codes, 6);
  if (dtcCount == 0) {
    Serial.println("No DTC"); 
  } else {
    Serial.print(dtcCount); 
    Serial.print(" DTC:");
    for (byte n = 0; n < dtcCount; n++) {
      Serial.print(' ');
      Serial.print(codes[n], HEX);
    }
    Serial.println();
  }

  delay(2000);
  

  delay(10000);
  Serial.println("Setup done");
  delay(250);

  
}

void loop()
{
    readPID_SPEED();
  readPID_RPM();
  //readPID_DISTANCE();
  readPID_ENGINE_LOAD();
  readPID_INTAKE_TEMP();
  //readPID_INTAKE_PRESSURE();
  readPID_THROTTLE();

  readPID_FUEL_LEVEL();
  readPID_COOLANT_TEMP();
 // readPID_ENGINE_REF_TORQUE();
 // readPID_ENGINE_OIL_TEMP();
 // readPID_FUEL_PRESSURE();
  readBatteryVoltage();
  delay(1000);
}

void readPID_RPM()
{
    int value;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("RPM = ");
    if (obd.readPID(PID_RPM, value)) {
      Serial.print(value);
      Serial.print("rpm");
    }
    Serial.println();
}

void readPID_ENGINE_LOAD()
{
    int value1;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("ENGINE LOAD = ");
    if (obd.readPID(PID_ENGINE_LOAD, value1)) {
      Serial.print(value1);
      Serial.print("%");
    }
    Serial.println();
}
void readPID_ABSOLUTE_ENGINE_LOAD()
{
    int value2;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("ABSOLUTE ENGINE LOAD = ");
    if (obd.readPID(PID_ABSOLUTE_ENGINE_LOAD, value2)) {
      Serial.print(value2);
      Serial.print("Newton");
    }
    Serial.println();
}

void readPID_SPEED()
{
    int value3;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("Vehicle Speed = ");
    if (obd.readPID(PID_SPEED, value3)) {
      Serial.print(value3);
      Serial.print("Km/h");
    }
    Serial.println();
}

void readPID_DISTANCE()
{
    int value3;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("Vehicle Running Distance = ");
    if (obd.readPID(PID_DISTANCE, value3)) {
      Serial.print(value3);
      Serial.print("Km");
    }
    Serial.println();
}

void readPID_INTAKE_TEMP()
{
    int value4;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("Intake Air Temperature = ");
    if (obd.readPID(PID_INTAKE_TEMP, value4)) {
      Serial.print(value4);
      Serial.print("°C");
    }
    Serial.println();
}

void readPID_FUEL_LEVEL()
{
    int value5;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("fuel Level = ");
    if (obd.readPID(PID_FUEL_LEVEL, value5)) {
      Serial.print(value5);
      Serial.print("%");
    }
    Serial.println();
}

void readPID_FUEL_PRESSURE()
{
    int value6;
    Serial.print('[');
    Serial.print(millis());  
    Serial.print(']');
    Serial.print("fuel Pressure = ");
    if (obd.readPID(PID_FUEL_PRESSURE, value6)) {
      Serial.print(value6);
      Serial.print("%");
    }
    Serial.println();
}

void readPID_ENGINE_OIL_TEMP()
{
    int value7;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("Engine Oil Temperature = ");
    if (obd.readPID(PID_ENGINE_OIL_TEMP, value7)) {
      Serial.print(value7);
      Serial.print("°C");
    }
    Serial.println();
}

void readPID_ENGINE_REF_TORQUE()
{
    int value8;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("Engine Reference Torque = ");
    if (obd.readPID(PID_ENGINE_REF_TORQUE, value8)) {
      Serial.print(value8);
      Serial.print("Nm");
    }
    Serial.println();
}

void readPID_COOLANT_TEMP()
{
    int value9;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("Engine Coolant Temperature = ");
    if (obd.readPID(PID_COOLANT_TEMP, value9)) {
      Serial.print(value9);
      Serial.print("°C");
    }
    Serial.println();
}

void readPID_THROTTLE()
{
    int value10;
    Serial.print('[');
    Serial.print(millis());
    Serial.print(']');
    Serial.print("Throttle Position = ");
    if (obd.readPID(PID_THROTTLE, value10)) {
      Serial.print(value10);
      Serial.print("%");
    }
    Serial.println();
}

void readBatteryVoltage()
{
  Serial.println();
  Serial.print('[');
  Serial.print(millis());
  Serial.print(']');
  Serial.print("Battery voltage = ");
  Serial.print(obd.getVoltage(), 1);
  Serial.println('V');
}