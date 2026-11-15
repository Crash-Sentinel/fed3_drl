
#include <FED3.h>

static const String sketch = "DRL";
FED3 fed3 (sketch); 

const unsigned long behaviorWaitTime = 20; 

unsigned long initialTime; 
unsigned long next_time_stamp; 

bool canFeedNow;

void setup() {
  // put your setup code here, to run once:
  fed3.begin();

  fed3.disableSleep();
  
  initialTime = fed3.currentSecond;
  next_time_stamp = (initialTime + behaviorWaitTime) % 60;
  canFeedNow = false;
}

void loop() {
  
  if (canFeedNow == false && fed3.currentSecond > next_time_stamp) {
    canFeedNow = true;
  }

  if (canFeedNow) {
    fed3.pixelsOn(0,0,10,0);
  }

  if (fed3.Right) {
    fed3.logRightPoke();
  }

  if (fed3.Left) {
    fed3.logLeftPoke();
    if (canFeedNow) {
      fed3.Feed();
      canFeedNow = false;
      fed3.logdata();
      fed3.pixelsOff();
    }
  }

  fed3.run();
}
