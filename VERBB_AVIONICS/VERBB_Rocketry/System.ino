/*
_____________________________________________________________
Code for the entire system of the Teensy 4.1
Code by: Radhakrishna Vojjala
Changed by: Lydia Nyambane
Date of last modification: 11/9/2026
_____________________________________________________________
This file contains the Setup and Update functions for the entire system. The code is meant to be called in setup() and loop().
*/

// System wide setup function.

void systemSetup() {

  Serial.begin(SERIAL_BAUD);

  Wire.begin(); // default I2C clock
  Wire1.begin(); // default I2C1 clock
  Wire1.setSCL(I2C_1_SCL);
  Wire1.setSDA(I2C_1_SDA);
  Wire2.begin(); // default I2C2 clock
  Wire2.setSCL(I2C_2_SCL);
  Wire2.setSDA(I2C_2_SDA);
  Wire2.setClock(400000);

  spiPort.begin();// begin SPI port


  OLED.begin();
  OLED.update("Init...", true);


  Serial.println("Initialising....");
  pinMode(ERR_LED_PIN, OUTPUT); // red LED
  pinMode(LOOP_LED_PIN, OUTPUT); // yellow LED
  pinMode(LOOP_ERR_LED_PIN, OUTPUT);// red LED
  pinMode(pin33, INPUT);
  pinMode(pin36, INPUT);

  // LED test
  digitalWrite(ERR_LED_PIN, HIGH);
  delay(100);
  digitalWrite(LOOP_LED_PIN, HIGH);
  delay(100);
  digitalWrite(LOOP_ERR_LED_PIN, HIGH);
  delay(100);
  digitalWrite(ERR_LED_PIN, LOW);
  delay(100);
  digitalWrite(LOOP_LED_PIN, LOW);
  delay(100);
  digitalWrite(LOOP_ERR_LED_PIN, LOW);
  delay(100);

  if (bno.begin()){
    Serial.println("BNO Online!");
    OLED.update("BNO \nOnline!", true);
    BNO = true;
    
  }
  else {
    Serial.println("BNO Offline! Check wiring.");
    OLED.update("BNO \nOffline!\nCheck \nwiring.", true);
    digitalWrite(ERR_LED_PIN, HIGH);
    delay(500);
    digitalWrite(ERR_LED_PIN, LOW);
  }


  if (MSsetup()){
    Serial.println("MS5611 Online!");
    OLED.update("MS5611 \nOnline!", true);
    PRESSURE = true;
  }
  else {
    Serial.println("MS5611 Offline! Check wiring.");
    OLED.update("MS5611 \nOffline!\nCheck \nwiring.", true);
    digitalWrite(ERR_LED_PIN, HIGH);
    delay(500);
    digitalWrite(ERR_LED_PIN, LOW);
  }

  //inStatus = inTher.begin(10);
  //outStatus = outTher.begin(10);
  //outStatus2 = outTher2.begin(10);
  /*
  if (inStatus){
    Serial.println("Internal Thermistor Online!");
    printOLED("Internal Thermistor\nOnline!", true);
  }
  else {
    Serial.println("Internal Thermistor Offline. Check wiring.");
    printOLED("Internal Thermistor\nOffline.\nCheck wiring.", true);
    digitalWrite(ERR_LED_PIN, HIGH);
    delay(500);
    digitalWrite(ERR_LED_PIN, LOW);
  }
  */

  /*
  // First Thermistor
  if (outStatus){
    Serial.println("External Thermistor1 Online!");
    OLED.update("External Thermistor\nOnline!", true);
  }
  else {
    Serial.println("External Thermistor1 Offline. Check wiring.");
    OLED.update("External Thermistor\nOffline.\nCheck wiring.", true);
    digitalWrite(ERR_LED_PIN, HIGH);
    delay(500);
    digitalWrite(ERR_LED_PIN, LOW);
  }
  //Second Thermistor
  if (outStatus2){
    Serial.println("External Thermistor2 Online!");
    OLED.update("External Thermistor\nOnline!", true);
  }
  else {
    Serial.println("External Thermistor2 Offline. Check wiring.");
    OLED.update("External Thermistor\nOffline.\nCheck wiring.", true);
    digitalWrite(ERR_LED_PIN, HIGH);
    delay(500);
    digitalWrite(ERR_LED_PIN, LOW);
  }
  */

  GPSsetup();

  /*
     Add setup code for additional sensors here
  */
  /**
  if (veml.begin()){
    Serial.println("VEML 7700 Online!");
    veml.setGain(VEML7700_GAIN_1_8);
    veml.setIntegrationTime(VEML7700_IT_25MS);
    veml.interruptEnable(false);
  }
  else {
    Serial.println("VEML 7700 Offline! Check wiring.");
    digitalWrite(ERR_LED_PIN, HIGH);
    delay(500);
    digitalWrite(ERR_LED_PIN, LOW);
    hasError = true;
  } 
  */

  if (BNO_Header_Indicator == true && MS6511_Header_Indicator == false && PhotoResistor_Header_Indicator == false) {
  header = "Accel(x),Accel(y),Accel(z),Deg/S(x),Deg/S(y),Deg/S(z),Ori(x),Ori(y),Ori(z),Mag_T(x),Mag_T(y),Mag_T(z)"; //BNO Data
  }
  else if (BNO_Header_Indicator == false && MS6511_Header_Indicator == true && PhotoResistor_Header_Indicator == false) {
  header = "Pa,kPa,ATM,PSI,MSTemp(C),MSTemp(F),Alt SL Ft,Alt SL M,Alt Rel Ft,Alt Rel M,VertVel(ft/s),VertVel(m/s)"; //MS5611 Data 
  }
  else if (BNO_Header_Indicator == false && MS6511_Header_Indicator == false && PhotoResistor_Header_Indicator == false) { //All data
  header = "hh:mm:ss,T(min),T(s),T(ms),Hz,Fix Type,PVT,Sats,Date,Time,Lat,Lon,Alt(Ft),Alt(M),HorizAccuracy(MM),VertAccuracy(MM),VertVel(Ft/S),VertVel(M/S),ECEFstat,ECEFX(M),ECEFY(M),ECEFZ(M),NedVelNorth(M/S),NedVelEast(M/S),NedVelDown(M/S),GndSpd(M/S),Head(Deg),PDOP,Photoresistor,Pa,kPa,ATM,PSI,MSTemp(C),MSTemp(F),Alt SL Ft,Alt SL M,Alt Rel Ft,Alt Rel M,VertVel(ft/s),VertVel(m/s),Accel(x),Accel(y),Accel(z),Deg/S(x),Deg/S(y),Deg/S(z),Ori(x),Ori(y),Ori(z),Mag_T(x),Mag_T(y),Mag_T(z),Version: " + String(VERSION);
  }
  else if (BNO_Header_Indicator == false && MS6511_Header_Indicator == false && PhotoResistor_Header_Indicator == true) { //Photo resistor data
  header = "Photoreistor";
  }
  else {
  header = "ERROR: more than one data mode set to true";
  Serial.println("WARNING: more than one data mode flag is true!");
  }


  SDsetup(dataFilename, dataFileN1, dataFileN2, dataFileN3, dataFileLetter);
  logData(header);

  Serial.println("Setup Finished");
  OLED.update("Setup \nFinished", true);
  Serial.println(header);

 
}

