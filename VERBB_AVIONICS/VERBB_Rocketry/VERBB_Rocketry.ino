/*
_____________________________________________________________
Code for the VERBB Flight Computer using teensy 4.1
Code by: Lydia Nyambane
Date of last modification: 11/09/2026
Version 1.0
_____________________________________________________________

*/

#include "Arduino.h"
#include <Wire.h>
#include <SPI.h>
#include <SD.h>// if arduino Sd library or SdFat is in your librarys, code may not compile
#include <Adafruit_BNO055.h> 
#include <SparkFun_u-blox_GNSS_Arduino_Library.h>
#include <Adafruit_GFX.h>
#include <MS5611.h>   // Download from: https://github.com/jarzebski/Arduino-MS5611
#include <SFE_MicroOLED.h>  // MicroOled library
#include "Thermistor.h"
#include "OLED.h" // Custom Library to use OLED
//#include "Adafruit_VEML7700.h"
#include "Variables.h"


// Additional libraries here

#define CHIP_SELECT BUILTIN_SDCARD  // use built in teensy sd

//configuration variables based on flight needs
bool usingGPSSpi = false; //set to false if using i2c for gps
#define GPS_RUN_RATE  25.0 // Max GPS update speed in Hz. May not update at this speed.
double DATA_RATE = 1.0; // Max rate of data aqusition in Hz. Set to 100 or some huge number to remove the limiter


#define VERSION "1.0"


//Thermistor outTher(A14);
//Thermistor2 outTher2(A7);

  void ms5611data () {
    data.concat(String(pressPa));
      data.concat(",");
      data.concat(String(presskPa));
      data.concat(",");
      data.concat(String(pressATM));
      data.concat(",");
      data.concat(String(pressPSI));
      data.concat(",");
      data.concat(String(MStempC));
      data.concat(",");
      data.concat(String(MStempF));
      data.concat(",");
      data.concat(String(absAltFt));
      data.concat(",");
      OLEDstr.concat("MSft: " + String(absAltFt) + "\n");
      data.concat(String(absAltM));
      data.concat(",");
      data.concat(String(relAltFt));
      data.concat(",");
      data.concat(String(relAltM));
      data.concat(",");
      data.concat(String(vertVelFt));
      data.concat(",");
      data.concat(String(vertVelM));
      data.concat(",");
  }
  
  void BNOdata () {
     data.concat(String(accelerometer[0]));
     data.concat(",");
     data.concat(String(accelerometer[1]));
     data.concat(",");
     data.concat(String(accelerometer[2]));
     data.concat(",");
     data.concat(String(gyroscope[0]));
     data.concat(",");
     data.concat(String(gyroscope[1]));
     data.concat(",");
     data.concat(String(gyroscope[2]));
     data.concat(",");
     data.concat(String(orientation[2]));
     data.concat(",");
     data.concat(String(orientation[1]));
     data.concat(",");
     data.concat(String(orientation[0]));
     data.concat(",");
     data.concat(String(magnetometer[0]));
     data.concat(",");
     data.concat(String(magnetometer[1]));
     data.concat(",");
     data.concat(String(magnetometer[2]));
     data.concat(",");
  }
  


void setup() {

  systemSetup();
}



