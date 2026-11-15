/**
 * @file fed3_drl_commented.ino
 * @author Bennett Miller
 * @brief Differential Reinforcement of Low Rates Script for the FED3 device by KravitzLabs.
 * @version 0.1
 * @date 2026-11-13
 * 
 * @copyright Copyright (c) 2026
 * 
 * @details 
 * if reward asked <  20s -> reset timer and log when poked
 * if reward asked >= 20s -> feed, reset timer, and log when poked
 * 
 * @note  
 * This is the same functionality as fed3_drl.ino, just with comments and graphs for clarity.
 * Please use fed3_drl.ino when actually flashing the program to the devices to save memory.
 * 
 */
#include <FED3.h>

/// @brief The name of the Program Script
static const String sketch = "DRL";

/// @brief An object that represents the FED3 device.
/// @param [in] sketch The string that defines what the program will be displayed as.
/// @return FED3 data typed object. Class is defined in FED3.h
FED3 fed3 (sketch); 

/// @brief The amount of seconds to wait.
const unsigned long behaviorWaitTime = 20; 

/// @brief The current time that the board begins logging.
unsigned long initialTime;                 

/// @brief The calculated time that would allow feeding to happen. ([0-59] interval)
unsigned long next_time_stamp;            

/**
 * @brief A boolean variable that represents whether the FED3 device will feed or not.
 * 
 * @details
 *    if canFeedNow is false -> cannot feed
 *    if canFeedNow is true  -> can    feed 
 */
bool canFeedNow;                            

/**
 * @brief Set up function, occurs before loop() occurs
 * 
 * @see loop()
 */
void setup() {
  // put your setup code here, to run once:
  fed3.begin();

  fed3.disableSleep();
  
  initialTime = fed3.currentSecond;
  next_time_stamp = (initialTime + behaviorWaitTime) % 60;
  canFeedNow = false;
}

/**
 * @brief Main execution loop.
 * 
 * @details
 *  Contains the main algorithm behind the feeding program.
 */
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