// System wide update function. Updates all sensors.

void systemUpdate(){

  // updating timers

  nowTimeMS = millis();
  
  if (loop_count % 200 == 0) {
    digitalWrite(LOOP_LED_PIN, HIGH); //Flashes when collecting data 
  } else {
    digitalWrite(LOOP_LED_PIN, LOW);
  }

  nowTimeS = nowTimeMS / 1000.0;
  nowTimeMin = nowTimeS / 60;
  freq = 1.0/((nowTimeMS-prevTime)/1000.0);
  HHMMSS = timeToHhmmss(nowTimeMS);

  SDstatus = logData(data);

    if (!SDstatus) {      
      digitalWrite(ERR_LED_PIN, HIGH);
      Serial.println("SD failed!");
    }

  
  //solid LED1 if a board does not setup
  if(!BNO || !PRESSURE || !gps || !sd){
    digitalWrite(ERR_LED_PIN, HIGH);
  }else{
    digitalWrite(ERR_LED_PIN, LOW);
  }

  //solid LED3 if sensor gets unplugged
  if(!BNOupdate() || GPSupdate() || !MSupdate()){
    digitalWrite(LOOP_ERR_LED_PIN, HIGH);
    
    //check to see which are updating, should all print 0;
    Serial.println(!BNOupdate());
    Serial.println(GPSupdate());
    Serial.println(!MSupdate());
  }else{
    digitalWrite(LOOP_ERR_LED_PIN, LOW);
  }
  

  // updating other sensors
 
  //if(usingLSM) LSMupdate();


  /*
  inTher.update();
  inTempF = inTher.getTempF();
  inTempC = inTher.getTempC();
  */

  /* Thermistor Code
  outTher.update();
  outTempF = outTher.getTempF();
  outTempC = outTher.getTempC();

  outTher2.update();
  outTempF2 = outTher2.getTempF();
  outTempC2 = outTher2.getTempC();
  */


  /*
    Addtional sensor update code here.
  */
  
  /*
  vemlLux = veml.readLux();
  vemlALS = veml.readALS();
  vemlWht = veml.readWhite();
  */
  digitalWrite(LOOP_LED_PIN, LOW);
}

// Function to convert timer to HHMMSS format 

String timeToHhmmss(int milli) {

  int timerS = milli / 1000;
  int hours = timerS / 3600;
  int hoursRem = timerS % 3600;
  int mins = hoursRem / 60;
  int secs = hoursRem % 60;
  char timeStr[20];
  sprintf(timeStr, "%02d:%02d:%02d", hours, mins, secs);
  return String(timeStr);
}