void loop() {
  loopcounter = (millis() - nowTimeMS) >= loopTime;

  if (loopcounter) {
    nowTimeMS = millis();
    loop_count++;
    systemUpdate();

    // update dipswitch
    if(digitalRead(pin36) && digitalRead(pin33)){
      DATA_RATE = 1.0;
      Serial.println(digitalRead(pin36));
      Serial.println(digitalRead(pin33));
    }else if (!digitalRead(pin36) && digitalRead(pin33)){
      DATA_RATE = 10.0;
      Serial.println(digitalRead(pin36));
      Serial.println(digitalRead(pin33));
    }else if (!digitalRead(pin36) && !digitalRead(pin33)){
      DATA_RATE = 100.0;
      Serial.println(digitalRead(pin36));
      Serial.println(digitalRead(pin33));
    }else if (digitalRead(pin36) && !digitalRead(pin33)){
      DATA_RATE = 25.0;
      Serial.println(digitalRead(pin36));
      Serial.println(digitalRead(pin33));  
    }

    Serial.print("data rate is now ");
    Serial.println(DATA_RATE);

    loopTime = 1000 / DATA_RATE;

    data = "";
    OLEDstr = "";

    // assembling the data srting;
    if (BNO_Header_Indicator == false && MS6511_Header_Indicator == false && PhotoResistor_Header_Indicator == false) {
    data = "";
    OLEDstr = "";
    
    data.concat(HHMMSS);
    data.concat(",");
    data.concat(String(nowTimeMin));
    data.concat(",");
    data.concat(String(nowTimeS));
    data.concat(",");
    data.concat(String(nowTimeMS));
    data.concat(",");
    data.concat(String(freq));
    data.concat(",");
    data.concat(fixTypeGPS);
    data.concat(",");
    data.concat(String(pvtStatus));
    data.concat(",");
    data.concat(String(SIV));
    data.concat(",");
    data.concat(String(gpsMonth));
    data.concat("/");
    data.concat(String(gpsDay));
    data.concat("/");
    data.concat(String(gpsYear));
    data.concat(",");
    data.concat((gpsHour));
    data.concat(":");
    data.concat(String(gpsMinute));
    data.concat(":");
    data.concat(String(gpsSecond));
    data.concat(",");

    char paddedNumber[8]; // Buffer to hold the padded number (7 digits + null terminator)
    data.concat(String(gpsLatInt));
    data.concat(".");
    // Format the number with padded zeros using sprintf()
    sprintf(paddedNumber, "%07ld", gpsLatDec);
    data.concat(String(paddedNumber)); // Pad the number with zeros up to 7 digits
    data.concat(",");
    // OLEDstr.concat("Lat: " + String(gpsLatInt) + "." + String(paddedNumber) + "\n");

    data.concat(String(gpsLonInt)); 
    data.concat(".");
    // Format the number with padded zeros using sprintf()
    sprintf(paddedNumber, "%07ld", gpsLonDec);
    data.concat(String(paddedNumber)); // Pad the number with zeros up to 7 digits
    data.concat(",");
    //OLEDstr.concat("Lon: " + String(gpsLonInt) + "." + String(paddedNumber) + "\n");

    data.concat(String(gpsAltFt));
    data.concat(",");
    OLEDstr.concat("GPSft: " + String(gpsAltFt) + "\n");
    data.concat(String(gpsAltM));
    data.concat(",");
    data.concat(String(gpsHorizAcc));
    data.concat(",");
    data.concat(String(gpsVertAcc));
    data.concat(",");
    data.concat(String(gpsVertVelFt));
    data.concat(",");
    data.concat(String(gpsVertVelM));
    data.concat(",");
    data.concat(String(ecefStatus));
    data.concat(",");
    data.concat(String(ecefX));
    data.concat(",");
    data.concat(String(ecefY)); 
    data.concat(",");
    data.concat(String(ecefZ));
    data.concat(","); 
    data.concat(String(velocityNED[0]));
    data.concat(",");
    data.concat(String(velocityNED[1])); 
    data.concat(",");
    data.concat(String(velocityNED[2]));
    data.concat(","); 
    data.concat(String(gpsGndSpeed));
    data.concat(",");
    data.concat(String(gpsHeading));
    data.concat(",");
    data.concat(String(gpsPDOP));
    data.concat(",");
    
    /*
    //Thermistor Data 
    data.concat(String(outTempF));
    data.concat(",");
    data.concat(String(outTempC));
    data.concat(",");
    data.concat(String(outTempF2)); //Second Thermistor
    data.concat(",");
    data.concat(String(outTempC2));
    data.concat(",");
    data.concat(String(inTempF));
    data.concat(",");
    data.concat(String(inTempC));
    data.concat(",");
    */

    //Photoresistor Data 
    data.concat(analogRead(analogPin));
    data.concat(",");

    //MS5611 Data 
    data.concat(String(pressPa));
    data.concat(",");
    data.concat(String(presskPa));
    data.concat(",");
    data.concat(String(pressATM));
    data.concat(",");
    data.concat(String(pressPSI));
    data.concat(",");
    data.concat(String(MStempC));
    data.concat(",");
    data.concat(String(MStempF));
    data.concat(",");
    data.concat(String(absAltFt));
    data.concat(",");
    OLEDstr.concat("MSft: " + String(absAltFt) + "\n");
    data.concat(String(absAltM));
    data.concat(",");
    data.concat(String(relAltFt));
    data.concat(",");
    data.concat(String(relAltM));
    data.concat(",");
    data.concat(String(vertVelFt));
    data.concat(",");
    data.concat(String(vertVelM));
    data.concat(",");

    //BNO data
    data.concat(String(accelerometer[0]));
    data.concat(",");
    data.concat(String(accelerometer[1]));
    data.concat(",");
    data.concat(String(accelerometer[2]));
    data.concat(",");
    data.concat(String(gyroscope[0]));
    data.concat(",");
    data.concat(String(gyroscope[1]));
    data.concat(",");
    data.concat(String(gyroscope[2]));
    data.concat(",");
    data.concat(String(orientation[2]));
    data.concat(",");
    data.concat(String(orientation[1]));
    data.concat(",");
    data.concat(String(orientation[0]));
    data.concat(",");
    data.concat(String(magnetometer[0]));
    data.concat(",");
    data.concat(String(magnetometer[1]));
    data.concat(",");
    data.concat(String(magnetometer[2]));
    data.concat(",");
    }
    
    /*
    Light Sensor Data 
    data.concat(String(vemlLux));
    data.concat(",");
    data.concat(String(vemlWht));
    data.concat(",");
    data.concat(String(vemlALS));
    data.concat(",");
    */

    //Read BNO Data Only 
    if (BNO_Header_Indicator == true) {
     BNOdata();
     OLEDstr.concat ("BNO Data Only");
    }

    //Read MS5611 data only 
    if (MS6511_Header_Indicator == true) {
      ms5611data();
      OLEDstr.concat ("MS5611 Data Only");
    }

    if (PhotoResistor_Header_Indicator == true) {
      data.concat(analogRead(analogPin));
      data.concat(",");
    }

    /*
      data form additional sensors
    */

    Serial.println(data);
    //SDstatus = logData(data, dataFilename, dataFileLetter);
    
    SDstatus = logData(data);

    if (!SDstatus) {      
      digitalWrite(ERR_LED_PIN, HIGH);
      Serial.println("SD failed!");
    }

    OLEDstr.concat("L: " + String(analogRead(analogPin)) + "Sats: " + String(SIV) + "   Hz: " + String(freq) + "\n"); //Pressure and Light sensor data 
    //OLEDstr.concat("Ext: " + String(outTempF) + " F\nInt: " + String(inTempF) + " F\nMS: " + String(MStempF) + " F");
    
    // Reduce OLED update frequency if keeping oled attacthed
    /*
    static unsigned long lastOLEDupdate = 0;
    if(nowTimeMS - lastOLEDupdate > 500) { // Only update OLED every 500ms
      OLED.update(OLEDstr);
      lastOLEDupdate = nowTimeMS;
    }
    */
    OLED.update(OLEDstr);

    Serial.println("Hz: " + String(freq));
   

    prevTime = nowTimeMS;
  }
}

