//#pragma once
/* *****************************************************************
* 5Rose_C main entry
* Author: Edward French
* Version: v315 12/05/26
******************************************************************/

#include "Arduino.h"
#include "stdint.h"
#include "math.h"
#include <string>
//#include <EEPROM.h>
#include "C:\Users\etfre\AppData\Local\Arduino15\packages\teensy\hardware\avr\1.59.0\libraries\EEPROM\EEPROM.h"
//#include "C:\arduino\hardware\teensy\avr\libraries\EEPROM\EEPROM.h"
#include "5Rose_C_Defines.h"
//#include "C:\arduino\hardware\teensy\avr\libraries\SD\src\SD.h"
#include <SD.h>
//#include "C:\arduino\hardware\teensy\avr\libraries\SPI\SPI.h"
#include <SPI.h>
#include <TeensyStep.h>

//#include "C:\arduino\hardware\teensy\avr\libraries\TeensyStep-master\src\TeensyStep.h" //  https://github.com/luni64/TeensyStep
//#include "C:\arduino\libraries\IniFile-master\src\IniFile.h" // https://github.com/stevemarple/IniFile
#include <IniFile.h>
//#include <MemoryFree.h>
#include "TeensyStepAdvanced.h"   // GroupPath, PathMove, setInterruptPriority
using namespace TeensyStep;

//==================================================================
// Pin assignments:  See 5RoseDefines.h
//==================================================================
// TeensyStep  initialization
Stepper stepperSpindle(PIN_SPINDLE_STEP, PIN_SPINDLE_DIR);
Stepper stepperAxis_Z(PIN_AXIS_Z_STEP, PIN_AXIS_Z_DIR);
Stepper stepperAxis_X(PIN_AXIS_X_STEP, PIN_AXIS_X_DIR);
Stepper stepperAxis_M3(PIN_AXIS_3_STEP, PIN_AXIS_3_DIR);
Stepper stepperAxis_M4(PIN_AXIS_4_STEP, PIN_AXIS_4_DIR);

// TeensyStep controllers
RotateControl controllerAxis;
RotateControl controllerSpindle;

/// <summary>
/// Setup
/// </summary>
/// <comment>
/// Initial setup
/// </comment>
/// <returns></returns>
void setup()
{
	//const char* nextionEnd = "\xFF\xFF\xFF";
	pinMode(LED_BUILTIN, OUTPUT);

	// Initialize Serial0 (USB port) Baud rate is always at USB max.
	Serial.begin(115200);
	MilliDelay(15);
	uint32_t serialBaud = Serial.baud();

#ifdef DEBUG
	Serial.print("Serial Baud:");
	Serial.println(serialBaud);
#endif // DEBUG

	SerialInitialize();

	// Initialize Nextion LCD for 115200 baud and enable Serial1,2,or3.
	// Note: Nextion requires 3 0xFF bytes to signal end of transmission
	// Serial1
//////
//////	Serial1.begin(921600); //Nextion Serial baud rate set in Nextion pageMain Preinitialize Event tab
//////
//////	Serial1.print("bauds=921600");
//////	Serial1.print(nextionEnd);
//////	MilliDelay(50);
//////	Serial1.print("bauds=921600");
//////	Serial1.print(nextionEnd);
//////	MilliDelay(50);
//////	Serial1.print("bkcmd=0");  // Set Nextion to return NO replies to each command
//////	Serial1.print(nextionEnd);
//////	MilliDelay(50);
//////
//////	Serial.println("Check Serial1");
//////	if (Serial1.available() > 0)
//////	{
//////		serialId = 1;
//////#ifdef DEBUG
//////		Serial.print("1-serialId: ");
//////		Serial.println(serialId);
//////#endif // Debug
//////	}
//////
//////	if (serialId == 9)
//////	{
//////		Serial.println("Check Serial2");
//////		// Serial2
//////		Serial2.begin(921600); //Nextion Serial baud rate set in Nextion pageMain Preinitialize Event tab
//////		Serial2.print("bauds=921600");
//////		Serial2.print(nextionEnd);
//////		MilliDelay(50);
//////		Serial.println("Check Serial2");
//////		Serial2.print("bauds=921600");
//////		Serial2.print(nextionEnd);
//////		MilliDelay(50);
//////		Serial2.print("bkcmd=0");  // Set Nextion to return NO replies to each command
//////		Serial2.print(nextionEnd);
//////		MilliDelay(50);
//////
//////		if (Serial2.available() > 0)
//////		{
//////			serialId = 2;
//////#ifdef DEBUG
//////			Serial.print("2-serialId: ");
//////			Serial.println(serialId);
//////#endif // Debug
//////		}
//////	}
//////
//////	if (serialId == 9)
//////	{
//////		Serial.println("Check Serial3");
//////		// Serial3
//////		Serial3.begin(921600); //Nextion Serial baud rate set in Nextion pageMain Preinitialize Event tab
//////		//Serial3.print("bauds=115200");
//////		Serial3.print("bauds=921600");
//////		Serial3.print(nextionEnd);
//////		MilliDelay(50);
//////		//Serial3.print("bauds=115200");
//////		Serial3.print("bauds=921600");
//////		Serial3.print(nextionEnd);
//////		MilliDelay(50);
//////		Serial3.print("bkcmd=0");  // Set Nextion to return NO replies to each command
//////		Serial3.print(nextionEnd);
//////		MilliDelay(50);
//////		if (Serial3.available() > 0)
//////		{
//////			serialId = 3;
//////#ifdef DEBUG
//////			Serial.print("3-serialId: ");
//////			Serial.println(serialId);
//////#endif // Debug
//////		}
//////	}

	
#ifdef DEBUG
	Serial.print("serialId: ");
	Serial.println(serialId);
	Serial.println("Version: v3.1.4");
#endif // Debug
	//Update with values from EEProm
	EEPROM.get(eePromAddress_Setup, configSetup);
	EEPROM.get(eePromAddress_Main, configMain);
#ifdef DEBUG
	Serial.print("                                eePromAddress_Main: ");
	Serial.println(eePromAddress_Main);
#endif // DEBUG
	EEPROM.get(eePromAddress_Sync, configSync);

	EEPROM.get(eePromAddress_Multi, configMulti);
	EEPROM.get(eePromAddress_Ind_Prime, configIndex_Prime);
	EEPROM.get(eePromAddress_Ind_1, configIndex_1);
	EEPROM.get(eePromAddress_Ind_2, configIndex_2);
	EEPROM.get(eePromAddress_Ind_3, configIndex_3);
	EEPROM.get(eePromAddress_Ind_4, configIndex_4);
	EEPROM.get(eePromAddress_Ind_5, configIndex_5);
	EEPROM.get(eePromAddress_Mov, configMove);
	EEPROM.get(eePromAddress_Rose, configRose);
	EEPROM.get(eePromAddress_Rec, configRec);
	EEPROM.get(eePromAddress_Grk, configGreekKey);

#ifdef DEBUG
	Serial.print("configMain.axisId: ");
	Serial.println(configMain.axisId);
	Serial.print("configOne.axisId: ");
	Serial.println(configMulti.axisId);
	Serial.print("configIndex_Main.indexId: ");
	Serial.println(configIndex_Prime.indexId);
	Serial.print("configMove.axisId: ");
	Serial.println(configMove.axisId);
	Serial.print("configSync.axisId: ");
	Serial.println(configSync.axisId);
	Serial.print("configRec.axisId: ");
	Serial.println(configRec.axisId);
	Serial.print("configGreekKey.axisId: ");
	Serial.println(configGreekKey.axisId);
	Serial.print("configRose.axisId: ");
	Serial.println(configRose.axisId);
#endif // DEBUG



	// Config as well as all other EEProm settings should be run from Nextion whenever Teensy is updated.  
	// EEProm may contain invalid settings otherwise.


// Enable SD card reader
// 
//  Note: Only pins 9 and 10 are supported
	pinMode(PIN_SPI_CS_10, OUTPUT);
	digitalWrite(PIN_SPI_CS_10, HIGH);

	pinMode(PIN_SPI_CS_9, OUTPUT);
	digitalWrite(PIN_SPI_CS_9, HIGH);

	// Start SD
	BeginSD();

	pinMode(PIN_SPINDLE_ENABLE, OUTPUT);
	pinMode(PIN_AXIS_Z_ENABLE, OUTPUT);

	pinMode(PIN_AXIS_X_ENABLE, OUTPUT);
	pinMode(PIN_AXIS_3_ENABLE, OUTPUT);
	pinMode(PIN_AXIS_4_ENABLE, OUTPUT);


	SetEnable(ID_SPINDLE, false, true);
	SetEnable(ID_AXIS_Z, false, true);
	SetEnable(ID_AXIS_X, false, true);
	SetEnable(ID_AXIS_3, false, true);
	SetEnable(ID_AXIS_4, false, true);

	if (configSetup.keepSpindleEnabled == 1)
	{
		SetEnable(ID_SPINDLE, true, true);
		SerialPrint("pageMore.c3=1");
		SerialPrint(nextionEnd);

		SerialPrint("gkSpindleEnable=1");
		SerialPrint(nextionEnd);

		SerialPrint("pageSplash.vaSpEnabled.val=1");
		SerialPrint(nextionEnd);

	}
	if (configSetup.keepZEnabled == 1)
	{
		// Enable Z
		SetEnable(ID_AXIS_Z, true, true);
		SerialPrint("pageMore.c5=1");
		SerialPrint(nextionEnd);

		SerialPrint("gkZEnable=1");
		SerialPrint(nextionEnd);

		SerialPrint("pageSplash.vaAxisEnabledZ.val=1");
		SerialPrint(nextionEnd);
	}
	if (configSetup.keepXEnabled == 1)
	{
		// Enable X
		SetEnable(ID_AXIS_X, true, true);
		SerialPrint("pageMore.c7=1");
		SerialPrint(nextionEnd);

		SerialPrint("gkXEnable=1");
		SerialPrint(nextionEnd);

		SerialPrint("pageSplash.vaAxisEnabledX.val=1");
		SerialPrint(nextionEnd);
	}
	if (configSetup.keepM3Enabled == 1)
	{
		// Enable M3
		SetEnable(ID_AXIS_3, true, true);
		SerialPrint("pageMore.c9=1");
		SerialPrint(nextionEnd);

		SerialPrint("gkM3Enable=1");
		SerialPrint(nextionEnd);

		SerialPrint("pageSplash.vAxisEnabledM3.val=1");
		SerialPrint(nextionEnd);


	}
	if (configSetup.keepM4Enabled == 1)
	{
		// Enable M4
		SetEnable(ID_AXIS_4, true, true);
		SerialPrint("pageMore.c11=1");
		SerialPrint(nextionEnd);

		SerialPrint("gkM4Enable=1");
		SerialPrint(nextionEnd);

		SerialPrint("pageSplash.vAxisEnabledM4.val=1");
		SerialPrint(nextionEnd);
	}

	Serial.print("configSetup.keepSpindleEnabled: ");
	Serial.println(configSetup.keepSpindleEnabled);
	SerialPrint("pageSplash.t2.txt=");
	SerialWrite(0x22);
	SerialPrint(configSetup.keepSpindleEnabled);
	SerialPrint(nextionQuoteEnd);

	Serial.print("configSetup.keepM4Enabled: ");
	Serial.println(configSetup.keepM4Enabled);
	SerialPrint("pageSplash.t3.txt=");
	SerialWrite(0x22);
	SerialPrint(configSetup.keepM4Enabled);
	SerialPrint(nextionQuoteEnd);

	//motorCount = configSetup.motorCount;
	//vendorId = configSetup.vendorId;
	//motorCount = 5;
	//vendorId = 4;


//  **** Disable limit switches ****
// 
	////if (configSetup.motorCount == 5)
	////{
	//	pinMode(PIN_AXIS_4_ENABLE, OUTPUT);
	//	SetEnable(ID_AXIS_4, false, true);

		if (configSetup.limit_Min_M4 > 9 && configSetup.limit_Min_M4 < 40)
		{
			pinMode(configSetup.limit_Min_M4, INPUT_PULLUP);
			MilliDelay(10);
			digitalWrite(configSetup.limit_Min_M4, configSetup.limit_NCorNO);  // Enable
		}

		if (configSetup.limit_Max_M4 > 9 && configSetup.limit_Max_M4 < 40)
		{
			pinMode(configSetup.limit_Max_M4, INPUT_PULLUP);
			MilliDelay(10);
			digitalWrite(configSetup.limit_Max_M4, configSetup.limit_NCorNO);  // Enable
		}

	////}
	////else
	////{
	////	digitalWriteFast(PIN_AXIS_4_ENABLE, LOW);
	////}

	// Initialize Limit switches	
	if (configSetup.limit_Min_Z > 9 && configSetup.limit_Min_Z < 40)
	{
		pinMode(configSetup.limit_Min_Z, INPUT_PULLUP);
		MilliDelay(10);
		digitalWrite(configSetup.limit_Min_Z, configSetup.limit_NCorNO);  // Enable
		Serial.print("configSetup.limit_Min_Z: ");
		Serial.println(configSetup.limit_Min_Z);
		Serial.print("configSetup.limit_NCorNO: ");
		Serial.println(configSetup.limit_NCorNO);

		
		Serial.print("configSetup.limit_NCorNO: ");
		Serial.println(digitalRead(configSetup.limit_Min_Z));
	}

	if (configSetup.limit_Max_Z > 9 && configSetup.limit_Max_Z < 40)
	{
		pinMode(configSetup.limit_Max_Z, INPUT_PULLUP);
		MilliDelay(10);
		digitalWrite(configSetup.limit_Max_Z, configSetup.limit_NCorNO);  // Enable
	}

	if (configSetup.limit_Min_X > 9)
	{
		pinMode(configSetup.limit_Min_X, INPUT_PULLUP);
		MilliDelay(10);
		digitalWrite(configSetup.limit_Min_X, configSetup.limit_NCorNO);  // Enable
	}

	if (configSetup.limit_Max_X > 9)
	{
		pinMode(configSetup.limit_Max_X, INPUT_PULLUP);
		MilliDelay(10);
		digitalWrite(configSetup.limit_Max_X, configSetup.limit_NCorNO);  // Enable
	}

	if (configSetup.limit_Min_M3 > 9)
	{
		pinMode(configSetup.limit_Min_M3, INPUT_PULLUP);
		MilliDelay(10);
		digitalWrite(configSetup.limit_Min_M3, configSetup.limit_NCorNO);  // Enable
	}

	if (configSetup.limit_Max_M3 > 9)
	{
		pinMode(configSetup.limit_Max_M3, INPUT_PULLUP);
		MilliDelay(10);
		digitalWrite(configSetup.limit_Max_M3, configSetup.limit_NCorNO);  // Enable
	}

	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		pinMode(configSetup.auxillaryPin, OUTPUT);
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Enable
		uint8_t auxState = digitalRead(configSetup.auxillaryPin);

#ifdef DEBUG
		Serial.print("auxState: ");
		Serial.println(auxState);
#endif // DEBUG
	}
	else
	{
		Serial.println("auxillaryPin not enabled");
	}

	MilliDelay(10);

	if (configSetup.eStop > 9 && configSetup.eStop < 40)
	{
		pinMode(configSetup.eStop, INPUT_PULLUP);
		digitalWrite(configSetup.eStop, configSetup.limit_NCorNO);  // Enable
	}


	MilliDelay(10);

	//SetEnable(ID_SPINDLE, false, true);

#ifndef TEENSY_32
	for (int i = 0; i < 3; i++) // Verify Teensy is operational
	{
		digitalWrite(LED_BUILTIN, HIGH);
		MilliDelay(50);
		digitalWrite(LED_BUILTIN, LOW);
		MilliDelay(300);
	}
#endif // !TEENSY_32

	// Set Spindle and M3 Synchro ratio
	synchro_Ratio = configSetup.gearRatio_M3 / configSetup.gearRatio_Spindle;

