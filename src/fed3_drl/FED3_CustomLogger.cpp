
#include "FED3_CustomLogger.hpp"

#define ARB_CONSTANT 0x01

static const String name = "DRL";

FED3 fed3 (name);
DateTime now;
DateTime lastRecorded = DateTime(ARB_CONSTANT);

File logBetterFile;

void logPokeBetter(unsigned long *initialMillis, bool isFedPoke, bool isLeftFirst) {
  if (fed3.PelletAvailable == false) {
    unsigned long startMillis = millis();

    fed3.leftPokeTime = startMillis;
    fed3.rightPokeTime = startMillis;

    fed3.leftInterval = 0.0;
    fed3.rightInterval = 0.0;

    bool finishedLeft = false;
    bool finishedRight = false;
    bool bothActivated = false;

    while (digitalRead(LEFT_POKE) == LOW || digitalRead(RIGHT_POKE) == LOW) {
      if (digitalRead(LEFT_POKE) == LOW && digitalRead(RIGHT_POKE) == LOW) bothActivated = true;
      
      if (finishedLeft == false || digitalRead(LEFT_POKE) == HIGH) {
        unsigned long tempMillis = millis();
        fed3.leftInterval = (tempMillis - fed3.leftPokeTime > INT_MAX) ? INT_MAX : tempMillis - fed3.leftPokeTime;
        fed3.LeftCount ++;
        finishedLeft = true;
      }

      if (finishedRight == false || digitalRead(RIGHT_POKE) == HIGH) {
        unsigned long tempMillis = millis();
        fed3.rightInterval = (tempMillis - fed3.rightPokeTime > INT_MAX) ? INT_MAX : tempMillis - fed3.rightPokeTime; 
        fed3.RightCount ++;
        finishedRight = true;
      }
    }

    if (bothActivated) {
      fed3.Event = "DualPoke";
    } else if (isLeftFirst) {
      fed3.Event = "Left";

      if (fed3.leftInterval < fed3.minPokeTime) {
        fed3.Event = "ShortLeft";
      }
    } else {
      fed3.Event = "Right";

      if (fed3.rightInterval < fed3.minPokeTime) {
        fed3.Event = "ShortRight";
      }
    }
  } 

  fed3.UpdateDisplay();

  if (fed3.leftInterval == 0.0) {
    fed3.DisplayRightInt();
  } else if (fed3.rightInterval == 0.0) {
    fed3.DisplayLeftInt();
  } else {
    fed3.DisplayLeftInt();
    fed3.DisplayRightInt();
  }
  
  logBetter(initialMillis, isFedPoke);
  fed3.Left = false;
  fed3.Right = false;

}

// void logLeftPokeBetter(unsigned long *initialMillis, bool isFedPoke){
//   if (fed3.PelletAvailable == false){
//     fed3.leftPokeTime = millis();
//     fed3.LeftCount ++;
//     fed3.leftInterval = 0.0;
//     while (digitalRead (LEFT_POKE) == LOW) {}  //Hang here until poke is clear

//     // clamping leftInterval
//     unsigned long tempMillis = millis();
//     fed3.leftInterval = (tempMillis-fed3.leftPokeTime > INT_MAX) ? INT_MAX : tempMillis-fed3.leftPokeTime;

//     fed3.UpdateDisplay();
//     fed3.DisplayLeftInt();
//     if (fed3.leftInterval < fed3.minPokeTime) {
//       fed3.Event = "LeftShort";
//     }
//     else{
//       fed3.Event = "Left";
//     }

//     // this might be a bad idea, especially if the mice / rats like poking both holes the machine
//     // fed3.rightInterval = 0.0;

//     logBetter(initialMillis, isFedPoke);
//     fed3.Left = false;
//   }
// }

// void logRightPokeBetter(unsigned long *initialMillis, bool isFedPoke){
//   if (fed3.PelletAvailable == false){
//     fed3.rightPokeTime = millis();
//     fed3.RightCount ++;
//     fed3.rightInterval = 0.0;
//     while (digitalRead (RIGHT_POKE) == LOW) {} //Hang here until poke is clear
    
//     // clamping rightInterval
//     unsigned long tempMillis = millis();
//     fed3.rightInterval = (temp-fed3.rightPokeTime > INT_MAX) ? INT_MAX : temp-fed3.rightPokeTime;
    
//     fed3.UpdateDisplay();
//     fed3.DisplayRightInt();
//     if (fed3.rightInterval < fed3.minPokeTime) {
//       fed3.Event = "RightShort";
//     }
//     else{
//       fed3.Event = "Right";
//     }

//     // this might be a bad idea, especially if the mice / rats like poking both holes the machine
//     // fed3.leftInterval = 0.0;

//     logBetter(initialMillis, isFedPoke);
//     fed3.Right = false; 
//   }
// }

void logBetterHeader() {
  if (!fed3.SD.exists(filename + ".csv")) {
    File logBetterFile = fed3.SD.open((filename + ".csv"), FILE_WRITE);

    logBetterFile.print("Date");
    logBetterFile.print(",");
    
    logBetterFile.print("Time");
    logBetterFile.print(",");
    logBetterFile.print("Event");
    logBetterFile.print(",");
    logBetterFile.print("Time Elapsed (seconds)");
    logBetterFile.print(",");
    logBetterFile.print("Time Elapsed (ms)");
    logBetterFile.print(",");
    logBetterFile.print("Current Session");
    logBetterFile.print(",");
    logBetterFile.print("Right Poke Interval (ms how long rat stuck nose)");
    logBetterFile.print(",");
    logBetterFile.print("Left Poke Interval (ms how long rat stuck nose)");
    logBetterFile.print(",");

    logBetterFile.print("Retrival Interval (ms)");
    logBetterFile.print(",");

    logBetterFile.print("\n");

    logBetterFile.flush();
    logBetterFile.close(); 

  }
}

void logBetter(unsigned long *initialMillis, bool isFedPoke) {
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

  // Logging event
  logBetterFile.print(fed3.Event);
  logBetterFile.print(",");

  // Create a new interval after about 1 hour of inactivity
  if (now.hour() >= lastRecorded.hour() + 1) {   
    // name has the same value here that sessiontype has in the actual file
    currentSessionIndex++;
    currentTrial = 0;
    lastRecorded = DateTime(ARB_CONSTANT);
    *initialMillis = millis();
  }

  // logging the last interval (gives the seconds that have passed from last trial, gives 0 if this is the first trial)
  if (lastRecorded.unixtime() == DateTime(ARB_CONSTANT).unixtime()) {
    logBetterFile.print(0);
  } else {
    logBetterFile.print((now - lastRecorded).seconds());
  }
  lastRecorded = now;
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

  logBetterFile.print(",");
  if (isFedPoke) {
    logBetterFile.print(fed3.retInterval);
  } else {
    logBetterFile.print("0");
  }
  
  currentTrial++;

  logBetterFile.print("\n");
  logBetterFile.flush();
  logBetterFile.close();
}
