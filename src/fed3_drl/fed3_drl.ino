
#include "FED3_CustomLogger.hpp"

// Uncomment this for seeing values and for enabling debug mode
#define DEBUG

#if defined(DEBUG) 
  #define DEBUG_MODE 1
#else
  #define DEBUG_MODE 0
#endif

// Modify these values to change behavior. 
// (Please keep it so that way it all stays in within an interval, this is because of my mod arithmetic)
unsigned long ledStartSecond = 50; // seconds
unsigned long ledDuration = 15; // seconds, if = 60 then the lights stay on for the whole time. 

unsigned long initialMillis;
bool alreadyFed = false;

void setup() {
  // put your setup code here, to run once:
  fed3.begin();

  initialMillis = millis();

  logBetterHeader();

  if (DEBUG_MODE) {
    Serial.begin(9600);
  }

  fed3.disableSleep();
}

void loop() {
  
  fed3.run();
  
  unsigned long elapsed = (fed3.currentSecond - ledStartSecond + 60) % 60;

  if (elapsed == ledDuration) alreadyFed = false;

  if (!alreadyFed && elapsed < ledDuration) {
    fed3.pixelsOn(0, 0, 10, 0);

    if (fed3.Left) {
      fed3.Feed(logBetter, &initialMillis, true);
      // logLeftPokeBetter(&initialMillis, true);
      alreadyFed = true;
    }

    if (fed3.Right) {
      logRightPokeBetter(&initialMillis, false);
    }

  } else {
    fed3.pixelsOff();

    if (fed3.Left)  {
      logLeftPokeBetter(&initialMillis, false);
      alreadyFed = true; // stop allowing reward for cycle if rat tries to feed before time interval
    }

    if (fed3.Right) {
      logRightPokeBetter(&initialMillis, false);
      alreadyFed = true; // stop allowing reward for cycle if rat tries to feed before time interval
    }
      
  }

  if (DEBUG_MODE) {
    Serial.print("fed3.currentSecond: ");
    Serial.println(fed3.currentSecond);

    Serial.print("alreadyFed: ");
    Serial.println(alreadyFed);

    Serial.print("elapsed: ");
    Serial.println(elapsed);

    Serial.println();
  }
  
  // while (fed3.currentSecond >= ledStartSecond && fed3.currentSecond <= (ledStartSecond + ledDuration)) {
    
  //   if (fed3.Left) {
  //     if (!canFeed) {
  //       canFeed = true;
  //       fed3.Feed();

  //     }
  //     logLeftPokeBetter();
  //     logBetter();
  //   }

  //   if (fed3.Right) {
  //     logRightPokeBetter();
  //     logBetter();
  //   }
  // }

  // canFeed = false;

  // if (canFeedNow == false && fed3.currentSecond >= next_time_stamp) {
  //   canFeedNow = true;
  // }

  // if (canFeedNow) {
  //   // fed3.disableSleep();
  //   if (fed3.currentSecond > next_feed_stamp) {
  //     canFeedNow = false;
  //     fed3.pixelsOff();
  //   } else {
  //     // fed3.pixelsOn(0,0,10,0);
  //     // delay(1000);
  //     fed3.ConditionedStimulus(brightLEDTime * 1000);
  //     noTone(BUZZER);
  //   }
  // }

  // if (fed3.Right) {
  //   logRightPokeBetter();
  //   logBetter();
  // }

  // if (fed3.Left) {
  //   if (canFeedNow) {
  //     canFeedNow = false;
  //     fed3.pixelsOff();
  //     fed3.Feed();
  //   }
  //   logLeftPokeBetter();
  //   logBetter();
  // }

  // if (DEBUG_MODE) {
  //   Serial.print("initialTime:");
  //   Serial.println(initialTime);

  //   Serial.print("next_time_stamp: ");
  //   Serial.println(next_time_stamp);

  //   Serial.print("next_feed_stamp: ");
  //   Serial.println(next_feed_stamp);
    
  //   Serial.print("canFeedNow: ");
  //   Serial.println(canFeedNow);

  //   Serial.print("fed3.currentSecond: ");
  //   Serial.println(fed3.currentSecond);

  //   Serial.println();
  // }
}