#ifdef VERBOSE
	Serial.print("configSetup.gearRatio_Spindle: ");
	Serial.println(configSetup.gearRatio_Spindle, 5);
	Serial.print("configSetup.gearRatio_AxisM3: ");
	Serial.println(configSetup.gearRatio_M3, 5);

	Serial.print("synchro_Ratio: ");
	Serial.println(synchro_Ratio, 5);
#endif // VERBOSE

#ifdef DEBUG
	const char* initialized = "Initialized...";
	Serial.println(initialized);
#endif // DEBUG

	// Uncomment to get size of defined structs.
	StructSizeCalc();
	Serial.println("v4_C");
}

/// <summary>
/// Loop
/// </summary>
/// <comment>
/// Main program loop
/// </comment>
/// <returns></returns>
void loop()
{
	const char* pageCallerId_Char = "Page Caller ID:  ";

	const char* steps360_Char = "Steps/360: ";
	const char* gearRatio_Char = "Gear Ratio: ";
	const char* maxSpd_Char = "MaxSpeed:  ";
	const char* accel_Char = "Accel:  ";
	const char* polarity_Char = "Polarity:  ";
	const char* distance_Char = "Distance:  ";

	const char* axisId_Char = "Axis ID:  ";
	const char* indexId_Char = "Index ID:  ";
	const char* z_LimitMin_Char = "Limit Min Z:  ";
	const char* z_LimitMax_Char = "Limit Max Z:  ";

	const char* x_LimitMin_Char = "Limit Min X:  ";
	const char* x_LimitMax_Char = "Limit Max X:  ";

	const char* m3_LimitMin_Char = "Limit Min M3:  ";
	const char* m3_LimitMax_Char = "Limit Max M3:  ";

	const char* m4_LimitMin_Char = "Limit Min M4:  ";
	const char* m4_LimitMax_Char = "Limit Max M4:  ";

	const char* index1_Char = "Index1:  ";
	const char* index2_Char = "Index2:  ";
	const char* index3_Char = "Index3:  ";
	const char* index4_Char = "Index4:  ";
	const char* index5_Char = "Index5:  ";

	const char* degreeDivision_Char = " Degree or Division:  ";
	const char* radialOrAxial_Char = "Radial or Axial:  ";
	const char* helixType_Char = "Helix Type:  ";
	const char* amplitude_Char = "Amplitude:  ";
	const char* revolutions_Char = "Revolutions:  ";
	const char* waveDir_Char = "Wave Direction:  ";
	const char* waves_Char = "Waves:  ";
	const char* degrees_Char = "Degrees:  ";
	const char* segmentActual_Char = "Segment or Actual:  ";
	const char* segmentLength_Char = "Segment Length:  ";
	const char* patternCount_Char = "Pattern Count:  ";
	const char* pattern_Char = "Pattern:  ";
	const char* reverseDirection_Char = "Reverse Direction:  ";
	const char* fileOrFixed_Char = " File or Fixed:  ";

	const char* rose_D_Char = "d: ";
	const char* rose_N_Char = "n: ";

	if (Serial1.available() > 0)
	{
		serialId = 1;
#ifdef DEBUG
		Serial.print("1.serialId: ");
#endif // Debug
	}
	//	else if (Serial2.available() > 0)
	//	{
	//		serialId = 2;
	//#ifdef DEBUG
	//		Serial.print("2.serialId: ");
	//#endif // Debug
	//	}
	else if (Serial3.available() > 0)
	{
		serialId = 3;
#ifdef DEBUG
		Serial.print("3.serialId: ");
#endif // Debug
	}
#ifndef TEENSY_32
	else if (Serial4.available() > 0)
	{
		serialId = 4;
#ifdef DEBUG
		Serial.print("3.serialId: ");
#endif // Debug
	}
#endif //Teensy_32

	// All Nextion incoming data packets are terminated with one 0xFF byte

	int serialPortAvailable = 0;
	if ((Serial1.available() > 0) || (Serial3.available() > 0))
	{
		serialPortAvailable = 1;
	}
#ifndef TEENSY_32
	else if (Serial4.available() > 0)
	{

		serialPortAvailable = 1;
	}
#endif // Teensy 32

	if (serialPortAvailable > 0)
	{
		incomingByte = SerialRead(serialId);

#ifdef DEBUG
		Serial.print("serialId: ");
		Serial.println(serialId);
#endif // DEBUG

		// Allow processing time for serial data
		MilliDelay(15);


		switch (incomingByte)
		{
			//case 33 through 42: Not Used.
			//{
			//	break;
			//}
		case 41: // ) - Not Used
		{

			break;
		}
		case 42: // * - 
		{

			break;
		}
		case 43: // + - Sync: endPitch
		{
			//ToDo:
			configSync.endPitch = GetSerialFloat(serialId);

			EEPROM.put(eePromAddress_Sync, configSync);
#ifdef DEBUG
			Serial.print("configSync.endPitch:  ");
			Serial.println(configSync.endPitch);
#endif // DEBUG
			break;
		}
		case 44: // � - Sync: startPitch
		{
			//ToDo:
			configSync.startPitch = GetSerialFloat(serialId);
			//configSync.revolutions_Spindle = configSync.startPitch;

			EEPROM.put(eePromAddress_Sync, configSync);
#ifdef DEBUG
			Serial.print("configSync.startPitch:  ");
			Serial.println(configSync.startPitch);
#endif // DEBUG
			break;
		}
		case 45: // � - Don't use
		{
			break;
		}
		case 46: // . - Greek Key: Pattern count(pattern repeats)
		{
			configGreekKey.patternCount_Pattern = GetSerialInteger();
			EEPROM.put(eePromAddress_Grk, configGreekKey);
			break;
		}
		//case 47 - 57: Don't Use
			//{
			//	break;
			//}
		case 58: // : Colon - Spindle MaxSpeed
		{
			int maxSpeed_Spindle = (int)GetSerialFloat(serialId);
#ifdef DEBUG
			const char* pageCallerId_Char = "pageCallerId:";
			Serial.print(pageCallerId_Char);
			Serial.println(pageCallerId);
#endif // DEBUG
			switch (pageCallerId)
			{
			case PAGE_MAIN:
			{

				configMain.maxSpd_Spindle = maxSpeed_Spindle;
				EEPROM.put(eePromAddress_Main, configMain);
#ifdef DEBUG
				Serial.print(maxSpd_Char);
				Serial.println(configMain.maxSpd_Spindle);
#endif // DEBUG
				break;
			}
			case PAGE_MULTI:
			case PAGE_ONE:
			{
				configMulti.maxSpd_Spindle = maxSpeed_Spindle;
				EEPROM.put(eePromAddress_Multi, configMulti);

				break;
			}
			case PAGE_INDEX:
			{
				configIndex_Prime.maxSpd_Spindle = maxSpeed_Spindle;
				EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
#ifdef DEBUG
				Serial.print(maxSpd_Char);
				Serial.println(configIndex_Prime.maxSpd_Spindle);
#endif // DEBUG
				break;
			}
			case PAGE_SYNC:
			case PAGE_REC:
			case PAGE_GRK:
			case PAGE_PROGRAM:
			{
				configSync.maxSpd_Spindle = maxSpeed_Spindle;
				configRec.maxSpd_Spindle = maxSpeed_Spindle;
				configGreekKey.maxSpd_Spindle = maxSpeed_Spindle;

				EEPROM.put(eePromAddress_Sync, configSync);
				EEPROM.put(eePromAddress_Rec, configRec);
				EEPROM.put(eePromAddress_Grk, configGreekKey);
#ifdef DEBUG
				Serial.print(maxSpd_Char);
				Serial.println(configSync.maxSpd_Spindle);
#endif // DEBUG
				break;
			}
			case PAGE_ROSE:
			{
				configRose.maxSpd_Spindle = maxSpeed_Spindle;
				EEPROM.put(eePromAddress_Rose, configRose);
#ifdef DEBUG
				Serial.print(maxSpd_Char);
				Serial.println(configRose.maxSpd_Spindle);
#endif // DEBUG
				break;
			}
			}
			break;
		}
		case 59: // ; Semicolon - Spindle Acceleration
		{
			int spindleAccel = (int)GetSerialFloat(serialId);
			switch (pageCallerId)
			{
			case PAGE_MAIN:
			{
				configMain.accel_Spindle = spindleAccel;
				EEPROM.put(eePromAddress_Main, configMain);
#ifdef DEBUG
				Serial.print(accel_Char);
				Serial.println(configMain.accel_Spindle);
#endif // DEBUG
				break;
			}
			case PAGE_MULTI:
			case PAGE_ONE:
			{

				configMulti.accel_Spindle = spindleAccel;
#ifdef DEBUG
				Serial.print(accel_Char);
				Serial.println(configMulti.accel_Spindle);
#endif // DEBUG
				EEPROM.put(eePromAddress_Multi, configMulti);
				break;
			}
			case PAGE_INDEX:
			{
				configIndex_Prime.accel_Spindle = spindleAccel;
				EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
#ifdef DEBUG
				Serial.print(accel_Char);
				Serial.println(configIndex_Prime.accel_Spindle);
#endif // DEBUG
				break;
			}
			case PAGE_SYNC:
			case PAGE_REC:
			case PAGE_GRK:
			case PAGE_PROGRAM:
			{
				configSync.accel_Spindle = spindleAccel;
				configRec.accel_Spindle = spindleAccel;
				configGreekKey.accel_Spindle = spindleAccel;

				EEPROM.put(eePromAddress_Sync, configSync);
				EEPROM.put(eePromAddress_Rec, configRec);
				EEPROM.put(eePromAddress_Grk, configGreekKey);
#ifdef DEBUG
				Serial.print(accel_Char);
				Serial.println(configSync.accel_Spindle);
#endif // DEBUG
				break;
			}
			case PAGE_ROSE:
			{
				configRose.accel_Spindle = spindleAccel;
				EEPROM.put(eePromAddress_Rose, configRose);
#ifdef DEBUG
				Serial.print(accel_Char);
				Serial.println(configRose.accel_Spindle);
#endif // DEBUG
				break;
			}
			} // end switch (pageCallerId)

			break;
		}
		case 60: // < Less than - MultiSync Waves
		{
			Serial.print("configMulti.axisId: ");
			Serial.println(configMulti.axisId);
			int32_t newWave = (int32_t)GetSerialFloat(serialId);
			switch (configMulti.axisId)
			{
				case ID_SPINDLE:
				{
					configMulti.waves_Spindle = newWave;
	#ifdef DEBUG
					Serial.print("configMulti.waves_Spindle: ");
					Serial.println(configMulti.waves_Spindle);
	#endif // DEBUG
					EEPROM.put(eePromAddress_Multi, configMulti);

					break;
				}
				case ID_AXIS_Z:
				{
					configMulti.waves_Z = newWave;
#ifdef DEBUG
					Serial.print("configMulti.waves_Z: ");
					Serial.println(configMulti.waves_Z);
#endif // DEBUG
					EEPROM.put(eePromAddress_Multi, configMulti);

					break;
				}
				case ID_AXIS_X:
				{
					configMulti.waves_X = newWave;
#ifdef DEBUG
					Serial.print("configMulti.waves_X: ");
					Serial.println(configMulti.waves_X);
#endif // DEBUG
					EEPROM.put(eePromAddress_Multi, configMulti);

					break;
				}
				case ID_AXIS_3:
				{
					configMulti.waves_M3 = newWave;
#ifdef DEBUG
					Serial.print("configMulti.waves_M3: ");
					Serial.println(configMulti.waves_M3);
#endif // DEBUG
					EEPROM.put(eePromAddress_Multi, configMulti);

					break;
				}
				case ID_AXIS_4:
				{
					configMulti.waves_M4 = newWave;
#ifdef DEBUG
					Serial.print("configMulti.waves_M4: ");
					Serial.println(configMulti.waves_M4);
#endif // DEBUG
					EEPROM.put(eePromAddress_Multi, configMulti);

					break;
				}
			}
			break;
		}
		case 61: // = Do pageProgram CCW
		{
			GetFilenameFromSerial();
			Program_FromFile(DIR_CCW);

			break;
		}
		case 62: // > Greater than - Do pageProgram CW
		{
			GetFilenameFromSerial();
			Program_FromFile(DIR_CW);
			break;
		}
		case 63: // ? Question mark - pageRec Retro Spindle Change
		{
			configRec.retro_SpindleChange = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print("configRec.retro_SpindleChange");
			Serial.println(configRec.retro_SpindleChange, 5);
#endif // DEBUG
			break;
		}
		case 64: // @ - Restart microSD port
		{
#ifdef DEBUG
			Serial.println("Restart microSD port");
#endif // DEBUG
			lastFileIndex = -1;
			currentFileIndex = 0;
			BeginSD();
			break;
		}
		case 65: // A - Load Settings.ini
		{
			iniFileType = INI_4AXES;
			GetFilenameFromSerial();
			LoadSettings();
			break;
		}
		case 66: //B - AxisId
		{
			int axisId = GetSerialInteger();
#ifdef DEBUG
			Serial.print("                   1234             pageCallerId:  ");
			Serial.println(pageCallerId);
			Serial.print("1.axisId:  ");
			Serial.println(axisId);
#endif // DEBUG
			switch (pageCallerId)
			{
			case PAGE_MAIN:
			{
				configMain.axisId = axisId;

				EEPROM.put(eePromAddress_Main, configMain);
				uint32_t myVal = 15;

#ifdef DEBUG
				Serial.print("              567                   configMain.axisId:  ");
				Serial.println(configMain.axisId);

				EEPROM.get(600, myVal);
				Serial.print("maxSpd_Spindle--600:  ");
				Serial.println(myVal);

				EEPROM.get(604, myVal);
				Serial.print("maxSpd_Axis_Z--604:  ");
				Serial.println(myVal);

				EEPROM.get(608, myVal);
				Serial.print("maxSpd_Axis_X--608:  ");
				Serial.println(myVal);

				EEPROM.get(612, myVal);
				Serial.print("maxSpd_Axis_M3--612:  ");
				Serial.println(myVal);

				EEPROM.get(616, myVal);
				Serial.print("maxSpd_Axis_M4--616:  ");
				Serial.println(myVal);


				EEPROM.get(672, myVal);
				Serial.print("myVal--AxisId:  ");
				Serial.println(myVal);
#endif // DEBUG
				break;
			}
			case PAGE_MULTI:
			case PAGE_ONE:
			{
#ifdef DEBUG
				Serial.print("2.axisId:  ");
				Serial.print(configMulti.axisId);
#endif // DEBUG
				configMulti.axisId = axisId;
				EEPROM.put(eePromAddress_Multi, configMulti);
#ifdef DEBUG
				Serial.print("   3.axisId:  ");
				Serial.println(configMulti.axisId);
#endif // DEBUG
				break;
			}
			case PAGE_INDEX:
			{
				configIndex_Prime.axisId = axisId;
#ifdef DEBUG
				Serial.print("Index axisId:  ");
				Serial.println(configIndex_Prime.axisId);
#endif // DEBUG
				EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
				break;
			}
			case PAGE_MOVE:
			{
				configMove.axisId = axisId;
				EEPROM.put(eePromAddress_Mov, configMove);
				break;
			}
			case PAGE_BE:
			{
				break;
			}
			case PAGE_SYNC:
			case PAGE_REC:
			case PAGE_GRK:
			case PAGE_PROGRAM:
			{
				configSync.axisId = axisId;
				configRec.axisId = axisId;
				configGreekKey.axisId = axisId;
				//configMove.axisId = axisId;

				EEPROM.put(eePromAddress_Sync, configSync);
				EEPROM.put(eePromAddress_Rec, configRec);
				EEPROM.put(eePromAddress_Grk, configGreekKey);
				//EEPROM.put(eePromAddress_Mov, configMove);
#ifdef DEBUG
				Serial.print(axisId_Char);
				Serial.println(configSync.axisId);
#endif // DEBUG
				break;
			}

			case PAGE_ROSE:
			{
				configRose.axisId = axisId;
				EEPROM.put(eePromAddress_Rose, configRose);
				break;
			}


			}

#ifdef DEBUG
			Serial.print(axisId_Char);
			Serial.println(axisId);
#endif // DEBUG

			break;
		}
		case 67: // C - Used to rotate spindle in Greek Key 
		{
			break;
		}
		case 68: // D - Rec Style: Triangle, Square, Sawtooth, Sine
		{
			configRec.style = GetSerialInteger();
			EEPROM.put(eePromAddress_Rec, configRec);
			break;
		}
		case 69: //E - Index by divisions or degrees
		{
			switch (configIndex_Prime.indexId)
			{
			case INDEX_1:
			{
				// Set degreeOrDivision
				configIndex_1.degreeOrDivision = GetSerialIntegerOnly();
#ifdef DEBUG
				Serial.print(index1_Char);
				Serial.print(degreeDivision_Char);
				Serial.println(configIndex_1.degreeOrDivision);
#endif // DEBUG
				EEPROM.put(eePromAddress_Ind_1, configIndex_1);
				break;
			}
			case INDEX_2:
			{
				// Set degreeOrDivision
				configIndex_2.degreeOrDivision = GetSerialIntegerOnly();
#ifdef DEBUG
				Serial.print(index2_Char);
				Serial.print(degreeDivision_Char);
				Serial.println(configIndex_2.degreeOrDivision);
#endif // DEBUG
				EEPROM.put(eePromAddress_Ind_2, configIndex_2);
				break;
			}
			case INDEX_3:
			{
				// Set degreeOrDivision
				configIndex_3.degreeOrDivision = GetSerialIntegerOnly();
#ifdef DEBUG
				Serial.print(index3_Char);
				Serial.print(degreeDivision_Char);
				Serial.println(configIndex_3.degreeOrDivision);
#endif // DEBUG
				EEPROM.put(eePromAddress_Ind_3, configIndex_3);
				break;
			}
			case INDEX_4:
			{
				// Set degreeOrDivision
				configIndex_4.degreeOrDivision = GetSerialIntegerOnly();
#ifdef DEBUG
				Serial.print(index4_Char);
				Serial.print(degreeDivision_Char);
				Serial.println(configIndex_4.degreeOrDivision);
#endif // DEBUG
				EEPROM.put(eePromAddress_Ind_4, configIndex_4);
				break;
			}
			case INDEX_5:
			{
				// Set degreeOrDivision
				configIndex_5.degreeOrDivision = GetSerialIntegerOnly();
#ifdef DEBUG
				Serial.print(index5_Char);
				Serial.print(degreeDivision_Char);
				Serial.println(configIndex_5.degreeOrDivision);
#endif // DEBUG
				EEPROM.put(eePromAddress_Ind_5, configIndex_5);
				break;
			}
			}

			break;
		}
		case 70: // F - Rose: Radial or axial
		{
			configRose.radial_Axial = GetSerialInteger();
			EEPROM.put(eePromAddress_Rose, configRose);
			break;
		}
		case 71: // G - EStop
		{
			configSetup.eStop = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print("eStop:  ");
			Serial.println(configSetup.eStop);
#endif // DEBUG
			break;
		}
		case 72: // H - Multi: Return multiple motors
		{
			ReturnToStartPosition_Multi();
			break;
		}
		case 73: // I-SyncZ Helix Type
		{
			configSync.helixType = GetSerialInteger();
			EEPROM.put(eePromAddress_Sync, configSync);
#ifdef DEBUG
			Serial.print(helixType_Char);
			Serial.println(configSync.helixType);
#endif // DEBUG
			break;
		}
		case 74: // J - Sync:Z In
		{
			int directionSpindle = 1;
			int directionAxis = 1;
#ifdef DEBUG
			Serial.print("helixType: ");
			Serial.println(configSync.helixType);
#endif // DEBUG

			switch (configSync.helixType)
			{
				case 0: // Left for right handed Z axis leadscrew, Right for left handed Z axis leadscrew.
				case 48:
				{
					directionAxis = DIR_CCW;// 0; // CCW
					directionSpindle = DIR_CCW;// 0; //CCW
					break;
				}
				case 1: //Right for right handed Z axis leadscrew, Left for left handed Z axis leadscrew.
				case 49:
				{
					directionAxis = DIR_CCW; // CCW
					directionSpindle = DIR_CW; //CW
					break;
				}
			}

			Sync(directionSpindle, directionAxis);
			break;
		}
		case 75: // K - Sync: Z Out 
		{
			int directionSpindle = 1;
			int directionAxis = 1;

			Serial.print("helixType: ");
			Serial.println(configSync.helixType);
			switch (configSync.helixType)
			{
				case 0:// Left for right handed Z axis leadscrew, Right for left handed Z axis leadscrew.
				case 48:
				{
					directionAxis = DIR_CW; // CW
					directionSpindle = DIR_CW; // CW
					break;
				}
				case 1: //Right for right handed Z axis leadscrew, Left for left handed Z axis leadscrew.
				case 49:
				{
					directionAxis = DIR_CW; // CW
					directionSpindle = DIR_CCW;//0; // CCW
					break;
				}
			}

			Sync(directionSpindle, directionAxis);
			break;
		}
		case 76: // L - Greek Key File: Segment or Actual
		{
			configGreekKey.segmentOrActual = GetSerialInteger();// (int)GetSerialFloat(serialId);
#ifdef DEBUG
			Serial.print(segmentActual_Char);
			Serial.println(configGreekKey.segmentOrActual);
#endif // DEBUG
			EEPROM.put(eePromAddress_Grk, configGreekKey);
			break;
		}
		case 77: // M - Greek Key File: Pattern Count
		{
			configGreekKey.patternCount_File = (int)GetSerialFloat(serialId);//  GetSerialInteger();
#ifdef DEBUG
			Serial.print(patternCount_Char);
			Serial.println(configGreekKey.patternCount_File);
#endif // DEBUG
			EEPROM.put(eePromAddress_Grk, configGreekKey);
			break;
		}
		case 78: // N - GetFileListFromSD
		{
#ifdef DEBUG
			Serial.print("Call_78:   ");
			Serial.println(currentFileIndex);
				
			Serial.print("PageCallerId: ");
			Serial.println(pageCallerId);

#endif // DEBUG
			switch (pageCallerId)
			{
				case PAGE_PROGRAM:
				case PAGE_INDEX:
				{
	#ifdef DEBUG				
					Serial.print("GetFileList_SD_78: ");
					Serial.println(currentFileIndex);

	#endif // DEBUG
					//GetFileListFromSD(currentFileIndex);
					GetFileList_SD(currentFileIndex);
					break;
				}
				case PAGE_INI:
				{
	#ifdef DEBUG				
					Serial.print("GetIniFileListFromSD_78: ");
					Serial.println(currentFileIndex);

	#endif // DEBUG
					//GetIniFileListFromSD(currentFileIndex);
					GetIniFileListFromSD(0);
					break;
				}
			}


			break;
		}
		case 79: // O - Setup: Alt X Distance per revolution (Text)
		{
			configSetup.distancePerRev_XAlt = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(distance_Char);
			Serial.println(configSetup.distancePerRev_XAlt, 5);
#endif // DEBUG
			break;
		}
		case 80: // P - Setup: Keep steppers enabled
		{
			configSetup.keepSteppersEnabled = GetSerialInteger();

#ifdef DEBUG
			Serial.print("configSetup.keepSteppersEnabled:");
			Serial.println(configSetup.keepSteppersEnabled);
#endif // DEBUG
			// All
			const char* pageMore_c1_0 = "pageMore.c1.val=0";
			const char* pageMore_c1_1 = "pageMore.c1.val=1";
			// Spindle
			const char* pageMore_c3_0 = "pageMore.c3.val=0";
			const char* pageMore_c3_1 = "pageMore.c3.val=1";
			// Z
			const char* pageMore_c5_0 = "pageMore.c5.val=0";
			const char* pageMore_c5_1 = "pageMore.c5.val=1";
			// X
			const char* pageMore_c7_0 = "pageMore.c7.val=0";
			const char* pageMore_c7_1 = "pageMore.c7.val=1";
			// M3
			const char* pageMore_c9_0 = "pageMore.c9.val=0";
			const char* pageMore_c9_1 = "pageMore.c9.val=1";
			// M4
			const char* pageMore_c11_0 = "pageMore.c11.val=0";
			const char* pageMore_c11_1 = "pageMore.c11.val=1";

			// 0 = Disabled, 1 = Enabled
			// Enable or disable the steppers
			if (configSetup.keepSteppersEnabled == 1) // Enable all steppers
			{
				// Enable all steppers
				configSetup.keepSpindleEnabled = 1;
				configSetup.keepZEnabled = 1;
				configSetup.keepXEnabled = 1;
				configSetup.keepM3Enabled = 1;
				configSetup.keepM4Enabled = 1;

				SetEnable(ID_SPINDLE, true, true);
				SetEnable(ID_AXIS_Z, true, true);
				SetEnable(ID_AXIS_X, true, true);
				SetEnable(ID_AXIS_3, true, true);
				SetEnable(ID_AXIS_4, true, true);

				SerialPrint(pageMore_c1_1);
				SerialPrint(nextionEnd);
				SerialPrint(pageMore_c3_1);
				SerialPrint(nextionEnd);
				SerialPrint(pageMore_c5_1);
				SerialPrint(nextionEnd);
				SerialPrint(pageMore_c7_1);
				SerialPrint(nextionEnd);
				SerialPrint(pageMore_c9_1);
				SerialPrint(nextionEnd);
				SerialPrint(pageMore_c11_1);
				SerialPrint(nextionEnd);
			}
			else // Disable all steppers
			{
				configSetup.keepSpindleEnabled = 0;
				configSetup.keepZEnabled = 0;
				configSetup.keepXEnabled = 0;
				configSetup.keepM3Enabled = 0;
				configSetup.keepM4Enabled = 0;

				SerialPrint(pageMore_c1_0);
				SerialPrint(nextionEnd);
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);

				SerialPrint(pageMore_c3_0);
				SerialPrint(nextionEnd);
				SerialPrint(pageMore_c5_0);
				SerialPrint(nextionEnd);
				SerialPrint(pageMore_c7_0);
				SerialPrint(nextionEnd);
				SerialPrint(pageMore_c9_0);
				SerialPrint(nextionEnd);
				SerialPrint(pageMore_c11_0);
				SerialPrint(nextionEnd);


				//if (configSetup.keepSpindleEnabled == 1)
				//{
				//	// Enable Spindle
				//	SetEnable(ID_SPINDLE, true, true);
				//	SerialPrint(pageMore_c3_1);
				//	SerialPrint(nextionEnd);
				//}
				//else
				//{
				//	// Disable Spindle
				//	SetEnable(ID_SPINDLE, false, true);
				//	SerialPrint(pageMore_c3_0);
				//	SerialPrint(nextionEnd);
				//}

				//if (configSetup.keepZEnabled == 1)
				//{
				//	// Enable Z
				//	SetEnable(ID_AXIS_Z, true, true);
				//	SerialPrint(pageMore_c5_1);
				//	SerialPrint(nextionEnd);
				//}
				//else
				//{
				//	// Disable Z
				//	SetEnable(ID_AXIS_Z, false, true);
				//	SerialPrint(pageMore_c5_0);
				//	SerialPrint(nextionEnd);
				//}

				//if (configSetup.keepXEnabled == 1)
				//{
				//	// Enable X
				//	SetEnable(ID_AXIS_X, true, true);
				//	SerialPrint(pageMore_c7_1);
				//	SerialPrint(nextionEnd);
				//}
				//else
				//{
				//	// Disable X
				//	SetEnable(ID_AXIS_X, false, true);
				//	SerialPrint(pageMore_c7_0);
				//	SerialPrint(nextionEnd);
				//}

				//if (configSetup.keepM3Enabled == 1)
				//{
				//	// Enable M3
				//	SetEnable(ID_AXIS_3, true, true);
				//	SerialPrint(pageMore_c9_1);
				//	SerialPrint(nextionEnd);
				//}
				//else
				//{
				//	// Disable M3
				//	SetEnable(ID_AXIS_3, false, true);
				//	SerialPrint(pageMore_c9_0);
				//	SerialPrint(nextionEnd);
				//}

				//if (configSetup.keepM4Enabled == 1)
				//{
				//	// Enable M4
				//	SetEnable(ID_AXIS_4, true, true);
				//	SerialPrint(pageMore_c11_1);
				//	SerialPrint(nextionEnd);
				//}
				//else
				//{
				//	// Disable M4
				//	SetEnable(ID_AXIS_4, false, true);
				//	SerialPrint(pageMore_c11_0);
				//	SerialPrint(nextionEnd);
				//}

			}
			EEPROM.put(eePromAddress_Setup, configSetup);
			break;
		}
		case 81: // Q - Index1 counter clockwise
		{
			switch (configIndex_Prime.indexId)
			{
			case INDEX_1:
			{
				if (configIndex_1.fileOrFixed == FILE_SD)
				{

					IndexFromFile(DIR_CCW);
				}
				else
				{
					//IndexSpindle(DIR_CCW);
					Index(DIR_CCW);
				}

				break;
			}
			case INDEX_2:
			{
				if (configIndex_2.fileOrFixed == FILE_SD)
				{
					IndexFromFile(DIR_CCW);
				}
				else
				{
					//IndexSpindle(DIR_CCW);
					Index(DIR_CCW);
				}

				break;
			}
			case INDEX_3:
			{
				if (configIndex_3.fileOrFixed == FILE_SD)
				{
					IndexFromFile(DIR_CCW);
				}
				else
				{
					//IndexSpindle(DIR_CCW);
					Index(DIR_CCW);
				}

				break;
			}
			case INDEX_4:
			{
				if (configIndex_4.fileOrFixed == FILE_SD)
				{
					IndexFromFile(DIR_CCW);
				}
				else
				{
					//IndexSpindle(DIR_CCW);
					Index(DIR_CCW);
				}

				break;
			}
			case INDEX_5:
			{
				if (configIndex_5.fileOrFixed == FILE_SD)
				{
					IndexFromFile(DIR_CCW);
				}
				else
				{
					//IndexSpindle(DIR_CCW);
					Index(DIR_CCW);
				}

				break;
			}
			}


			break;
		}
		case 82: // R - Index1 Clockwise
		{

			badFilename = false;
#ifdef DEBUG
			Serial.print(indexId_Char);
			Serial.println(configIndex_Prime.indexId);
			Serial.print(index1_Char);
			Serial.print(fileOrFixed_Char);
			Serial.println(configIndex_1.fileOrFixed);
#endif // DEBUG
			switch (configIndex_Prime.indexId)
			{
			case INDEX_1:
			{
				if (configIndex_1.fileOrFixed == FILE_SD)
				{
					IndexFromFile(DIR_CW);
				}
				else
				{
					//IndexSpindle(DIR_CW);
					Index(DIR_CW);
				}
				break;
			}
			case INDEX_2:
			{
				if (configIndex_2.fileOrFixed == FILE_SD)
				{
					IndexFromFile(DIR_CW);
				}
				else
				{
					//IndexSpindle(DIR_CW);
					Index(DIR_CW);
				}
				break;
			}
			case INDEX_3:
			{
				if (configIndex_3.fileOrFixed == FILE_SD)
				{
					IndexFromFile(DIR_CW);
				}
				else
				{
					//IndexSpindle(DIR_CW);
					Index(DIR_CW);
				}

				break;
			}
			case INDEX_4:
			{
				if (configIndex_4.fileOrFixed == FILE_SD)
				{
					IndexFromFile(DIR_CW);
				}
				else
				{
					//IndexSpindle(DIR_CW);
					Index(DIR_CW);
				}

				break;
			}
			case INDEX_5:
			{
				if (configIndex_5.fileOrFixed == FILE_SD)
				{
					IndexFromFile(DIR_CW);
				}
				else
				{
					//IndexSpindle(DIR_CW);
					Index(DIR_CW);
				}

				break;
			}
			}

			break;
		}
		case 83: // S - Stop Steppers - Implemented in individual methods
		{

			break;
		}
		case 84: // T - Rose: n
		{
			configRose.n = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rose, configRose);

			kFactor = configRose.n / configRose.d;
			SerialPrint("pageRose.t103.txt=");
			SerialWrite(0x22);
			SerialPrint(kFactor, 4);
			SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
			Serial.print(rose_N_Char);
			Serial.println(configRose.n);
			Serial.print(rose_D_Char);
			Serial.println(configRose.d);
			Serial.print("kFactor: ");
			Serial.println(kFactor);
#endif // DEBUG


			break;
		}
		case 85: //U - Greek Key File: Axis Segment Length
		{
			configGreekKey.segmentLength_File = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Grk, configGreekKey);
#ifdef DEBUG
			Serial.print(segmentLength_Char);
			Serial.println(configGreekKey.segmentLength_File);
#endif // DEBUG
			break;
		}
		case 86: // V - Stop spindle when limit switch triggered
		{
			configSetup.limit_StopSpindle = GetSerialInteger();
			EEPROM.put(eePromAddress_Setup, configSetup);

			const char* pageLimits_c1_0 = "pageLimits.c1.val=0";
			const char* pageLimits_c1_1 = "pageLimits.c1.val=1";
#ifdef DEBUG
			Serial.print("StopSpindle: ");
			Serial.println(configSetup.limit_StopSpindle);
#endif // DEBUG
			if (configSetup.limit_StopSpindle)
			{
				SerialPrint(pageLimits_c1_1);
			}
			else
			{
				SerialPrint(pageLimits_c1_0);
			}
			SerialPrint(nextionEnd);

			break;
		}
		case 87: // W - Shared: Radial or Axial
		{
			int radialOrAxial = GetSerialInteger();
			configRec.radial_Axial = radialOrAxial;
			configGreekKey.radialOrAxial_File = radialOrAxial;
			configGreekKey.radialOrAxial_Pattern = radialOrAxial;
			EEPROM.put(eePromAddress_Rec, configRec);
			EEPROM.put(eePromAddress_Grk, configGreekKey);
			break;
		}
		case 88:  // X - Sync: Variable Pitch
		{
			configSync.variablePitch = GetSerialInteger();
			EEPROM.put(eePromAddress_Sync, configSync);
			break;
		}
		case 89:  // Y - Rose: d
		{
			configRose.d = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rose, configRose);

			kFactor = configRose.n / configRose.d;
			SerialPrint("pageRose.t103.txt=");
			SerialWrite(0x22);
			SerialPrint(kFactor,4);
			SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
			Serial.print(rose_D_Char);
			Serial.println(configRose.d);
