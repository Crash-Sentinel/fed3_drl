### Basic readme

## Updated Code for FED3.cpp:
```
void FED3::Feed(void (*logFunct)(unsigned long*, bool), unsigned long *initialMillis, bool isFedPoke) {
  //Run this loop repeatedly until statement below is false
  bool pelletDispensed = false;
  int pulse = 0;
  bool pixelsoff = true;
  
  do {	
	
    if (pelletDispensed == false) {
	    pelletDispensed = RotateDisk(-300);
    }

    if (pixelsoff==true){
      pixelsOff();
    }
    
    //If pellet is detected during or after this motion
    if (pelletDispensed == true) {    
      ReleaseMotor ();
      pelletTime = millis();
      
      display.fillCircle(25, 99, 5, BLACK);
      display.refresh();
      retInterval = (millis() - pelletTime);
      //while pellet is present and under 60s has elapsed
      while (digitalRead (PELLET_WELL) == LOW and retInterval < 60000) {  //After pellet is detected, hang here for up to 1 minute to detect when it is removed
        retInterval = (millis() - pelletTime);
        DisplayRetrievalInt();
       
        //Log pokes while pellet is present 
        if (digitalRead(LEFT_POKE) == LOW) {             //If left poke is triggered
          leftPokeTime = millis();
          if (countAllPokes) LeftCount ++;
          leftInterval = 0.0;
          while (digitalRead (LEFT_POKE) == LOW) {}  //Hang here until poke is clear
          
          // clamping leftInterval
          unsigned long tempMillis = millis();
          leftInterval = (tempMillis-leftPokeTime > INT_MAX) ? INT_MAX : tempMillis-leftPokeTime;
          
          UpdateDisplay();
          Event = "Left_Pellet";

          logFunct(initialMillis, isFedPoke);
          // logdata();
          }

        if (digitalRead(RIGHT_POKE) == LOW) {            //If right poke is triggered
          rightPokeTime = millis();
          RightCount ++;
           rightInterval = 0.0;
          while (digitalRead (RIGHT_POKE) == LOW) {}  //Hang here until poke is clear
          
          unsigned long tempMillis = millis();
          rightInterval = (tempMillis-rightPokeTime > INT_MAX) ? INT_MAX : tempMillis-rightPokeTime;
          

          UpdateDisplay();
          Event = "Right_Pellet";

          logFunct(initialMillis, isFedPoke);
          // logdata();
          }
        } 
      
      //after 60s has elapsed
      while (digitalRead (PELLET_WELL) == LOW) { //if pellet is not taken after 60 seconds, wait here and go to sleep
        run();
        //Log pokes while pellet is present 
        if (digitalRead(LEFT_POKE) == LOW) {             //If left poke is triggered
          leftPokeTime = millis();
          if (countAllPokes) LeftCount ++;
          leftInterval = 0.0;
          while (digitalRead (LEFT_POKE) == LOW) {}  //Hang here until poke is clear
          
          unsigned long tempMillis = millis();
          leftInterval = (tempMillis-leftPokeTime > INT_MAX) ? INT_MAX : tempMillis-leftPokeTime;

          UpdateDisplay();
          Event = "Left_Pellet_Post_60sec";

          logFunct(initialMillis, isFedPoke);
          // logdata();
          }

        if (digitalRead(RIGHT_POKE) == LOW) {            //If right poke is triggered
          rightPokeTime = millis();
          if (countAllPokes) RightCount ++;
           rightInterval = 0.0;
          while (digitalRead (RIGHT_POKE) == LOW) {}  //Hang here until poke is clear
          
          unsigned long tempMillis = millis();
          rightInterval = (tempMillis-rightPokeTime > INT_MAX) ? INT_MAX : tempMillis - rightPokeTime;
          
          UpdateDisplay();
          Event = "Right_Pellet_Post_60sec";

          logFunct(initialMillis, isFedPoke);
          // logdata();
          }
      }

      ReleaseMotor ();
      PelletCount++;
      
      // If pulse duration is specified, send pulse from BNC port      
      if (pulse > 0){
        BNC (pulse, 1);  
      }
      
      Left = false;
      Right = false;
      Event = "Pellet";
      
      //calculate IntetPelletInterval
      DateTime now = rtc.now();
      interPelletInterval = now.unixtime() - lastPellet;  //calculate time in seconds since last pellet logged
      lastPellet  = now.unixtime();

      logFunct(initialMillis, isFedPoke);
      // logdata();
      numMotorTurns = 0; //reset numMotorTurns
      PelletAvailable = true;
      UpdateDisplay();
      
      break;
    }

    if (PelletAvailable == false){
        pelletDispensed = dispenseTimer_ms(1500);  //delay between pellets that also checks pellet well
        numMotorTurns++;

        //Jam clearing movements
        if (pelletDispensed == false) {
          if (numMotorTurns % 5 == 0) {
            pelletDispensed = MinorJam();
          }
	   }
        if (pelletDispensed == false) {
          if (numMotorTurns % 10 == 0 and numMotorTurns % 20 != 0) {
            pelletDispensed = VibrateJam();
          }
	   }
        if (pelletDispensed == false) {
          if (numMotorTurns % 20 == 0) {
            pelletDispensed = ClearJam();
          }
        }

        if (pelletDispensed == false) {
          if (numMotorTurns > 100) {
            DisplayJammed();
          }
        }

    }
  } while (PelletAvailable == false);
}
```
