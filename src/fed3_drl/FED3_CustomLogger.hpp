
#pragma once

#include "RTClib.h"
#include <SdFat.h>
#include <FED3.h>

static String filename = "FED_DRL_DATA_ALL_";

// increments when a new session is detected
static int currentSessionIndex = 1;
static int currentTrial = 1;
static int durationForDualPoke = 500; //milliseconds

extern FED3 fed3;
extern DateTime now, lastRecorded;
extern unsigned long millisec;

extern RTC_PCF8523 rtc_1;
extern SdFat SD;
extern File logBetterFile;

// void logLeftPokeBetter(unsigned long *initialMillis, bool isFedPoke);
// void logRightPokeBetter(unsigned long *initialMillis, bool isFedPoke);

void logPokeBetter(unsigned long *initialMillis, bool isFedPoke, bool isLeftFirst);
void logBetter(unsigned long *initialMillis, bool isFedPoke);
void logBetterHeader();