#endif // DEBUG
			break;
		}
		case 90:  // Z - Main: Axis Clockwise
		{
			Main_TwoSteppers(DIR_CW, DIR_CW, configMain.axisId);

			break;
		}
		case 91:  // [ - Main: Axis Counterclockwise
		{
			Main_TwoSteppers(DIR_CCW, DIR_CCW, configMain.axisId);
			break;
		}
		case 92: // \ - *** Don't Use***
		{
			break;
		}
		case 93: // ] - Sync: Revolutions or Degrees
		{
#ifdef DEBUG
			Serial.print("1.RevolutionsOrDegrees:  ");
			Serial.println(configSync.spindle_RevolutionsOrDegrees);
#endif // DEBUG

			int newVal = GetSerialInteger();
#ifdef DEBUG
			Serial.print("a.newVal:  ");
			Serial.println(newVal);
#endif // DEBUG
			configSync.spindle_RevolutionsOrDegrees = (int32_t)newVal;
#ifdef DEBUG
			Serial.print("2.RevolutionsOrDegrees:  ");
			Serial.println(configSync.spindle_RevolutionsOrDegrees);
#endif // DEBUG
			EEPROM.put(eePromAddress_Sync, configSync);
#ifdef DEBUG
			Serial.print("3.RevolutionsOrDegrees:  ");
			Serial.println(configSync.spindle_RevolutionsOrDegrees);
#endif // DEBUG
			break;
		}
		case 94: // ^ - Enable stepper
		{
			int axisId = GetSerialInteger();
#ifdef DEBUG
			Serial.print(axisId_Char);
			Serial.println(axisId);
#endif // DEBUG
			switch (axisId)
			{
			case ID_AXIS_Z:
			{
				SetEnable(ID_AXIS_Z, true, true);
				break;
			}
			case ID_AXIS_X:
			{
				SetEnable(ID_AXIS_X, true, true);
				break;
			}
			case ID_AXIS_3:
			{
				SetEnable(ID_AXIS_3, true, true);
				break;
			}
			case ID_AXIS_4:
			{
				SetEnable(ID_AXIS_4, true, true);
				break;
			}
			case ID_SPINDLE:
			{
				SetEnable(ID_SPINDLE, true, true);
				break;
			}
			}
			break;
		}
		case 95: //_ - Disable stepper
		{
			// Manually disable stepper
			int axisId = GetSerialInteger();
			switch (axisId)
			{
				case ID_AXIS_Z:
				{
					SetEnable(ID_AXIS_Z, false, false);
					//SerialPrint("gkZEnable=0");
					//SerialPrint(nextionEnd);
					break;
				}
				case ID_AXIS_X:
				{
					SetEnable(ID_AXIS_X, false, false);
					//SerialPrint("gkXEnable=0");
					//SerialPrint(nextionEnd);
					break;
				}
				case ID_AXIS_3:
				{
					SetEnable(ID_AXIS_3, false, false);
					//SerialPrint("gkM3Enable=0");
					//SerialPrint(nextionEnd);
					break;
				}
				case ID_AXIS_4:
				{
					SetEnable(ID_AXIS_4, false, false);
					SerialPrint("gkM4Enable=0");
					SerialPrint(nextionEnd);
					break;
				}
				case ID_SPINDLE:
				{
					SetEnable(ID_SPINDLE, false, false);
					//SerialPrint("gkSpindleEnable=0");
					//SerialPrint(nextionEnd);
					break;
				}
			}
			break;
		}
		case 96: // ' - *** Don't Use***
		{
			break;
		}
		case 97: // a - Rose: Spindle revolutions
		{
			configRose.spindleRevolutions = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rose, configRose);
