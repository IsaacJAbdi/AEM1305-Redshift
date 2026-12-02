/*
_____________________________________________________________
Code for SPI SD card reader for Pi Pico W
Code by: Radhakrishna Vojjala
Modified by Andrew Schmit
Date of last modification: 9/21/2025
_____________________________________________________________
This file contains the Setup and Update functions for any SPI SD card reader.
*/

// SD setup Function

bool SDsetup(char *dataFile, byte const &N1, byte const &N2, byte const &N3, byte const &Letter) {

  pinMode(BUILTIN_SDCARD, OUTPUT);

  if (!SD.begin(BUILTIN_SDCARD)) {
    SDstatus = false;
    Serial.println("SD failed! Trying again...");
    OLED.update("SD failed!\nTrying again...", true);

    for (int i = 0; i < 10; i++) {
      if (SD.begin(BUILTIN_SDCARD)) {
        SDstatus = true;
        break;
      }
    }

    if (!SDstatus) {
      Serial.println("SD failed! Check wiring and SD.");
      OLED.update("SD failed!\nCheck wiring and SD.", true);
      digitalWrite(ERR_LED_PIN, HIGH);
      delay(500);
      digitalWrite(ERR_LED_PIN, LOW);
      sd = false;
      return SDstatus;   // no point continuing if the card never came up
    }
  } else {
    SDstatus = true;
  }

  // Reset before searching -- this flag is what we check at the end
  SDfull = true;

  // 'int' so the counter can actually reach 999 without wrapping
  // (byte/uint8_t wraps at 255, which caused the repeated-open bug).
  for (int i = 0; i < 1000; i++) {

    dataFile[N1] = '0' + i / 100;
    dataFile[N2] = '0' + (i % 100) / 10;
    dataFile[N3] = '0' + i % 10;

    char fileA[strlen(dataFile) + 1];
    char fileB[strlen(dataFile) + 1];

    strcpy(fileA, dataFile);
    fileA[Letter] = 'A';

    strcpy(fileB, dataFile);
    fileB[Letter] = 'B';

    // Only treat this number as "free" if BOTH the A and B files are free,
    // so an orphaned leftover B file from a previous run can't cause a
    // number to be skipped or only half-created.
    bool aExists = SD.exists(fileA);
    bool bExists = SD.exists(fileB);

    if (!aExists && !bExists) {

      // Open both files ONCE here and keep them open for the whole flight.
      // logData() writes+flushes instead of open/close every call, which
      // is what was causing the repeated-open / failed-logging behavior
      // at higher DATA_RATE settings.
      dataLogA = SD.open(fileA, FILE_WRITE);
      dataLogB = SD.open(fileB, FILE_WRITE);

      if (!dataLogA || !dataLogB) {
        Serial.println("SD failed to open persistent file handles.");
        OLED.update("SD open\nfailed.", true);
        digitalWrite(ERR_LED_PIN, HIGH);
        delay(500);
        digitalWrite(ERR_LED_PIN, LOW);
        SDstatus = false;
        sd = false;
        return SDstatus;
      }

      Serial.println("SD works, logging to: " + String(fileA));
      OLED.update("SD works,\nlogging to:\n" + String(fileA), true);

      Serial.println("SD works, logging to: " + String(fileB));
      OLED.update("SD works,\nlogging to:\n" + String(fileB), true);

      SDfull = false;
      break;
    }
  }

  if (SDfull) {
    Serial.println("Not enough file names, Clear SD.");
    OLED.update("Not enough file\nnames, Clear SD.", true);
    SDstatus = false;
    sd = false;   // FIX: this branch previously left `sd` true, so the
                  // ERR_LED check in systemUpdate() never caught this case.
  }

  return SDstatus;
}

// SD logging Function
// Writes to the two persistent file handles opened in SDsetup() and
// flushes instead of closing, avoiding a full open/close cycle every call.

bool logData(String const &Data) {

  if (!dataLogA || !dataLogB) {
    return false;
  }

  dataLogA.println(Data);
  dataLogA.flush();

  dataLogB.println(Data);
  dataLogB.flush();

  return true;
}

// Optional: call this on a clean shutdown / recovery event to close
// the files properly instead of relying only on flush().

void SDshutdown() {
  if (dataLogA) dataLogA.close();
  if (dataLogB) dataLogB.close();
}
