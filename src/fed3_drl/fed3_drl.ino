
#include "FED3_CustomLogger.hpp"

// Uncomment this for seeing values and for enabling debug mode
// #define DEBUG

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
      // feed here uses a different function (method overloading)
      // that will also log the poke as well
      fed3.Feed(logBetter, &initialMillis, true); // this needs to be updated
      alreadyFed = true; // don't allow repoking if mouse / rat gets the reward already
    }

    if (fed3.Right) {
      logPokeBetter(&initialMillis, false, false);
      alreadyFed = true; // getting the wrong poke results in no food and also the interval for feeding failing
    }

  } else {
    fed3.pixelsOff();

    if (fed3.Left)  {
      logPokeBetter(&initialMillis, false, true);
      alreadyFed = true; // stop allowing reward for cycle if rat tries to feed before time interval
    }

    if (fed3.Right) {
      logPokeBetter(&initialMillis, false, false);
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
}