#ifdef DEBUG
			Serial.print("Spindle Revolutions-a97: ");
			Serial.println(configRose.spindleRevolutions);
#endif // DEBUG
			break;
		}
		case 98: // b - Test EEPROM settings Setup screen
		{
			TestEEPROMSetup();
			break;
		}
		case 99: // c - Cancel/Stop Axis  
		{
			// Implemented in individual methods
			break;
		}
		case 100: // d - pageMulti Clockwise
		{
#ifdef DEBUG
			Serial.print("case 100 CW axisId: ");
			Serial.println(configMulti.axisId);
#endif // DEBUG
			OneRunStepper(DIR_CW);

			break;
		}
		case 101: // e - pageMulti CounterClockwise
		{
#ifdef DEBUG
			Serial.print("case 101 CCW axisId: ");
			Serial.println(configMulti.axisId);
#endif // DEBUG
			OneRunStepper(DIR_CCW);

			break;
		}
		case 102: // f - pageRec MinusLast
		{
			configRec.noLast = GetSerialInteger();
			EEPROM.put(eePromAddress_Rec, configRec);
			break;
		}
		case 103: // g - pageMulti: TargetDistance-Z
		{
			configMulti.targetDistance_Z = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Multi, configMulti);
			break;
		}
		case 104: // h - pageMulti: TargetDistance-X
		{
			configMulti.targetDistance_X = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Multi, configMulti);
#ifdef DEBUG
			Serial.print("2.configMulti.targetDistance_X: ");
			Serial.println(configMulti.targetDistance_X);
#endif // DEBUG
			break;
		}
		case 105: // i - Rose pattern CCW
		{

#ifdef DEBUG
			Serial.print(axisId_Char);
			Serial.print("   CCW: ");
			Serial.println(configRose.axisId);
#endif // DEBUG
			RoseRadial(DIR_CCW);
			break;
		}
		case 106: // j - pageMulti: TargetDistance-M3
		{
			configMulti.targetDistance_M3 = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Multi, configMulti);
			break;
		}
		case 107: // k - Main: Spindle Clockwise
		{
			Main_TwoSteppers(DIR_CW, DIR_CW, ID_SPINDLE);
			break;
		}
		case 108: // l - Main: Spindle counter clockwise
		{
			Main_TwoSteppers(DIR_CCW, DIR_CCW, ID_SPINDLE);
			break;
		}
		case 109: // m - Run Multi
		{
			Multi_Sync();
			break;
		}
		case 110: // n - Spindle Speed Percentage
		{
#ifdef DEBUG

			Serial.println("Enter case 110: >>>>>>>>>>>>>>>>>>>>>>>>>>");
			Serial.print("pageCallerId: ");
			Serial.println(pageCallerId);
#endif // DEBUG
			GetSpindleSpeed();

			break;
		}
		case 111: // o - Axis Speed Percentage
		{
#ifdef DEBUG

			Serial.println("Enter case 111: >>>>>>>>>>>>>>>>>>>>>>>>>>");
			Serial.print("pageCallerId: ");
			Serial.println(pageCallerId);
#endif // DEBUG
			GetAxisSpeed();

			break;
		}
		case 112: // p - Setup: Spindle Microsteps
		{
			configSetup.microsteps_Spindle = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);

			break;
		}
		case 113: // q - M4 axis microsteps
		{
			configSetup.microsteps_M4 = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
			break;
		}
		case 114: // r - Setup: Spindle FullSteps
		{
			configSetup.steps360_Spindle = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(steps360_Char);
			Serial.println(configSetup.steps360_Spindle);
#endif // DEBUG
			break;
		}
		case 115: // s - Setup: Spindle Gear Ratio
		{
			configSetup.gearRatio_Spindle = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);

			// Reset synchro_Ratio
			synchro_Ratio = configSetup.gearRatio_M3 / configSetup.gearRatio_Spindle;
#ifdef DEBUG
			Serial.print(gearRatio_Char);
			Serial.println(configSetup.gearRatio_Spindle);
#endif // DEBUG
			break;
		}
		case 116: // t - Setup M3: Distance per revolution
		{
			configSetup.distancePerRev_M3 = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(distance_Char);
			Serial.println(configSetup.distancePerRev_M3, 5);
#endif // DEBUG
			break;
		}
		case 117: // u - Setup: Polarity M4 (High or Low)
		{
			int polarityM4 = GetSerialInteger();

			// true (1): LOW  false (0): HIGH
			polarityM4 >= 1 ? (configSetup.polarity_M4 = true) : (configSetup.polarity_M4 = false);
			EEPROM.put(eePromAddress_Setup, configSetup);

			const char* pageMotor_4_t59 = "pageMotor_4.t59.txt=";
			const char* lowChar = "Low";
			const char* highChar = "High";
			SerialPrint(pageMotor_4_t59);
			SerialWrite(0x22);
			SerialPrint(configSetup.polarity_M4 ? lowChar : highChar);
			SerialPrint(nextionQuoteEnd);
			break;
		}
		case 118: // v - M3 axis microsteps
		{
			configSetup.microsteps_M3 = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
			break;
		}
		case 119: // w - M3 axis Steps/360 
		{
			configSetup.steps360_M3 = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(steps360_Char);
			Serial.println(configSetup.steps360_M3);
#endif // DEBUG
			break;
		}
		case 120: // x - M3 axis Gear Ratio
		{
			configSetup.gearRatio_M3 = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);

			// Reset synchro_Ratio
			synchro_Ratio = configSetup.gearRatio_M3 / configSetup.gearRatio_Spindle;
#ifdef DEBUG
			Serial.print(gearRatio_Char);
			Serial.println(configSetup.gearRatio_M3);
