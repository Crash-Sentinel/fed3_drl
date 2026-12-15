
#include "FED3_CustomLogger.hpp"

#define ARB_CONSTANT 0x01

static const String name = "DRL";

FED3 fed3 (name);
DateTime now;
DateTime lastRecorded = DateTime(ARB_CONSTANT);

File logBetterFile;

void logLeftPokeBetter(unsigned long *initialMillis){
  if (fed3.PelletAvailable == false){
    fed3.leftPokeTime = millis();
    fed3.LeftCount ++;
    fed3.leftInterval = 0.0;
    while (digitalRead (LEFT_POKE) == LOW) {}  //Hang here until poke is clear
    fed3.leftInterval = (millis()-fed3.leftPokeTime);
    fed3.UpdateDisplay();
    fed3.DisplayLeftInt();
    if (fed3.leftInterval < fed3.minPokeTime) {
      fed3.Event = "LeftShort";
    }
    else{
      fed3.Event = "Left";
    }

    // this might be a bad idea, especially if the mice / rats like poking both holes the machine
    // fed3.rightInterval = 0.0;

    logBetter(initialMillis);
    fed3.Left = false;
  }
}

void logRightPokeBetter(unsigned long *initialMillis){
  if (fed3.PelletAvailable == false){
    fed3.rightPokeTime = millis();
    fed3.RightCount ++;
    fed3.rightInterval = 0.0;
    while (digitalRead (RIGHT_POKE) == LOW) {} //Hang here until poke is clear
    fed3.rightInterval = (millis()-fed3.rightPokeTime);
    fed3.UpdateDisplay();
    fed3.DisplayRightInt();
    if (fed3.rightInterval < fed3.minPokeTime) {
      fed3.Event = "RightShort";
    }
    else{
      fed3.Event = "Right";
    }

    // this might be a bad idea, especially if the mice / rats like poking both holes the machine
    // fed3.leftInterval = 0.0;

    logBetter(initialMillis);
    fed3.Right = false; 
  }
}

void logBetterHeader() {
  if (!fed3.SD.exists(filename + ".csv")) {
    File logBetterFile = fed3.SD.open((filename + ".csv"), FILE_WRITE);

    logBetterFile.print("Date");
    logBetterFile.print(",");
    
    logBetterFile.print("Time");
    logBetterFile.print(",");
    logBetterFile.print("Time Elapsed (seconds)");
    logBetterFile.print(",");
    logBetterFile.print("Time Elapsed (ms)");
    logBetterFile.print(",");
    logBetterFile.print("Current Session");
    logBetterFile.print(",");
    logBetterFile.print("Right Poke Interval (ms; how long rat stuck nose)");
    logBetterFile.print(",");
    logBetterFile.print("Left Poke Interval (ms; how long rat stuck nose)");
    logBetterFile.print(",");

    logBetterFile.print("\n");

    logBetterFile.flush();
    logBetterFile.close(); 

  }
}

void logBetter(unsigned long *initialMillis) {
  File logBetterFile = fed3.SD.open((filename + ".csv"), FILE_WRITE);
  now = fed3.getRTC().now();
  
  // Logging Date:
  logBetterFile.print(now.month());
  logBetterFile.print("/");
  logBetterFile.print(now.day());
  logBetterFile.print("/");
  logBetterFile.print(now.year());
  
  logBetterFile.print(","); // Separate columns
  
  // Logging Time
  logBetterFile.print(now.hour());
  logBetterFile.print(":");
  if (now.minute() < 10)
    logBetterFile.print("0");      // Trick to add leading zero for formatting
  logBetterFile.print(now.minute());
  logBetterFile.print(":");
  if (now.second() < 10)
    logBetterFile.print("0");      // Trick to add leading zero for formatting
  logBetterFile.print(now.second());
  logBetterFile.print(",");

  // Create a new interval after about 3 hours of inactivity
  if (now.hour() >= lastRecorded.hour() + 3) {   
    // name has the same value here that sessiontype has in the actual file
    currentSessionIndex++;
    currentTrial = 0;
    *initialMillis = millis();
  }

  // logging the last interval (gives the seconds that have passed from last trial, gives 0 if this is the first trial)
  if (lastRecorded.unixtime() == DateTime(ARB_CONSTANT).unixtime()) {
    logBetterFile.print(0);
    lastRecorded = now;
  } else {
    logBetterFile.print((now - lastRecorded).seconds());
  }
  logBetterFile.print(",");

  // Logging Time in millisecond (difference of what the current millisecond is from the first experiment running)
  logBetterFile.print(millis() - *initialMillis);
  logBetterFile.print(",");

  
  // Log said interval or still say that it is the same session
  logBetterFile.print(name + "_" + currentSessionIndex + "_" + currentTrial);

  // Logging right poke interval
  logBetterFile.print(",");
  logBetterFile.print(fed3.rightInterval);

  // Logging left poke interval
  logBetterFile.print(",");
  logBetterFile.print(fed3.leftInterval);

  lastRecorded = now;
  currentTrial++;

  logBetterFile.print("\n");
  logBetterFile.flush();
  logBetterFile.close();
}