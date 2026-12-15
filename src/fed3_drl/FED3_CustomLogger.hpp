
#pragma once

#include "RTClib.h"
#include <SdFat.h>
#include <FED3.h>

static String filename = "FED_DRL_DATA_ALL_";

// increments when a new session is detected
static int currentSessionIndex = 1;
static int currentTrial = 1;

extern FED3 fed3;
extern DateTime now, lastRecorded;
extern unsigned long millisec;

extern RTC_PCF8523 rtc_1;
extern SdFat SD;
extern File logBetterFile;

void logLeftPokeBetter(unsigned long*, bool);
void logRightPokeBetter(unsigned long*, bool);
void logBetterHeader();
void logBetter(unsigned long*, bool);