#endif // DEBUG
			break;
		}
		case 121: // y - Z Axis Microsteps
		{
			configSetup.microsteps_Z = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
			break;
		}
		case 122: // z - Z Axis FullSteps
		{
			configSetup.steps360_Z = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(steps360_Char);
			Serial.println(configSetup.steps360_Z);
#endif // DEBUG
			break;
		}
		case 123: // { - Z Distance per revolution
		{
			configSetup.distancePerRev_Z = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(distance_Char);
			Serial.println(configSetup.distancePerRev_Z, 5);
#endif // DEBUG
			break;
		}
		case 124: // | - Show all Teensy EEPROM values
		{
			TestAllTeensyEEPROMValues();
			break;
		}
		case 125: // } - Show Axis Id
		{
#ifdef DEBUG


			Serial.print("configMain.axisId: ");
			Serial.println(configMain.axisId);
			Serial.print("configOne.axisId: ");
			Serial.println(configMulti.axisId);
			Serial.print("configIndex_Main.indexId: ");
			Serial.println(configIndex_Prime.indexId);
			Serial.print("configMove.axisId: ");
			Serial.println(configMove.axisId);
			Serial.print("configSync.axisId: ");
			Serial.println(configSync.axisId);
			Serial.print("configRec.axisId: ");
			Serial.println(configRec.axisId);
			Serial.print("configGreekKey.axisId: ");
			Serial.println(configGreekKey.axisId);
			Serial.print("configRose.axisId: ");
			Serial.println(configRose.axisId);
#endif // DEBUG
			break;
		}
		case 126: // ~ - Multi: target distance Spindle
		{
			configMulti.targetDistance_Spindle = GetSerialFloat(serialId);
#ifdef DEBUG
			Serial.print("targetDistance_Spindle:");
			Serial.println(configMulti.targetDistance_Spindle);
#endif // DEBUG
			EEPROM.put(eePromAddress_Multi, configMulti);
			break;
		}
		case 127: // Don't use
		{
			break;
		}
		case 128: // Don't use
		{
			break;
		}
		case 129: // Don't use
		{
			break;
		}
		case 130: // Don't use
		{
			break;
		}
		case 131: // Don't use
		{
			break;
		}
		case 132: // Don't use
		{
			break;
		}
		case 133: // Don't use
		{
			break;
		}
		case 134: // Don't use
		{
			break;
		}
		case 135: // Don't use
		{
			break;
		}
		case 136: // Don't use
		{
			break;
		}
		case 137: // Don't use
		{
			break;
		}
		case 138: // Don't use
		{
			break;
		}
		case 139: // Don't use
		{
			break;
		}
		case 140: // Don't use
		{
			break;
		}
		case 141: // Don't use
		{
			break;
		}
		case 142: // Don't use
		{
			break;
		}
		case 143: // Don't use
		{
			break;
		}
		case 144: // Don't use
		{
			break;
		}
		case 145: // Don't use
		{
			break;
		}
		case 146: // Don't use
		{
			break;
		}
		case 147: // Don't use
		{
			break;
		}
		case 148: // Don't use
		{
			break;
		}
		case 149: // Don't use
		{
			break;
		}
		case 150: // Don't use
		{
			break;
		}
		case 151: // Don't use
		{
			break;
		}
		case 152: // Don't use
		{
			break;
		}
		case 153: // Don't use
		{
			break;
		}
		case 154: // Don't use
		{
			break;
		}
		case 155: // Don't use
		{
			break;
		}
		case 156: // Don't use
		{
			break;
		}
		case 157: // Don't use
		{
			break;
		}
		case 158: // Don't use
		{
			break;
		}
		case 159: // Don't use
		{
			break;
		}
		case 160: // Don't use
		{
			break;
		}
		case 161: // � - pageLimits: NC or NO
		{
			configSetup.limit_NCorNO = GetSerialInteger();
#ifdef DEBUG
			Serial.print("configSetup.limit_NCorNO :");
			Serial.println(configSetup.limit_NCorNO);
#endif // DEBUG

			EEPROM.put(eePromAddress_Setup, configSetup);

			const char* pageLimits_c2_0 = "pageLimits.c2.val=0";
			const char* pageLimits_c2_1 = "pageLimits.c2.val=1";
			const char* pageLimits_c3_0 = "pageLimits.c3.val=0";
			const char* pageLimits_c3_1 = "pageLimits.c3.val=1";

			if (configSetup.limit_NCorNO == 0)
			{

				SerialPrint(pageLimits_c2_1);
				SerialPrint(nextionEnd);
				SerialPrint(pageLimits_c3_0);
				SerialPrint(nextionEnd);
			}
			else
			{
				SerialPrint(pageLimits_c2_0);
				SerialPrint(nextionEnd);
				SerialPrint(pageLimits_c3_1);
				SerialPrint(nextionEnd);
			}

			break;
		}
		case 162: // � - Setup: M4: Radial or Lineal
		{
			configSetup.radialOrLinear_M4 = GetSerialInteger();
			// Radial = 0, Linear = 1

			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print("radialOrLinear_Axis_M4: ");
			Serial.println(configSetup.radialOrLinear_M4);
#endif // DEBUG
			const char* pageMotor_4_c0_0 = "pageMotor_4.c0.val=0";
			const char* pageMotor_4_c0_1 = "pageMotor_4.c0.val=1";
			const char* pageMotor_4_c1_0 = "pageMotor_4.c1.val=0";
			const char* pageMotor_4_c1_1 = "pageMotor_4.c1.val=1";
			// True=Linear, False = Radial
			if (configSetup.radialOrLinear_M4)
			{
				SerialPrint(pageMotor_4_c0_0);
				SerialPrint(nextionEnd);
				SerialPrint(pageMotor_4_c1_1);
				SerialPrint(nextionEnd);
			}
			else
			{
				SerialPrint(pageMotor_4_c0_1);
				SerialPrint(nextionEnd);
				SerialPrint(pageMotor_4_c1_0);
				SerialPrint(nextionEnd);
			}
			break;
		}
		case 163: // � - TestEEPROM_Limits
		{
			TestEEPROM_Limits();
			break;
		}
		case 164: // � - TestEEPROM_Returns
		{
			TestEEPROM_Returns();
			break;
		}
		case 165: // � - Main: X Axis CCW
		{
			Main_TwoSteppers(DIR_CCW, DIR_CCW, ID_AXIS_X);
			break;
		}
		case 166: // � - Main: X Axis CW
		{
			Main_TwoSteppers(DIR_CW, DIR_CW, ID_AXIS_X);
			break;
		}
		case 167: // � - M4 Distance/360
		{
			configSetup.steps360_M4 = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
//#ifdef DEBUG
			Serial.print(distance_Char);
			Serial.println(configSetup.steps360_M4);
//#endif // DEBUG
			break;
		}
		case 168: // � - Setup M4: Distance per revolution
		{
			configSetup.distancePerRev_M4 = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(distance_Char);
			Serial.println(configSetup.distancePerRev_M4, 5);
#endif // DEBUG
			break;
		}
		case 169: // � - M4 axis Gear Ratio
		{
			configSetup.gearRatio_M4 = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(gearRatio_Char);
			Serial.println(configSetup.gearRatio_M4);
#endif // DEBUG
			break;
		}
		case 170: // � - Setup: Cutter Motor Pin
		{
			int nueValue = GetSerialInteger();
			configSetup.auxillaryPin = nueValue;
			//configSetup.cutterMotorPin = (int)GetSerialFloat(serialId);

#ifdef DEBUG
			Serial.print("nueValue:                    ");
			Serial.println(nueValue);
			Serial.print("configSetup.cutterMotorPin:  ");
			Serial.println(configSetup.auxillaryPin);
#endif // DEBUG
			EEPROM.put(eePromAddress_Setup, configSetup);
			break;
		}
		case 171: // � - Main: M3 Axis CCW
		{
			Main_TwoSteppers(DIR_CCW, DIR_CCW, ID_AXIS_3);
			break;
		}
		case 172: // � - Main: M3 Axis CW
		{
			Main_TwoSteppers(DIR_CW, DIR_CW, ID_AXIS_3);
			break;
		}
		case 173: // Don't use 
		{
			break;
		}
		case 174: // � - Limit:  M4 Max
		{
			configSetup.limit_Max_M4 = GetSerialFloat(serialId);

			if (configSetup.limit_Max_M4 < 9)
			{
				configSetup.limit_Max_M4 = 56;
			}
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(m4_LimitMax_Char);
			Serial.println(configSetup.limit_Max_Z);
#endif // DEBUG
			break;
		}
		case 175: // � - Limit:  M4 Min
		{
			configSetup.limit_Min_M4 = GetSerialFloat(serialId);
			if (configSetup.limit_Min_M4 < 9)
			{
				configSetup.limit_Min_M4 = 55;
			}
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(m4_LimitMin_Char);
			Serial.println(configSetup.limit_Min_Z);
#endif // DEBUG
			break;
		}
		case 176: // � - All: M4 Radius
		{
			configSetup.radiusM4 = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print("radiusM4: ");
			Serial.println(configSetup.radiusM4);
#endif // DEBUG
			break;
		}
		case 177: // � - Not Used
		{

			break;
		}
		case 178: // � - Main: Synchro 
		{
			configMain.synchro_M3_Spindle = GetSerialInteger();
			EEPROM.put(eePromAddress_Main, configMain);
			break;
		}
		case 179: // � - Main: Synchro %
		{
			configMain.synchro_M3_Percentage = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Main, configMain);
			break;
		}
		case 180: // Don't use
		{
			break;
		}
		case 181: // � - Move: Distance (Text)
		{
			float newDistance = GetSerialFloat(serialId);
#ifdef DEBUG
			Serial.print("newDistance: ");
			Serial.println(newDistance);
#endif // Debug
			switch (configMove.axisId)
			{
			case ID_MOVE_AXIS_Z1:
			{
				configMove.distance_MoveZ1 = newDistance;
				break;
			}
			case ID_MOVE_AXIS_Z2:
			{
				configMove.distance_MoveZ2 = newDistance;
#ifdef DEBUG
				Serial.print("AxisId: ");
				Serial.println(configMove.axisId);
				Serial.print("distance_MoveZ2: ");
				Serial.println(configMove.distance_MoveZ2);
#endif // Debug
				break;
			}
			case ID_MOVE_AXIS_X1:
			{
				configMove.distance_MoveX1 = newDistance;
				break;
			}
			case ID_MOVE_AXIS_X2:
			{
				configMove.distance_MoveX2 = newDistance;
#ifdef DEBUG
				Serial.print("AxisId: ");
				Serial.println(configMove.axisId);
				Serial.print("distance_MoveX2: ");
				Serial.println(configMove.distance_MoveX2);
#endif // Debug
				break;
			}
			case ID_MOVE_AXIS_M3_1:
			{
				configMove.distance_MoveM3_1 = newDistance;
				break;
			}
			case ID_MOVE_AXIS_M3_2:
			{
				configMove.distance_MoveM3_2 = newDistance;
				break;
			}
			case ID_MOVE_AXIS_M4_1:
			{
				configMove.distance_MoveM4_1 = newDistance;
				break;
			}
			case ID_MOVE_AXIS_M4_2:
			{
				configMove.distance_MoveM4_2 = newDistance;
				break;
			}
			}

			EEPROM.put(eePromAddress_Mov, configMove);
#ifdef DEBUG

			Serial.print("newDistance: ");
			Serial.println(newDistance);
#endif // DEBUG
			break;
		}
		case 182: // � - Greek Key: Pattern Type  (2 through 7)
		{
			int pattern = GetSerialInteger();// 

			configGreekKey.patternId = pattern;
			EEPROM.put(eePromAddress_Grk, configGreekKey);

			break;
		}
		case 183: // � - Move:  CCW
		{
			MoveAxis(configMove.axisId, DIR_CCW);
			break;
		}
		case 184: // � - Move: CW
		{
			MoveAxis(configMove.axisId, DIR_CW);
			break;
		}
		case 185: // � - Axis Max speed
		{
#ifdef DEBUG
			Serial.print("case 185-pageCallerId: ");
			Serial.println(pageCallerId);
#endif // DEBUG
			int maxSpd_axis = GetSerialFloat(serialId);
#ifdef DEBUG
			Serial.print("case 185-maxSpd_axis: ");
			Serial.println(maxSpd_axis);
#endif // DEBUG
			switch (pageCallerId)
			{
			case PAGE_MAIN:
			{
				switch (configMain.axisId)
				{
				case ID_AXIS_Z:
				{
					configMain.maxSpd_Z = maxSpd_axis;
					break;
				}
				case ID_AXIS_X:
				{
					configMain.maxSpd_X = maxSpd_axis;
					break;
				}
				case ID_AXIS_3:
				{
					configMain.maxSpd_M3 = maxSpd_axis;
					break;
				}
				case ID_AXIS_4:
				{
					configMain.maxSpd_M4 = maxSpd_axis;
					break;
				}
				}

				EEPROM.put(eePromAddress_Main, configMain);

				break;
			}
			case PAGE_MOVE:
			{
				switch (configMove.axisId)
				{
				case ID_MOVE_AXIS_Z1:
				case ID_MOVE_AXIS_Z2:
				{
					configMove.maxSpd_Z = maxSpd_axis;
					break;
				}
				case ID_MOVE_AXIS_X1:
				case ID_MOVE_AXIS_X2:
				{
					configMove.maxSpd_X = maxSpd_axis;
					break;
				}
				case ID_MOVE_AXIS_M3_1:
				case ID_MOVE_AXIS_M3_2:
				{
					configMove.maxSpd_M3 = maxSpd_axis;
					break;
				}
				case ID_MOVE_AXIS_M4_1:
				case ID_MOVE_AXIS_M4_2:
				{
					configMove.maxSpd_M4 = maxSpd_axis;
					break;
				}
				}

				EEPROM.put(eePromAddress_Mov, configMove);
				break;
			}
			case PAGE_INDEX:
			{

				switch (configIndex_Prime.axisId)
				{
				case ID_AXIS_3:
				{
					configIndex_Prime.maxSpd_M3 = maxSpd_axis;
#ifdef DEBUG
					Serial.print("configIndex_Main.maxSpd_Axis_M3: ");
					Serial.println(configIndex_Prime.maxSpd_M3);
#endif // DEBUG
					break;
				}
				case ID_AXIS_4:
				{
					configIndex_Prime.maxSpd_M4 = maxSpd_axis;
					break;
				}
				}
				EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);

				break;
			}
			case PAGE_MULTI:
			case PAGE_ONE:
			{
#ifdef DEBUG

				Serial.print("pageMulti-configMulti.axisId: ");
				Serial.println(pageCallerId);
#endif // DEBUG
				switch (configMulti.axisId)
				{
				case ID_AXIS_Z:
				{
					configMulti.maxSpd_Z = maxSpd_axis;
#ifdef DEBUG
					Serial.print(maxSpd_Char);
					Serial.println(configMulti.maxSpd_Z);
#endif // DEBUG
					break;
				}
				case ID_AXIS_X:
				{
					configMulti.maxSpd_X = maxSpd_axis;
#ifdef DEBUG
					Serial.print(maxSpd_Char);
					Serial.println(configMulti.maxSpd_X);
#endif // DEBUG
					break;
				}
				case ID_AXIS_3:
				{
					configMulti.maxSpd_M3 = maxSpd_axis;
#ifdef DEBUG
					Serial.print(maxSpd_Char);
					Serial.println(configMulti.maxSpd_M3);
#endif // DEBUG
					break;
				}
				case ID_AXIS_4:
				{
					configMulti.maxSpd_M4 = maxSpd_axis;
#ifdef DEBUG
					Serial.print(maxSpd_Char);
					Serial.println(configMulti.maxSpd_M4);
#endif // DEBUG
					break;
				}

				} // end switch (configOne.axisId)

				EEPROM.put(eePromAddress_Multi, configMulti);

				break;
			}
			case PAGE_SYNC:
			case PAGE_REC:
			case PAGE_GRK:
			case PAGE_PROGRAM:
			{

				switch (configSync.axisId)
				{
				case ID_AXIS_Z:
				{
					configSync.maxSpd_Z = maxSpd_axis;
					configRec.maxSpd_Z = maxSpd_axis;
					configGreekKey.maxSpd_Z = maxSpd_axis;
					break;
				}
				case ID_AXIS_X:
				{
					configSync.maxSpd_X = maxSpd_axis;
					configRec.maxSpd_X = maxSpd_axis;
					configGreekKey.maxSpd_X = maxSpd_axis;
#ifdef DEBUG
					Serial.print("configRec.maxSpd_Axis_X: ");
					Serial.print(configRec.maxSpd_X);
#endif // DEBUG
					break;
				}
				case ID_AXIS_3:
				{
					configSync.maxSpd_M3 = maxSpd_axis;
					configRec.maxSpd_M3 = maxSpd_axis;
					configGreekKey.maxSpd_M3 = maxSpd_axis;
					break;
				}
				case ID_AXIS_4:
				{
					configSync.maxSpd_M4 = maxSpd_axis;
					configRec.maxSpd_M4 = maxSpd_axis;
					configGreekKey.maxSpd_M4 = maxSpd_axis;
					break;
				}
				}
				EEPROM.put(eePromAddress_Sync, configSync);
				EEPROM.put(eePromAddress_Rec, configRec);
				EEPROM.put(eePromAddress_Grk, configGreekKey);

				configPageRec eePromRecPage;
				EEPROM.get(eePromAddress_Rec, eePromRecPage);
#ifdef DEBUG
				Serial.print("eePromRecPage.maxSpd_Axis_X: ");
				Serial.println(eePromRecPage.maxSpd_X);
#endif // DEBUG
				break;
			}
			case PAGE_ROSE:
			{
				switch (configRose.axisId)
				{
				case ID_AXIS_Z:
				{
					configRose.maxSpd_Z = maxSpd_axis;
					break;
				}
				case ID_AXIS_X:
				{
					configRose.maxSpd_X = maxSpd_axis;
					break;
				}
				case ID_AXIS_3:
				{
					configRose.maxSpd_M3 = maxSpd_axis;
					break;
				}
				case ID_AXIS_4:
				{
					configRose.maxSpd_M4 = maxSpd_axis;
					break;
				}
				}

				EEPROM.put(eePromAddress_Rose, configRose);
				break;
			}
			}
			break;
		}
		case 186: // � - Axis Accel
		{
			int accel_axis = GetSerialFloat(serialId);
#ifdef DEBUG
			Serial.print("case 186-accel_axis: ");
			Serial.println(accel_axis);
#endif // DEBUG
			switch (pageCallerId)
			{
				case PAGE_MAIN:
				{
					switch (configMain.axisId)
					{
					case ID_AXIS_Z:
					{
						configMain.accel_Z = accel_axis;
						break;
					}
					case ID_AXIS_X:
					{
						configMain.accel_X = accel_axis;

#ifdef DEBUG
						Serial.print("X-accel_axis: ");
						Serial.println(configMain.accel_X);
#endif // DEBUG
						break;
					}
					case ID_AXIS_3:
					{
						configMain.accel_M3 = accel_axis;
	#ifdef DEBUG
						Serial.print("axisId:");
						Serial.println(configMain.axisId);
						Serial.print("....................accel_Axis_M3:");
						Serial.println(configMain.accel_M3);
	#endif // DEBUG
						break;
					}
					case ID_AXIS_4:
					{
						configMain.accel_M4 = accel_axis;
	#ifdef DEBUG
						Serial.print("axisId:");
						Serial.println(configMain.axisId);
						Serial.print("....................accel_Axis_M4:");
						Serial.println(configMain.accel_M4);
	#endif // DEBUG
						break;
					}
					}
					EEPROM.put(eePromAddress_Main, configMain);
					break;

				}

				case PAGE_MOVE:
				{
					switch (configMove.axisId)
					{
					case ID_MOVE_AXIS_Z1:
					case ID_MOVE_AXIS_Z2:
					{
						configMove.accel_Z = accel_axis;
						break;
					}
					case ID_MOVE_AXIS_X1:
					case ID_MOVE_AXIS_X2:
					{
						configMove.accel_X = accel_axis;
						break;
					}
					case ID_MOVE_AXIS_M3_1:
					case ID_MOVE_AXIS_M3_2:
					{
						configMove.accel_M3 = accel_axis;
						break;
					}
					case ID_MOVE_AXIS_M4_1:
					case ID_MOVE_AXIS_M4_2:
					{
						configMove.accel_M4 = accel_axis;
						break;
					}
					}

					EEPROM.put(eePromAddress_Mov, configMove);
					break;
				}
				case PAGE_INDEX:
				{
					switch (configIndex_Prime.axisId)
					{
					case ID_AXIS_3:
					{
						configIndex_Prime.accel_M3 = accel_axis;
#ifdef DEBUG
						Serial.print("configIndex_Main.accel_Axis_M3: ");
						Serial.println(configIndex_Prime.accel_M3);
#endif // DEBUG
						break;
					}
					case ID_AXIS_4:
					{
						configIndex_Prime.accel_M4 = accel_axis;
						break;
					}
					}
					EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);

					break;
				}
				case PAGE_MULTI:
				case PAGE_ONE:
				{
					switch (configMulti.axisId)
					{
					case ID_AXIS_Z:
					{
						configMulti.accel_Z = accel_axis;
						break;
					}
					case ID_AXIS_X:
					{
						configMulti.accel_X = accel_axis;
						break;
					}
					case ID_AXIS_3:
					{
						configMulti.accel_M3 = accel_axis;
	#ifdef DEBUG
						Serial.print(accel_Char);
						Serial.println(configMulti.accel_M3);
	#endif // DEBUG
						break;
					}
					case ID_AXIS_4:
					{
						configMulti.accel_M4 = accel_axis;
	#ifdef DEBUG
						Serial.print(accel_Char);
						Serial.println(configMulti.accel_M4);
	#endif // DEBUG
						break;
					}
					} // end switch (pageCallerId)

					EEPROM.put(eePromAddress_Multi, configMulti);
	#ifdef DEBUG
					Serial.print(accel_Char);
					Serial.println(configMulti.accel_Spindle);
	#endif // DEBUG
					break;

				}
				case PAGE_SYNC:
				case PAGE_REC:
				case PAGE_GRK:
				case PAGE_PROGRAM:
				{
					switch (configSync.axisId)
					{
					case ID_AXIS_Z:
					{
						configSync.accel_Z = accel_axis;
						configRec.accel_Z = accel_axis;
						configGreekKey.accel_Z = accel_axis;
						break;
					}
					case ID_AXIS_X:
					{
						configSync.accel_X = accel_axis;
						configRec.accel_X = accel_axis;
						configGreekKey.accel_X = accel_axis;
						break;
					}
					case ID_AXIS_3:
					{
						configSync.accel_M3 = accel_axis;
						configRec.accel_M3 = accel_axis;
						configGreekKey.accel_M3 = accel_axis;
						break;
					}
					case ID_AXIS_4:
					{
						configSync.accel_M4 = accel_axis;
						configRec.accel_M4 = accel_axis;
						configGreekKey.accel_M4 = accel_axis;
						break;
					}
					}
					EEPROM.put(eePromAddress_Sync, configSync);
					EEPROM.put(eePromAddress_Rec, configRec);
					EEPROM.put(eePromAddress_Grk, configGreekKey);
					break;

				}
				case PAGE_ROSE:
				{
					switch (configRose.axisId)
					{
					case ID_AXIS_Z:
					{
						configRose.accel_Z = accel_axis;
						break;
					}
					case ID_AXIS_X:
					{
						configRose.accel_X = accel_axis;
						break;
					}
					case ID_AXIS_3:
					{
						configRose.accel_M3 = accel_axis;
						break;
					}
					case ID_AXIS_4:
					{
						configRose.accel_M4 = accel_axis;
						break;
					}
					}

					EEPROM.put(eePromAddress_Rose, configRose);
					break;
				}
			}
			break;
		}
		case 187: // � - Setup: X microsteps
		{
			configSetup.microsteps_X = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
			break;
		}
		case 188: // � - Setup: X Full Steps
		{
			configSetup.steps360_X = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(steps360_Char);
			Serial.println(configSetup.steps360_X);
#endif // DEBUG
			break;
		}
		case 189: // � - Setup: X Distance per revolution (Text)
		{
			configSetup.distancePerRev_X = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(distance_Char);
			Serial.println(configSetup.distancePerRev_X, 5);
#endif // DEBUG
			break;
		}
		case 190: // � - Filename-Index and Program
		{
			GetFilenameFromSerial();
			lastFileIndex = -1;
			break;
		}
		case 191: // � - Index: Size
		{
			float newIndexSize = GetSerialFloat(serialId);

			IndexSize(newIndexSize, configIndex_Prime.indexId);

#ifdef DEBUG
			Serial.print(indexId_Char);
			Serial.print(configIndex_Prime.indexId);
			Serial.print("   Size:   ");
			Serial.println(newIndexSize);

			Serial.print("Index AxisId: ");
			Serial.println(configIndex_Prime.axisId);
			Serial.print("configIndex_1.sizeInUnits:  ");
			Serial.println(configIndex_1.sizeInUnits);
			Serial.print("configIndex_2.sizeInUnits:  ");
			Serial.println(configIndex_2.sizeInUnits);
			Serial.print("configIndex_3.sizeInUnits:  ");
			Serial.println(configIndex_3.sizeInUnits);
			Serial.print("configIndex_4.sizeInUnits:  ");
			Serial.println(configIndex_4.sizeInUnits);
			Serial.print("configIndex_5.sizeInUnits:  ");
			Serial.println(configIndex_5.sizeInUnits);
#endif // DEBUG


			break;
		}
		case 192: // � - Sync: startPitch (Revolutions)
		{
			configSync.revolutions_Spindle = GetSerialFloat(serialId);

			EEPROM.put(eePromAddress_Sync, configSync);
#ifdef DEBUG
			Serial.print("revolutions_Spindle: ");
			Serial.println(configSync.revolutions_Spindle);
#endif // DEBUG
			break;
		}
		case 193: // � - Sync: Distance
		{
			configSync.distance = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Sync, configSync);
