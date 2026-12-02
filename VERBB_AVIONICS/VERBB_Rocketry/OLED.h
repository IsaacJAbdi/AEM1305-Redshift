/************************************************
      MnSGC Ballooning PTERODACTYL Sketch
      Created by: Ashton Posey
      Modified by: Andrew Schmit
      Date: 9/21/2025
************************************************/
//Purpose: Class to control an OLED display

#define PIN_RESET 9
#define DC_JUMPER 1

#define SW 64
#define SH 48

MicroOLED oled(PIN_RESET, DC_JUMPER);    // I2C declaration

unsigned long waitTime = 2000; // time to hold the message

/************************************************************************************************************************************************
OLED Class Definition
************************************************************************************************************************************************/
class OLED{
  public:
    void begin();
    void update(String disp); // single argument
    void update(String disp, bool wait);  
    //void scroll(String msg, int delayTime = 200); //default 200ms per scroll
    void scroll(String msg, int delayTime = 500);  // scroll with half-second pause

  private:
    int _pin1;
    int _pin2;
};

/************************************************************************************************************************************************
OLED Member Defenition
************************************************************************************************************************************************/
void OLED::begin(){ // this initializes the OLED
  //Wire.begin();
  oled.begin();
  oled.clear(ALL); // Clear the display's internal memory
  oled.display();  // Display what's in the buffer (splashscreen)
  oled.clear(PAGE); // Clear the buffer.

  randomSeed(analogRead(A0) + analogRead(A1));
  
}

void OLED::update(String disp) {
  oled.clear(PAGE);
  oled.setFontType(0);
  oled.setCursor(0, 0);
  oled.println(disp);
  oled.display();
}

void OLED::update(String disp, bool wait) {
  oled.clear(PAGE);
  oled.setFontType(0);
  oled.setCursor(0, 0);
  oled.println(disp);
  oled.display();
  if (wait) {
    delay(waitTime);   // pause to show setup/status messages
  }
}

