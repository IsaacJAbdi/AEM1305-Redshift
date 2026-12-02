/*
_____________________________________________________________
Variables for Pi Pico W data logger/VERBB
Code by: Radhakrishna Vojjala
Modified by: Lydia Nyambane
Date of last modification: 11/09/2026
_____________________________________________________________
This file contains most of the variables used for the Pi Pico W flight logger.
If other sensors are added, add their variables to this file for cleaner code formatting.
*/

// Variables for the system

#define SERIAL_BAUD 115200
#define ERR_LED_PIN 32
#define LOOP_LED_PIN 30
#define LOOP_ERR_LED_PIN 31
#define I2C_1_SDA 17
#define I2C_1_SCL 16
#define I2C_2_SDA 24
#define I2C_2_SCL 25
#define pin36 36 //for dipswitch
#define pin33 33


int nowTimeMS = 0;
float nowTimeS = 0;
float nowTimeMin = 0;
int prevTime = 0;
String HHMMSS = "";
String data = "";
float freq = 0;
bool hasError = false;
unsigned long loopTime = 0;
int long loopcounter = 0;
int long loop_count = 0;

//Data Viewing
String header = "";
int analogPin = A14; //Pin 38
bool BNO_Header_Indicator = false; //Set as true to view BNO data
bool MS6511_Header_Indicator = false; //Set as true to view MS5611 data
bool PhotoResistor_Header_Indicator = false; //Only View Photo resistor data
//Only one can be true at a time 
//Set all to false to see all the data

//Thermistor inTher(A0);
//extern Thermistor outTher; 
//extern Thermistor2 outTher2;

/*
bool inStatus = false;
bool outStatus = false;
bool outStatus2 = false;
float inTempF = 0;
float inTempC = 0;
float outTempF = 0;
float outTempC = 0;
float outTempF2 = 0;
float outTempC2 = 0;
*/

File dataLogA;
File dataLogB;
bool SDstatus = true;
bool SDfull = true;
bool filesAvailable = true;
char dataFilename[] = "VERBB000A.csv";
const byte dataFileN1 = 5;
const byte dataFileN2 = 6;
const byte dataFileN3 = 7;
const byte dataFileLetter = 8;

//bools for setup functions to flash during updats
bool BNO = false;
bool PRESSURE = false;
bool gps = false;
bool sd = true;

// Variables for GPS

#define DYN_MODEL DYN_MODEL_AIRBORNE2g
#define spiPort SPI
const uint8_t csPin = 10;// cs pin for gps spi

SFE_UBLOX_GNSS sparkFunGNSS;

String GPStype = "M9N";
int gpsBaud = 38400;  // 9600 for M8N, 38400 for M9N
unsigned long gpsTimer = 0;
byte gpsStatus = 0;
int gpsMonth = 999;
int gpsDay = 999;
int gpsYear = 999;
int gpsHour = 999;
int gpsMinute = 999;
int gpsSecond = 999;
int gpsMillisecond = 999;
int gpsTimeOfWeek = 999;
double gpsLat = 999;
double gpsLon = 999;
double gpsAltM = 999;
double gpsAltFt = 999;
double gpsGndSpeed = 999;
double gpsHeading = 999;
double gpsPDOP = 999;
long gpsLatDec = 999;
int gpsLatInt = 999;
long gpsLonDec = 999;
int gpsLonInt = 999;
float altitudeFtGPS = 999;
float latitudeGPS = 999;
float longitudeGPS = 999;
long ecefX = 999, ecefY = 999, ecefZ = 999;
double posAcc = 999;
int SIV = 0;
double latCalc = 999, longCalc = 999, altCalcFt = 999;
double UTMNorthing = 999, UTMEasting = 999;
char UTMZoneLetter = '?';
int UTMZoneNum = 999;
bool pvtStatus = false;
bool ecefStatus = false;
double gpsVertVelFt = 999;
double gpsVertVelM = 999;
unsigned long gpsPrevTime = 0;
double gpsPrevAlt = 0;
double velocityNED[3] = { 999, 999, 999 };
int gpsHorizAcc = 999;
int gpsVertAcc = 999;
String fixTypeGPS = "N/A";  // create an empty string called msgStr with a capacity if 40 chars
const uint8_t currentKeyLengthBytes = 16;
const char currentDynamicKey[] = "7875bc2e9cb9252cef9070aef9ecd091";
const uint16_t currentKeyGPSWeek = 2297;  // Update this when you add new keys
const uint32_t currentKeyGPSToW = 84558;
const uint8_t nextKeyLengthBytes = 16;
const char nextDynamicKey[] = "3fce6f457544996e2e6292b260b52cd7";
const uint16_t nextKeyGPSWeek = 2301;  // Update this when you add new keys
const uint32_t nextKeyGPSToW = 84558;

// Variables for BNO IMU

Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire);
float magnetometer[3] = { 999, 999, 999 };   // {x, y, z}
float accelerometer[3] = { 999, 999, 999 };  // {x, y, z}
float gyroscope[3] = { 999, 999, 999 };      // {x, y, z}
float orientation[3] = { 999, 999, 999 };    // {yaw (rotation about z axis), roll (rotation about y axis), pitch (rotation about x axis)}

// Variables for Stemma QT OLED. Other varables may be found in the OLED's header file.

String OLEDstr = "";

// Variables for MS5611

MS5611 ms;
bool msOnline = false;
double refPress = 0;
double MStempC = 999;
double MStempF = 1830.2;  // 999C in F
double pressPa = 0;
double presskPa = 0;
double pressATM = 0;
double pressPSI = 0;
double absAltM = 0;
double absAltFt = 0;
double relAltM = 0;
double relAltFt = 0;
double vertVelM = 0;
double vertVelFt = 0;


// OLED
OLED OLED;   // Initialising OLED screen.
unsigned short OLEDdt = 1500; //dt stands for delay time, The time given to the user to read the Screen.

// Light Sensor
//Adafruit_VEML7700 veml = Adafruit_VEML7700();
//uint16_t vemlALS = 0;
//uint16_t vemlWht = 0;
//float vemlLux;