#ifdef DEBUG
			Serial.print(distance_Char);
			Serial.println(configSync.distance, 5);
#endif // DEBUG
			break;
		}
		case 194: // � - pageMulti: Direction
		{
			int direction = GetSerialInteger();
			if (direction == 3) //CCW
			{
				direction = (-1);
			}
			else
			{
				direction = (1);
			}
			//configMulti.direction = GetSerialInteger();
			switch (configMulti.axisId)
			{
				case ID_SPINDLE:
				{
					configMulti.direction_Spindle = direction;
	#ifdef DEBUG
					Serial.print("Spindle ");
	#endif // DEBUG

					break;
				}
				case ID_AXIS_Z:
				{
					configMulti.direction_Z = direction;
	#ifdef DEBUG
					Serial.print("Z ");
	#endif // DEBUG
				
					break;
				}
				case ID_AXIS_X:
				{
					configMulti.direction_X = direction;
	#ifdef DEBUG
					Serial.print("X ");
	#endif // DEBUG

					break;
				}
				case ID_AXIS_3:
				{
					configMulti.direction_M3 = direction;
	#ifdef DEBUG
					Serial.print("M3 ");
	#endif // DEBUG

					break;
				}
				case ID_AXIS_4:
				{
					configMulti.direction_M4 = direction;
	#ifdef DEBUG
					Serial.print("M4 ");
	#endif // DEBUG

					break;
				}
			}
			EEPROM.put(eePromAddress_Multi, configMulti);
#ifdef DEBUG
			Serial.print(configMulti.axisId);
			Serial.print(" direction: ");
			Serial.println(direction);
#endif // DEBUG
			break;
		}
		case 195: // � - Setup: M3: Radial or Lineal
		{
			configSetup.radialOrLinear_M3 = GetSerialInteger();
			// Radial = 0, Linear = 1

			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print("radialOrLinear_Axis_M4: ");
			Serial.println(configSetup.radialOrLinear_M3);
#endif // DEBUG

			const char* pageMotor_3_c0_0 = "pageMotor_3.c0.val=0";
			const char* pageMotor_3_c0_1 = "pageMotor_3.c0.val=1";
			const char* pageMotor_3_c1_0 = "pageMotor_3.c1.val=0";
			const char* pageMotor_3_c1_1 = "pageMotor_3.c1.val=1";
			// True=Linear, False = Radial
			if (configSetup.radialOrLinear_M3)
			{
				SerialPrint(pageMotor_3_c0_0);
				SerialPrint(nextionEnd);
				SerialPrint(pageMotor_3_c1_1);
				SerialPrint(nextionEnd);
			}
			else
			{
				SerialPrint(pageMotor_3_c0_1);
				SerialPrint(nextionEnd);
				SerialPrint(pageMotor_3_c1_0);
				SerialPrint(nextionEnd);
			}
			break;
		}
		case 196: // � - Index:SourceFixed
		{
			int newSource = GetSerialInteger();
			switch (configIndex_Prime.indexId)
			{
			case INDEX_1:
			{
				configIndex_1.fileOrFixed = newSource;
				if (configIndex_1.fileOrFixed == 49)
				{
					configIndex_1.fileOrFixed = 1;
				}
				else if (configIndex_1.fileOrFixed == 48)
				{
					configIndex_1.fileOrFixed = 0;
				}
				EEPROM.put(eePromAddress_Ind_1, configIndex_1);
#ifdef DEBUG
				Serial.print(index1_Char);
				Serial.print(fileOrFixed_Char);
				Serial.println(configIndex_1.fileOrFixed);
#endif // DEBUG
				break;
			}
			case INDEX_2:
			{
				configIndex_2.fileOrFixed = newSource;
				if (configIndex_2.fileOrFixed == 49)
				{
					configIndex_2.fileOrFixed = 1;
				}
				else if (configIndex_2.fileOrFixed == 48)
				{
					configIndex_2.fileOrFixed = 0;
				}
				EEPROM.put(eePromAddress_Ind_2, configIndex_2);
#ifdef DEBUG
				Serial.print(index2_Char);
				Serial.print(fileOrFixed_Char);
				Serial.println(configIndex_2.fileOrFixed);
#endif // DEBUG
				break;
			}
			case INDEX_3:
			{
				configIndex_3.fileOrFixed = newSource;
				if (configIndex_3.fileOrFixed == 49)
				{
					configIndex_3.fileOrFixed = 1;
				}
				else if (configIndex_3.fileOrFixed == 48)
				{
					configIndex_3.fileOrFixed = 0;
				}
				EEPROM.put(eePromAddress_Ind_3, configIndex_3);
#ifdef DEBUG
				Serial.print(index3_Char);
				Serial.print(fileOrFixed_Char);
				Serial.println(configIndex_3.fileOrFixed);
#endif // DEBUG
				break;
			}
			case INDEX_4:
			{
				configIndex_4.fileOrFixed = newSource;
				if (configIndex_4.fileOrFixed == 49)
				{
					configIndex_4.fileOrFixed = 1;
				}
				else if (configIndex_4.fileOrFixed == 48)
				{
					configIndex_4.fileOrFixed = 0;
				}
				EEPROM.put(eePromAddress_Ind_4, configIndex_4);
#ifdef DEBUG
				Serial.print(index4_Char);
				Serial.print(fileOrFixed_Char);
				Serial.println(configIndex_4.fileOrFixed);
#endif // DEBUG
				break;
			}
			case INDEX_5:
			{
				configIndex_5.fileOrFixed = newSource;
				if (configIndex_5.fileOrFixed == 49)
				{
					configIndex_5.fileOrFixed = 1;
				}
				else if (configIndex_5.fileOrFixed == 48)
				{
					configIndex_5.fileOrFixed = 0;
				}
				EEPROM.put(eePromAddress_Ind_5, configIndex_5);
#ifdef DEBUG
				Serial.print(index5_Char);
				Serial.print(fileOrFixed_Char);
				Serial.println(configIndex_5.fileOrFixed);
#endif // DEBUG
				break;
			}
			}

			break;
		}
		case 197: // � - Not Used
		{

			break;
		}
		case 198: // Æ - Rec: Run 
		{
			int waveDir = GetSerialFloat(serialId);

			// In: -1  Out: 1  (Nextion can't send negative numbers)
			if (waveDir != WAVE_OUT)
			{
				waveDir = WAVE_IN;
			}

#ifdef DEBUG
			Serial.print(waveDir_Char);
			Serial.println(waveDir);
			Serial.print(axisId_Char);
			Serial.println(configRec.axisId);
			Serial.print(radialOrAxial_Char);
			Serial.println(configRec.radial_Axial);
			Serial.print("Style:");
			Serial.println(configRec.style);
#endif // DEBUG
			Reciprocate(waveDir);
			////switch (configRec.style)
			////{
			////	case TRIANGLE_STYLE: // Triangle
			////	{
			////		Reciprocate_Triangle(waveDir);
			////		break;
			////	}
			////	case SAWTOOTH_STYLE: // Sawtooth
			////	{
			////		Reciprocate_Sawtooth(waveDir);
			////		break;
			////	}
			////	case SQUARE_STYLE: // Square
			////	{
			////		Reciprocate_Square(waveDir);
			////		break;
			////	}
			////}

			break;
		}
		case 199: // � - pageMulti: TargetDistance-M4
		{
			configMulti.targetDistance_M4 = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Multi, configMulti);
			break;
		}
		case 200: // � - pageMulti: Multi Axes Checked
		{
			int checkedAxis = GetSerialInteger();
			int totalChecked = 0;
#ifdef DEBUG
			Serial.print("1. configMulti.multiAxesIDs:  ");
			Serial.println(configMulti.multiAxesIDs);

			Serial.print("checkedAxis: ");
			Serial.println(checkedAxis);
			Serial.print("AxisId: ");
#endif // DEBUG
			switch (configMulti.axisId)
			{
				case ID_AXIS_Z:
				{
					Serial.println("Z: ");

					configMulti.checked_Z = checkedAxis;
					if (checkedAxis == 1)
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs + 1;
					}
					else
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs - 1;
					}
					break;
				}
				case ID_AXIS_X:
				{
					Serial.println("X: ");
					configMulti.checked_X = checkedAxis;
					if (checkedAxis == 1)
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs + 2;
					}
					else
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs - 2;
					}
					break;
				}
				case ID_AXIS_3:
				{
					Serial.println("M3: ");
					configMulti.checked_M3 = checkedAxis;
					if (checkedAxis == 1)
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs + 4;
					}
					else
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs - 4;
					}
					break;
				}
				case ID_AXIS_4:
				{
					Serial.println("M4: ");
					configMulti.checked_M4 = checkedAxis;
					if (checkedAxis == 1)
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs + 8;
					}
					else
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs - 8;
					}
					break;
				}
				case ID_SPINDLE:
				{
					Serial.println("Spindle: ");
					configMulti.checked_Spindle = checkedAxis;
					if (checkedAxis == 1)
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs + 16;
					}
					else
					{
						configMulti.multiAxesIDs = configMulti.multiAxesIDs - 16;
					}
					break;
				}
			}
			//Serial.println(checkedAxis);

			//configMulti.multiAxesIDs = configMulti.checked_Z+ configMulti.checked_X+ configMulti.checked_M3+ configMulti.checked_M4+ configMulti.checked_Spindle;

			if (configMulti.checked_Z == 1)
			{
				totalChecked = 1;
			}
			if (configMulti.checked_X == 1)
			{
				totalChecked = totalChecked +2;
			}

			if (configMulti.checked_M3 == 1)
			{
				totalChecked = totalChecked + 4;
			}
			if (configMulti.checked_M4 == 1)
			{
				totalChecked = totalChecked + 8;
			}
			if (configMulti.checked_Spindle == 1)
			{
				totalChecked = totalChecked + 16;
			}
			configMulti.multiAxesIDs = totalChecked;
#ifdef DEBUG
			Serial.print("2. configMulti.multiAxesIDs:  ");
			Serial.println(configMulti.multiAxesIDs);
#endif // DEBUG
			EEPROM.put(eePromAddress_Multi, configMulti);
			break;
		}
		case 201: // � - Rose: CW
		{
#ifdef DEBUG
			Serial.print(axisId_Char);
			Serial.print("   CW: ");
			Serial.println(configRose.axisId);
#endif // DEBUG
			RoseRadial(DIR_CW);
			break;
		}
		case 202: // Ê - Rec: Retro Distance
		{
			configRec.retro_AxisChange = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print(configRec.retro_AxisChange);
			Serial.println(configRec.retro_AxisChange, 5);
#endif // DEBUG
			break;
		}
		case 203: // � - Rec: Axial Waves (Count)
		{
			configRec.waves_Axial = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print(waves_Char);
			Serial.println(configRec.waves_Axial);
#endif // DEBUG
			break;
		}
		case 204: // � - Rec: Axial Amplitude
		{
			configRec.amplitude_Axial_Spindle = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print(amplitude_Char);
			Serial.println(configRec.amplitude_Axial_Spindle);
#endif // DEBUG
			break;
		}
		case 205: // � - Rec: Axial Distance
		{
			configRec.distance_Axial_Axis = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print(distance_Char);
			Serial.println(configRec.distance_Axial_Axis, 5);
#endif // DEBUG
			break;
		}
		case 206: // Î -  Return: Spindle and Z axis to start positions
		{
			pageCallerId = GetSerialInteger();

			switch (pageCallerId)
			{
			case PAGE_MAIN:
			{
				// Axis return.  See 88 for Spindle and Synchro M3
				returnType = RETURN_AXIS;
				Return_Main();
				break;
			}

			case PAGE_MOVE:
			{
				ReturnToStartPosition_MovePage(configMove.axisId);
				break;
			}
			case PAGE_SYNC:
			case PAGE_REC:
			case PAGE_GRK:
			{
				//ReturnToStartPosition(configRose.axisId);
				ReturnToStartPosition_Multi();
				break;
			}
			case PAGE_PROGRAM:
			{
				//ReturnToStartPosition(configSync.axisId);
				//ReturnToStartPosition_Multi();
				ReturnToStartPosition_Cumulative();
				break;
			}
			case PAGE_ROSE:
			{
				//ReturnToStartPosition(configRose.axisId);
				ReturnToStartPosition_Multi();
				break;
			}

			case PAGE_MULTI:
			case PAGE_ONE:
			{
				//ReturnToStartPosition(configMulti.axisId);
				ReturnToStartPosition_Multi();
				break;
			}
			case PAGE_INDEX:
			{
				ReturnToStartPosition_Multi();
				break;
			}
			}

			break;
		}
		case 207: // � - Index: Synchro
		{
			configIndex_Prime.synchro_M3_Spindle = GetSerialInteger();
			EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
			break;
		}
		case 208: // � - Index: Synchro Percentage
		{
			configIndex_Prime.synchro_M3_Percentage = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
			break;
		}
		case 209: // � - Main: M4 Axis CCW
		{
			Main_TwoSteppers(DIR_CCW, DIR_CCW, ID_AXIS_4);
			break;
		}
		case 210: // � - Main: M4 Axis CW
		{
			Main_TwoSteppers(DIR_CW, DIR_CW, ID_AXIS_4);
			break;
		}
		case 211: // � - Z axis keep enabled
		{
			Serial.print("Case 211---");
			//int newESetting = (int)GetSerialFloat(serialId);
			int newESetting = GetSerialInteger();
			Serial.print("Z newESetting: ");
			Serial.println(newESetting);

			configSetup.keepZEnabled = newESetting;
			EEPROM.put(eePromAddress_Setup, configSetup);
			

			// Z
			const char* pageMore_c5_0 = "pageMore.c5.val=0";
			const char* pageMore_c5_1 = "pageMore.c5.val=1";

			if (configSetup.keepZEnabled == 1)
			{
				// Enable Z
				SetEnable(ID_AXIS_Z, true, true);
				SerialPrint(pageMore_c5_1);
				SerialPrint(nextionEnd);
			}
			else
			{
				// Disable Z
				SetEnable(ID_AXIS_Z, false, false);
				SerialPrint(pageMore_c5_0);
				SerialPrint(nextionEnd);
			}
			break;
		}
		case 212: // � - Rec: radial Waves (Count)
		{
			configRec.waves_Radial = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print(waves_Char);
			Serial.println(configRec.waves_Radial);
#endif // DEBUG
			break;
		}
		case 213: // � - Rec: radial Degrees
		{
			configRec.degrees_Radial_Spindle = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print(degrees_Char);
			Serial.println(configRec.degrees_Radial_Spindle);
#endif // DEBUG
			break;
		}
		case 214: // � - Rec: radial Amplitude Axis
		{
			configRec.amplitude_Radial_Axis = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print(amplitude_Char);
			Serial.println(configRec.amplitude_Radial_Axis);
#endif // DEBUG
			break;
		}
		case 215: // � - pageMain: Return Spindle and Synchro M3 to start positions
		{
			pageCallerId = GetSerialInteger();

			if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
			{
				returnType = RETURN_SPINDLE_M3;

			}
			else
			{
				returnType = RETURN_SPINDLE;
			}

			Return_Main();
			break;
		}
		case 216: // � - Setup:Polarity Spindle (High or Low)
		{
			int polaritySpindle = GetSerialInteger();

			// HIGH = 1, LOW = 0
			polaritySpindle >= 1 ? (configSetup.polarity_Spindle = true) : (configSetup.polarity_Spindle = false);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(polarity_Char);
			Serial.println(configSetup.polarity_Spindle);
#endif // DEBUG
			const char* pageSpindle_t45 = "pageSpindle.t45.txt=";
			const char* lowChar = "Low";
			const char* highChar = "High";
			SerialPrint(pageSpindle_t45);
			SerialWrite(0x22);
			SerialPrint(configSetup.polarity_Spindle ? lowChar : highChar);
			SerialPrint(nextionQuoteEnd);
			break;
		}
		case 217: // � - Setup: Polarity Z (High or Low)
		{
			int polarityZ = GetSerialInteger();

			// true (1): LOW  false (0): HIGH
			polarityZ >= 1 ? (configSetup.polarity_Z = true) : (configSetup.polarity_Z = false);
			EEPROM.put(eePromAddress_Setup, configSetup);
			const char* pageZ_t49 = "pageZ.t49.txt=";
			const char* lowChar = "Low";
			const char* highChar = "High";
			SerialPrint(pageZ_t49);
			SerialWrite(0x22);
			SerialPrint(configSetup.polarity_Z ? lowChar : highChar);
			SerialPrint(nextionQuoteEnd);
			break;
		}
		case 218: // � - Setup: Polarity X (High or Low)
		{
			int polarityX = GetSerialInteger();

			// true (1): LOW  false (0): HIGH
			polarityX >= 1 ? (configSetup.polarity_X = true) : (configSetup.polarity_X = false);
			EEPROM.put(eePromAddress_Setup, configSetup);
			const char* pageX_t63 = "pageX.t63.txt=";
			const char* lowChar = "Low";
			const char* highChar = "High";
			SerialPrint(pageX_t63);
			SerialWrite(0x22);
			SerialPrint(configSetup.polarity_X ? lowChar : highChar);
			SerialPrint(nextionQuoteEnd);
			break;
		}
		case 219: // � - Setup: Polarity M3 (High or Low)
		{
			int polarityB = GetSerialInteger();

			// true (1): LOW  false (0): HIGH
			polarityB >= 1 ? (configSetup.polarity_M3 = true) : (configSetup.polarity_M3 = false);
			EEPROM.put(eePromAddress_Setup, configSetup);

			const char* pageMotor_3_t59 = "pageMotor_3.t59.txt=";
			const char* lowChar = "Low";
			const char* highChar = "High";
			SerialPrint(pageMotor_3_t59);
			SerialWrite(0x22);
			SerialPrint(configSetup.polarity_M3 ? lowChar : highChar);
			SerialPrint(nextionQuoteEnd);
			break;
		}
		case 220: // � - Limit: Z Min
		{
			//configSetup.limit_Min_Z = (int)GetSerialFloat(serialId);
			configSetup.limit_Min_Z = GetSerialFloat(serialId);
#ifdef DEBUG
			Serial.print("Limit Z Min: ");
			Serial.println(configSetup.limit_Min_Z);
#endif // DEBUG
			if (configSetup.limit_Min_Z < 9)
			{
				configSetup.limit_Min_Z = 57;
			}
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(z_LimitMin_Char);
			Serial.println(configSetup.limit_Min_Z);
#endif // DEBUG
			break;
		}
		case 221: // � - Limit:  Z Max
		{
			configSetup.limit_Max_Z = (int)GetSerialFloat(serialId);
			if (configSetup.limit_Max_Z < 9)
			{
				configSetup.limit_Max_Z = 57;
			}
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(z_LimitMax_Char);
			Serial.println(configSetup.limit_Max_Z);
#endif // DEBUG
			break;
		}
		case 222: // � - Limit:  X Min
		{
			configSetup.limit_Min_X = (int)GetSerialFloat(serialId);
			if (configSetup.limit_Min_X < 9)
			{
				configSetup.limit_Min_X = 57;
			}
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(x_LimitMin_Char);
			Serial.println(configSetup.limit_Min_X);
#endif // DEBUG
			break;
		}
		case 223: // � - Limit:  X Max
		{
			configSetup.limit_Max_X = (int)GetSerialFloat(serialId);
			if (configSetup.limit_Max_X < 9)
			{
				configSetup.limit_Max_X = 57;
			}
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(x_LimitMax_Char);
			Serial.println(configSetup.limit_Max_X);
#endif // DEBUG
			break;
		}
		case 224: // � - Limit:  M3 Min
		{
			configSetup.limit_Min_M3 = (int)GetSerialFloat(serialId);
			if (configSetup.limit_Min_M3 < 9)
			{
				configSetup.limit_Min_M3 = 57;
			}
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(m3_LimitMin_Char);
			Serial.println(configSetup.limit_Min_M3);
#endif // DEBUG
			break;
		}
		case 225: // � - Limit:  M3 Max
		{
			configSetup.limit_Max_M3 = (int)GetSerialFloat(serialId);
			if (configSetup.limit_Max_M3 < 9)
			{
				configSetup.limit_Max_M3 = 57;
			}
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(m3_LimitMax_Char);
			Serial.println(configSetup.limit_Max_M3);
#endif // DEBUG
			break;
		}
		case 226: // � - X axis keep enabled
		{
			Serial.print("Case 226---");
			//int newESetting = (int)GetSerialFloat(serialId);
			int newESetting = GetSerialInteger();
			Serial.print("X newESetting: ");
			Serial.println(newESetting);

			configSetup.keepXEnabled = newESetting;
			EEPROM.put(eePromAddress_Setup, configSetup);

			// X
			const char* pageMore_c7_0 = "pageMore.c7.val=0";
			const char* pageMore_c7_1 = "pageMore.c7.val=1";

			if (configSetup.keepXEnabled == 1)
			{
				// Enable X
				SetEnable(ID_AXIS_X, true, true);
				SerialPrint(pageMore_c7_1);
				SerialPrint(nextionEnd);
			}
			else
			{
				// Disable X
				SetEnable(ID_AXIS_X, false, false);
				SerialPrint(pageMore_c7_0);
				SerialPrint(nextionEnd);
			}
			break;
		}
		case 227: // � - Rose: Axial Amplitude
		{
//			switch (configRose.axisId)
//			{
//			case ID_AXIS_Z:
//			{
//				configRose.amplitude_Axial_Z = GetSerialFloat(serialId);
//				EEPROM.put(eePromAddress_Rose, configRose);
//#ifdef DEBUG
//				Serial.print(amplitude_Char);
//				Serial.println(configRose.amplitude_Axial_Z);
//#endif // DEBUG
//				break;
//			}
//			case ID_AXIS_X:
//			{
//				configRose.amplitude_Axial_X = GetSerialFloat(serialId);
//				EEPROM.put(eePromAddress_Rose, configRose);
//#ifdef DEBUG
//				Serial.print(amplitude_Char);
//				Serial.println(configRose.amplitude_Axial_X);
//#endif // DEBUG
//				break;
//			}
//			case ID_AXIS_3:
//			{
//				configRose.amplitude_Axial_M3 = GetSerialFloat(serialId);
//				EEPROM.put(eePromAddress_Rose, configRose);
//#ifdef DEBUG
//				Serial.print(amplitude_Char);
//				Serial.println(configRose.amplitude_Axial_M3);
//#endif // DEBUG
//				break;
//			}
//			case ID_AXIS_4:
//			{
//				configRose.amplitude_Axial_M4 = GetSerialFloat(serialId);
//				EEPROM.put(eePromAddress_Rose, configRose);
//#ifdef DEBUG
//				Serial.print(amplitude_Char);
//				Serial.println(configRose.amplitude_Axial_M4);
//#endif // DEBUG
//				break;
//			}
//			}

			break;
		}
		case 228: // � - Rose: Radial Amplitude
		{
			switch (configRose.axisId)
			{
			case ID_AXIS_Z:
			{
				configRose.amplitude_Z = GetSerialFloat(serialId);
				EEPROM.put(eePromAddress_Rose, configRose);
#ifdef DEBUG
				Serial.print(amplitude_Char);
				Serial.println(configRose.amplitude_Z);
#endif // DEBUG
				break;
			}
			case ID_AXIS_X:
			{
				configRose.amplitude_X = GetSerialFloat(serialId);
				EEPROM.put(eePromAddress_Rose, configRose);
#ifdef DEBUG
				Serial.print(amplitude_Char);
				Serial.println(configRose.amplitude_X);
#endif // DEBUG
				break;
			}
			case ID_AXIS_3:
			{
				configRose.amplitude_M3 = GetSerialFloat(serialId);
				EEPROM.put(eePromAddress_Rose, configRose);
#ifdef DEBUG
				Serial.print(amplitude_Char);
				Serial.println(configRose.amplitude_M3);
#endif // DEBUG
				break;
			}
			case ID_AXIS_4:
			{
				configRose.amplitude_M4 = GetSerialFloat(serialId);
				EEPROM.put(eePromAddress_Rose, configRose);
#ifdef DEBUG
				Serial.print(amplitude_Char);
				Serial.println(configRose.amplitude_M4);
#endif // DEBUG
				break;
			}
			}
			break;
		}
		case 229: // � - M3 axis keep enabled
		{
			Serial.print("Case 229---");
			//int newESetting = (int)GetSerialFloat(serialId);
			int newESetting = GetSerialInteger();
			Serial.print("M3 newESetting: ");
			Serial.println(newESetting);

			configSetup.keepM3Enabled = newESetting;
			if (newESetting == 5)
			{
				configSetup.keepM3Enabled = 0;
			}
			EEPROM.put(eePromAddress_Setup, configSetup);

			// M3
			const char* pageMore_c9_0 = "pageMore.c9.val=0";
			const char* pageMore_c9_1 = "pageMore.c9.val=1";


			if (configSetup.keepM3Enabled == 1)
			{
				// Enable M3
				SetEnable(ID_AXIS_3, true, true);
				SerialPrint(pageMore_c9_1);
				SerialPrint(nextionEnd);
			}
			else
			{
				// Disable M3
				SetEnable(ID_AXIS_3, false, false);
				SerialPrint(pageMore_c9_0);
				SerialPrint(nextionEnd);
			}

			break;
		}
		case 230: // � - Greek Key File: Pattern Count/360
		{
			configGreekKey.countPatternPer360_File = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Grk, configGreekKey);
#ifdef DEBUG
			Serial.print(patternCount_Char);
			Serial.println(configGreekKey.countPatternPer360_File);
#endif // DEBUG
			break;
		}
		case 231: // � - Rose: Return Axis and Spindle
		{
			//int axisId = GetSerialInteger();
			pageCallerId = PAGE_ROSE;
			//ReturnToStartPosition(axisId);
			ReturnToStartPosition_Multi();
			break;
		}
		case 232: // � - Return: Spindle MaxSpd
		{
			configSetup.maxSpd_Return_Spindle = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(maxSpd_Char);
			Serial.println(configSetup.maxSpd_Return_Spindle);
#endif // DEBUG
			break;
		}
		case 233: // � - Return: Spindle Accel
		{
			configSetup.accel_Return_Spindle = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(accel_Char);
			Serial.println(configSetup.accel_Return_Spindle);
#endif // DEBUG
			break;
		}
		case 234: // � - Return: Axis MaxSpd
		{

			int returnAxisId = GetSerialIntegerOnly();

			int newValue = (int)GetSerialFloat(serialId);
#ifdef DEBUG
			Serial.print("returnAxisId: ");
			Serial.println(returnAxisId);
			Serial.print("Axis MaxSpd: ");
			Serial.println(newValue);
#endif // DEBUG
			switch (returnAxisId)
			{
			case ID_AXIS_Z:
			{
				configSetup.maxSpd_Return_Z = newValue;
				break;
			}
			case ID_AXIS_X:
			{
				configSetup.maxSpd_Return_X = newValue;
				break;
			}
			case ID_AXIS_3:
			{
				configSetup.maxSpd_Return_M3 = newValue;
				break;
			}
			case ID_AXIS_4:
			{
				configSetup.maxSpd_Return_M4 = newValue;
				break;
			}
			}

			EEPROM.put(eePromAddress_Setup, configSetup);

			break;
		}
		case 235: // � - Return: Axis Accel
		{
			int returnAxisId = GetSerialIntegerOnly();
			switch (returnAxisId)
			{
			case ID_AXIS_Z:
			{
				configSetup.accel_Return_Z = (int)GetSerialFloat(serialId);
				break;
			}
			case ID_AXIS_X:
			{
				configSetup.accel_Return_X = (int)GetSerialFloat(serialId);
				break;
			}
			case ID_AXIS_3:
			{
				configSetup.accel_Return_M3 = (int)GetSerialFloat(serialId);
				break;
			}
			case ID_AXIS_4:
			{
				configSetup.accel_Return_M4 = (int)GetSerialFloat(serialId);
				break;
			}
			}

			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(accel_Char);
			Serial.println(configSetup.accel_Return_Z);
#endif // DEBUG
			break;
		}
		case 236: //ì- Clear Stepper positions and set pageCallerId
		{
			//returnSteps_Spindle = 0;
			endPosition_Axis = 0;
			endPosition_Spindle = 0;

			pageCallerId = GetSerialInteger();

			// Update stepper enabled status
			switch (pageCallerId)
			{
				case PAGE_SPLASH:
					{
						SerialPrint("pageSplash.vaSpEnabled.val=");
						SerialPrint(configSetup.keepSpindleEnabled);
						SerialPrint(nextionEnd);

						SerialPrint("pageSplash.vaAxisEnabledZ.val=");
						SerialPrint(configSetup.keepZEnabled);
						SerialPrint(nextionEnd);

						SerialPrint("pageSplash.vaAxisEnabledX.val=");
						SerialPrint(configSetup.keepXEnabled);
						SerialPrint(nextionEnd);

						SerialPrint("pageSplash.vaAxisEnabledM3.val=");
						SerialPrint(configSetup.keepM3Enabled);
						SerialPrint(nextionEnd);

						SerialPrint("pageSplash.vaAxisEnabledM4.val=");
						SerialPrint(configSetup.keepM4Enabled);
						SerialPrint(nextionEnd);
						break;
					}

				case PAGE_MORE:
				{
					SerialPrint("pageMore.c3.val=");
					SerialPrint(configSetup.keepSpindleEnabled);
					SerialPrint(nextionEnd);

					SerialPrint("pageMore.c5.val=");
					SerialPrint(configSetup.keepZEnabled);
					SerialPrint(nextionEnd);

					SerialPrint("pageMore.c7.val=");
					SerialPrint(configSetup.keepXEnabled);
					SerialPrint(nextionEnd);

					SerialPrint("pageMore.c9.val=");
					SerialPrint(configSetup.keepM3Enabled);
					SerialPrint(nextionEnd);

					SerialPrint("pageMore.c11.val=");
					SerialPrint(configSetup.keepM4Enabled);
					SerialPrint(nextionEnd);
					break;
				}

				case PAGE_ROSE:
				{
					if (kFactor == 0)
					{
						kFactor = (float)(configRose.n) / (float)(configRose.d);
						SerialPrint("pageRose.t103.txt=");
						SerialWrite(0x22);
						SerialPrint(kFactor, 4);
						SerialPrint(nextionQuoteEnd);
					}
					break;
				}
			}

#ifdef DEBUG
			switch (pageCallerId)
			{
				case PAGE_MAIN:
				{

					Serial.print("Main AxisId: ");
					Serial.println(configMain.axisId);
					break;
				}
				case PAGE_ONE:
				case PAGE_MULTI:
				{
					Serial.print("One/Multi AxisId: ");
					Serial.println(configMulti.axisId);
					break;
				}
				case PAGE_INDEX:
				{

					Serial.print("Index AxisId: ");
					Serial.println(configIndex_Prime.axisId);
					Serial.print("configIndex_1.sizeInUnits:  ");
					Serial.println(configIndex_1.sizeInUnits);
					Serial.print("configIndex_2.sizeInUnits:  ");
					Serial.println(configIndex_2.sizeInUnits);
					Serial.print("configIndex_3.sizeInUnits:  ");
					Serial.println(configIndex_3.sizeInUnits);
					Serial.print("configIndex_4.sizeInUnits:  ");
					Serial.println(configIndex_4.sizeInUnits);
					Serial.print("configIndex_5.sizeInUnits:  ");
					Serial.println(configIndex_5.sizeInUnits);
					break;
				}
				case PAGE_MOVE:
				{

					Serial.print("Move AxisId: ");
					Serial.println(configMove.axisId);

					break;
				}
				case PAGE_SYNC:
				case PAGE_REC:
				case PAGE_GRK:
				case PAGE_PROGRAM:
				{

					Serial.print("Shared AxisId: ");
					Serial.println(configSync.axisId);

					break;
				}
				case PAGE_ROSE:
				{
					if (kFactor == 0)
					{
						kFactor = (float)(configRose.n) / (float)(configRose.d);
						SerialPrint("pageRose.t103.txt=");
						SerialWrite(0x22);
						SerialPrint(kFactor, 4);
						SerialPrint(nextionQuoteEnd);
					}
					break;
				}
				default:
				{
					Serial.print("PageId: ");
					Serial.println(pageCallerId);
				}
			}


			Serial.print(pageCallerId_Char);
			Serial.println(pageCallerId);
#endif // DEBUG
			break;
		}
		case 237: // � - Track Positions
		{
			// Not implemented
//			configGeneral.trackPositions = GetSerialInteger();
//			EEPROM.put(eePromAddress_General, configGeneral);
//#ifdef DEBUG
//			Serial.print("trackPositions:");
//			Serial.println(configGeneral.trackPositions);
//#endif // DEBUG
			break;
		}
		case 238: // � - M4 axis keep enabled
		{
			Serial.print("Case 238---");
			//int newESetting = (int)GetSerialFloat(serialId);
			int newESetting = GetSerialInteger();
			Serial.print("M4 newESetting: ");
			Serial.println(newESetting);

			configSetup.keepM4Enabled = newESetting;
			EEPROM.put(eePromAddress_Setup, configSetup);

			// M4
			const char* pageMore_c11_0 = "pageMore.c11.val=0";
			const char* pageMore_c11_1 = "pageMore.c11.val=1";

			if (configSetup.keepM4Enabled == 1)
			{
				// Enable M4
				SetEnable(ID_AXIS_4, true, true); 
				SerialPrint(pageMore_c11_1);
				SerialPrint(nextionEnd);
			}
			else
			{
				// Disable M4
				SetEnable(ID_AXIS_4, false, false);
				SerialPrint(pageMore_c11_0);
				SerialPrint(nextionEnd);
			}
			break;
		}
		case 239: // � - Setup: Alt X microsteps
		{
			configSetup.microsteps_XAlt = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
			break;
		}
		case 240: // � - Setup: Alt X Full Steps
		{
			configSetup.steps360_XAlt = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print(steps360_Char);
			Serial.println(configSetup.steps360_XAlt);
#endif // DEBUG
			break;
		}
		case 241: // � - Spindle keep enabled
		{
			Serial.print("Case 241---");
			//int newESetting = (int)GetSerialFloat(serialId);
			int newESetting = GetSerialInteger();
			Serial.print("Spindle newESetting: ");
			Serial.println(newESetting);
			//if (newESetting != 1)
			//{
				//newESetting = 0;
			//}

			Serial.print("Spindle newESetting: ");
			Serial.println(newESetting);
			configSetup.keepSpindleEnabled = newESetting;
			EEPROM.put(eePromAddress_Setup, configSetup);

			// Spindle
			const char* pageMore_c3_0 = "pageMore.c3.val=0";
			const char* pageMore_c3_1 = "pageMore.c3.val=1";

			if (configSetup.keepSpindleEnabled == 1)
			{
				// Enable Spindle
				SetEnable(ID_SPINDLE, true, true);
				SerialPrint(pageMore_c3_1);
				SerialPrint(nextionEnd);
			}
			else
			{
				// Disable Spindle
				SetEnable(ID_SPINDLE, false, false);
				SerialPrint(pageMore_c3_0);
				SerialPrint(nextionEnd);
			}
			break;
		}
		case 242: // � - Polarity (Enable) Alt X axis
		{
			int polarityAltX = GetSerialInteger();

			// true (1): LOW  false (0): HIGH
			polarityAltX >= 1 ? (configSetup.polarity_XAlt = true) : (configSetup.polarity_XAlt = false);
			EEPROM.put(eePromAddress_Setup, configSetup);
			const char* pageAlternateX_t63 = "pageAlternateX.t63.txt=";
			const char* lowChar = "Low";
			const char* highChar = "High";
			SerialPrint(pageAlternateX_t63);
			SerialWrite(0x22);
			SerialPrint(configSetup.polarity_XAlt ? lowChar : highChar);
			SerialPrint(nextionQuoteEnd);
			break;
		}
		case 243: // � - X or Alt X axis
		{
			configSetup.xAltX = GetSerialInteger();
			EEPROM.put(eePromAddress_Setup, configSetup);
			break;
		}
		case 244: // � - Not used
		{

			break;
		}
		case 245: // � - Not Used
		{

			break;
		}
		case 246: // � - Index:Id 
		{
			configIndex_Prime.indexId = GetSerialInteger();
#ifdef DEBUG
			Serial.print(indexId_Char);
			Serial.println(configIndex_Prime.indexId);
#endif // DEBUG
			EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
			break;
		}
		case 247: // � - Do Greek Key (Left and Right) 
		{
			reverseDirection = GetSerialInteger();
			if (reverseDirection == 0)
			{
				reverseDirection = DIR_CCW; // Nextion can't send negative number
			}
			else
			{
				reverseDirection = DIR_CW;
			}
#ifdef DEBUG
			Serial.print(axisId_Char);
			Serial.println(configGreekKey.axisId);
			Serial.print(pattern_Char);
			Serial.println(configGreekKey.patternId);
			Serial.print(reverseDirection_Char);
			Serial.println(reverseDirection);
#endif // DEBUG
			switch (configGreekKey.patternId)
			{
			case 2:
			case 50:
			{
				GreekKey_Pattern_4a();
				break;
			}
			case 3:
			case 51:
			{
				GreekKey_Pattern_4b();
				break;
			}
			case 4:
			case 52:
			{
				GreekKey_Pattern_2a();
				break;
			}
			case 5:
			case 53:
			{
				GreekKey_Pattern_2b();
				break;
			}
			case 6:
			case 54:
			{
				GreekKey_Pattern_3a();
				break;
			}
			case 7:
			case 55:
			{
				GreekKey_Pattern_3b();
				break;
			}
			}

			// 0 = Change to disabled, 1 = keep enabled
			if (configSetup.keepSteppersEnabled == 1)
			{
				SerialPrint("pageGrk.bt10.val=1"); // 0 = enabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageGrk.bt11.val=1"); // 0 = enabled
				SerialPrint("\xFF\xFF\xFF");
			}
			else
			{
				SerialPrint("pageGrk.bt10.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageGrk.bt10.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");

				SerialPrint("pageGrk.bt11.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageGrk.bt11.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
			}

			break;
		}
		case 248: // � - Write Settings to SD card
		{
			Serial.println("WriteSettingsToSD");
			WriteSettingsToSD();
			break;
		}
		case 249: // � - Page Recip: sineSegmentsPerWave
		{
			configRec.sine_SegmentsPerWave = (uint32_t)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print("sine_SegmentsPerWave: ");
			Serial.println(configRec.sine_SegmentsPerWave);
#endif // DEBUG
			break;
		}
		case 250: // � - Rose: Spindle revolutions
		{
			//float revs = GetSerialFloat(serialId);
			//configRose.spindleRevolutions = revs;
			configRose.spindleRevolutions = GetSerialFloat(serialId);

			EEPROM.put(eePromAddress_Rose, configRose);
#ifdef DEBUG
			Serial.print("Spindle Revolutions-250: ");
			Serial.println(configRose.spindleRevolutions);
			//Serial.println(revs);
#endif // DEBUG
			break;
		}
		case 251: // � - Greek Key Leg Segment Length
		{
			configGreekKey.segmentLength_Pattern = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Grk, configGreekKey);
#ifdef DEBUG
			Serial.print(segmentLength_Char);
			Serial.println(configGreekKey.segmentLength_Pattern);
#endif // DEBUG

			break;
		}
		case 252: // � - Greek Key Count/360
		{
			configGreekKey.countPatternPer360_Pattern = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Grk, configGreekKey);
#ifdef DEBUG
			Serial.print(patternCount_Char);
			Serial.println(configGreekKey.countPatternPer360_Pattern);
#endif // DEBUG
			break;
		}
		case 253: // � - Page Recip: Phase start
		{
			configRec.sine_PhaseStartDegrees = (uint32_t)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rec, configRec);
#ifdef DEBUG
			Serial.print("sine_PhaseStartDegrees: ");
			Serial.println(configRec.sine_PhaseStartDegrees);
#endif // DEBUG
			break;
		}
		case 254: // � - All: M3 Radius
		{
			configSetup.radiusM3 = GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Setup, configSetup);
#ifdef DEBUG
			Serial.print("radiusM3: ");
			Serial.println(configSetup.radiusM3);
#endif // DEBUG
			break;
		}
		//default:
		//{
		//	Serial.print("Input:");
		//	Serial.println("N/A");
		//}
			//Serial.println("1.End Switch");
		}

		MilliDelay(100);
	}

#ifdef DEBUG
	//Serial.println("2.End Loop.");
#endif // DEBUG
} // End loop()
