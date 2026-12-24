/* *****************************************************************
* Rose Engine utility methods
* Author: Edward French
******************************************************************/

// ================================================================================= 
// Utility Methods
// ================================================================================= 

/// <summary>
/// MilliDelay
/// </summary>
/// <comment>
/// Uses elapsedMillis to pause program.  Allows interupts.
/// </comment>
/// <param name="interval">Milliseconds</param>
/// <returns>void</returns>
void MilliDelay(unsigned long interval)
{
	elapsedMillis timeout;
	while (timeout < interval)
	{
	}
}

/// <summary>
/// structSizeCalc
/// </summary>
/// <comment>
/// Calculate struct sizes.  Used to calculate EEProm addresses.
/// </comment>
/// <param name="interval">Milliseconds</param>
/// <returns>void</returns>
void StructSizeCalc()
{
	const char * configIndex_Char = "configIndex:";
	const char * configPageMov_Char = "configPageMov:";
	const char * configPageSync_Char = "configPageSync:";
	const char * configPageSetup_Char = "configPageSetup:";
//	const char * configSteppers_Char = "configSteppers:";
	const char * configPageReci_Char = "configPageReci:";
	const char * configPageRose_Char = "configPageRose:";
	const char * configPageMulti_Char = "configPageMulti:";
	const char * configPageMainOne_Char = "configPageMainOne:";
	const char * configPageGreekKey_Char = "configPageGreekKey:";
	const char * configPageIndex_Char = "configPageIndex:";

#ifdef DEBUG

	Serial.print(configPageMov_Char);
	int sizeS = sizeof(configPageMov);
	Serial.println(sizeS);
	Serial.print(configPageSync_Char);
	sizeS = sizeof(configPageSync);
	Serial.println(sizeS);

	Serial.print(configPageSetup_Char);
	sizeS = sizeof(configPageSetup);
	Serial.println(sizeS);

	Serial.print(configPageReci_Char);
	sizeS = sizeof(configPageRec);
	Serial.println(sizeS);
	Serial.print(configPageRose_Char);
	sizeS = sizeof(configPageRose);
	Serial.println(sizeS);
	Serial.print(configPageMulti_Char);
	sizeS = sizeof(configPageMultiOne);
	Serial.println(sizeS);
	Serial.print(configPageMainOne_Char);
	sizeS = sizeof(configPageMain);
	Serial.println(sizeS);
	Serial.print(configPageGreekKey_Char);
	sizeS = sizeof(configPageGreekKey);
	Serial.println(sizeS);
	Serial.print(configPageIndex_Char);
	sizeS = sizeof(configPageIndex);
	Serial.println(sizeS);
	Serial.print(configIndex_Char);
	sizeS = sizeof(configIndex);
	Serial.println(sizeS);
#endif // DEBUG
	
}

//int freeMemory()
//{
//	char top;
//#ifdef __arm__
//	return &top - reinterpret_cast<char*>(sbrk(0));
//#elif defined(CORE_TEENSY) || (ARDUINO > 103 && ARDUINO != 151)
//	return &top - __brkval;
//#else  // __arm__
//	return __brkval ? &top - __brkval : &top - __malloc_heap_start;
//#endif  // __arm__
//}

int32_t ProgressReport(int32_t target, int32_t position)
{
	float progress;

	progress = floor(((float(position)) / (float(target))) * 100);

	if (progress < 1)
	{
		progress *= (-1);
	}

	switch (pageCallerId)
	{
	case PAGE_MULTI:
	{
		SerialPrint("pageMulti.jProgress.val=");
		break;
	}
	case PAGE_INDEX:
	{
		SerialPrint("pageIndex.jProgress.val=");
		break;
	}
	case PAGE_MOVE:
	{
		SerialPrint("pageMove.jProgress.val=");
		break;
	}
	case PAGE_SYNC:
	{
		SerialPrint("pageSync.jProgress.val=");
		break;
	}
	case PAGE_REC:
	{
		SerialPrint("pageRec.jProgress.val=");
		break;
	}
	case PAGE_GRK:
	{
		SerialPrint("pageGrk.jProgress.val=");
		break;
	}
	case PAGE_PROGRAM:
	{
		SerialPrint("pageProgram.jProgress.val=");
		break;
	}
	case PAGE_ROSE:
	{
		SerialPrint("pageRose.jProgress.val=");
		break;
	}
	}

	SerialPrint((float)progress);
	SerialPrint(nextionEnd);
	return progress;
}


/// <summary>
/// BeginSD
/// </summary>
/// <comment>
/// Initiate microSD
/// </comment>
/// <param name=""></param>
/// <returns>void</returns>
void BeginSD()
{

	// Note: Each failed check requires 2 seconds.  Recommend using CS 10 for SPI card reader.
//#ifdef DEBUG
	Serial.println("SD..begin");
//#endif // DEBUG
	if (SD.begin(254)) // Builtin microSD card: Use 254 instead of BUILTIN_SDCARD for compatibility with Teensy 3.2
	{
		microSD_Id = 1;
//#ifdef VERBOSE
		Serial.println("microSD-1");
//#endif // VERBOSE
	}
	else if (SD.begin(PIN_SPI_CS_10)) // SPI microSD CS on pin 10
	{
		microSD_Id = 10;

#ifdef VERBOSE
		Serial.println("microSD-10");
#endif // VERBOSE
	}

	else if (SD.begin(PIN_SPI_CS_9)) // SPI microSD CS on pin 9
	{
		microSD_Id = 9;
#ifdef VERBOSE
	Serial.println("microSD-9");
#endif // VERBOSE
		
	}
	else // No card
	{
		microSD_Id = 0;
	}

#ifdef VERBOSE
	Serial.print("microSD_Id: ");
	Serial.println(microSD_Id);
#endif // VERBOSE
}

void BeginSD_restart
()
{


	if (!SD.mediaPresent()) {
		while (!SD.begin(BUILTIN_SDCARD)) {
			Serial.println("SD is not present or not initialilzed.");
			delay(1000);
		}  // end while()
	}  // end if()

}

/// <summary>
/// SetEnable
/// </summary>
/// <comment>
/// Toggle stepper motor enable on and off
/// </comment>
/// <param name="axisId">Axis Id</param>
/// <param name="enabled">true to enable, false to disable</param>
/// <returns>void</returns>
void SetEnable(int axisId, bool enabled, bool checkKeepEnabled)
{
	bool ignoreDisable = false;
	int currentPinState = 0;
	int currentPin = 0;
	if (checkKeepEnabled)
	{
		if (configSetup.keepSteppersEnabled == 1)
		{
			ignoreDisable = true;
#ifdef DEBUG
			Serial.print("ignoreDisable:  ");
			Serial.println(ignoreDisable);
#endif // DEBUG
		}
	}

	MilliDelay(10);
	switch (axisId)
	{
		case ID_SPINDLE:
		{
			if (enabled)
			{
				digitalWrite(PIN_SPINDLE_ENABLE, configSetup.polarity_Spindle ? (LOW) : (HIGH)); // Enable 
				SerialPrint("pageSplash.vaSpEnabled.val=1"); // 1 = enabled
				SerialPrint("\xFF\xFF\xFF");

				//SerialPrint("pageMore.c3.val=1");
				//SerialPrint(nextionEnd);
			}
			else
			{			
				if(!ignoreDisable)
				{ 
					if (configSetup.keepSpindleEnabled==0)
					{ 
						digitalWrite(PIN_SPINDLE_ENABLE, configSetup.polarity_Spindle ? (HIGH) : (LOW)); // Disable 
						SerialPrint("pageSplash.vaSpEnabled.val=0"); // 1 = enabled
						SerialPrint(nextionEnd);

						//SerialPrint("pageMore.c3.val=0");
						//SerialPrint(nextionEnd);
					}
					else
					{
						digitalWrite(PIN_SPINDLE_ENABLE, configSetup.polarity_Spindle ? (LOW) : (HIGH)); // Enable 
						SerialPrint("pageSplash.vaSpEnabled.val=1"); // 1 = enabled
						SerialPrint("\xFF\xFF\xFF");
					}
				}

			}

			currentPinState = digitalReadFast(PIN_SPINDLE_ENABLE);
			currentPin = PIN_SPINDLE_ENABLE;
#ifdef DEBUG
			Serial.print("currentPinState: ");
			Serial.println(currentPinState);
			Serial.print("Spindle enable pin #: ");
			Serial.println(currentPin);
#endif // DEBUG
			break;
		}
		case ID_AXIS_Z:
		{
			if (enabled)
			{
				digitalWrite(PIN_AXIS_Z_ENABLE, configSetup.polarity_Z ? (LOW) : (HIGH)); // Enable 
				SerialPrint("pageSplash.vaAxisEnabledZ.val=1"); // 1 = enabled
				SerialPrint("\xFF\xFF\xFF");

				//SerialPrint("pageMore.c5.val=1");
				//SerialPrint(nextionEnd);
			}
			else
			{
				if (!ignoreDisable)
				{
					if (configSetup.keepZEnabled == 0)
					{
						digitalWrite(PIN_AXIS_Z_ENABLE, configSetup.polarity_Z ? (HIGH) : (LOW)); // Disable 
						SerialPrint("pageSplash.vaAxisEnabledZ.val=0"); // 1 = enabled
						SerialPrint("\xFF\xFF\xFF");

						//SerialPrint("pageMore.c5.val=0");
						//SerialPrint(nextionEnd);
					}
					else
					{
						digitalWrite(PIN_AXIS_Z_ENABLE, configSetup.polarity_Z ? (LOW) : (HIGH)); // Enable 
						SerialPrint("pageSplash.vaAxisEnabledZ.val=1"); // 1 = enabled
						SerialPrint("\xFF\xFF\xFF");
					}
				}
			}

			currentPinState = digitalReadFast(PIN_AXIS_Z_ENABLE);
			currentPin = PIN_AXIS_Z_ENABLE;
#ifdef DEBUG
			Serial.print("Z enable pin #: ");
			Serial.println(PIN_AXIS_Z_ENABLE);

#endif // DEBUG

			break;
		}
		case ID_AXIS_X:
		{
			if (enabled)
			{
				digitalWrite(PIN_AXIS_X_ENABLE, configSetup.polarity_X ? (LOW) : (HIGH)); // Enable 
				SerialPrint("pageSplash.vaAxisEnabledX.val=1"); // 1 = enabled
				SerialPrint("\xFF\xFF\xFF");
			}
			else
			{
				if (!ignoreDisable)
				{
					if (configSetup.keepXEnabled == 0)
					{
						digitalWrite(PIN_AXIS_X_ENABLE, configSetup.polarity_X ? (HIGH) : (LOW)); // Disable 
						SerialPrint("pageSplash.vaAxisEnabledX.val=0"); // 1 = enabled
						SerialPrint("\xFF\xFF\xFF");
					}
					else
					{
						digitalWrite(PIN_AXIS_X_ENABLE, configSetup.polarity_X ? (LOW) : (HIGH)); // Enable 
						SerialPrint("pageSplash.vaAxisEnabledX.val=1"); // 1 = enabled
						SerialPrint("\xFF\xFF\xFF");
					}
				}
			}

			currentPinState = digitalReadFast(PIN_AXIS_X_ENABLE);
			currentPin = PIN_AXIS_X_ENABLE;
#ifdef DEBUG
			Serial.print("X enable pin #: ");
			Serial.println(PIN_AXIS_X_ENABLE);
#endif // DEBUG

			break;
		}
		case ID_AXIS_3:
		{
			if (enabled)
			{
				digitalWrite(PIN_AXIS_3_ENABLE, configSetup.polarity_M3 ? (LOW) : (HIGH)); // Enable 
				SerialPrint("pageSplash.vAxisEnabledM3.val=1"); // 1 = enabled
				SerialPrint("\xFF\xFF\xFF");
			}
			else
			{
				if (!ignoreDisable)
				{
					if (configSetup.keepM3Enabled == 0)
					{
						digitalWrite(PIN_AXIS_3_ENABLE, configSetup.polarity_M3 ? (HIGH) : (LOW)); // Disable 
						SerialPrint("pageSplash.vAxisEnabledM3.val=0"); // 1 = enabled
						SerialPrint("\xFF\xFF\xFF");
					}
					else
					{
						digitalWrite(PIN_AXIS_3_ENABLE, configSetup.polarity_M3 ? (LOW) : (HIGH)); // Enable 
						SerialPrint("pageSplash.vAxisEnabledM3.val=1"); // 1 = enabled
						SerialPrint("\xFF\xFF\xFF");
					}
				}
			}

			currentPinState = digitalReadFast(PIN_AXIS_3_ENABLE);
			currentPin = PIN_AXIS_3_ENABLE;
#ifdef DEBUG
			Serial.print("M3 enable pin #: ");
			Serial.println(PIN_AXIS_3_ENABLE);
#endif // DEBUG

			break;
		}
		case ID_AXIS_4:
		{
			currentPinState = digitalReadFast(PIN_AXIS_4_ENABLE);
			currentPin = PIN_AXIS_4_ENABLE;
			Serial.print("M4.currentPinState: ");
			Serial.println(currentPinState);

			if (enabled)
			{
				digitalWrite(PIN_AXIS_4_ENABLE, configSetup.polarity_M4 ? (LOW) : (HIGH)); // Enable 
				digitalWriteFast(PIN_AXIS_4_ENABLE, configSetup.polarity_M4 ? (LOW) : (HIGH)); // Enable 
				SerialPrint("pageSplash.vAxisEnabledM4.val=1"); // 1 = enabled
				SerialPrint("\xFF\xFF\xFF");
				Serial.println("1.vAxisEnabledM4.val=1");

			}
			else
			{
				if (!ignoreDisable)
				{
					if (configSetup.keepM4Enabled == 0)
					{
						digitalWrite(PIN_AXIS_4_ENABLE, configSetup.polarity_M4 ? (HIGH) : (LOW)); // Disable 
						SerialPrint("pageSplash.vAxisEnabledM4.val=0");
						SerialPrint("\xFF\xFF\xFF");
						Serial.println("2.vAxisEnabledM4.val=0");
					}
					else
					{
						digitalWrite(PIN_AXIS_4_ENABLE, configSetup.polarity_M4 ? (LOW) : (HIGH)); // Enable 
						SerialPrint("pageSplash.vAxisEnabledM4.val=1"); // 1 = enabled
						SerialPrint("\xFF\xFF\xFF");
						Serial.println("3.vAxisEnabledM4.val=1");
					}
				}
			}

			currentPinState = digitalReadFast(PIN_AXIS_4_ENABLE);
			currentPin = PIN_AXIS_4_ENABLE;
#ifdef DEBUG
			Serial.print("M4 enable pin #: ");
			Serial.println(PIN_AXIS_4_ENABLE);
			Serial.print("currentPinState: ");
			Serial.println(currentPinState);

#endif // DEBUG

			break;
		}
	}

#ifdef DEBUG
	Serial.print("currentPinState: ");
	Serial.println(currentPinState);
#endif // DEBUG

	if (enabled)// Workaround for DM542T external driver
	{
		MilliDelay(enableTimeout);
	}
}

/// <summary>
/// Determines which Serial input to use when getting a float from input
/// </summary>
/// <comment>
/// </comment>
/// <param name="serialId">Id of serial input</param>
/// <returns>Float from serial input</returns>
double GetSerialFloat(int serialPortId)
{
	double retVal =-1;

	switch (serialPortId)
	{
		case 0:
		{
			retVal = GetSerialFloatA(Serial);
			break;
		}
		case 1:
		{
			retVal = GetSerialFloatA(Serial1);
			break;
		}
		//case 2:
		//{
		//	retVal = GetSerialFloatA(Serial2);
		//	break;
		//}
		case 3:
		{
			retVal = GetSerialFloatA(Serial3);
			break;
		}
#ifndef TEENSY_32
		case 4:
		{
			retVal = GetSerialFloatA(Serial4);
			break;
		}
#endif // Teensy 32
	}

	return retVal;
}

/// <summary>
/// Get a float from serial input
/// </summary>
/// <returns>Float from serial input</returns>
double GetSerialFloatA(Stream& port)
{
	const int bufferLength = 10;
	char in[bufferLength];
	char inputChar;
	char discardChar;
	double retVal = 0;
	int i;
	int j;

	for (j = 0; j < bufferLength; j++)
	{
		in[j] = char(0);
	}
	for (i = 0; i < bufferLength; i++)
	{
#ifdef VERBOSE
		Serial.println(in);
#endif //VERBOSE
		inputChar = port.read();
#ifdef VERBOSE
		Serial.println("");
		Serial.print("InputChar:----------abc------------ ");
		Serial.print(i);
		Serial.print(" :  ");
		Serial.print(inputChar);
		Serial.print("  ");
		Serial.println(int(inputChar));
#endif //VERBOSE
		switch (inputChar)
		{
			case 4:
			case 1:
			case 12:
			{
	#ifdef VERBOSE
				Serial.print("Discard bogus 4----------");
				Serial.println(i);
				i = -1;
	#endif //VERBOSE
				break;
			}
			case 255:
			{
#ifdef DEBUG
				Serial.print(">>>>>>>>>>>>>>>255: ");
				Serial.println(in);
#endif // DEBUG
				// Read and discard anything more on serial.
				while (port.available() > 0)
				{
					discardChar=port.read();
#ifdef DEBUG
					Serial.print(">>>>>>>>>>>>>>>discardChar: ");
					Serial.println(discardChar);
#endif // DEBUG
				}

				goto endLoop;
				break;
			}

			case 127:
			{
#ifdef VERBOSE

				Serial.print("Discard bogus 127----------");
				Serial.println(i);
				i = -1;
#endif //VERBOSE
				break;
			}
			default:
			{
				in[i] = inputChar;
#ifdef VERBOSE
				Serial.println(in);
#endif //VERBOSE
			}
		}
	}
endLoop:

	retVal = (float)atof(in);

#ifdef DEBUG
	Serial.print("In: ");
	Serial.println(in);
	Serial.print("retVal: ");
	Serial.println(retVal, 4);
#endif //DEBUG
	return retVal;
}


/// <summary>
/// Parse serial input for new integer value
/// </summary>
/// <comment>
/// </comment>
/// <returns>Integer value</returns>
int GetSerialInteger()
{
	char inputHex;

	// Value will be 0 to 100
	inputHex = SerialRead(serialId);
#ifdef VERBOSE
	Serial.print("1.inputHex:   ");
	Serial.println(inputHex);
#endif // VERBOSE
	int newInteger = (int)inputHex ;
	while (SerialAvailable() > 0)
	{
		// Discard remaining serial chars
		SerialRead(serialId);
	}

#ifdef DEBUG
	const char * int_Char = "Int:";
	Serial.print(int_Char);
	Serial.println(newInteger);
#endif // DEBUG
	return newInteger;
}

/// <summary>
/// Parse serial input for new integer value
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
int GetSerialIntegerOnly()
{
	char inputHex;

	// Value will be 0 to 100
	inputHex = SerialRead(serialId);

	int newInteger = (int)inputHex;

	return newInteger;
}


/// <summary>
/// GetFloatFromCharArray
/// </summary>
/// <comment>
/// Convert Char array to float
/// </comment>
/// <param name="in">char array</param>
/// <param name="decimalFound">Index of decimal</param>
/// <param name="decimalFound">Index of end char</param>
/// <returns>double</returns>
double GetFloatFromCharArray(char in[], int decimalFound, int endFound)
{
	double retVal = 0;
	retVal = atof(in);

#ifdef DEBUG
	Serial.println("");
	Serial.print("Input-----------:");
	Serial.println(in);
	Serial.print("Float-----------:");
	Serial.println(retVal);
#endif //DEBUG
	return retVal;
}

/// <summary>
/// StepsToDegrees
/// </summary>
/// <comment>
/// Convert steps to degrees
/// </comment>
/// <param name="steps">Steps</param>
/// <param name="axisId">axisId</param>
/// <returns></returns>
float StepsToDegrees(float steps, int axisId)
{
	float retVal = (steps / (configSetup.steps360_Spindle * configSetup.microsteps_Spindle * configSetup.gearRatio_Spindle)) * 360;
	if (axisId == ID_AXIS_3)
	{
		retVal = (steps / (configSetup.steps360_M3 * configSetup.microsteps_M3 * configSetup.gearRatio_M3)) * 360;
	}
	else if (axisId == ID_AXIS_4)
	{
		retVal = (steps / (configSetup.steps360_M3 * configSetup.microsteps_M3 * configSetup.gearRatio_M3)) * 360;
	}
	return retVal;
}

/// <summary>
/// RevolutionsToSteps
/// </summary>
/// <comment>
/// Convert spindle revolutions to steps
/// </comment>
/// <param name="revolutions">revolutions</param>
/// <param name="direction">Direction of revolutions</param>
/// <param name="axisId">axisId</param>
/// <returns>float</returns>
float RevolutionsToSteps(float revolutions, int direction, int axisId)
{
	// Spindle
	float retVal = revolutions * configSetup.gearRatio_Spindle * configSetup.microsteps_Spindle * configSetup.steps360_Spindle * direction;
	if (axisId == ID_AXIS_3)
	{
		retVal = revolutions * configSetup.gearRatio_M3 * configSetup.microsteps_M3 * configSetup.steps360_M3 * direction;
	}
	else if (axisId == ID_AXIS_4)
	{
		retVal = revolutions * configSetup.gearRatio_M4 * configSetup.microsteps_M4 * configSetup.steps360_M4 * direction;
	}

	return retVal;
}

/// <summary>
/// StepsToDistance_Axis
/// </summary>
/// <comment>
/// Convert axis steps to distance
/// </comment>
/// <param name="steps">Steps</param>
/// <param name="steps">Id of axis</param>
/// <returns></returns>
float StepsToDistance_Axis(float steps, int axisId)
{
	float retVal = 0;
	switch (axisId)
	{
		case ID_AXIS_Z:
		{
			retVal = (steps * configSetup.distancePerRev_Z) / (configSetup.steps360_Z * configSetup.microsteps_Z);
			break;
		}
		case ID_AXIS_X:
		{
			if(configSetup.xAltX==0)
			{ 
				retVal = (steps * configSetup.distancePerRev_X) / (configSetup.steps360_X * configSetup.microsteps_X);
			}
			else
			{
				retVal = (steps * configSetup.distancePerRev_XAlt) / (configSetup.steps360_XAlt * configSetup.microsteps_XAlt);
			}
			break;
		}
		case ID_AXIS_3: // Rotary axis
		{
			switch (configSetup.radialOrLinear_M3)
			{
				case RADIAL_M3:
				{
					retVal = (steps / (configSetup.steps360_M3 * configSetup.microsteps_M3 * configSetup.gearRatio_M3)) * 360;
				}
				case LINEAR_M3:
				{
					retVal = (steps * configSetup.distancePerRev_M3) / (configSetup.steps360_M3 * configSetup.microsteps_M3);
				}
			}
			break;
		}
		case ID_AXIS_4: // Rotary axis
		{
			switch (configSetup.radialOrLinear_M4)
			{
			case RADIAL_M4:
			{
				retVal = (steps / (configSetup.steps360_M3 * configSetup.microsteps_M3 * configSetup.gearRatio_M3)) * 360;
			}
			case LINEAR_M4:
			{
				retVal = (steps * configSetup.distancePerRev_M4) / (configSetup.steps360_M4 * configSetup.microsteps_M4);
			}
			}
			break;
		}
	}
	return retVal;
}

/// <summary>
/// DistanceToSteps_M3Radial
/// </summary>
/// <comment>
/// Convert distance to steps for axis B in radial mode.
/// </comment>
/// <param name="linearDistance">Distance</param>
/// <returns>float</returns>
float DistanceToSteps_M3Radial(float linearDistance)
{
	float retVal = 0;

	float stepsPer360 = configSetup.steps360_M3 * configSetup.microsteps_M3 * configSetup.gearRatio_M3;
	float circumference = 2 * M_PI * configSetup.radiusM3;
	float angle = linearDistance / circumference;
	retVal = stepsPer360 * angle;
#ifdef VERBOSE
	Serial.print("stepsPer360: ");
	Serial.println(stepsPer360);
	Serial.print("gearRatio_AxisB: ");
	Serial.println(configSetup.gearRatio_M3);
	Serial.print("circumference: ");
	Serial.println(circumference);
	Serial.print("linearDistance: ");
	Serial.println(linearDistance);
	Serial.print("angle: ");
	Serial.println(angle);
	Serial.print("retVal: ");
	Serial.println(retVal);
#endif // VERBOSE
	return retVal;
}


/// <summary>
/// DistanceToSteps_RadialB
/// </summary>
/// <comment>
/// Convert distance to steps for axis B in radial mode.
/// </comment>
/// <param name="linearDistance">Distance</param>
/// <returns>float</returns>
float DistanceToSteps_M4Radial(float linearDistance)
{
	float retVal = 0;

	float stepsPer360 = configSetup.steps360_M4* configSetup.microsteps_M4* configSetup.gearRatio_M4;
	float circumference = 2 * M_PI * configSetup.radiusM4;
	float angle = linearDistance / circumference;
	retVal = stepsPer360 * angle;
#ifdef VERBOSE
	Serial.print("stepsPer360: ");
	Serial.println(stepsPer360);
	Serial.print("gearRatio_Axis M4: ");
	Serial.println(configSetup.gearRatio_M4);
	Serial.print("circumference: ");
	Serial.println(circumference);
	Serial.print("linearDistance: ");
	Serial.println(linearDistance);
	Serial.print("angle: ");
	Serial.println(angle);
	Serial.print("retVal: ");
	Serial.println(retVal);
#endif // VERBOSE
	return retVal;
}

/// <summary>
/// DistanceToSteps_M3Linear
/// </summary>
/// <comment>
/// Convert distance to steps for axis M3 in linear mode.
/// </comment>
/// <param name="distance">Distance</param>
/// <returns>float</returns>
float DistanceToSteps_M3Linear(float distance)
{
	float retVal = (distance / (configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3));
#ifdef VERBOSE
	Serial.print("distance: ");
	Serial.println(distance);
	Serial.print("DistanceToSteps_M3Linear: ");
	Serial.println(retVal);
#endif // VERBOSE	
	return retVal;
}

/// <summary>
/// DistanceToSteps_M4Linear
/// </summary>
/// <comment>
/// Convert distance to steps for axis M4 in linear mode.
/// </comment>
/// <param name="distance">Distance</param>
/// <returns>float</returns>
float DistanceToSteps_M4Linear(float distance)
{
	float retVal = (distance / (configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4));
#ifdef VERBOSE
	Serial.print("distance: ");
	Serial.println(distance);
	Serial.print("DistanceToSteps_M4Linear: ");
	Serial.println(retVal);
#endif // VERBOSE	
	return retVal;
}

/// <summary>
/// DistanceToSteps_Axis
/// </summary>
/// <comment>
/// Convert distance to steps for axis.
/// </comment>
/// <param name="distance">Distance</param>
/// <param name="axisId">Axis Id</param>
/// <returns>float</returns>
float DistanceToSteps_Axis(float distance, int axisId)
{
	float retVal = 0;
	switch (axisId)
	{
		case ID_AXIS_Z:
		{
			retVal = (distance / configSetup.distancePerRev_Z)* (configSetup.steps360_Z * configSetup.microsteps_Z);
			
			Serial.print("distance: ");
			Serial.println(distance);
			Serial.print("configSetup.distancePerRev_Z: ");
			Serial.println(configSetup.distancePerRev_Z);
			Serial.print("configSetup.steps360_Z: ");
			Serial.println(configSetup.steps360_Z);
			Serial.print("configSetup.microsteps_Z: ");
			Serial.println(configSetup.microsteps_Z);
			break;
		}
		case ID_AXIS_X:
		{
			if (configSetup.xAltX == 0)
			{
				retVal = (distance / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X);
			}
			else
			{
				retVal = (distance / configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt);
			}
			break;
		}
		case ID_AXIS_3:
		{
			switch (configSetup.radialOrLinear_M3)
			{
				case RADIAL_M3: // Radial
				{
					retVal = DistanceToSteps_M3Radial(distance);

					break;
				}
				case LINEAR_M3: // Linear
				{
					retVal = DistanceToSteps_M3Linear(distance);
					break;
				}
			}
			break;
		}
		case ID_AXIS_4:
		{
			switch (configSetup.radialOrLinear_M4)
			{
				case RADIAL_M4: // Radial
				{
					retVal = DistanceToSteps_M4Radial(distance);

					break;
				}
				case LINEAR_M3: // Linear
				{
					retVal = DistanceToSteps_M4Linear(distance);
					break;
				}
			}
			break;
		}
	}
	Serial.print("distance: ");
	Serial.println(distance);
	Serial.print("DistanceToSteps-retVal: ");
	Serial.println(retVal);
	return retVal;
}

/// <summary>
/// AngularLengthAndMaxSpeed
/// </summary>
/// <comment>
/// Calculate max speeds and length for Greek Key angular moves.
/// </comment>
/// <param name="spindleMaxSpeed">Spindle Max Speed</param>
/// <param name="axisMaxSpeed">Axis Max Speed</param>
/// <returns>void</returns>
void AngularLengthAndMaxSpeed(long spindleMaxSpeed, long axisMaxSpeed)
{
	// Pathagorean Theorem
	if (hv_SpindleLegLength < 0)
	{
		hv_SpindleLegLength = hv_SpindleLegLength * (-1);
	}
	if (hv_AxisLegLength < 0)
	{
		hv_AxisLegLength = hv_AxisLegLength * (-1);
	}
	float hypotenuse = sqrt((hv_SpindleLegLength * hv_SpindleLegLength) + (hv_AxisLegLength * hv_AxisLegLength));
	float axisMultiplier = hypotenuse / hv_AxisLegLength;
	float spindleMultiplier = hypotenuse / hv_SpindleLegLength;
	hv_AxisLegLength = round(axisMaxSpeed * axisMultiplier);
	hv_SpindleLegLength = round(spindleMaxSpeed * spindleMultiplier);
}

void GetSpindleSpeed()
{

	//** const char* spindle_SpeedPercent_Char = "Spindle Speed Percent:";

	switch (pageCallerId)
	{
		case PAGE_MAIN:
		{
			configMain.speedPercent_Spindle = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Main, configMain);
			break;
		}

		case PAGE_MULTI:
		case PAGE_ONE:
		{
			configMulti.speedPercent_Spindle = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Multi, configMulti);
			break;
		}
		case PAGE_INDEX:
		{
			configIndex_Prime.speedPercent_Spindle = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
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
			configSync.speedPercent_Spindle = (int)GetSerialFloat(serialId);
			configRec.speedPercent_Spindle = configSync.speedPercent_Spindle;
			configGreekKey.speedPercent_Spindle = configSync.speedPercent_Spindle;

			EEPROM.put(eePromAddress_Sync, configSync);
			EEPROM.put(eePromAddress_Rec, configRec);
			EEPROM.put(eePromAddress_Grk, configGreekKey);
			break;
		}
		case PAGE_ROSE:
		{
			configRose.speedPercent_Spindle = (int)GetSerialFloat(serialId);
			EEPROM.put(eePromAddress_Rose, configRose);
			break;
		}
	}
}

void GetAxisSpeed()
{
#ifdef DEBUG
	Serial.println("Enter GetAxisSpeed - ");
	Serial.print("pageCallerId: ");
	Serial.println(pageCallerId);
#endif // DEBUG
	//const char* x_SpeedPercent_Char = "X axis Speed Percent:";
	//const char* m3_SpeedPercent_Char = "M3 axis Speed Percent:";
	//const char* m4_SpeedPercent_Char = "M4 axis Speed Percent:";
	//const char* z_SpeedPercent_Char = "Z axis Speed Percent:";
	//const char* axisId_Char = "Axis ID:";
	switch (pageCallerId)
	{
		case PAGE_MAIN:
		{
			int newSpeedPercentage = (int)GetSerialFloat(serialId);
			switch (configMain.axisId)
			{
				case ID_AXIS_Z:
				{
					configMain.speedPercent_Z = newSpeedPercentage;
					EEPROM.put(eePromAddress_Main, configMain);
					break;
				}
				case ID_AXIS_X:
				{
					configMain.speedPercent_X = newSpeedPercentage;
					EEPROM.put(eePromAddress_Main, configMain);
					break;
				}
				case ID_AXIS_3:
				{
					configMain.speedPercent_M3 = newSpeedPercentage;
					EEPROM.put(eePromAddress_Main, configMain);
					break;
				}
				case ID_AXIS_4:
				{
					configMain.speedPercent_M4 = newSpeedPercentage;
					EEPROM.put(eePromAddress_Main, configMain);
					break;
				}
			}
			break;
		}
		case PAGE_MULTI:
		case PAGE_ONE:
		{
			int newSpeedPercentage = (int)GetSerialFloat(serialId);
			switch (configMulti.axisId)
			{
				case ID_AXIS_Z:
				{
					configMulti.speedPercent_Z = newSpeedPercentage;
					break;
				}
				case ID_AXIS_X:
				{
					configMulti.speedPercent_X = newSpeedPercentage;
					break;
				}
				case ID_AXIS_3:
				{
					configMulti.speedPercent_M3 = newSpeedPercentage;
					break;
				}
				case ID_AXIS_4:
				{
					configMulti.speedPercent_M4 = newSpeedPercentage;
					break;
				}
				case ID_SPINDLE:
				{
					configMulti.speedPercent_Spindle = newSpeedPercentage;
					break;
				}
			}

			EEPROM.put(eePromAddress_Multi, configMulti);
			break;
		}
		case PAGE_INDEX:
		{
			switch (configIndex_Prime.axisId)
			{
				case ID_AXIS_3:
				{
					configIndex_Prime.speedPercent_M3 = (int)GetSerialFloat(serialId);
					break;
				}
				case ID_AXIS_4:
				{
					configIndex_Prime.speedPercent_M4 = (int)GetSerialFloat(serialId);
					break;
				}
			}

			EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
			break;
		}
		case PAGE_MOVE:
		{
			switch (configMove.axisId)
			{
				case ID_MOVE_AXIS_Z1:
				case ID_MOVE_AXIS_Z2:
				{
					configMove.speedPercent_Z = (int)GetSerialFloat(serialId);
					EEPROM.put(eePromAddress_Mov, configMove);
					break;
				}
				case ID_MOVE_AXIS_X1:
				case ID_MOVE_AXIS_X2:
				{
					configMove.speedPercent_X = (int)GetSerialFloat(serialId);
					EEPROM.put(eePromAddress_Mov, configMove);
					break;
				}
				case ID_MOVE_AXIS_M3_1:
				case ID_MOVE_AXIS_M3_2:
				{
					configMove.speedPercent_M3 = (int)GetSerialFloat(serialId);
					EEPROM.put(eePromAddress_Mov, configMove);
					break;
				}
				case ID_MOVE_AXIS_M4_1:
				case ID_MOVE_AXIS_M4_2:
				{
					configMove.speedPercent_M4 = (int)GetSerialFloat(serialId);
					EEPROM.put(eePromAddress_Mov, configMove);
					break;
				}
			}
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
			switch (configSync.axisId)
			{
				case ID_AXIS_Z:
				{
					configSync.speedPercent_Z = (int)GetSerialFloat(serialId);
					configRec.speedPercent_Z = configSync.speedPercent_Z;
					configGreekKey.speedPercent_Z = configSync.speedPercent_Z;
					break;
				}
				case ID_AXIS_X:
				{
					configSync.speedPercent_X = (int)GetSerialFloat(serialId);
					configRec.speedPercent_X = configSync.speedPercent_X;
					configGreekKey.speedPercent_X = configSync.speedPercent_X;
					break;
				}
				case ID_AXIS_3:
				{
					configSync.speedPercent_M3 = (int)GetSerialFloat(serialId);
					configRec.speedPercent_M3 = configSync.speedPercent_M3;
					configGreekKey.speedPercent_M3 = configSync.speedPercent_M3;
					break;
				}
				case ID_AXIS_4:
				{
					configSync.speedPercent_M4 = (int)GetSerialFloat(serialId);
					configRec.speedPercent_M4 = configSync.speedPercent_M4;
					configGreekKey.speedPercent_M4 = configSync.speedPercent_M4;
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
			if (configRose.axisId == ID_AXIS_Z)
			{
				configRose.speedPercent_Z = (int)GetSerialFloat(serialId);
			}
			else if (configRose.axisId == ID_AXIS_X)
			{
				configRose.speedPercent_X = (int)GetSerialFloat(serialId);
			}
			else if (configRose.axisId == ID_AXIS_3)
			{
				configRose.speedPercent_M3 = (int)GetSerialFloat(serialId);
			}
			else if (configRose.axisId == ID_AXIS_4)
			{
				configRose.speedPercent_M4 = (int)GetSerialFloat(serialId);
			}

			EEPROM.put(eePromAddress_Rose, configRose);
			break;
		}
	}
}


/// <summary>
/// Move axis
/// </summary>
/// <comment>
/// </comment>
/// <param name="axisId">Id of axis</param>
/// <param name="directionAxis">Counterclockwise: -1, Clockwise: 1</param>
/// <returns></returns>
void MoveAxis(int axisId, int directionAxis)
{
	StepControl stepController;
	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;
	int32_t currentPosition = 0;
	double stepsToMove = 0;
	float maxSpeed = 0;
	float acceleration = 0;
//	const char* distancePer360_Char = "Distance/360:";
//	const char* stepsPer360_Char = "Steps/360:";
//	const char* microsteps_Char = "Microsteps:";
//	const char* distance_Char = "Distance:";
//	const char* steps_Char = "Steps:";
//	const char* maxSpd_Char = "Max Speed:";
//	const char* speedPercent_Char = "Speed Percent:";
//	const char* nextSpeed_Char = "Next Speed:";
//	const char* accel_Char = "Accel:";
//	const char* position_Char = "Position:";
	const char* pageMove_bt2_val_Char = "pageMove.bt2.val=0";
	const char* pageMove_va0_Char = "pageMove.va0.val=0";
	const char* pageMove_bt1_Char = "pageMove.bt1.val=0";
	const char* pageMove_bt3_Char = "pageMove.bt3.val=0";
	const char* pageMove_t6_Char = "pageMove.t6.txt=";

	BeginMethodSettings();
#ifdef DEBUG
	Serial.print("pageCallerId: ");
	Serial.println(pageCallerId);
#endif // DEBUG
	// Set limit switches HIGH
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);
	////digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	////digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	switch (axisId)
	{
		case ID_MOVE_AXIS_Z1:
		{
			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;

			SetEnable(ID_AXIS_Z, true, true);

			stepPin = PIN_AXIS_Z_STEP;
			dirPin = PIN_AXIS_Z_DIR;


			stepsToMove = (configMove.distance_MoveZ1 / (configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));

			// Set speed and acceleration
			maxSpeed = configMove.speedPercent_Z * configMove.maxSpd_Z * .01;
			acceleration = configMove.accel_Z;

			// Set speed, acceleration, and target
			stepperAxis_Z
				.setMaxSpeed(maxSpeed)
				.setAcceleration(acceleration)
				.setTargetAbs(stepsToMove * directionAxis);

			stepController.moveAsync(stepperAxis_Z);

			break;
		}
		case ID_MOVE_AXIS_Z2:
		{
			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;
			SetEnable(ID_AXIS_Z, true, true);

			stepPin = PIN_AXIS_Z_STEP;
			dirPin = PIN_AXIS_Z_DIR;

			stepsToMove = (configMove.distance_MoveZ2 / (configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));

			// Set speed and acceleration
			maxSpeed = configMove.speedPercent_Z * configMove.maxSpd_Z * .01;
			acceleration = configMove.accel_Z;

			// Set speed, acceleration, and target
			stepperAxis_Z
				.setMaxSpeed(maxSpeed)
				.setAcceleration(acceleration)
				.setTargetAbs(stepsToMove * directionAxis);

			stepController.moveAsync(stepperAxis_Z);
			break;
		}

		case ID_MOVE_AXIS_X1:
		{
			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			SetEnable(ID_AXIS_X, true, true);

			stepPin = PIN_AXIS_X_STEP;
			dirPin = PIN_AXIS_X_DIR;

			if (configSetup.xAltX == 0)
			{
				stepsToMove = (configMove.distance_MoveX1 / (configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X));
			}
			else
			{
				stepsToMove = (configMove.distance_MoveX1 / (configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt));
			}

			// Set speed and acceleration
			maxSpeed = configMove.speedPercent_X * configMove.maxSpd_X * .01;
			acceleration = configMove.accel_X;

			// Set speed, acceleration, and target
			stepperAxis_X
				.setMaxSpeed(maxSpeed)
				.setAcceleration(acceleration)
				.setTargetAbs(stepsToMove* directionAxis);

			stepController.moveAsync(stepperAxis_X);
			break;
		}
		case ID_MOVE_AXIS_X2:
		{
			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			SetEnable(ID_AXIS_X, true, true);

			stepPin = PIN_AXIS_X_STEP;
			dirPin = PIN_AXIS_X_DIR;

			if (configSetup.xAltX == 0)
			{
				stepsToMove = (configMove.distance_MoveX2 / (configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X));
			}
			else
			{
				stepsToMove = (configMove.distance_MoveX2 / (configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt));
			}

			// Set speed and acceleration
			maxSpeed = configMove.speedPercent_X * configMove.maxSpd_X * .01;
			acceleration = configMove.accel_X;

			SetEnable(ID_AXIS_X, true, true);

			// Set speed, acceleration, and target
			stepperAxis_X
				.setMaxSpeed(maxSpeed)
				.setAcceleration(acceleration)
				.setTargetAbs(stepsToMove* directionAxis);

			stepController.moveAsync(stepperAxis_X);

			break;
		}
		case ID_MOVE_AXIS_M3_1:
		{
			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			SetEnable(ID_AXIS_3, true, true);

			stepPin = PIN_AXIS_3_STEP;
			dirPin = PIN_AXIS_3_DIR;

			if (configSetup.radialOrLinear_M3 == RADIAL_M3)
			{
				stepsToMove = DistanceToSteps_M3Radial(configMove.distance_MoveM3_1);
			}
			else
			{
				stepsToMove = DistanceToSteps_M3Linear(configMove.distance_MoveM3_1);// *(-1);
			}


			// Set speed and acceleration
			maxSpeed = configMove.speedPercent_M3 * configMove.maxSpd_M3 * .01;
			acceleration = configMove.accel_M3;

			// Set speed, acceleration, and target
			stepperAxis_M3
				.setMaxSpeed(maxSpeed)
				.setAcceleration(acceleration)
				.setTargetAbs(stepsToMove* directionAxis);

			stepController.moveAsync(stepperAxis_M3);
			break;
		}
		case ID_MOVE_AXIS_M3_2:
		{
			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			SetEnable(ID_AXIS_3, true, true);

			stepPin = PIN_AXIS_3_STEP;
			dirPin = PIN_AXIS_3_DIR;

			if (configSetup.radialOrLinear_M3 == RADIAL_M3)
			{
				stepsToMove = DistanceToSteps_M3Radial(configMove.distance_MoveM3_2);
			}
			else
			{
				stepsToMove = DistanceToSteps_M3Linear(configMove.distance_MoveM3_2);// *(-1);
			}

			// Set speed and acceleration
			maxSpeed = configMove.speedPercent_M3 * configMove.maxSpd_M3 * .01;
			acceleration = configMove.accel_M3;

			// Set speed, acceleration, and target
			stepperAxis_M3
				.setMaxSpeed(maxSpeed)
				.setAcceleration(acceleration)
				.setTargetAbs(stepsToMove* directionAxis);

			stepController.moveAsync(stepperAxis_M3);
			break;
		}

		case ID_MOVE_AXIS_M4_1:
		{
			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			SetEnable(ID_AXIS_4, true, true);

			stepPin = PIN_AXIS_4_STEP;
			dirPin = PIN_AXIS_4_DIR;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsToMove = DistanceToSteps_M4Radial(configMove.distance_MoveM4_1);
			}
			else
			{
				stepsToMove = DistanceToSteps_M4Linear(configMove.distance_MoveM4_1);// *(-1);
			}

			// Set speed and acceleration
			maxSpeed = configMove.speedPercent_M4 * configMove.maxSpd_M4 * .01;
			acceleration = configMove.accel_M4;

			// Set speed, acceleration, and target
			stepperAxis_M4
				.setMaxSpeed(maxSpeed)
				.setAcceleration(acceleration)
				.setTargetAbs(stepsToMove* directionAxis);

			stepController.moveAsync(stepperAxis_M4);
			break;
		}
		case ID_MOVE_AXIS_M4_2:
		{
			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			SetEnable(ID_AXIS_4, true, true);

			stepPin = PIN_AXIS_4_STEP;
			dirPin = PIN_AXIS_4_DIR;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsToMove = DistanceToSteps_M4Radial(configMove.distance_MoveM4_2);
			}
			else
			{
				stepsToMove = DistanceToSteps_M4Linear(configMove.distance_MoveM4_2);// *(-1);
			}

			// Set speed and acceleration
			maxSpeed = configMove.speedPercent_M4 * configMove.maxSpd_M4 * .01;
			acceleration = configMove.accel_M4;

			// Set speed, acceleration, and target
			stepperAxis_M4
				.setMaxSpeed(maxSpeed)
				.setAcceleration(acceleration)
				.setTargetAbs(stepsToMove* directionAxis);

			stepController.moveAsync(stepperAxis_M4);
			break;
		}
	}

	while (stepController.isRunning())
	{
		if (limitPin_Max > 9 && limitPin_Max < 40)
		{
			if ((digitalRead(limitPin_Max) != configSetup.limit_NCorNO) && directionAxis > 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Max");
#endif // DEBUG
				stepController.emergencyStop();
				stopSteppers = true;
				SetLimitColors(PAGE_MOVE, directionAxis);
				goto endLoop;
			}
		}
		if (limitPin_Min > 9 && limitPin_Min < 40)
		{
			if ((digitalRead(limitPin_Min) != configSetup.limit_NCorNO) && directionAxis < 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Min");
#endif // DEBUG
				stepController.emergencyStop();
				stopSteppers = true;
				SetLimitColors(PAGE_MOVE, directionAxis);
				goto endLoop;
			}
		}

		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
						Serial.println("                          EStop");
#endif // DEBUG
				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEStopColors(PAGE_MOVE);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
#ifdef DEBUG
					Serial.println("MotorPin: High");
					Serial.println(axisId);
#endif // Debug
				}
				return;
			}
		}

		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
			case 83: // - S
			{
				stepController.stop();
				stopSteppers = true;
				break;
			}
			}
		}

		MilliDelay(100);

		switch (axisId)
		{
			case ID_MOVE_AXIS_Z1:
			case ID_MOVE_AXIS_Z2:
			{
				currentPosition = stepperAxis_Z.getPosition();
				break;
			}

			case ID_MOVE_AXIS_X1:
			case ID_MOVE_AXIS_X2:
			{
				currentPosition = stepperAxis_X.getPosition();
				break;
			}
			case ID_MOVE_AXIS_M3_1:
			case ID_MOVE_AXIS_M3_2:
			{
				currentPosition = stepperAxis_M3.getPosition();

				break;
			}

			case ID_MOVE_AXIS_M4_1:
			case ID_MOVE_AXIS_M4_2:
			{
				currentPosition = stepperAxis_M4.getPosition();


				break;
			}
		}

		ProgressReport(stepsToMove * directionAxis, currentPosition);
	}

endLoop:

	if (!limitTriggered)
	{
		// Update Move flag on Nextion. 
		SerialPrint(pageMove_va0_Char);
		SerialPrint(nextionEnd);
		SerialPrint(pageMove_bt1_Char);
		SerialPrint(nextionEnd);
	}
	SerialPrint(pageMove_bt2_val_Char);
	SerialPrint(nextionEnd);
	SerialPrint(pageMove_bt3_Char);
	SerialPrint(nextionEnd);

	switch (axisId)
	{
		case ID_MOVE_AXIS_Z2:
		case ID_MOVE_AXIS_Z1:
		{
			SerialPrint(pageMove_t6_Char);
			SerialWrite(0x22);
			SerialPrint(distanceTotal_MoveZ);
			SerialPrint(nextionQuoteEnd);

			endPosition_Axis = stepperAxis_Z.getPosition();
			startPositionAbs_Axis = endPosition_Axis;
			startPositionAbs_Axis = endPosition_Axis;
			endPosition_Z = endPosition_Axis;
			cumulative_Z = cumulative_Z + endPosition_Z;

			SetEnable(ID_AXIS_Z, false, true);
			break;
		}
		case ID_MOVE_AXIS_X1:
		case ID_MOVE_AXIS_X2:
		{
			SerialPrint(pageMove_t6_Char);
			SerialWrite(0x22);
			SerialPrint(distanceTotal_MoveX);
			SerialPrint(nextionQuoteEnd);

			endPosition_Axis = stepperAxis_X.getPosition();
			startPositionAbs_Axis = endPosition_Axis;
			startPositionAbs_Axis = endPosition_Axis;
			endPosition_X = endPosition_Axis;
			cumulative_X = cumulative_X + endPosition_X;

			SetEnable(ID_AXIS_X, false, true);
			break;
		}
		case ID_MOVE_AXIS_M3_1:
		case ID_MOVE_AXIS_M3_2:
		{
			endPosition_Axis = stepperAxis_M3.getPosition();
			startPositionAbs_Axis = endPosition_Axis;
			endPosition_M3 = endPosition_Axis;
			cumulative_M3 = cumulative_M3 + endPosition_M3;

			SetEnable(ID_AXIS_3, false, true);
			break;
		}
		case ID_MOVE_AXIS_M4_1:
		case ID_MOVE_AXIS_M4_2:
		{
			endPosition_Axis = stepperAxis_M4.getPosition();
			startPositionAbs_Axis = endPosition_Axis;
			endPosition_M4 = endPosition_Axis;
			cumulative_M4 = cumulative_M4 + endPosition_M4;

			SetEnable(ID_AXIS_4, false, true);
			break;
		}
	}

	cumulative_Axis = cumulative_Axis + endPosition_Axis;

	// Update pageRec
	SerialPrint("pageRec.va0.val=0");
	SerialPrint(nextionEnd);
	SerialPrint("pageRec.bt1.val=0");
	SerialPrint(nextionEnd);

	// 0 = Change to disabled, 1 = keep enabled
	if (configSetup.keepSteppersEnabled == 1)
	{
		SerialPrint("pageMove.bt11.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
	}
	else
	{
		SerialPrint("pageMove.bt11.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageMove.bt11.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");
	}

	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
#ifdef DEBUG
		Serial.println("MotorPin: High ");
		Serial.println(axisId);
#endif // Debug
	}
}

/// <summary>
/// RunOneStepper
/// </summary>
/// <comment>
/// </comment>
/// <param name="direction">Counterclockwise: -1, Clockwise: 1</param>
/// <returns></returns>
void OneRunStepper(int direction) // pageMulti
{
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, LOW);  // Enable
	}


	eStopTriggered = false;
	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	checkedCount = 1;

	RotateControl rotateController;

	// Reset end positions
	startPositionAbs_Axis = 0;
	endPosition_Spindle = 0;
	endPosition_Axis = 0;
	stepperPosition_1 = 0;
	stepperPosition_2 = 0;
	stepperPosition_3 = 0;
	stepperPosition_4 = 0;
	stepperPosition_5 = 0;

#ifdef VERBOSE
	Serial.println("Enter RunOneStepper.");
	Serial.print("10.axisId:  ");
	Serial.println(configMulti.axisId);
#endif // VERBOSE

	stepPin = PIN_AXIS_Z_STEP;
	dirPin = PIN_AXIS_Z_DIR;

	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;

	int maxSpd = 0;
	int accel = 0;

	int newSpeedPercent = 0;
	float speedPercent = 0;
	float currentSpeedPercent = 0;
	int maxSpeedAndDirection = 0;
	int32_t speed_M3 = 1;
	
	switch (configMulti.axisId)
	{
		case ID_AXIS_Z:
		{
			stepPin = PIN_AXIS_Z_STEP;
			dirPin = PIN_AXIS_Z_DIR;
			maxSpd = configMulti.maxSpd_Z;
			accel = configMulti.accel_Z;
			speedPercent = configMulti.speedPercent_Z;
			currentSpeedPercent = (speedPercent) * .01;// *direction;
			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;

			break;
		}
		case ID_AXIS_X:
		{
			stepPin = PIN_AXIS_X_STEP;
			dirPin = PIN_AXIS_X_DIR;
			maxSpd = configMulti.maxSpd_X;
			accel = configMulti.accel_X;
			speedPercent = configMulti.speedPercent_X;
			currentSpeedPercent = speedPercent * .01;
			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			break;
		}
		case ID_AXIS_3:
		{
			stepPin = PIN_AXIS_3_STEP;
			dirPin = PIN_AXIS_3_DIR;
			maxSpd = configMulti.maxSpd_M3;
			accel = configMulti.accel_M3;
			speedPercent = configMulti.speedPercent_M3;
			currentSpeedPercent = speedPercent * .01;

			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			break;
		}
		case ID_AXIS_4:
		{
			stepPin = PIN_AXIS_4_STEP;
			dirPin = PIN_AXIS_4_DIR;
			maxSpd = configMulti.maxSpd_M4;
			accel = configMulti.accel_M4;
			speedPercent = configMulti.speedPercent_M4;
			currentSpeedPercent = speedPercent * .01;

			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			break;
		}
		case ID_SPINDLE:
		{
			stepPin = PIN_SPINDLE_STEP;
			dirPin = PIN_SPINDLE_DIR;
			maxSpd = configMulti.maxSpd_Spindle;
			accel = configMulti.accel_Spindle;
			speedPercent = configMulti.speedPercent_Spindle;
			currentSpeedPercent = speedPercent * .01;// *direction;

			break;
		}
	}

	stepperId_1 = configMulti.axisId;
	stepper1_step = stepPin;
	stepper1_dir = dirPin;


	// Set limit switches HIGH
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);

	////digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	////digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	maxSpeedAndDirection = maxSpd * direction;
	Serial.print("maxSpeedAndDirection");
	Serial.println(maxSpeedAndDirection);

	Stepper stepper_One(stepPin, dirPin);
	stepper_One.setPosition(0);
	MilliDelay(5);
	stepper_One
		.setMaxSpeed(maxSpd * direction)
		.setAcceleration(accel);

	SetEnable(configMulti.axisId, true, true);

	if (configMulti.axisId == ID_SPINDLE)
	{
		if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
		{
			stepperId_2 = ID_AXIS_3;
			stepper2_step = PIN_AXIS_3_STEP;
			stepper2_dir = PIN_AXIS_3_DIR;
			speed_M3 = round((maxSpd * direction) * configMain.synchro_M3_Percentage * .01); // * synchro_Ratio
			if (speed_M3 > configMain.maxSpd_M3)
			{
				maxSpd = maxSpd / (configMain.synchro_M3_Percentage * .01);
				speed_M3 = configMain.maxSpd_M3 * direction;
			}

			SetEnable(ID_AXIS_3, true, true);
			stepperAxis_M3.setPosition(0);
			stepperAxis_M3
				.setMaxSpeed(speed_M3)
				.setAcceleration(configRec.accel_Spindle);
			MilliDelay(5);

			rotateController.rotateAsync(stepper_One, stepperAxis_M3);
		}
		else
		{
			rotateController.rotateAsync(stepper_One);
			MilliDelay(5);
			rotateController.overrideSpeed(currentSpeedPercent);
		}
	}
	else
	{
		rotateController.rotateAsync(stepper_One);
		MilliDelay(5);
		rotateController.overrideSpeed(currentSpeedPercent);
	}

	while (rotateController.isRunning())
	{
		// Check for Cancel code  
		if (SerialAvailable() > 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
			    case 83: // - S
				{
					rotateController.overrideSpeed(0);
					MilliDelay(5);
					rotateController.stop();
					MilliDelay(100);
					goto endLoop;
					break;
				}
				case 110:  // Spindle speed
				{
					newSpeedPercent = (int)GetSerialFloat(serialId);
					configMulti.speedPercent_Spindle = newSpeedPercent;
					currentSpeedPercent = (float)(newSpeedPercent * .01);// *direction);
					EEPROM.put(eePromAddress_Multi, configMulti);

					rotateController.overrideSpeed(currentSpeedPercent); // set new speed
					break;
				}
				case 111:  // Axis Speed
				{
					newSpeedPercent = (int)GetSerialFloat(serialId);
					switch (configMulti.axisId)
					{
						case ID_AXIS_Z:
						{
							configMulti.speedPercent_Z = newSpeedPercent;
							currentSpeedPercent = float((newSpeedPercent) * .01);// *direction);
							break;
						}
						case ID_AXIS_X:
						{
							configMulti.speedPercent_X = newSpeedPercent;
							currentSpeedPercent = (float)(newSpeedPercent * .01);// *direction);
							break;
						}
						case ID_AXIS_3:
						{
							configMulti.speedPercent_M3 = newSpeedPercent;
							currentSpeedPercent = (float)(newSpeedPercent * .01);// *direction);
							break;
						}
						case ID_AXIS_4:
						{
							configMulti.speedPercent_M4 = newSpeedPercent;
							currentSpeedPercent = (float)(newSpeedPercent * .01);// *direction);
							break;
						}
					}

					EEPROM.put(eePromAddress_Multi, configMulti);

					rotateController.overrideSpeed(currentSpeedPercent); // set new speed
					break;
				}
				default:
				{
					break;
				}
			}
		}

		if (limitPin_Max > 9 && limitPin_Max < 40)
		{
			if ((digitalRead(limitPin_Max) != configSetup.limit_NCorNO) && direction == DIR_CW)
			{
				rotateController.overrideSpeed(0);
				rotateController.emergencyStop();
				SetLimitColors(pageCallerId, DIR_CW);
				goto endLoop;
			}
		}
		if (limitPin_Min > 9 && limitPin_Min < 40)
		{
			if ((digitalRead(limitPin_Min) != configSetup.limit_NCorNO) && direction == DIR_CCW)
			{
				rotateController.overrideSpeed(0);
				rotateController.emergencyStop();
				SetLimitColors(pageCallerId, DIR_CCW);
				goto endLoop;
			}
		}

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop ");
#endif // DEBUG
				rotateController.emergencyStop();
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);

				SetEStopColors(pageCallerId);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif

		MilliDelay(10);
	}

endLoop:

	
	// Set Return steps values
	if (configMulti.axisId == ID_SPINDLE)
	{
		endPosition_Spindle = stepper_One.getPosition();
		endPosition_Axis = 0;
		stepperPosition_1 = endPosition_Spindle * (-1);
	}
	else
	{
		endPosition_Axis = stepper_One.getPosition();
		stepperPosition_1 = endPosition_Axis * (-1);
	}

	// Reset enable/disable status on Nextion
	SetEnable(configMulti.axisId, false, true);
	switch (pageCallerId)
	{
		case PAGE_ONE:
		{
			if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
			{
				SetEnable(ID_AXIS_3, false, true);
				stepperPosition_2 = stepperAxis_M3.getPosition() * (-1);
				checkedCount = 2;
			}

			switch (configMulti.axisId)
			{
				case ID_AXIS_Z:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageOne.bt301.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt301.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt301.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
				case ID_AXIS_X:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageOne.bt302.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt302.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
				case ID_AXIS_3:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageOne.bt303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
				case ID_AXIS_4:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageOne.bt304.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt304.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
				case ID_SPINDLE:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageOne.bt300.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt300.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
			}
			break;
		}
		case PAGE_MULTI:
		{
			switch (configMulti.axisId)
			{
				case ID_AXIS_Z:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageMulti.bt1301.val=1"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1301.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
				case ID_AXIS_X:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageMulti.bt1302.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1302.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
				case ID_AXIS_3:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageMulti.bt1303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
				case ID_AXIS_4:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageMulti.bt1304.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1304.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
				case ID_SPINDLE:
				{
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled != 1)
					{
						SerialPrint("pageMulti.bt1300.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1300.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
					}
					break;
				}
			}
			break;
		}
	}

	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
	return;
}

 ///<summary>
/// Main_TwoSteppers
/// </summary>
/// <comment>
/// Allow switching axis while spindle is running
/// </comment>
/// <param name="direction_Axis">Axis rotation</param>
/// <param name="direction_Spindle">Spindle rotation</param>
/// <param name="initialCaller">Spindle or Axis</param>
void Main_TwoSteppers(
	int direction_Axis,
	int direction_Spindle,
	int initialCaller
)
{
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, LOW);  // Enable
	}
	RotateControl rotateController_MainSpindle;
	RotateControl rotateController_MainAxis;
	Stepper stepper_Spindle(PIN_SPINDLE_STEP, PIN_SPINDLE_DIR);
	
	stepPin = PIN_AXIS_Z_STEP;
	dirPin = PIN_AXIS_Z_DIR;
	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;
	int maxSpd_Spindle = 0;
	int accel_Spindle = 0;
	float speedPercentAxis = 0;
	int32_t maxSpeed_Axis = 0;
	int32_t accel_Axis = 0;
	float speedPercentSpindle = 0;
	float currentSpeedPercentSpindle = 0;

	bool stepper_Axis_Go = false;
	bool stepper_Spindle_Go = false;
	bool keepAxisEnabledState = true;  

//	const char * initialCaller_Char = "Initial Caller: ";
//	const char * spindle_Char = "Spindle-";
//	const char * maxSpd_Char = "MaxSpeed: ";
//	const char * accel_Char = "Accel: ";

//	const char * stop_Char = "Stop: ";
//	const char * stopped_Char = "Stopped";
//	const char * go_Char = "Go: ";
//	const char * axis_Char = "Axis-";

	eStopTriggered = false;
	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	if (initialCaller > ID_SPINDLE)
	{
		stepper_Axis_Go = true;
		
	}
	else
	{
		stepper_Spindle_Go = true;
		stepperId_1 = ID_SPINDLE;
		stepper1_step = PIN_SPINDLE_STEP;
		stepper1_dir = PIN_SPINDLE_DIR;
	}

	Stepper stepper_Z(PIN_AXIS_Z_STEP, PIN_AXIS_Z_DIR);
	Stepper stepper_X(PIN_AXIS_X_STEP, PIN_AXIS_X_DIR);
	Stepper stepper_M3(PIN_AXIS_3_STEP, PIN_AXIS_3_DIR);
	Stepper stepper_M4(PIN_AXIS_4_STEP, PIN_AXIS_4_DIR);

	stepper_Z.setPosition(0);
	stepper_X.setPosition(0);
	stepper_M3.setPosition(0);
	stepper_M4.setPosition(0);
	stepper_Spindle.setPosition(0);
	
	switch (configMain.axisId)
	{
		case ID_AXIS_Z:
		{
			speedPercentAxis = configMain.speedPercent_Z;
			stepPin = PIN_AXIS_Z_STEP;
			dirPin = PIN_AXIS_Z_DIR;

			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;
			maxSpeed_Axis = configMain.maxSpd_Z * direction_Axis;
			accel_Axis = configMain.accel_Z;
			stepper_Z.setPosition(0);
			stepper_Z
				.setMaxSpeed(maxSpeed_Axis)
				.setAcceleration(accel_Axis);

			MilliDelay(5);

			break;
		}
		case ID_AXIS_X:
		{

			speedPercentAxis = configMain.speedPercent_X;
			stepPin = PIN_AXIS_X_STEP;
			dirPin = PIN_AXIS_X_DIR;

			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			maxSpeed_Axis = configMain.maxSpd_X * direction_Axis;
			accel_Axis = configMain.accel_X;
			stepper_X.setPosition(0);
			stepper_X
				.setMaxSpeed(maxSpeed_Axis)
				.setAcceleration(accel_Axis);

			MilliDelay(5);

			break;
		}
		case ID_AXIS_3:
		{
			speedPercentAxis = configMain.speedPercent_M3;
			stepPin = PIN_AXIS_3_STEP;
			dirPin = PIN_AXIS_3_DIR;

			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			maxSpeed_Axis = configMain.maxSpd_M3 * direction_Axis;

			accel_Axis = configMain.accel_M3;
			stepper_M3.setPosition(0);
			stepper_M3
				.setMaxSpeed(maxSpeed_Axis)
				.setAcceleration(accel_Axis);
		
			MilliDelay(5);

			break;
		}
		case ID_AXIS_4:
		{
			speedPercentAxis = configMain.speedPercent_M4;
			stepPin = PIN_AXIS_4_STEP;
			dirPin = PIN_AXIS_4_DIR;

			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			maxSpeed_Axis = configMain.maxSpd_M4 * direction_Axis;

			accel_Axis = configMain.accel_M4;
			stepper_M4.setPosition(0);
			stepper_M4
				.setMaxSpeed(maxSpeed_Axis)
				.setAcceleration(accel_Axis);

			MilliDelay(5);

			break;
		}
	}
	stepperId_2 = configMain.axisId;
	stepper2_step = stepPin;
	stepper2_dir = dirPin;

	// Set limit switches HIGH
	
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);
	////digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	////digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	speedPercentSpindle = configMain.speedPercent_Spindle;
	maxSpd_Spindle = configMain.maxSpd_Spindle;
	accel_Spindle = configMain.accel_Spindle;
	currentSpeedPercentSpindle = speedPercentSpindle * .01;

	MilliDelay(5);
	stepper_Spindle
		.setMaxSpeed(maxSpd_Spindle * direction_Spindle)
		.setAcceleration(accel_Spindle);

	checkedCount = 2;
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepper3_step = PIN_AXIS_3_STEP;
		stepper3_dir = PIN_AXIS_3_DIR;
		stepper_M3.setPosition(0);
		stepper_M3
			.setMaxSpeed(maxSpd_Spindle* direction_Spindle* synchro_Ratio* (configMain.synchro_M3_Percentage * 0.01))
			.setAcceleration(accel_Spindle);
		MilliDelay(5);
	}

	if (stepper_Axis_Go)
	{
		Serial.print("limitPin_Min: ");
		Serial.println(digitalRead(limitPin_Min));
		keepAxisEnabledState = false;
		switch (configMain.axisId)
		{
			case ID_AXIS_Z:
			{
				SetEnable(ID_AXIS_Z, true, true);
				rotateController_MainAxis.rotateAsync(stepper_Z);
				rotateController_MainAxis.overrideSpeed(0);
				MilliDelay(10);
				rotateController_MainAxis.overrideSpeed(configMain.speedPercent_Z * .01);
				break;
			}
			case ID_AXIS_X:
			{
				SetEnable(ID_AXIS_X, true, true);
				rotateController_MainAxis.overrideSpeed(0);
				rotateController_MainAxis.overrideAcceleration(0);
				rotateController_MainAxis.rotateAsync(stepper_X);

				MilliDelay(10);
				rotateController_MainAxis.overrideSpeed(configMain.speedPercent_X * .01);
				break;
			}
			case ID_AXIS_3:
			{
				SetEnable(ID_AXIS_3, true, true);
				rotateController_MainAxis.rotateAsync(stepper_M3);
				rotateController_MainAxis.overrideSpeed(0);
				MilliDelay(10);
				rotateController_MainAxis.overrideSpeed(configMain.speedPercent_M3 * .01);
				break;
			}
			case ID_AXIS_4:
			{
				SetEnable(ID_AXIS_4, true, true);
				rotateController_MainAxis.rotateAsync(stepper_M4);
				rotateController_MainAxis.overrideSpeed(0);
				MilliDelay(10);
				rotateController_MainAxis.overrideSpeed(configMain.speedPercent_M4 * .01);
				break;
			}
		}
	}

	if (stepper_Spindle_Go)
	{
		SetEnable(ID_SPINDLE, true, true);
		MilliDelay(5);

		if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
		{
			SetEnable(ID_AXIS_3, true, true);
			rotateController_MainSpindle.rotateAsync(stepper_Spindle, stepper_M3);			
		}
		else
		{ 
			rotateController_MainSpindle.rotateAsync(stepper_Spindle);
		}

		rotateController_MainSpindle.overrideSpeed(0);
		MilliDelay(10);
		rotateController_MainSpindle.overrideSpeed(currentSpeedPercentSpindle);
	}

	int dirPin_1 = digitalReadFast(PIN_AXIS_3_DIR);
	Serial.print("M3-dirPin_1: ");
	Serial.println(dirPin_1);
	dirPin_1 = digitalReadFast(PIN_SPINDLE_DIR);
	Serial.print("Spindle-dirPin_1: ");
	Serial.println(dirPin_1);
	Serial.print("Z-dirPin_1: ");
	Serial.println(digitalReadFast(PIN_AXIS_Z_DIR));
	Serial.print("X-dirPin_1: ");
	Serial.println(digitalReadFast(PIN_AXIS_X_DIR));

	//digitalWrite(configSetup.eStop, LOW);
	Serial.print("eStop: ");
	Serial.println(digitalReadFast(configSetup.eStop));

	while (stepper_Axis_Go || stepper_Spindle_Go)
	{
#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
				Serial.print("                          EStop : ");
				Serial.println(digitalRead(configSetup.eStop));

				rotateController_MainSpindle.emergencyStop();
				rotateController_MainAxis.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				// Change Btn color on Nextion
				SetEStopColors(PAGE_MAIN);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif // Estop
		MilliDelay(5);
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);

			switch (incomingByte)
			{
				case 66: //B - AxisId
				{
					configMain.axisId = GetSerialInteger();
					EEPROM.put(eePromAddress_Main, configMain);
					break;
				}
				case 83: // - S Spindle stop
				{
					Serial.print("Keep Enabled-Spindle: ");
					Serial.println(configSetup.keepSpindleEnabled);

					rotateController_MainSpindle.overrideSpeed(0);
					MilliDelay(5);
					rotateController_MainSpindle.stop();

					if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
					{
						SetEnable(ID_AXIS_3, false, true);
					}

					SetEnable(ID_SPINDLE, false, true);
					stepper_Spindle_Go = false;

					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled == 1)
					{
						SerialPrint("pageMain.bt10.val=1"); // 0 = enabled
						SerialPrint("\xFF\xFF\xFF");
					}
					else
					{
						if (configSetup.keepSpindleEnabled == 0)
						{
							SerialPrint("pageMain.bt10.val=0"); // 1 = disabled
							SerialPrint("\xFF\xFF\xFF");
							SerialPrint("pageMain.bt10.txt="); // 1 = disabled
							SerialPrint("\x22");
							SerialPrint("Disabled");
							SerialPrint("\x22\xFF\xFF\xFF");
						}
					}
					break;
				}
				case 90: // Z - Z Axis CW
				{
					if (!rotateController_MainAxis.isRunning())
					{
						stepper_Axis_Go = true;
						direction_Axis = DIR_CW;

						speedPercentAxis = (float)((configMain.speedPercent_Z) * .01);
						stepper_Z.setMaxSpeed(configMain.maxSpd_Z* direction_Axis);

						SetEnable(ID_AXIS_Z, true, true);
						rotateController_MainAxis.rotateAsync(stepper_Z);
						rotateController_MainAxis.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainAxis.overrideSpeed(speedPercentAxis);
					}
					break;
				}
				case 91: // [ - Z Axis CCW
				{
					if (!rotateController_MainAxis.isRunning())
					{
						stepper_Axis_Go = true;
						direction_Axis = DIR_CCW;

						speedPercentAxis = (float)((configMain.speedPercent_Z) * .01);
						stepper_Z.setMaxSpeed(configMain.maxSpd_Z * direction_Axis);
	
						SetEnable(ID_AXIS_Z, true, true);
						rotateController_MainAxis.rotateAsync(stepper_Z);
						rotateController_MainAxis.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainAxis.overrideSpeed(speedPercentAxis);
					}
					break;
				}
				case 99: // c - Axis stop
				{
					Serial.print ("Keep Enabled-Z: ");
					Serial.println(configSetup.keepZEnabled);
					Serial.print("Keep Enabled-X: ");
					Serial.println(configSetup.keepXEnabled);
					Serial.print("Keep Enabled-M3: ");
					Serial.println(configSetup.keepM3Enabled);
					Serial.print("Keep Enabled-M4: ");
					Serial.println(configSetup.keepM4Enabled);

					rotateController_MainAxis.overrideSpeed(0);
					MilliDelay(5);
					rotateController_MainAxis.stop();
					
					switch (configMain.axisId)
					{
						case ID_AXIS_Z:
						{
							SetEnable(ID_AXIS_Z, false, true);
							keepMotorEnabled = configSetup.keepZEnabled;
							break;
						}
						case ID_AXIS_X:
						{
							SetEnable(ID_AXIS_X, false, true);
							keepMotorEnabled = configSetup.keepXEnabled;
							break;
						}
						case ID_AXIS_3:
						{
							SetEnable(ID_AXIS_3, false, true);
							keepMotorEnabled = configSetup.keepM3Enabled;
							break;
						}
						case ID_AXIS_4:
						{
							SetEnable(ID_AXIS_4, false, true);
							Serial.println("SetEnable(ID_AXIS_4, false, true)");
							keepMotorEnabled = configSetup.keepM4Enabled;
							Serial.print("keepMotorEnabled:");
							Serial.println(keepMotorEnabled);

							break;
						}
					}

					stepper_Axis_Go = false;

					Serial.print("configSetup.keepSteppersEnabled: ");
					Serial.println(configSetup.keepSteppersEnabled);
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled == 1)
					{
						SerialPrint("pageMain.bt11.val=1"); // 0 = enabled
						SerialPrint("\xFF\xFF\xFF");
						Serial.println("11..........pageMain.bt11.val=1");

					}
					else
					{
						if (keepMotorEnabled == 0)
						{
							SerialPrint("pageMain.bt11.val=0"); // 1 = disabled
							SerialPrint("\xFF\xFF\xFF");
							SerialPrint("pageMain.bt11.txt="); // 1 = disabled
							SerialPrint("\x22");
							SerialPrint("Disabled");
							SerialPrint("\x22\xFF\xFF\xFF");
							Serial.println("12............pageMain.bt11.val=0");
						}
						else
						{
							Serial.println("13...............keepMotorEnabled=1");
						}
					}

					// Ensure user doesn't switch axes too fast.
					MilliDelay(1000);

					break;
				}
				case 107: // k -  Z spindle CW
				{
					if (!rotateController_MainSpindle.isRunning())
					{
						direction_Spindle = DIR_CW;

						speedPercentSpindle = (float)(configMain.speedPercent_Spindle * .01);
						stepper_Spindle.setMaxSpeed(maxSpd_Spindle);
						stepper_Spindle_Go = true;
						SetEnable(ID_SPINDLE, true, true);

						if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
						{
							stepper_M3.setPosition(0);
							stepper_M3
								.setMaxSpeed(maxSpd_Spindle* direction_Spindle* synchro_Ratio* (configMain.synchro_M3_Percentage * 0.01))
								.setAcceleration(accel_Spindle);

							MilliDelay(5);
							SetEnable(ID_AXIS_3, true, true);
							rotateController_MainSpindle.rotateAsync(stepper_Spindle, stepper_M3);
						}
						else
						{ 
							rotateController_MainSpindle.rotateAsync(stepper_Spindle);
						}

						rotateController_MainSpindle.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainSpindle.overrideSpeed(speedPercentSpindle);
					}

					break;
				}

				case 108: // l - Z spindle CCW
				{
					if (!rotateController_MainSpindle.isRunning())
					{
						direction_Spindle = DIR_CCW;
						speedPercentSpindle = (float)(configMain.speedPercent_Spindle * .01);
						stepper_Spindle.setMaxSpeed(maxSpd_Spindle* DIR_CCW);
						stepper_Spindle_Go = true;

						SetEnable(ID_SPINDLE, true, true);

						if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
						{
							stepper_M3.setPosition(0);
							stepper_M3
								.setMaxSpeed(maxSpd_Spindle* direction_Spindle* synchro_Ratio* (configMain.synchro_M3_Percentage * 0.01)* DIR_CCW)
								.setAcceleration(accel_Spindle);

							MilliDelay(5);
							SetEnable(ID_AXIS_3, true, true);
							rotateController_MainSpindle.rotateAsync(stepper_Spindle, stepper_M3);
						}
						else
						{
							rotateController_MainSpindle.rotateAsync(stepper_Spindle);
						}

						rotateController_MainSpindle.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainSpindle.overrideSpeed(speedPercentSpindle);
					}
					break;
				}
				case 110: // n - Main spindle speed
				{
					configMain.speedPercent_Spindle = (int)GetSerialFloat(serialId);
					speedPercentSpindle = (float)(configMain.speedPercent_Spindle * .01);
					EEPROM.put(eePromAddress_Main, configMain);

					rotateController_MainSpindle.overrideSpeed(speedPercentSpindle);
					break;
				}
				case 111: // Axis Speed
				{
					int newSpeedPercent = (int)GetSerialFloat(serialId);
					switch (configMain.axisId)
					{
						case ID_AXIS_Z:
						{
							configMain.speedPercent_Z = newSpeedPercent;
							speedPercentAxis = (float)((newSpeedPercent) * .01);
							break;
						}
						case ID_AXIS_X:
						{
							configMain.speedPercent_X = newSpeedPercent;
							speedPercentAxis = (float)(newSpeedPercent * .01);
							break;
						}
						case ID_AXIS_3:
						{
							configMain.speedPercent_M3 = newSpeedPercent;
							speedPercentAxis = (float)((newSpeedPercent) * .01);
							break;
						}
						case ID_AXIS_4:
						{
							configMain.speedPercent_M4 = newSpeedPercent;
							speedPercentAxis = (float)((newSpeedPercent) * .01);
							break;
						}
					}
					EEPROM.put(eePromAddress_Main, configMain);

					rotateController_MainAxis.overrideSpeed(speedPercentAxis);
					break;
				}
				case 165: // ¥ - X Axis CCW
				{
					if (!rotateController_MainAxis.isRunning())
					{
						stepper_Axis_Go = true;
						direction_Axis = DIR_CCW;

						speedPercentAxis = (float)(configMain.speedPercent_X * .01);
						stepper_X.setMaxSpeed(configMain.maxSpd_X* direction_Axis);

						SetEnable(ID_AXIS_X, true, true);
						rotateController_MainAxis.rotateAsync(stepper_X);
						rotateController_MainAxis.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainAxis.overrideSpeed(speedPercentAxis);
					}

					break;
				}
				case 166: // ¦ - X Axis CW
				{
					
					if (!rotateController_MainAxis.isRunning())
					{
						stepper_Axis_Go = true;
						direction_Axis = DIR_CW;

						speedPercentAxis = (float)(configMain.speedPercent_X * .01);
						stepper_X.setMaxSpeed(configMain.maxSpd_X* direction_Axis);

						SetEnable(ID_AXIS_X, true, true);
						rotateController_MainAxis.rotateAsync(stepper_X);
						rotateController_MainAxis.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainAxis.overrideSpeed(speedPercentAxis); 
					}

					break;
				}
				case 171: // « - M3 Axis CCW
				{
					if (!rotateController_MainAxis.isRunning())
					{
						stepper_Axis_Go = true;
						direction_Axis = DIR_CCW;

						speedPercentAxis = (float)((configMain.speedPercent_M3) * .01);
						stepper_M3.setMaxSpeed(configMain.maxSpd_M3* direction_Axis);

						SetEnable(ID_AXIS_3, true, true);
						rotateController_MainAxis.rotateAsync(stepper_M3);
						rotateController_MainAxis.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainAxis.overrideSpeed(speedPercentAxis);
					}

					break;
				}
				case 172: // ¬ - M3 Axis CW
				{
					if (!rotateController_MainAxis.isRunning())
					{
						stepper_Axis_Go = true;
						direction_Axis = DIR_CW;

						speedPercentAxis = (float)((configMain.speedPercent_M3) * .01);
						stepper_M3.setMaxSpeed(configMain.maxSpd_M3* direction_Axis);

						SetEnable(ID_AXIS_3, true, true);
						rotateController_MainAxis.rotateAsync(stepper_M3);
						rotateController_MainAxis.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainAxis.overrideSpeed(speedPercentAxis);
					}

					break;
				}

				case 209: // « - M4 Axis CCW
				{
					if (!rotateController_MainAxis.isRunning())
					{
						stepper_Axis_Go = true;
						direction_Axis = DIR_CCW;

						if (configSetup.radialOrLinear_M4 == 1) // Linear
						{
							direction_Axis = DIR_CW;
						}

						speedPercentAxis = (float)((configMain.speedPercent_M4) * .01);
						stepper_M4.setMaxSpeed(configMain.maxSpd_M4* direction_Axis);

						SetEnable(ID_AXIS_4, true, true);
						rotateController_MainAxis.rotateAsync(stepper_M4);
						rotateController_MainAxis.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainAxis.overrideSpeed(speedPercentAxis);
					}

					break;
				}
				case 210: // ¬ - M4 Axis CW
				{
					if (!rotateController_MainAxis.isRunning())
					{
						stepper_Axis_Go = true;
						direction_Axis = DIR_CW;

						if (configSetup.radialOrLinear_M4 == 1) // Linear
						{
							direction_Axis = DIR_CCW;
						}

						speedPercentAxis = (float)((configMain.speedPercent_M4) * .01);
						stepper_M4.setMaxSpeed(configMain.maxSpd_M4* direction_Axis);

						SetEnable(ID_AXIS_4, true, true);
						rotateController_MainAxis.rotateAsync(stepper_M4);
						rotateController_MainAxis.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainAxis.overrideSpeed(speedPercentAxis);
					}

					break;
				}
				case 197: // Å - Set AxisID
				{
					configMain.axisId = GetSerialInteger();
					EEPROM.put(eePromAddress_Main, configMain);
					break;
				}
			}
		}

		if (stepper_Axis_Go)
		{
			if (limitPin_Max > 9 && limitPin_Max < 40)
			{
				if ((digitalRead(limitPin_Max) != configSetup.limit_NCorNO) && direction_Axis == DIR_CW)
				{
					rotateController_MainAxis.overrideSpeed(0);
					rotateController_MainAxis.emergencyStop();
					if (configSetup.limit_StopSpindle)
					{
						// Stop the spindle
						rotateController_MainSpindle.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainSpindle.emergencyStop();

						if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
						{
							SetEnable(ID_AXIS_3, false, true);
						}
						SetEnable(ID_SPINDLE, false, true);
						stepper_Spindle_Go = false;

						// 0 = Change to disabled, 1 = keep enabled
						if (configSetup.keepSteppersEnabled == 1)
						{
							SerialPrint("pageMain.bt10.val=1"); // 0 = enabled
							SerialPrint("\xFF\xFF\xFF");
						}
						else
						{
							if (configSetup.keepSpindleEnabled == 0)
							{
								SerialPrint("pageMain.bt10.val=0"); // 1 = disabled
								SerialPrint("\xFF\xFF\xFF");
								SerialPrint("pageMain.bt10.txt="); // 1 = disabled
								SerialPrint("\x22");
								SerialPrint("Disabled");
								SerialPrint("\x22\xFF\xFF\xFF");
							}
						}
					}

					stepper_Axis_Go = false;

					switch (configMain.axisId)
					{
						case ID_AXIS_Z:
						{
							SetEnable(ID_AXIS_Z, false, true);
							keepMotorEnabled = configSetup.keepZEnabled;
							break;
						}
						case ID_AXIS_X:
						{
							SetEnable(ID_AXIS_X, false, true);
							keepMotorEnabled = configSetup.keepXEnabled;
							break;
						}
						case ID_AXIS_3:
						{
							SetEnable(ID_AXIS_3, false, true);
							keepMotorEnabled = configSetup.keepM3Enabled;
							break;
						}
						case ID_AXIS_4:
						{
							SetEnable(ID_AXIS_4, false, true);
							keepMotorEnabled = configSetup.keepM4Enabled;
							break;
						}
					}

					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled == 1)
					{
						SerialPrint("pageMain.bt11.val=1"); // 0 = enabled
						SerialPrint("\xFF\xFF\xFF");
					}
					else
					{
						if (keepMotorEnabled == 0)
						{
							SerialPrint("pageMain.bt11.val=0"); // 1 = disabled
							SerialPrint("\xFF\xFF\xFF");
							SerialPrint("pageMain.bt11.txt="); // 1 = disabled
							SerialPrint("\x22");
							SerialPrint("Disabled");
							SerialPrint("\x22\xFF\xFF\xFF");
						}
					}
					SetLimitColors(PAGE_MAIN, direction_Axis);

				}
			}
			if (limitPin_Min > 9 && limitPin_Min < 40)
			{
				if ((digitalRead(limitPin_Min) != configSetup.limit_NCorNO) && direction_Axis == DIR_CCW)
				{
#ifdef DEBUG

					Serial.print("Limit_Min - CCW - Tripped:  ");
					Serial.println(configSetup.limit_NCorNO);
#endif // DEBUG
					rotateController_MainAxis.overrideSpeed(0);
					rotateController_MainAxis.emergencyStop();
					stepper_Axis_Go = false;

					if (configSetup.limit_StopSpindle)
					{
						// Stop the spindle
						rotateController_MainSpindle.overrideSpeed(0);
						MilliDelay(5);
						rotateController_MainSpindle.emergencyStop();

						if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
						{
							SetEnable(ID_AXIS_3, false, true);
						}
						SetEnable(ID_SPINDLE, false, true);
						stepper_Spindle_Go = false;

						// 0 = Change to disabled, 1 = keep enabled
						if (configSetup.keepSteppersEnabled == 1)
						{
							SerialPrint("pageMain.bt10.val=1"); // 0 = enabled
							SerialPrint("\xFF\xFF\xFF");
						}
						else
						{
							if (configSetup.keepSpindleEnabled == 0)
							{
								SerialPrint("pageMain.bt10.val=0"); // 1 = disabled
								SerialPrint("\xFF\xFF\xFF");
								SerialPrint("pageMain.bt10.txt="); // 1 = disabled
								SerialPrint("\x22");
								SerialPrint("Disabled");
								SerialPrint("\x22\xFF\xFF\xFF");
							}
						}
					}

					switch (configMain.axisId)
					{
						case ID_AXIS_Z:
						{
							SetEnable(ID_AXIS_Z, false, true);
							keepMotorEnabled = configSetup.keepZEnabled;
							break;
						}
						case ID_AXIS_X:
						{
							SetEnable(ID_AXIS_X, false, true);
							keepMotorEnabled = configSetup.keepXEnabled;
							break;
						}
						case ID_AXIS_3:
						{
							SetEnable(ID_AXIS_3, false, true);
							keepMotorEnabled = configSetup.keepM3Enabled;
							break;
						}
						case ID_AXIS_4:
						{
							SetEnable(ID_AXIS_4, false, true);
							keepMotorEnabled = configSetup.keepM4Enabled;
							break;
						}
					}
					// 0 = Change to disabled, 1 = keep enabled
					if (configSetup.keepSteppersEnabled == 1)
					{
						SerialPrint("pageMain.bt11.val=1"); // 0 = enabled
						SerialPrint("\xFF\xFF\xFF");
					}
					else
					{
						if (keepMotorEnabled == 0)
						{
							SerialPrint("pageMain.bt11.val=0"); // 1 = disabled
							SerialPrint("\xFF\xFF\xFF");
							SerialPrint("pageMain.bt11.txt="); // 1 = disabled
							SerialPrint("\x22");
							SerialPrint("Disabled");
							SerialPrint("\x22\xFF\xFF\xFF");
						}
					}

					// Change Btn color on Nextion
					SerialPrint("pageMain.bt5.bco=55715");
					SerialPrint("\xFF\xFF\xFF");
					MilliDelay(10);
					SerialPrint("pageMain.bt5.val=0");
					SerialPrint("\xFF\xFF\xFF");
				}
			}
		}

		MilliDelay(5);
	}

	stepper_Axis_Go = false;
	stepper_Spindle_Go = false;

	//int32_t endPosition_M3 = stepper_M3.getPosition();

	if(!keepAxisEnabledState)
	{ 
		switch (configMain.axisId)
		{
			case ID_AXIS_Z:
			{
				endPosition_Axis = stepper_Z.getPosition();

				SetEnable(ID_AXIS_Z, false, true);
				break;
			}
			case ID_AXIS_X:
			{
				endPosition_Axis = stepper_X.getPosition();

				SetEnable(ID_AXIS_X, false, true);
				break;
			}
			case ID_AXIS_3:
			{
				endPosition_Axis = stepper_M3.getPosition();

				SetEnable(ID_AXIS_3, false, true);
				break;
			}
			case ID_AXIS_4:
			{
				endPosition_Axis = stepper_M4.getPosition();

				SetEnable(ID_AXIS_4, false, true);
				break;
			}
		}
	}

	spindle_Position = stepper_Spindle.getPosition();
	axis_Position = endPosition_Axis;

	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
		m3_Position = stepper_M3.getPosition();
	}

	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}

///<summary>
/// Multi_SimultaneousTargets
/// </summary>
/// <comment>
/// Run multiple steppers simultaneously
/// </comment>
void Multi_Sync()
{
#ifdef VERBOSE
	Serial.println("Enter Multi_SimultaneousTargets");
#endif // VERBOSE
	int32_t currentPosition = 0;
	int32_t targetSteps = 0;

	BeginMethodSettings();

	stepperAxis_Z.setPosition(0);
	stepperAxis_X.setPosition(0);
	stepperAxis_M3.setPosition(0);
	stepperAxis_M4.setPosition(0);
	stepperSpindle.setPosition(0);

	// Reset global variables
	stepperId_1 = 43;
	stepperId_2 = 44;
	stepperId_3 = 45;
	stepperId_4 = 46;
	stepperId_5 = 47;

	int limitPin_Max_1 = configSetup.limit_Max_Z;
	int limitPin_Min_1 = configSetup.limit_Min_Z;
	int limitPin_Max_2 = configSetup.limit_Max_Z;
	int limitPin_Min_2 = configSetup.limit_Min_Z;
	int limitPin_Max_3 = configSetup.limit_Max_Z;
	int limitPin_Min_3 = configSetup.limit_Min_Z;
	int limitPin_Max_4 = configSetup.limit_Max_Z;
	int limitPin_Min_4 = configSetup.limit_Min_Z;

	int stepsPerRevolution = 0;
//	int direction = 0;
	double stepsToMove_1 = 0;
	double stepsToMove_2 = 0;
	double stepsToMove_3 = 0;
	double stepsToMove_4 = 0;
	double stepsToMove_5 = 0;

	float newSpeed_1 = 0;
	float newSpeed_2 = 0;
	float newSpeed_3 = 0;
	float newSpeed_4 = 0;
	float newSpeed_5 = 0;
	int direction_1 = 1;
	int direction_2 = 1;
	int direction_3 = 1;
	int direction_4 = 1;
	int direction_5 = 1;
	int accel_1 = 1;
	int accel_2 = 1;
	int accel_3 = 1;
	int accel_4 = 1;
	int accel_5 = 1;

	int multiAxisChecked = 0;
	bool doWaves = false;
	int waveCount = 1;
	int waveMotorId = 1;
	bool stepper_1_ChangeDir = false;
	bool stepper_2_ChangeDir = false;
	bool stepper_3_ChangeDir = false;
	bool stepper_4_ChangeDir = false;
	bool stepper_5_ChangeDir = false;

	checkedCount = 0;

	if (configMulti.waves_Z > 0 || configMulti.waves_X > 0 || configMulti.waves_M3 > 0 || configMulti.waves_M4 > 0 || configMulti.waves_Spindle > 0)
	{
		doWaves = true;
	}

	Serial.print("1.waveCount: ");
	Serial.println(waveCount);


	// Z Axis
	multiAxisChecked = 1 & configMulti.multiAxesIDs; // Z
	Serial.print("1.multiAxisChecked: ");
	Serial.println(multiAxisChecked);
	if (multiAxisChecked == 1)
	{
		checkedCount += 1;
		Serial.print("1.checkedCount: ");
		Serial.println(checkedCount);

		stepper1_step = PIN_AXIS_Z_STEP;
		stepper1_dir = PIN_AXIS_Z_DIR;
		stepperId_1 = ID_AXIS_Z;

		limitPin_Max_1 = configSetup.limit_Max_Z;
		limitPin_Min_1 = configSetup.limit_Min_Z;
		//digitalWrite(limitPin_Max_1, HIGH);
		//digitalWrite(limitPin_Min_1, HIGH);

		digitalWrite(limitPin_Max_1, configSetup.limit_NCorNO);
		digitalWrite(limitPin_Min_1, configSetup.limit_NCorNO);

		direction_1 = configMulti.direction_Z;

		stepsToMove_1 = (configMulti.targetDistance_Z / (configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));
		stepsToMove_1 = stepsToMove_1 * direction_1;

		// Set speed and acceleration
		newSpeed_1 = configMulti.speedPercent_Z * configMulti.maxSpd_Z * .01;
		accel_1 = configMulti.accel_Z;

		Serial.print("1.configMulti.waves_Z: ");
		Serial.println(configMulti.waves_Z);

		if (doWaves && configMulti.waves_Z > 0)
		{
			//stepsToMove_1 = stepsToMove_1 / (configMulti.waves_Z * 2);
			waveMotorId = 1;
			waveCount = configMulti.waves_Z *2;
			stepper_1_ChangeDir = true;

			Serial.print("waveMotorId: ");
			Serial.println(waveMotorId);
			Serial.print("2.configMulti.waves_Z: ");
			Serial.println(configMulti.waves_Z);
			Serial.print("2.waveCount: ");
			Serial.println(waveCount);
		}
		else if (doWaves && configMulti.waves_Z < 0)
		{
			stepper_1_ChangeDir = true;
			Serial.print("3.configMulti.waves_Z: ");
			Serial.println(configMulti.waves_Z);
		}

		stepperAxis_Z
			.setMaxSpeed(newSpeed_1)
			.setAcceleration(accel_1)
			.setTargetAbs(stepsToMove_1);

		Serial.print("Z stepsToMove: ");
		Serial.println(stepsToMove_1);

		SetEnable(ID_AXIS_Z, true, true);
	}
	else
	{
		stepperAxis_Z
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_AXIS_Z, false, true);

	}

	// X Axis
	multiAxisChecked = 2 & configMulti.multiAxesIDs; // X
	Serial.print("2.multiAxisChecked: ");
	Serial.println(multiAxisChecked);
	if (multiAxisChecked == 2)
	{
		checkedCount += 1;
		Serial.print("2.checkedCount: ");
		Serial.println(checkedCount);
		direction_1 = configMulti.direction_X;
		if (checkedCount == 1)
		{
			stepper1_step = PIN_AXIS_X_STEP;
			stepper1_dir = PIN_AXIS_X_DIR;
			stepperId_1 = ID_AXIS_X;
			stepsToMove_1 = (configMulti.targetDistance_X / (configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X)) * direction_1;

			// Set speed and acceleration
			newSpeed_1 = configMulti.speedPercent_X * configMulti.maxSpd_X * .01;
			accel_1 = configMulti.accel_X;

			limitPin_Max_1 = configSetup.limit_Max_X;
			limitPin_Min_1 = configSetup.limit_Min_X;
			//digitalWrite(limitPin_Max_1, HIGH);
			//digitalWrite(limitPin_Min_1, HIGH);

			digitalWrite(limitPin_Max_1, configSetup.limit_NCorNO);
			digitalWrite(limitPin_Min_1, configSetup.limit_NCorNO);

			if (doWaves && configMulti.waves_X > 0)
			{
				//stepsToMove_1 = stepsToMove_1 / (configMulti.waves_X * 2);
				waveMotorId = 2;
				waveCount = configMulti.waves_X * 2;
				stepper_1_ChangeDir = true;
				Serial.print("3.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_X < 0)
			{
				stepper_1_ChangeDir = true;
			}

			stepperAxis_X
				.setMaxSpeed(newSpeed_1)
				.setAcceleration(accel_1)
				.setTargetAbs(stepsToMove_1);
		}
		else // checkedCount = 2
		{
			stepper2_step = PIN_AXIS_X_STEP;
			stepper2_dir = PIN_AXIS_X_DIR;
			stepperId_2 = ID_AXIS_X;
			direction_2 = configMulti.direction_X;

			stepsToMove_2 = static_cast<int32_t>(configMulti.targetDistance_X / (configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X)) * direction_2;

			// Set speed and acceleration
			newSpeed_2 = configMulti.speedPercent_X * configMulti.maxSpd_X * .01;
			accel_2 = configMulti.accel_X;

			limitPin_Max_2 = configSetup.limit_Max_X;
			limitPin_Min_2 = configSetup.limit_Min_X;
			//digitalWrite(limitPin_Max_2, HIGH);
			//digitalWrite(limitPin_Min_2, HIGH);

			digitalWrite(limitPin_Max_2, configSetup.limit_NCorNO);
			digitalWrite(limitPin_Min_2, configSetup.limit_NCorNO);

			if (doWaves && configMulti.waves_X > 0)
			{
				//stepsToMove_2 = stepsToMove_2 / (configMulti.waves_X * 2);
				waveMotorId = 2;
				waveCount = configMulti.waves_X * 2;
				stepper_2_ChangeDir = true;
				Serial.print("4.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_X < 0)
			{
				stepper_2_ChangeDir = true;
			}

			stepperAxis_X
				.setMaxSpeed(newSpeed_2)
				.setAcceleration(accel_2)
				.setTargetAbs(stepsToMove_2);
		}

		SetEnable(ID_AXIS_X, true, true);
	}
	else
	{
		stepperAxis_X
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_AXIS_X, false, true);

	}

	// M3 Axis
	multiAxisChecked = 4 & configMulti.multiAxesIDs; // M3
	Serial.print("3.multiAxisChecked: ");
	Serial.println(multiAxisChecked);
	if (multiAxisChecked == 4)
	{
		checkedCount += 1;
		Serial.print("3.checkedCount: ");
		Serial.println(checkedCount);
		direction_1 = configMulti.direction_M3;

		if (checkedCount == 1)
		{
			stepper1_step = PIN_AXIS_3_STEP;
			stepper1_dir = PIN_AXIS_3_DIR;
			stepperId_1 = ID_AXIS_3;
			if (configSetup.radialOrLinear_M3 == RADIAL_M3)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M3 * configSetup.steps360_M3 * configSetup.gearRatio_M3);
				stepsToMove_1 = stepsPerRevolution * (configMulti.targetDistance_M3 / 360) * direction_1;
			}
			else
			{
				limitPin_Max_1 = configSetup.limit_Max_M3;
				limitPin_Min_1 = configSetup.limit_Min_M3;
				//digitalWrite(limitPin_Max_1, HIGH);
				//digitalWrite(limitPin_Min_1, HIGH);

				digitalWrite(limitPin_Max_1, configSetup.limit_NCorNO);
				digitalWrite(limitPin_Min_1, configSetup.limit_NCorNO);

				stepsToMove_1 = (configMulti.targetDistance_M3 / (configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3)) * direction_1;
			}

			newSpeed_1 = configMulti.speedPercent_M3 * configMulti.maxSpd_M3 * .01;
			accel_1 = configMulti.accel_M3;

			if (doWaves && configMulti.waves_M3 > 0)
			{
				//stepsToMove_1 = stepsToMove_1 / (configMulti.waves_M3 * 2);
				waveMotorId = 3;
				waveCount = configMulti.waves_M3 * 2;
				stepper_1_ChangeDir = true;
				Serial.print("5.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_M3 < 0)
			{
				stepper_1_ChangeDir = true;
			}

			stepperAxis_M3
				.setMaxSpeed(newSpeed_1)
				.setAcceleration(accel_1)
				.setTargetAbs(stepsToMove_1);
#ifdef DEBUG
			Serial.print("1-M3 steps: ");
			Serial.println(stepsToMove_1);
			Serial.print("1-M3 speed: ");
			Serial.println(newSpeed_1);
#endif // DEBUG
		}
		else if (checkedCount == 2)
		{
			stepper2_step = PIN_AXIS_3_STEP;
			stepper2_dir = PIN_AXIS_3_DIR;
			stepperId_2 = ID_AXIS_3;
			direction_2 = configMulti.direction_M3;

			if (configSetup.radialOrLinear_M3 == RADIAL_M3)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M3 * configSetup.steps360_M3 * configSetup.gearRatio_M3);
				stepsToMove_2 = static_cast<int32_t>(stepsPerRevolution * (configMulti.targetDistance_M3 / 360) * direction_2);
			}
			else
			{
				limitPin_Max_2 = configSetup.limit_Max_M3;
				limitPin_Min_2 = configSetup.limit_Min_M3;
				//digitalWrite(limitPin_Max_2, HIGH);
				//digitalWrite(limitPin_Min_2, HIGH);

				digitalWrite(limitPin_Max_2, configSetup.limit_NCorNO);
				digitalWrite(limitPin_Min_2, configSetup.limit_NCorNO);

				stepsToMove_2 = (configMulti.targetDistance_M3 / (configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3)) * direction_2;
			}

			newSpeed_2 = configMulti.speedPercent_M3 * configMulti.maxSpd_M3 * .01;
			accel_2 = configMulti.accel_M3;

			if (doWaves && configMulti.waves_M3 > 0)
			{
				//stepsToMove_2 = stepsToMove_2 / (configMulti.waves_M3 * 2);
				waveMotorId = 3;
				waveCount = configMulti.waves_M3 * 2;
				stepper_2_ChangeDir = true;
				Serial.print("6.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_M3 < 0)
			{
				stepper_2_ChangeDir = true;
			}

			stepperAxis_M3
				.setMaxSpeed(newSpeed_2)
				.setAcceleration(accel_2)
				.setTargetAbs(stepsToMove_2);
#ifdef DEBUG
			Serial.print("2-M3 steps: ");
			Serial.println(stepsToMove_2);
#endif // DEBUG
		}
		else // checkedCount = 3
		{
			stepper3_step = PIN_AXIS_3_STEP;
			stepper3_dir = PIN_AXIS_3_DIR;
			stepperId_3 = ID_AXIS_3;
			direction_3 = configMulti.direction_M3;

			if (configSetup.radialOrLinear_M3 == RADIAL_M3)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M3 * configSetup.steps360_M3 * configSetup.gearRatio_M3);
				stepsToMove_3 = stepsPerRevolution * (configMulti.targetDistance_M3 / 360) * direction_3;
			}
			else
			{
				limitPin_Max_3 = configSetup.limit_Max_M3;
				limitPin_Min_3 = configSetup.limit_Min_M3;
				//digitalWrite(limitPin_Max_3, HIGH);
				//digitalWrite(limitPin_Min_3, HIGH);

				digitalWrite(limitPin_Max_3, configSetup.limit_NCorNO);
				digitalWrite(limitPin_Min_3, configSetup.limit_NCorNO);

				stepsToMove_3 = (configMulti.targetDistance_M3 / (configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3)) * direction_3;
			}

			newSpeed_3 = configMulti.speedPercent_M3 * configMulti.maxSpd_M3 * .01;
			accel_3 = configMulti.accel_M3;

			Serial.print("configMulti.waves_M3: ");
			Serial.println(configMulti.waves_M3);
			if (doWaves && configMulti.waves_M3 > 0)
			{
				//stepsToMove_3 = stepsToMove_3 / (configMulti.waves_M3 * 2);
				waveMotorId = 3;
				waveCount = configMulti.waves_M3 * 2;
				stepper_3_ChangeDir = true;
				Serial.print("7.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_M3 < 0)
			{
				stepper_3_ChangeDir = true;
			}

			stepperAxis_M3
				.setMaxSpeed(newSpeed_3)
				.setAcceleration(accel_3)
				.setTargetAbs(stepsToMove_3);
#ifdef DEBUG
			Serial.print("3-M3 steps: ");
			Serial.println(stepsToMove_3);
#endif // DEBUG
		}

		SetEnable(ID_AXIS_3, true, true);
#ifdef DEBUG
		Serial.println("1-M3 enabled? ");
#endif // DEBUG
	}
	else
	{
		stepperAxis_M3
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_AXIS_3, false, true);

	}

	// M4 Axis
	multiAxisChecked = 8 & configMulti.multiAxesIDs; // M4
	Serial.print("4.multiAxisChecked: ");
	Serial.println(multiAxisChecked);
	if (multiAxisChecked == 8)
	{
		checkedCount += 1;
		Serial.print("4.checkedCount: ");
		Serial.println(checkedCount);
		direction_1 = configMulti.direction_M4;
		if (checkedCount == 1)
		{
			stepper1_step = PIN_AXIS_4_STEP;
			stepper1_dir = PIN_AXIS_4_DIR;
			stepperId_1 = ID_AXIS_4;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M4 * configSetup.steps360_M4 * configSetup.gearRatio_M4);
				stepsToMove_1 = stepsPerRevolution * (configMulti.targetDistance_M4 / 360) * direction_1;
			}
			else
			{
				limitPin_Max_1 = configSetup.limit_Max_M4;
				limitPin_Min_1 = configSetup.limit_Min_M4;
				//digitalWrite(limitPin_Max_1, HIGH);
				//digitalWrite(limitPin_Min_1, HIGH);

				digitalWrite(limitPin_Max_1, configSetup.limit_NCorNO);
				digitalWrite(limitPin_Min_1, configSetup.limit_NCorNO);

				stepsToMove_1 = (configMulti.targetDistance_M4 / (configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)) * direction_1;
			}
			newSpeed_1 = configMulti.speedPercent_M4 * configMulti.maxSpd_M4 * .01;
			accel_1 = configMulti.accel_M4;

			if (doWaves && configMulti.waves_M4 > 0)
			{
				//stepsToMove_1 = stepsToMove_1 / (configMulti.waves_M4 * 2);
				waveMotorId = 4;
				waveCount = configMulti.waves_M4 * 2;
				stepper_1_ChangeDir = true;
				Serial.print("8.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_M4 < 0)
			{
				stepper_1_ChangeDir = true;
			}

			stepperAxis_M4
				.setMaxSpeed(newSpeed_1)
				.setAcceleration(accel_1)
				.setTargetAbs(stepsToMove_1);
		}
		else if (checkedCount == 2)
		{
			stepper2_step = PIN_AXIS_4_STEP;
			stepper2_dir = PIN_AXIS_4_DIR;
			stepperId_2 = ID_AXIS_4;
			direction_2 = configMulti.direction_M4;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M4 * configSetup.steps360_M4 * configSetup.gearRatio_M4);
				stepsToMove_2 = static_cast<int32_t>(stepsPerRevolution * (configMulti.targetDistance_M4 / 360) * direction_2);
			}
			else
			{
				limitPin_Max_2 = configSetup.limit_Max_M4;
				limitPin_Min_2 = configSetup.limit_Min_M4;
				//digitalWrite(limitPin_Max_2, HIGH);
				//digitalWrite(limitPin_Min_2, HIGH);

				digitalWrite(limitPin_Max_2, configSetup.limit_NCorNO);
				digitalWrite(limitPin_Min_2, configSetup.limit_NCorNO);

				stepsToMove_2 = static_cast<int32_t>(configMulti.targetDistance_M4 / (configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)) * direction_2;
			}
			newSpeed_2 = configMulti.speedPercent_M4 * configMulti.maxSpd_M4 * .01;
			accel_2 = configMulti.accel_M4;

			if (doWaves && configMulti.waves_M4 > 0)
			{
				//stepsToMove_2 = stepsToMove_2 / (configMulti.waves_M4 * 2);
				waveMotorId = 4;
				waveCount = configMulti.waves_M4 * 2;
				stepper_2_ChangeDir = true;
				Serial.print("9.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_M4 < 0)
			{
				stepper_2_ChangeDir = true;
			}

			stepperAxis_M4
				.setMaxSpeed(newSpeed_2)
				.setAcceleration(accel_2)
				.setTargetAbs(stepsToMove_2);


		}
		else if (checkedCount == 3)
		{
			stepper3_step = PIN_AXIS_4_STEP;
			stepper3_dir = PIN_AXIS_4_DIR;
			stepperId_3 = ID_AXIS_4;
			direction_3 = configMulti.direction_M4;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M4 * configSetup.steps360_M4 * configSetup.gearRatio_M4);
				stepsToMove_3 = stepsPerRevolution * (configMulti.targetDistance_M4 / 360) * direction_3;
			}
			else
			{
				limitPin_Max_3 = configSetup.limit_Max_M4;
				limitPin_Min_3 = configSetup.limit_Min_M4;
				//digitalWrite(limitPin_Max_3, HIGH);
				//digitalWrite(limitPin_Min_3, HIGH);

				digitalWrite(limitPin_Max_3, configSetup.limit_NCorNO);
				digitalWrite(limitPin_Min_3, configSetup.limit_NCorNO);

				stepsToMove_3 = (configMulti.targetDistance_M4 / (configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)) * direction_3;
			}

			newSpeed_3 = configMulti.speedPercent_M4 * configMulti.maxSpd_M4 * .01;
			accel_3 = configMulti.accel_M4;

			if (doWaves && configMulti.waves_M4 > 0)
			{
				//stepsToMove_3 = stepsToMove_3 / (configMulti.waves_M4 * 2);
				waveMotorId = 4;
				waveCount = configMulti.waves_M4 * 2;
				stepper_3_ChangeDir = true;
				Serial.print("10.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_M4 < 0)
			{
				stepper_3_ChangeDir = true;
			}

			stepperAxis_M4
				.setMaxSpeed(newSpeed_3)
				.setAcceleration(accel_3)
				.setTargetAbs(stepsToMove_3);

		}
		else //(checkedCount == 4)
		{
			stepper4_step = PIN_AXIS_4_STEP;
			stepper4_dir = PIN_AXIS_4_DIR;
			stepperId_4 = ID_AXIS_4;
			direction_4 = configMulti.direction_M4;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M4 * configSetup.steps360_M4 * configSetup.gearRatio_M4);
				stepsToMove_4 = stepsPerRevolution * (configMulti.targetDistance_M4 / 360) * direction_4;
			}
			else
			{
				limitPin_Max_4 = configSetup.limit_Max_M4;
				limitPin_Min_4 = configSetup.limit_Min_M4;
				//digitalWrite(limitPin_Max_4, HIGH);
				//digitalWrite(limitPin_Min_4, HIGH);

				digitalWrite(limitPin_Max_4, configSetup.limit_NCorNO);
				digitalWrite(limitPin_Min_4, configSetup.limit_NCorNO);

				stepsToMove_4 = (configMulti.targetDistance_M4 / (configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)) * direction_4;
			}

			newSpeed_4 = configMulti.speedPercent_M4 * configMulti.maxSpd_M4 * .01;
			accel_4 = configMulti.accel_M4;

			if (doWaves && configMulti.waves_M4 > 0)
			{
				//stepsToMove_4 = stepsToMove_4 / (configMulti.waves_M4 * 2);
				waveMotorId = 4;
				waveCount = configMulti.waves_M4 * 2;
				stepper_4_ChangeDir = true;
				Serial.print("11.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_M4 < 0)
			{
				stepper_4_ChangeDir = true;
			}

			stepperAxis_M4
				.setMaxSpeed(newSpeed_4)
				.setAcceleration(accel_4)
				.setTargetAbs(stepsToMove_4);
		}

		SetEnable(ID_AXIS_4, true, true);
	}
	else
	{
		stepperAxis_M4
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_AXIS_4, false, true);

	}

	// Spindle
	multiAxisChecked = 16 & configMulti.multiAxesIDs; // Spindle
	Serial.print("0.multiAxisChecked: ");
	Serial.println(multiAxisChecked);
	if (multiAxisChecked == 16)
	{
		checkedCount += 1;
		Serial.print("0.checkedCount: ");
		Serial.println(checkedCount);
		direction_1 = configMulti.direction_Spindle;

		if (checkedCount == 1)
		{
			stepper1_step = PIN_SPINDLE_STEP;
			stepper1_dir = PIN_SPINDLE_DIR;
			stepperId_1 = ID_SPINDLE;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_1 = stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_1;

			// Set speed and acceleration
			newSpeed_1 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_1 = configMulti.accel_Spindle;

			if (doWaves && configMulti.waves_Spindle > 0)
			{
				//stepsToMove_1 = stepsToMove_1 / (configMulti.waves_Spindle * 2);
				waveMotorId = 5;
				waveCount = configMulti.waves_Spindle * 2;
				stepper_1_ChangeDir = true;
				Serial.print("12.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_Spindle < 0)
			{
				stepper_1_ChangeDir = true;
			}

			stepperSpindle
				.setMaxSpeed(newSpeed_1)
				.setAcceleration(accel_1)
				.setTargetAbs(stepsToMove_1);
#ifdef DEBUG
			Serial.print("1-Spindle steps: ");
			Serial.println(stepsToMove_1);
#endif // DEBUG
		}
		else if (checkedCount == 2)// ToDo: Check limit switches
		{
			stepper2_step = PIN_SPINDLE_STEP;
			stepper2_dir = PIN_SPINDLE_DIR;
			stepperId_2 = ID_SPINDLE;
			direction_2 = configMulti.direction_Spindle;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_2 = static_cast<int32_t>(stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_2);

			// Set speed and acceleration
			newSpeed_2 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_2 = configMulti.accel_Spindle;

			if (doWaves && configMulti.waves_Spindle > 0)
			{
				//stepsToMove_2 = stepsToMove_2 / (configMulti.waves_Spindle * 2);
				waveMotorId = 5;
				waveCount = configMulti.waves_Spindle * 2;
				stepper_2_ChangeDir = true;
				Serial.print("13.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_Spindle < 0)
			{
				stepper_2_ChangeDir = true;
			}

			stepperSpindle
				.setMaxSpeed(newSpeed_2)
				.setAcceleration(accel_2)
				.setTargetAbs(stepsToMove_2);
#ifdef DEBUG
			Serial.print("2-Spindle steps: ");
			Serial.println(stepsToMove_2);
			Serial.print("2-Spindle speed: ");
			Serial.println(newSpeed_2);
#endif // DEBUG
		}
		else if (checkedCount == 3)
		{
			stepper3_step = PIN_SPINDLE_STEP;
			stepper3_dir = PIN_SPINDLE_DIR;
			stepperId_3 = ID_SPINDLE;
			direction_3 = configMulti.direction_Spindle;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_3 = stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_3;

			// Set speed and acceleration
			newSpeed_3 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_3 = configMulti.accel_Spindle;

			if (doWaves && configMulti.waves_Spindle > 0)
			{
				//stepsToMove_3 = stepsToMove_3 / (configMulti.waves_Spindle * 2);
				waveMotorId = 5;
				waveCount = configMulti.waves_Spindle * 2;
				stepper_3_ChangeDir = true;
				Serial.print("14.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_Spindle < 0)
			{
				stepper_3_ChangeDir = true;
			}

			stepperSpindle
				.setMaxSpeed(newSpeed_3)
				.setAcceleration(accel_3)
				.setTargetAbs(stepsToMove_3);
#ifdef DEBUG
			Serial.print("3-Spindle steps: ");
			Serial.println(stepsToMove_3);
#endif // DEBUG
		}
		else if (checkedCount == 4)
		{
			stepper4_step = PIN_SPINDLE_STEP;
			stepper4_dir = PIN_SPINDLE_DIR;
			stepperId_4 = ID_SPINDLE;
			direction_4 = configMulti.direction_Spindle;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_4 = stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_4;

			// Set speed and acceleration
			newSpeed_4 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_4 = configMulti.accel_Spindle;

			if (doWaves && configMulti.waves_Spindle > 0)
			{
				//stepsToMove_4 = stepsToMove_4 / (configMulti.waves_Spindle * 2);
				waveMotorId = 5;
				waveCount = configMulti.waves_Spindle * 2;
				stepper_4_ChangeDir = true;
				Serial.print("15.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_Spindle < 0)
			{
				stepper_4_ChangeDir = true;
			}

			stepperSpindle
				.setMaxSpeed(newSpeed_4)
				.setAcceleration(accel_4)
				.setTargetAbs(stepsToMove_4);
		}
		else //(checkedCount == 5)
		{
			stepper5_step = PIN_SPINDLE_STEP;
			stepper5_dir = PIN_SPINDLE_DIR;
			stepperId_5 = ID_SPINDLE;
			direction_5 = configMulti.direction_Spindle;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_5 = stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_5;

			// Set speed and acceleration
			newSpeed_5 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_5 = configMulti.accel_Spindle;

			if (doWaves && configMulti.waves_Spindle > 0)
			{
				//stepsToMove_5 = stepsToMove_5 / (configMulti.waves_Spindle * 2);
				waveMotorId = 5;
				waveCount = configMulti.waves_Spindle * 2;
				stepper_5_ChangeDir = true;
				Serial.print("16.waveCount: ");
				Serial.println(waveCount);
			}
			else if (doWaves && configMulti.waves_Spindle < 0)
			{
				stepper_5_ChangeDir = true;
			}

			stepperSpindle
				.setMaxSpeed(newSpeed_5)
				.setAcceleration(accel_5)
				.setTargetAbs(stepsToMove_5);
		}

		SetEnable(ID_SPINDLE, true, true);
		Serial.println("Spindle enabled? ");
		Serial.println("===========================================");

	}
	else
	{
		stepperSpindle
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_SPINDLE, false, true);

	}

	Serial.println("Define StepControl");
	StepControl stepController;
	Serial.println("StepControl Defined");

	Stepper stepper1(stepper1_step, stepper1_dir);
	Serial.println("stepper1 Defined");
	Serial.println("    ");
	stepper1
		.setMaxSpeed(newSpeed_1)
		.setAcceleration(accel_1)
		.setTargetAbs(stepsToMove_1);
	Serial.println("stepper1 Initialized");

	Stepper stepper2(stepper2_step, stepper2_dir);
	stepper2
		.setMaxSpeed(newSpeed_2)
		.setAcceleration(accel_2)
		.setTargetAbs(stepsToMove_2);

	Serial.println("stepper2 Initialized");

	Stepper stepper3(stepper3_step, stepper3_dir);
	stepper3
		.setMaxSpeed(newSpeed_3)
		.setAcceleration(accel_3)
		.setTargetAbs(stepsToMove_3);
	Serial.println("stepper3 Initialized");

	Stepper stepper4(stepper4_step, stepper4_dir);
	stepper4
		.setMaxSpeed(newSpeed_4)
		.setAcceleration(accel_4)
		.setTargetAbs(stepsToMove_4);
	Serial.println("stepper4 Initialized");

	Stepper stepper5(stepper5_step, stepper5_dir);
	stepper5
		.setMaxSpeed(newSpeed_5)
		.setAcceleration(accel_5)
		.setTargetAbs(stepsToMove_5);
	Serial.println("stepper5 Initialized");
	Serial.println("Steppers Defined");

	if (!doWaves)
	{
		waveCount = 1;
	}
	else
	{
		stepsToMove_1 = stepsToMove_1 / waveCount;
		stepsToMove_2 = stepsToMove_2 / waveCount;
		stepsToMove_3 = stepsToMove_3 / waveCount;
		stepsToMove_4 = stepsToMove_4 / waveCount;
		stepsToMove_5 = stepsToMove_5 / waveCount;

		stepper1.setTargetRel(stepsToMove_1);
		stepper2.setTargetRel(stepsToMove_2);
		stepper3.setTargetRel(stepsToMove_3);
		stepper4.setTargetRel(stepsToMove_4);
		stepper5.setTargetRel(stepsToMove_5);
	}
	Serial.print("17.waveCount: ");
	Serial.println(waveCount);

	for (int i = 1; i <= waveCount; i++)
	{
		MilliDelay(3);
		currentPosition = i;
		//ProgressReport(waveCount, currentPosition);
		Serial.print("---------------------------------------- i: ");
		Serial.println(i);

		Serial.print("18. waveCount: ");
		Serial.println(waveCount);

		if (i > 1)
		{
			// Change direction on each leg
			stepper1.setTargetRel(stepsToMove_1);
			stepper2.setTargetRel(stepsToMove_2);
			stepper3.setTargetRel(stepsToMove_3);
			stepper4.setTargetRel(stepsToMove_4);
			stepper5.setTargetRel(stepsToMove_5);

			if (stepper_1_ChangeDir)
			{
				stepper1.setTargetRel(stepsToMove_1 *= -1);
				Serial.print("stepsToMove_1: ");
				Serial.println(stepsToMove_1);
			}
			if (stepper_2_ChangeDir)
			{
				stepper2.setTargetRel(stepsToMove_2 *= -1);
			}
			if (stepper_3_ChangeDir)
			{
				stepper3.setTargetRel(stepsToMove_3 *= -1);
			}
			if (stepper_4_ChangeDir)
			{
				stepper4.setTargetRel(stepsToMove_4 *= -1);
			}
			if (stepper_5_ChangeDir)
			{
				stepper5.setTargetRel(stepsToMove_5 *= -1);
			}
		}

		switch (checkedCount)
		{
			case 1:
			{
				stepController.moveAsync(stepper1);
				break;
			}
			case 2:
			{
				stepController.moveAsync(stepper1, stepper2);
				break;
			}
			case 3:
			{
				stepController.moveAsync(stepper1, stepper2, stepper3);
				break;
			}
			case 4:
			{
				stepController.moveAsync(stepper1, stepper2, stepper3, stepper4);
				break;
			}
			case 5:
			{
				stepController.moveAsync(stepper1, stepper2, stepper3, stepper4, stepper5);
				break;
			}
		}

		Serial.println("moveAsync");
		int eStop = 0;
		while (stepController.isRunning())
		{
			//Serial.println("Running");
			if (limitPin_Max_1 > 9 && limitPin_Max_1 < 40)
			{
				if ((digitalRead(limitPin_Max_1) != configSetup.limit_NCorNO) && direction_1 > 0)
				{
					stepController.emergencyStop();
					stopSteppers = true;

					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEnable(ID_AXIS_4, false, false);
					SetEStopColors(PAGE_MULTI);
					goto endLoop;
				}
			}

			if (limitPin_Min_1 > 9 && limitPin_Min_1 < 40)
			{
				if ((digitalRead(limitPin_Min_1) != configSetup.limit_NCorNO) && direction_1 < 0)
				{
	#ifdef DEBUG
					Serial.print("                          limitPin_Min_1:  ");
	#endif // DEBUG
					stepController.emergencyStop();

					stopSteppers = true;

					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEStopColors(PAGE_MULTI);
					goto endLoop;
				}
			}

			if (limitPin_Max_2 > 9 && limitPin_Max_2 < 40)
			{
				if ((digitalRead(limitPin_Max_2) != configSetup.limit_NCorNO) && direction_2 > 0)
				{
	#ifdef DEBUG
					Serial.println("                          limitPin_Max_2");
	#endif // DEBUG
					stepController.emergencyStop();

					stopSteppers = true;

					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEStopColors(PAGE_MULTI);
					goto endLoop;
				}
			}
			if (limitPin_Min_2 > 9 && limitPin_Min_2 < 40)
			{
				if ((digitalRead(limitPin_Min_2) != configSetup.limit_NCorNO) && direction_2 < 0)
				{
	#ifdef DEBUG
					Serial.println("                          limitPin_Min_2");
	#endif // DEBUG
					stepController.emergencyStop();

					stopSteppers = true;

					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEStopColors(PAGE_MULTI);
					goto endLoop;
				}
			}

			if (limitPin_Max_3 > 9 && limitPin_Max_3 < 40)
			{
				if ((digitalRead(limitPin_Max_3) != configSetup.limit_NCorNO) && direction_3 > 0)
				{
	#ifdef DEBUG
					Serial.println("                          limitPin_Max_3");
	#endif // DEBUG
					stepController.emergencyStop();

					stopSteppers = true;

					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEStopColors(PAGE_MULTI);
					goto endLoop;
				}
			}
			if (limitPin_Min_3 > 9 && limitPin_Min_3 < 40)
			{
				if ((digitalRead(limitPin_Min_3) != configSetup.limit_NCorNO) && direction_3 < 0)
				{
	#ifdef DEBUG
					Serial.println("                          limitPin_Min_3");
	#endif // DEBUG
					stepController.emergencyStop();

					stopSteppers = true;

					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEStopColors(PAGE_MULTI);
					goto endLoop;
				}
			}

			if (limitPin_Max_4 > 9 && limitPin_Max_4 < 40)
			{
				if ((digitalRead(limitPin_Max_4) != configSetup.limit_NCorNO) && direction_4 > 0)
				{
	#ifdef DEBUG
					Serial.println("                          limitPin_Max_4");
	#endif // DEBUG
					stepController.emergencyStop();

					stopSteppers = true;

					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEnable(ID_AXIS_4, false, false);
					SetEStopColors(PAGE_MULTI);
					goto endLoop;
				}
			}
			if (limitPin_Min_4 > 9 && limitPin_Min_4 < 40)
			{
				if ((digitalRead(limitPin_Min_4) != configSetup.limit_NCorNO) && direction_4 < 0)
				{
	#ifdef DEBUG
					Serial.println("                          limitPin_Min_4");
	#endif // DEBUG
					stepController.emergencyStop();

					stopSteppers = true;

					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEnable(ID_AXIS_4, false, false);
					SetEStopColors(PAGE_MULTI);
					goto endLoop;
				}
			}

			if (configSetup.eStop > 9 && configSetup.eStop < 40)
			{
				eStop = digitalRead(configSetup.eStop);
				if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
				{
	#ifdef DEBUG
					Serial.print("EStop:  ");
					Serial.println(eStop);
	#endif // DEBUG
					stepController.emergencyStop();

					stopSteppers = true;

					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEnable(ID_AXIS_4, false, false);
					SetEStopColors(PAGE_MULTI);
					if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
					{
						digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
					}
					return;
				}
			}

			// Check for Cancel code  
			if (SerialAvailable() >= 0)
			{
				incomingByte = SerialRead(serialId);
				switch (incomingByte)
				{
					case 83: // - S
					{
						stepController.stopAsync();
						stopSteppers = true;
						goto endLoop;
						break;
					}
				}
			}

			// Get progress
			currentPosition = stepper1.getPosition();


			targetSteps = int32_t(stepsToMove_1);
			MilliDelay(10);
			ProgressReport(targetSteps, currentPosition);
			//Serial.println("End Leg");
		}


	}


endLoop:

	if (configSetup.keepSteppersEnabled != 1)
	{
		switch (stepperId_1)
		{
		case ID_AXIS_Z:
		{
			SerialPrint("pageMulti.bt1301.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1301.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_AXIS_X:
		{
			SerialPrint("pageMulti.bt1302.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1302.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_AXIS_3:
		{
			SerialPrint("pageMulti.bt1303.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1303.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_AXIS_4:
		{
			SerialPrint("pageMulti.bt1304.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1304.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_SPINDLE:
		{
			SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");

			break;
		}
		}
		switch (stepperId_2)
		{
		case ID_AXIS_X:
		{
			SerialPrint("pageMulti.bt1302.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1302.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_AXIS_3:
		{
			SerialPrint("pageMulti.bt1303.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1303.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_AXIS_4:
		{
			SerialPrint("pageMulti.bt1304.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1304.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_SPINDLE:
		{
			SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		}
		switch (stepperId_3)
		{
		case ID_AXIS_3:
		{
			SerialPrint("pageMulti.bt1303.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1303.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_AXIS_4:
		{
			SerialPrint("pageMulti.bt1304.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1304.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_SPINDLE:
		{
			SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		}
		switch (stepperId_4)
		{
		case ID_AXIS_4:
		{
			SerialPrint("pageMulti.bt1304.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1304.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_SPINDLE:
		{
			SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		}
		switch (stepperId_5)
		{
		case ID_SPINDLE:
		{
			SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		}
	}
	else
	{
#ifdef VERBOSE
		Serial.print("keepSteppersEnabled:  ");
		Serial.println(configSetup.keepSteppersEnabled);
#endif // VERBOSE
	}

	// Set Return page values
	//endPosition_Z = stepperAxis_Z.getPosition();
	//endPosition_X = stepperAxis_X.getPosition();
	//endPosition_M3 = stepperAxis_M3.getPosition();
	//endPosition_M4 = stepperAxis_M4.getPosition();
	//endPosition_Spindle = stepperSpindle.getPosition();

	stepperPosition_1 = stepper1.getPosition() * (-1);
	stepperPosition_2 = stepper2.getPosition() * (-1);
	stepperPosition_3 = stepper3.getPosition() * (-1);
	stepperPosition_4 = stepper4.getPosition() * (-1);
	stepperPosition_5 = stepper5.getPosition() * (-1);

	SetEnable(stepperId_1, false, true);
	SetEnable(stepperId_2, false, true);
	SetEnable(stepperId_3, false, true);
	SetEnable(stepperId_4, false, true);
	SetEnable(stepperId_5, false, true);

	SerialPrint("pageMulti.bt1.val=0");
	SerialPrint(nextionEnd);

	SerialPrint("pageMulti.bt2.val=0");
	SerialPrint(nextionEnd);

	SerialPrint("pageMulti.va0.val=0");
	SerialPrint(nextionEnd);

	stepperAxis_Z.setPosition(0);
	stepperAxis_X.setPosition(0);
	stepperAxis_M3.setPosition(0);
	stepperAxis_M4.setPosition(0);
	stepperSpindle.setPosition(0);
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}

//void Multi_Sync_MoveAsync()
//{
//	switch (checkedCount)
//	{
//	case 1:
//	{
//		stepController.moveAsync(stepper1);
//		break;
//	}
//	case 2:
//	{
//		stepController.moveAsync(stepper1, stepper2);
//		break;
//	}
//	case 3:
//	{
//		stepController.moveAsync(stepper1, stepper2, stepper3);
//		break;
//	}
//	case 4:
//	{
//		stepController.moveAsync(stepper1, stepper2, stepper3, stepper4);
//		break;
//	}
//	case 5:
//	{
//		stepController.moveAsync(stepper1, stepper2, stepper3, stepper4, stepper5);
//		break;
//	}
//	}
//
//	Serial.println("moveAsync");
//	int eStop = 0;
//	while (stepController.isRunning())
//	{
//		//Serial.println("Running");
//		if (limitPin_Max_1 > 9 && limitPin_Max_1 < 40)
//		{
//			if ((digitalRead(limitPin_Max_1) != configSetup.limit_NCorNO) && direction_1 > 0)
//			{
//				stepController.emergencyStop();
//				stopSteppers = true;
//
//				// Disable all motors
//				SetEnable(ID_SPINDLE, false, false);
//				SetEnable(ID_AXIS_Z, false, false);
//				SetEnable(ID_AXIS_X, false, false);
//				SetEnable(ID_AXIS_3, false, false);
//				SetEnable(ID_AXIS_4, false, false);
//				SetEStopColors(PAGE_MULTI);
//				goto endLoop;
//			}
//		}
//
//		if (limitPin_Min_1 > 9 && limitPin_Min_1 < 40)
//		{
//			if ((digitalRead(limitPin_Min_1) != configSetup.limit_NCorNO) && direction_1 < 0)
//			{
//#ifdef DEBUG
//				Serial.print("                          limitPin_Min_1:  ");
//#endif // DEBUG
//				stepController.emergencyStop();
//
//				stopSteppers = true;
//
//				// Disable all motors
//				SetEnable(ID_SPINDLE, false, false);
//				SetEnable(ID_AXIS_Z, false, false);
//				SetEnable(ID_AXIS_X, false, false);
//				SetEnable(ID_AXIS_3, false, false);
//				SetEStopColors(PAGE_MULTI);
//				goto endLoop;
//			}
//		}
//
//		if (limitPin_Max_2 > 9 && limitPin_Max_2 < 40)
//		{
//			if ((digitalRead(limitPin_Max_2) != configSetup.limit_NCorNO) && direction_2 > 0)
//			{
//#ifdef DEBUG
//				Serial.println("                          limitPin_Max_2");
//#endif // DEBUG
//				stepController.emergencyStop();
//
//				stopSteppers = true;
//
//				// Disable all motors
//				SetEnable(ID_SPINDLE, false, false);
//				SetEnable(ID_AXIS_Z, false, false);
//				SetEnable(ID_AXIS_X, false, false);
//				SetEnable(ID_AXIS_3, false, false);
//				SetEStopColors(PAGE_MULTI);
//				goto endLoop;
//			}
//		}
//		if (limitPin_Min_2 > 9 && limitPin_Min_2 < 40)
//		{
//			if ((digitalRead(limitPin_Min_2) != configSetup.limit_NCorNO) && direction_2 < 0)
//			{
//#ifdef DEBUG
//				Serial.println("                          limitPin_Min_2");
//#endif // DEBUG
//				stepController.emergencyStop();
//
//				stopSteppers = true;
//
//				// Disable all motors
//				SetEnable(ID_SPINDLE, false, false);
//				SetEnable(ID_AXIS_Z, false, false);
//				SetEnable(ID_AXIS_X, false, false);
//				SetEnable(ID_AXIS_3, false, false);
//				SetEStopColors(PAGE_MULTI);
//				goto endLoop;
//			}
//		}
//
//		if (limitPin_Max_3 > 9 && limitPin_Max_3 < 40)
//		{
//			if ((digitalRead(limitPin_Max_3) != configSetup.limit_NCorNO) && direction_3 > 0)
//			{
//#ifdef DEBUG
//				Serial.println("                          limitPin_Max_3");
//#endif // DEBUG
//				stepController.emergencyStop();
//
//				stopSteppers = true;
//
//				// Disable all motors
//				SetEnable(ID_SPINDLE, false, false);
//				SetEnable(ID_AXIS_Z, false, false);
//				SetEnable(ID_AXIS_X, false, false);
//				SetEnable(ID_AXIS_3, false, false);
//				SetEStopColors(PAGE_MULTI);
//				goto endLoop;
//			}
//		}
//		if (limitPin_Min_3 > 9 && limitPin_Min_3 < 40)
//		{
//			if ((digitalRead(limitPin_Min_3) != configSetup.limit_NCorNO) && direction_3 < 0)
//			{
//#ifdef DEBUG
//				Serial.println("                          limitPin_Min_3");
//#endif // DEBUG
//				stepController.emergencyStop();
//
//				stopSteppers = true;
//
//				// Disable all motors
//				SetEnable(ID_SPINDLE, false, false);
//				SetEnable(ID_AXIS_Z, false, false);
//				SetEnable(ID_AXIS_X, false, false);
//				SetEnable(ID_AXIS_3, false, false);
//				SetEStopColors(PAGE_MULTI);
//				goto endLoop;
//			}
//		}
//
//		if (limitPin_Max_4 > 9 && limitPin_Max_4 < 40)
//		{
//			if ((digitalRead(limitPin_Max_4) != configSetup.limit_NCorNO) && direction_4 > 0)
//			{
//#ifdef DEBUG
//				Serial.println("                          limitPin_Max_4");
//#endif // DEBUG
//				stepController.emergencyStop();
//
//				stopSteppers = true;
//
//				// Disable all motors
//				SetEnable(ID_SPINDLE, false, false);
//				SetEnable(ID_AXIS_Z, false, false);
//				SetEnable(ID_AXIS_X, false, false);
//				SetEnable(ID_AXIS_3, false, false);
//				SetEnable(ID_AXIS_4, false, false);
//				SetEStopColors(PAGE_MULTI);
//				goto endLoop;
//			}
//		}
//		if (limitPin_Min_4 > 9 && limitPin_Min_4 < 40)
//		{
//			if ((digitalRead(limitPin_Min_4) != configSetup.limit_NCorNO) && direction_4 < 0)
//			{
//#ifdef DEBUG
//				Serial.println("                          limitPin_Min_4");
//#endif // DEBUG
//				stepController.emergencyStop();
//
//				stopSteppers = true;
//
//				// Disable all motors
//				SetEnable(ID_SPINDLE, false, false);
//				SetEnable(ID_AXIS_Z, false, false);
//				SetEnable(ID_AXIS_X, false, false);
//				SetEnable(ID_AXIS_3, false, false);
//				SetEnable(ID_AXIS_4, false, false);
//				SetEStopColors(PAGE_MULTI);
//				goto endLoop;
//			}
//		}
//
//		if (configSetup.eStop > 9 && configSetup.eStop < 40)
//		{
//			eStop = digitalRead(configSetup.eStop);
//			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
//			{
//#ifdef DEBUG
//				Serial.print("EStop:  ");
//				Serial.println(eStop);
//#endif // DEBUG
//				stepController.emergencyStop();
//
//				stopSteppers = true;
//
//				// Disable all motors
//				SetEnable(ID_SPINDLE, false, false);
//				SetEnable(ID_AXIS_Z, false, false);
//				SetEnable(ID_AXIS_X, false, false);
//				SetEnable(ID_AXIS_3, false, false);
//				SetEnable(ID_AXIS_4, false, false);
//				SetEStopColors(PAGE_MULTI);
//				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
//				{
//					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
//				}
//				return;
//			}
//		}
//
//		// Check for Cancel code  
//		if (SerialAvailable() >= 0)
//		{
//			incomingByte = SerialRead(serialId);
//			switch (incomingByte)
//			{
//			case 83: // - S
//			{
//				stepController.stopAsync();
//				stopSteppers = true;
//				break;
//			}
//			}
//		}
//
//		// Get progress
//		currentPosition = stepper1.getPosition();
//		//switch (stepperId_1)
//		//{
//		//	case ID_AXIS_Z:
//		//	{
//		//		currentPosition = stepperAxis_Z.getPosition();
//		//		break;
//		//	}
//		//	case ID_AXIS_X:
//		//	{
//		//		currentPosition = stepperAxis_X.getPosition();
//		//		break;
//		//	}
//		//	case ID_AXIS_3:
//		//	{
//		//		currentPosition = stepperAxis_M3.getPosition();
//		//		break;
//		//	}
//		//	case ID_AXIS_4:
//		//	{
//		//		currentPosition = stepperAxis_M4.getPosition();
//		//		break;
//		//	}
//		//	case ID_SPINDLE:
//		//	{
//		//		currentPosition = stepperSpindle.getPosition();
//		//		break;
//		//	}
//		//}
//
//		targetSteps = int32_t(stepsToMove_1);
//		MilliDelay(10);
//		ProgressReport(targetSteps, currentPosition);
//	}
//endLoop:
//
//}
//



///<summary>
/// Multi_SimultaneousTargets
/// </summary>
/// <comment>
/// Run multiple steppers simultaneously
/// </comment>
void Multi_Sync_Org()
{
#ifdef VERBOSE
	Serial.println("Enter Multi_SimultaneousTargets");
#endif // VERBOSE
	int32_t currentPosition = 0;
	int32_t targetSteps = 0;

	BeginMethodSettings();

	stepperAxis_Z.setPosition(0);
	stepperAxis_X.setPosition(0);
	stepperAxis_M3.setPosition(0);
	stepperAxis_M4.setPosition(0);
	stepperSpindle.setPosition(0);

	// Reset global variables
	stepperId_1 = 43;
	stepperId_2 = 44;
	stepperId_3 = 45;
	stepperId_4 = 46;
	stepperId_5 = 47;

	int limitPin_Max_1 = configSetup.limit_Max_Z;
	int limitPin_Min_1 = configSetup.limit_Min_Z;
	int limitPin_Max_2 = configSetup.limit_Max_Z;
	int limitPin_Min_2 = configSetup.limit_Min_Z;
	int limitPin_Max_3 = configSetup.limit_Max_Z;
	int limitPin_Min_3 = configSetup.limit_Min_Z;
	int limitPin_Max_4 = configSetup.limit_Max_Z;
	int limitPin_Min_4 = configSetup.limit_Min_Z;

	int stepsPerRevolution = 0;
//	int direction = 0;
	double stepsToMove_1 = 0;
	double stepsToMove_2 = 0;
	double stepsToMove_3 = 0;
	double stepsToMove_4 = 0;
	double stepsToMove_5 = 0;

	float newSpeed_1 = 0;
	float newSpeed_2 = 0;
	float newSpeed_3 = 0;
	float newSpeed_4 = 0;
	float newSpeed_5 = 0;
	int direction_1 = 1;
	int direction_2 = 1;
	int direction_3 = 1;
	int direction_4 = 1;
	int direction_5 = 1;
	int accel_1 = 1;
	int accel_2 = 1;
	int accel_3 = 1;
	int accel_4 = 1;
	int accel_5 = 1;

	int multiAxisChecked = 0;

	checkedCount = 0;


	// Z Axis
	multiAxisChecked = 1 & configMulti.multiAxesIDs; // Z
	if (multiAxisChecked == 1)
	{
		checkedCount += 1;
		stepper1_step = PIN_AXIS_Z_STEP;
		stepper1_dir = PIN_AXIS_Z_DIR;
		stepperId_1 = ID_AXIS_Z;

		limitPin_Max_1 = configSetup.limit_Max_Z;
		limitPin_Min_1 = configSetup.limit_Min_Z;
		digitalWrite(limitPin_Max_1, HIGH);
		digitalWrite(limitPin_Min_1, HIGH);

		direction_1 = configMulti.direction_Z;

		stepsToMove_1 = (configMulti.targetDistance_Z / (configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));
		stepsToMove_1 = stepsToMove_1 * direction_1;

		// Set speed and acceleration
		newSpeed_1 = configMulti.speedPercent_Z * configMulti.maxSpd_Z * .01;
		accel_1 = configMulti.accel_Z;

		stepperAxis_Z
			.setMaxSpeed(newSpeed_1)
			.setAcceleration(accel_1)
			.setTargetAbs(stepsToMove_1);

		SetEnable(ID_AXIS_Z, true, true);
	}
	else
	{
		stepperAxis_Z
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_AXIS_Z, false, true);

	}

	// X Axis
	multiAxisChecked = 2 & configMulti.multiAxesIDs; // X
	if (multiAxisChecked == 2)
	{
		checkedCount += 1;

		direction_1 = configMulti.direction_X;
		if (checkedCount == 1)
		{
			stepper1_step = PIN_AXIS_X_STEP;
			stepper1_dir = PIN_AXIS_X_DIR;
			stepperId_1 = ID_AXIS_X;
			stepsToMove_1 = (configMulti.targetDistance_X / (configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X)) * direction_1;

			// Set speed and acceleration
			newSpeed_1 = configMulti.speedPercent_X * configMulti.maxSpd_X * .01;
			accel_1 = configMulti.accel_X;

			limitPin_Max_1 = configSetup.limit_Max_X;
			limitPin_Min_1 = configSetup.limit_Min_X;
			digitalWrite(limitPin_Max_1, HIGH);
			digitalWrite(limitPin_Min_1, HIGH);

			stepperAxis_X
				.setMaxSpeed(newSpeed_1)
				.setAcceleration(accel_1)
				.setTargetAbs(stepsToMove_1);
		}
		else // checkedCount = 2
		{
			stepper2_step = PIN_AXIS_X_STEP;
			stepper2_dir = PIN_AXIS_X_DIR;
			stepperId_2 = ID_AXIS_X;
			direction_2 = configMulti.direction_X;

			stepsToMove_2 = static_cast<int32_t>(configMulti.targetDistance_X / (configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X)) * direction_2;

			// Set speed and acceleration
			newSpeed_2 = configMulti.speedPercent_X * configMulti.maxSpd_X * .01;
			accel_2 = configMulti.accel_X;

			limitPin_Max_2 = configSetup.limit_Max_X;
			limitPin_Min_2 = configSetup.limit_Min_X;
			digitalWrite(limitPin_Max_2, HIGH);
			digitalWrite(limitPin_Min_2, HIGH);

			stepperAxis_X
				.setMaxSpeed(newSpeed_2)
				.setAcceleration(accel_2)
				.setTargetAbs(stepsToMove_2);
		}

		SetEnable(ID_AXIS_X, true, true);
	}
	else
	{
		stepperAxis_X
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_AXIS_X, false, true);

	}

	// M3 Axis
	multiAxisChecked = 4 & configMulti.multiAxesIDs; // M3
	if (multiAxisChecked == 4)
	{
		checkedCount += 1;
		direction_1 = configMulti.direction_M3;

		if (checkedCount == 1)
		{
			stepper1_step = PIN_AXIS_3_STEP;
			stepper1_dir = PIN_AXIS_3_DIR;
			stepperId_1 = ID_AXIS_3;
			if (configSetup.radialOrLinear_M3 == RADIAL_M3)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M3 * configSetup.steps360_M3 * configSetup.gearRatio_M3);
				stepsToMove_1 = stepsPerRevolution * (configMulti.targetDistance_M3 / 360) * direction_1;
			}
			else
			{
				limitPin_Max_1 = configSetup.limit_Max_M3;
				limitPin_Min_1 = configSetup.limit_Min_M3;
				digitalWrite(limitPin_Max_1, HIGH);
				digitalWrite(limitPin_Min_1, HIGH);

				stepsToMove_1 = (configMulti.targetDistance_M3 / (configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3)) * direction_1;
			}

			newSpeed_1 = configMulti.speedPercent_M3 * configMulti.maxSpd_M3 * .01;
			accel_1 = configMulti.accel_M3;

			stepperAxis_M3
				.setMaxSpeed(newSpeed_1)
				.setAcceleration(accel_1)
				.setTargetAbs(stepsToMove_1);
#ifdef DEBUG
			Serial.print("1-M3 steps: ");
			Serial.println(stepsToMove_1);
			Serial.print("1-M3 speed: ");
			Serial.println(newSpeed_1);
#endif // DEBUG
		}
		else if (checkedCount == 2)
		{
			stepper2_step = PIN_AXIS_3_STEP;
			stepper2_dir = PIN_AXIS_3_DIR;
			stepperId_2 = ID_AXIS_3;
			direction_2 = configMulti.direction_M3;

			if (configSetup.radialOrLinear_M3 == RADIAL_M3)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M3 * configSetup.steps360_M3 * configSetup.gearRatio_M3);
				stepsToMove_2 = static_cast<int32_t>(stepsPerRevolution * (configMulti.targetDistance_M3 / 360) * direction_2);
			}
			else
			{
				limitPin_Max_2 = configSetup.limit_Max_M3;
				limitPin_Min_2 = configSetup.limit_Min_M3;
				digitalWrite(limitPin_Max_2, HIGH);
				digitalWrite(limitPin_Min_2, HIGH);

				stepsToMove_2 = (configMulti.targetDistance_M3 / (configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3)) * direction_2;
			}

			newSpeed_2 = configMulti.speedPercent_M3 * configMulti.maxSpd_M3 * .01;
			accel_2 = configMulti.accel_M3;

			stepperAxis_M3
				.setMaxSpeed(newSpeed_2)
				.setAcceleration(accel_2)
				.setTargetAbs(stepsToMove_2);
#ifdef DEBUG
			Serial.print("2-M3 steps: ");
			Serial.println(stepsToMove_2);
#endif // DEBUG
		}
		else // checkedCount = 3
		{
			stepper3_step = PIN_AXIS_3_STEP;
			stepper3_dir = PIN_AXIS_3_DIR;
			stepperId_3 = ID_AXIS_3;
			direction_3 = configMulti.direction_M3;

			if (configSetup.radialOrLinear_M3 == RADIAL_M3)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M3 * configSetup.steps360_M3 * configSetup.gearRatio_M3);
				stepsToMove_3 = stepsPerRevolution * (configMulti.targetDistance_M3 / 360) * direction_3;
			}
			else
			{
				limitPin_Max_3 = configSetup.limit_Max_M3;
				limitPin_Min_3 = configSetup.limit_Min_M3;
				digitalWrite(limitPin_Max_3, HIGH);
				digitalWrite(limitPin_Min_3, HIGH);

				stepsToMove_3 = (configMulti.targetDistance_M3 / (configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3)) * direction_3;
			}

			newSpeed_3 = configMulti.speedPercent_M3 * configMulti.maxSpd_M3 * .01;
			accel_3 = configMulti.accel_M3;

			stepperAxis_M3
				.setMaxSpeed(newSpeed_3)
				.setAcceleration(accel_3)
				.setTargetAbs(stepsToMove_3);
#ifdef DEBUG
			Serial.print("3-M3 steps: ");
			Serial.println(stepsToMove_3);
#endif // DEBUG
		}

		SetEnable(ID_AXIS_3, true, true);
#ifdef DEBUG
		Serial.println("1-M3 enabled? ");
#endif // DEBUG
	}
	else
	{
		stepperAxis_M3
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_AXIS_3, false, true);

	}

	// M4 Axis
	multiAxisChecked = 8 & configMulti.multiAxesIDs; // M4
	if (multiAxisChecked == 8)
	{
		checkedCount += 1;

		direction_1 = configMulti.direction_M4;
		if (checkedCount == 1)
		{
			stepper1_step = PIN_AXIS_4_STEP;
			stepper1_dir = PIN_AXIS_4_DIR;
			stepperId_1 = ID_AXIS_4;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M4 * configSetup.steps360_M4 * configSetup.gearRatio_M4);
				stepsToMove_1 = stepsPerRevolution * (configMulti.targetDistance_M4 / 360) * direction_1;
			}
			else
			{
				limitPin_Max_1 = configSetup.limit_Max_M4;
				limitPin_Min_1 = configSetup.limit_Min_M4;
				digitalWrite(limitPin_Max_1, HIGH);
				digitalWrite(limitPin_Min_1, HIGH);
				stepsToMove_1 = (configMulti.targetDistance_M4 / (configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)) * direction_1;
			}
			newSpeed_1 = configMulti.speedPercent_M4 * configMulti.maxSpd_M4 * .01;
			accel_1 = configMulti.accel_M4;

			stepperAxis_M4
				.setMaxSpeed(newSpeed_1)
				.setAcceleration(accel_1)
				.setTargetAbs(stepsToMove_1);
		}
		else if (checkedCount == 2)
		{
			stepper2_step = PIN_AXIS_4_STEP;
			stepper2_dir = PIN_AXIS_4_DIR;
			stepperId_2 = ID_AXIS_4;
			direction_2 = configMulti.direction_M4;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M4 * configSetup.steps360_M4 * configSetup.gearRatio_M4);
				stepsToMove_2 = static_cast<int32_t>(stepsPerRevolution * (configMulti.targetDistance_M4 / 360) * direction_2);
			}
			else
			{
				limitPin_Max_2 = configSetup.limit_Max_M4;
				limitPin_Min_2 = configSetup.limit_Min_M4;
				digitalWrite(limitPin_Max_2, HIGH);
				digitalWrite(limitPin_Min_2, HIGH);

				stepsToMove_2 = static_cast<int32_t>(configMulti.targetDistance_M4 / (configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)) * direction_2;
			}
			newSpeed_2 = configMulti.speedPercent_M4 * configMulti.maxSpd_M4 * .01;
			accel_2 = configMulti.accel_M4;

			stepperAxis_M4
				.setMaxSpeed(newSpeed_2)
				.setAcceleration(accel_2)
				.setTargetAbs(stepsToMove_2);


		}
		else if (checkedCount == 3)
		{
			stepper3_step = PIN_AXIS_4_STEP;
			stepper3_dir = PIN_AXIS_4_DIR;
			stepperId_3 = ID_AXIS_4;
			direction_3 = configMulti.direction_M4;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M4 * configSetup.steps360_M4 * configSetup.gearRatio_M4);
				stepsToMove_3 = stepsPerRevolution * (configMulti.targetDistance_M4 / 360) * direction_3;
			}
			else
			{
				limitPin_Max_3 = configSetup.limit_Max_M4;
				limitPin_Min_3 = configSetup.limit_Min_M4;
				digitalWrite(limitPin_Max_3, HIGH);
				digitalWrite(limitPin_Min_3, HIGH);

				stepsToMove_3 = (configMulti.targetDistance_M4 / (configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)) * direction_3;
			}

			newSpeed_3 = configMulti.speedPercent_M4 * configMulti.maxSpd_M4 * .01;
			accel_3 = configMulti.accel_M4;

			stepperAxis_M4
				.setMaxSpeed(newSpeed_3)
				.setAcceleration(accel_3)
				.setTargetAbs(stepsToMove_3);

		}
		else //(checkedCount == 4)
		{
			stepper4_step = PIN_AXIS_4_STEP;
			stepper4_dir = PIN_AXIS_4_DIR;
			stepperId_4 = ID_AXIS_4;
			direction_4 = configMulti.direction_M4;

			if (configSetup.radialOrLinear_M4 == RADIAL_M4)
			{
				stepsPerRevolution = (int)round(configSetup.microsteps_M4 * configSetup.steps360_M4 * configSetup.gearRatio_M4);
				stepsToMove_4 = stepsPerRevolution * (configMulti.targetDistance_M4 / 360) * direction_4;
			}
			else
			{
				limitPin_Max_4 = configSetup.limit_Max_M4;
				limitPin_Min_4 = configSetup.limit_Min_M4;
				digitalWrite(limitPin_Max_4, HIGH);
				digitalWrite(limitPin_Min_4, HIGH);

				stepsToMove_4 = (configMulti.targetDistance_M4 / (configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)) * direction_4;
			}

			newSpeed_4 = configMulti.speedPercent_M4 * configMulti.maxSpd_M4 * .01;
			accel_4 = configMulti.accel_M4;

			stepperAxis_M4
				.setMaxSpeed(newSpeed_4)
				.setAcceleration(accel_4)
				.setTargetAbs(stepsToMove_4);
		}

		SetEnable(ID_AXIS_4, true, true);
	}
	else
	{
		stepperAxis_M4
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_AXIS_4, false, true);

	}

	// Spindle
	multiAxisChecked = 16 & configMulti.multiAxesIDs; // Spindle
	if (multiAxisChecked == 16)
	{
		checkedCount += 1;
		direction_1 = configMulti.direction_Spindle;

		if (checkedCount == 1)
		{
			stepper1_step = PIN_SPINDLE_STEP;
			stepper1_dir = PIN_SPINDLE_DIR;
			stepperId_1 = ID_SPINDLE;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_1 = stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_1;

			// Set speed and acceleration
			newSpeed_1 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_1 = configMulti.accel_Spindle;

			stepperSpindle
				.setMaxSpeed(newSpeed_1)
				.setAcceleration(accel_1)
				.setTargetAbs(stepsToMove_1);
#ifdef DEBUG
			Serial.print("1-Spindle steps: ");
			Serial.println(stepsToMove_1);
#endif // DEBUG
		}
		else if (checkedCount == 2)
		{
			stepper2_step = PIN_SPINDLE_STEP;
			stepper2_dir = PIN_SPINDLE_DIR;
			stepperId_2 = ID_SPINDLE;
			direction_2 = configMulti.direction_Spindle;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_2 = static_cast<int32_t>(stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_2);

			// Set speed and acceleration
			newSpeed_2 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_2 = configMulti.accel_Spindle;

			stepperSpindle
				.setMaxSpeed(newSpeed_2)
				.setAcceleration(accel_2)
				.setTargetAbs(stepsToMove_2);
#ifdef DEBUG
			Serial.print("2-Spindle steps: ");
			Serial.println(stepsToMove_2);
			Serial.print("2-Spindle speed: ");
			Serial.println(newSpeed_2);
#endif // DEBUG
		}
		else if (checkedCount == 3)
		{
			stepper3_step = PIN_SPINDLE_STEP;
			stepper3_dir = PIN_SPINDLE_DIR;
			stepperId_3 = ID_SPINDLE;
			direction_3 = configMulti.direction_Spindle;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_3 = stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_3;

			// Set speed and acceleration
			newSpeed_3 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_3 = configMulti.accel_Spindle;

			stepperSpindle
				.setMaxSpeed(newSpeed_3)
				.setAcceleration(accel_3)
				.setTargetAbs(stepsToMove_3);
#ifdef DEBUG
			Serial.print("3-Spindle steps: ");
			Serial.println(stepsToMove_3);
#endif // DEBUG
		}
		else if (checkedCount == 4)
		{
			stepper4_step = PIN_SPINDLE_STEP;
			stepper4_dir = PIN_SPINDLE_DIR;
			stepperId_4 = ID_SPINDLE;
			direction_4 = configMulti.direction_Spindle;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_4 = stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_4;

			// Set speed and acceleration
			newSpeed_4 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_4 = configMulti.accel_Spindle;

			stepperSpindle
				.setMaxSpeed(newSpeed_4)
				.setAcceleration(accel_4)
				.setTargetAbs(stepsToMove_4);
		}
		else //(checkedCount == 5)
		{
			stepper5_step = PIN_SPINDLE_STEP;
			stepper5_dir = PIN_SPINDLE_DIR;
			stepperId_5 = ID_SPINDLE;
			direction_5 = configMulti.direction_Spindle;

			stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsToMove_5 = stepsPerRevolution * (configMulti.targetDistance_Spindle / 360) * direction_5;

			// Set speed and acceleration
			newSpeed_5 = configMulti.speedPercent_Spindle * configMulti.maxSpd_Spindle * .01;
			accel_5 = configMulti.accel_Spindle;
			stepperSpindle
				.setMaxSpeed(newSpeed_5)
				.setAcceleration(accel_5)
				.setTargetAbs(stepsToMove_5);
		}

		SetEnable(ID_SPINDLE, true, true);
		Serial.println("Spindle enabled? ");
	}
	else
	{
		stepperSpindle
			.setMaxSpeed(0)
			.setAcceleration(0)
			.setTargetAbs(0);
		SetEnable(ID_SPINDLE, false, true);

	}


	StepControl stepController;

	Stepper stepper1(stepper1_step, stepper1_dir);
	stepper1
		.setMaxSpeed(newSpeed_1)
		.setAcceleration(accel_1)
		.setTargetAbs(stepsToMove_1);
	Stepper stepper2(stepper2_step, stepper2_dir);
	stepper2
		.setMaxSpeed(newSpeed_2)
		.setAcceleration(accel_2)
		.setTargetAbs(stepsToMove_2);
	Stepper stepper3(stepper3_step, stepper3_dir);
	stepper3
		.setMaxSpeed(newSpeed_3)
		.setAcceleration(accel_3)
		.setTargetAbs(stepsToMove_3);
	Stepper stepper4(stepper4_step, stepper4_dir);
	stepper4
		.setMaxSpeed(newSpeed_4)
		.setAcceleration(accel_4)
		.setTargetAbs(stepsToMove_4);
	Stepper stepper5(stepper5_step, stepper5_dir);
	stepper5
		.setMaxSpeed(newSpeed_5)
		.setAcceleration(accel_5)
		.setTargetAbs(stepsToMove_5);

	switch (checkedCount)
	{
		case 1:
		{
			stepController.moveAsync(stepper1);
			break;
		}
		case 2:
		{
			stepController.moveAsync(stepper1, stepper2);
			break;
		}
		case 3:
		{
			stepController.moveAsync(stepper1, stepper2, stepper3);
			break;
		}
		case 4:
		{
			stepController.moveAsync(stepper1, stepper2, stepper3, stepper4);
			break;
		}
		case 5:
		{
			stepController.moveAsync(stepper1, stepper2, stepper3, stepper4, stepper5);
			break;
		}
	}

	Serial.println("moveAsync");
	int eStop = 0;
	while(stepController.isRunning())
	{
		//Serial.println("Running");
		if (limitPin_Max_1 > 9 && limitPin_Max_1 < 40)
		{
			if ((digitalRead(limitPin_Max_1) != configSetup.limit_NCorNO) && direction_1 > 0)
			{
				stepController.emergencyStop();
				stopSteppers = true;

				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_MULTI);
				goto endLoop;
			}
		}

		if (limitPin_Min_1 > 9 && limitPin_Min_1 < 40)
		{
			if ((digitalRead(limitPin_Min_1) != configSetup.limit_NCorNO) && direction_1 < 0)
			{
#ifdef DEBUG
				Serial.print("                          limitPin_Min_1:  ");
#endif // DEBUG
				stepController.emergencyStop();

				stopSteppers = true;

				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEStopColors(PAGE_MULTI);
				goto endLoop;
			}
		}

		if (limitPin_Max_2 > 9 && limitPin_Max_2 < 40)
		{
			if ((digitalRead(limitPin_Max_2) != configSetup.limit_NCorNO) && direction_2 > 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Max_2");
#endif // DEBUG
				stepController.emergencyStop();

				stopSteppers = true;

				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEStopColors(PAGE_MULTI);
				goto endLoop;
			}
		}
		if (limitPin_Min_2 > 9 && limitPin_Min_2 < 40)
		{
			if ((digitalRead(limitPin_Min_2) != configSetup.limit_NCorNO) && direction_2 < 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Min_2");
#endif // DEBUG
				stepController.emergencyStop();

				stopSteppers = true;

				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEStopColors(PAGE_MULTI);
				goto endLoop;
			}
		}

		if (limitPin_Max_3 > 9 && limitPin_Max_3 < 40)
		{
			if ((digitalRead(limitPin_Max_3) != configSetup.limit_NCorNO) && direction_3 > 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Max_3");
#endif // DEBUG
				stepController.emergencyStop();

				stopSteppers = true;

				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEStopColors(PAGE_MULTI);
				goto endLoop;
			}
		}
		if (limitPin_Min_3 > 9 && limitPin_Min_3 < 40)
		{
			if ((digitalRead(limitPin_Min_3) != configSetup.limit_NCorNO) && direction_3 < 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Min_3");
#endif // DEBUG
				stepController.emergencyStop();

				stopSteppers = true;

				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEStopColors(PAGE_MULTI);
				goto endLoop;
			}
		}

		if (limitPin_Max_4 > 9 && limitPin_Max_4 < 40)
		{
			if ((digitalRead(limitPin_Max_4) != configSetup.limit_NCorNO) && direction_4 > 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Max_4");
#endif // DEBUG
				stepController.emergencyStop();

				stopSteppers = true;

				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_MULTI);
				goto endLoop;
			}
		}
		if (limitPin_Min_4 > 9 && limitPin_Min_4 < 40)
		{
			if ((digitalRead(limitPin_Min_4) != configSetup.limit_NCorNO) && direction_4 < 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Min_4");
#endif // DEBUG
				stepController.emergencyStop();

				stopSteppers = true;

				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_MULTI);
				goto endLoop;
			}
		}

		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			eStop = digitalRead(configSetup.eStop);
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.print("EStop:  ");
				Serial.println(eStop);
#endif // DEBUG
				stepController.emergencyStop();

				stopSteppers = true;

				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_MULTI);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}

		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
			case 83: // - S
			{
				stepController.stopAsync();
				stopSteppers = true;
				break;
			}
			}
		}

		// Get progress
		currentPosition = stepper1.getPosition();
		//switch (stepperId_1)
		//{
		//	case ID_AXIS_Z:
		//	{
		//		currentPosition = stepperAxis_Z.getPosition();
		//		break;
		//	}
		//	case ID_AXIS_X:
		//	{
		//		currentPosition = stepperAxis_X.getPosition();
		//		break;
		//	}
		//	case ID_AXIS_3:
		//	{
		//		currentPosition = stepperAxis_M3.getPosition();
		//		break;
		//	}
		//	case ID_AXIS_4:
		//	{
		//		currentPosition = stepperAxis_M4.getPosition();
		//		break;
		//	}
		//	case ID_SPINDLE:
		//	{
		//		currentPosition = stepperSpindle.getPosition();
		//		break;
		//	}
		//}

		targetSteps = int32_t(stepsToMove_1);
		MilliDelay(10);
		ProgressReport(targetSteps, currentPosition);
	}

endLoop:

	if (configSetup.keepSteppersEnabled != 1)
	{
		switch (stepperId_1)
		{
			case ID_AXIS_Z:
			{
				SerialPrint("pageMulti.bt1301.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1301.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_AXIS_X:
			{
				SerialPrint("pageMulti.bt1302.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1302.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_AXIS_3:
			{
				SerialPrint("pageMulti.bt1303.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1303.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_AXIS_4:
			{
				SerialPrint("pageMulti.bt1304.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1304.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_SPINDLE:
			{
				SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");

				break;
			}
		}
		switch (stepperId_2)
		{
			case ID_AXIS_X:
			{
				SerialPrint("pageMulti.bt1302.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1302.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_AXIS_3:
			{
				SerialPrint("pageMulti.bt1303.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1303.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_AXIS_4:
			{
				SerialPrint("pageMulti.bt1304.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1304.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_SPINDLE:
			{
				SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
		}
		switch (stepperId_3)
		{
			case ID_AXIS_3:
			{
				SerialPrint("pageMulti.bt1303.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1303.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_AXIS_4:
			{
				SerialPrint("pageMulti.bt1304.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1304.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_SPINDLE:
			{
				SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
		}
		switch (stepperId_4)
		{
			case ID_AXIS_4:
			{
				SerialPrint("pageMulti.bt1304.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1304.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
			case ID_SPINDLE:
			{
				SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
		}
		switch (stepperId_5)
		{
			case ID_SPINDLE:
			{
				SerialPrint("pageMulti.bt1300.val=0"); // 0 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageMulti.bt1300.txt="); // 0 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
				break;
			}
		}
	}
	else
	{
#ifdef VERBOSE
		Serial.print("keepSteppersEnabled:  ");
		Serial.println(configSetup.keepSteppersEnabled);
#endif // VERBOSE
	}

	// Set Return page values
	//endPosition_Z = stepperAxis_Z.getPosition();
	//endPosition_X = stepperAxis_X.getPosition();
	//endPosition_M3 = stepperAxis_M3.getPosition();
	//endPosition_M4 = stepperAxis_M4.getPosition();
	//endPosition_Spindle = stepperSpindle.getPosition();

	stepperPosition_1 = stepper1.getPosition() * (-1);
	stepperPosition_2 = stepper2.getPosition() * (-1);
	stepperPosition_3 = stepper3.getPosition() * (-1);
	stepperPosition_4 = stepper4.getPosition() * (-1);
	stepperPosition_5 = stepper5.getPosition() * (-1);

	SetEnable(stepperId_1, false, true);
	SetEnable(stepperId_2, false, true);
	SetEnable(stepperId_3, false, true);
	SetEnable(stepperId_4, false, true);
	SetEnable(stepperId_5, false, true);

	SerialPrint("pageMulti.bt1.val=0");
	SerialPrint(nextionEnd);

	SerialPrint("pageMulti.bt2.val=0");
	SerialPrint(nextionEnd);

	SerialPrint("pageMulti.va0.val=0");
	SerialPrint(nextionEnd);

	stepperAxis_Z.setPosition(0);
	stepperAxis_X.setPosition(0);
	stepperAxis_M3.setPosition(0);
	stepperAxis_M4.setPosition(0);
	stepperSpindle.setPosition(0);
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}


/// <summary>
/// Index
/// </summary>
/// <comment>
/// 
/// </comment>
/// <param name="directionSpindle">Counterclockwise: -1, Clockwise: 1</param>
/// <returns></returns>
void Index(int directionAxis)
{
	BeginMethodSettings();
	StepControl stepController;
	uint32_t maxSpd_M3 = 0;

	//const char* direction_Char = "Direction:";
//	const char* stepsToMove_Char = "Steps to Move:";

	const char* pageIndex_bt3_val_Char = "pageIndex.bt3.val=0";
	const char* pageIndex_va0_Char = "pageIndex.va0.val=0";
	const char* pageIndex_bt1_val_Char = "pageIndex.bt1.val=0";
	const char* pageIndex_bt2_val_Char = "pageIndex.bt2.val=0";

	stepperAxis_M3.setAcceleration(0);
	stepperAxis_M4.setAcceleration(0);
	stepperSpindle.setAcceleration(0);

	stepperAxis_M3.setMaxSpeed(0);
	stepperAxis_M4.setMaxSpeed(0);
	stepperSpindle.setMaxSpeed(0);

	stepperAxis_M3.setPosition(0);
	stepperAxis_M4.setPosition(0);
	stepperSpindle.setPosition(0);

	stepperAxis_M3.setTargetAbs(0);
	stepperAxis_M4.setTargetAbs(0);
	stepperSpindle.setTargetAbs(0);

	cumulative_M3 = 0;

	stepperId_1 = configIndex_Prime.axisId;
	checkedCount = 1;
	switch (stepperId_1)
	{
		case ID_SPINDLE:
		{
			stepper1_step = PIN_SPINDLE_STEP;
			stepper1_dir = PIN_SPINDLE_DIR;
			break;
		}
		case ID_AXIS_3:
		{
			stepper1_step = PIN_AXIS_3_STEP;
			stepper1_dir = PIN_AXIS_3_DIR;
			break;
		}
		case ID_AXIS_4:
		{
			stepper1_step = PIN_AXIS_4_STEP;
			stepper1_dir = PIN_AXIS_4_DIR;
			break;
		}
	}

//	int32_t stepsPerRevolution = 0;
	int32_t stepsPerRevolution_Spindle = 0;
	int32_t stepsPerRevolution_M3 = 0;
	int32_t stepsPerRevolution_M4 = 0;
	//int32_t stepsToMove = 0;
	int32_t stepsToMove_Spindle = 0;
	int32_t stepsToMove_M3 = 0;
	int32_t stepsToMove_M4 = 0;

	int stepsToMoveSynchro = 0;
//	int enableAxis = 0;
	uint32_t maxSpeed = 0;
	uint32_t accel = 0;
	double indexSize = 0;
	int degreesOrDivisions = 0;
//	int32_t progress = 0;
	int32_t currentPosition = 0;

	switch (configIndex_Prime.indexId)
	{
		case INDEX_1:
		{
			indexSize = configIndex_1.sizeInUnits;
			degreesOrDivisions = configIndex_1.degreeOrDivision;
			break;
		}
		case INDEX_2:
		{
			indexSize = configIndex_2.sizeInUnits;
			degreesOrDivisions = configIndex_2.degreeOrDivision;
			break;
		}
		case INDEX_3:
		{
			indexSize = configIndex_3.sizeInUnits;
			degreesOrDivisions = configIndex_3.degreeOrDivision;
			break;
		}
		case INDEX_4:
		{
			indexSize = configIndex_4.sizeInUnits;
			degreesOrDivisions = configIndex_4.degreeOrDivision;
			break;
		}
		case INDEX_5:
		{
			indexSize = configIndex_5.sizeInUnits;
			degreesOrDivisions = configIndex_5.degreeOrDivision;
			break;
		}
	}

	float stepRev_Temp = 0;
	switch (configIndex_Prime.axisId)
	{
		case ID_SPINDLE:
		{
			//stepsToMove = 0;
			SetEnable(ID_SPINDLE, true, true);
			stepRev_Temp = (configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
			stepsPerRevolution_Spindle = static_cast<int>(stepRev_Temp);

			//maxSpeed
			maxSpeed = configIndex_Prime.maxSpd_Spindle * (configIndex_Prime.speedPercent_Spindle * .01);
			stepperSpindle.setMaxSpeed(maxSpeed);
			//accel
			accel = configIndex_Prime.accel_Spindle;
			stepperSpindle.setAcceleration(accel);

			if (degreesOrDivisions == BY_DEGREES) // Degrees
			{
				stepsToMove_Spindle = static_cast<int32_t>(stepRev_Temp * (indexSize / 360) * directionAxis);
			}
			else
			{
				stepsToMove_Spindle = stepsPerRevolution_Spindle / (indexSize)*directionAxis;
			}

			stepperSpindle.setTargetAbs(stepsToMove_Spindle);
#ifdef DEBUG
			Serial.print("stepsToMove_Spindle: ");
			Serial.println(stepsToMove_Spindle);
			Serial.println("-----------------------------");
#endif // DEBUG
			if (configIndex_Prime.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
			{
				checkedCount = 2;
				stepsToMoveSynchro = stepsToMove_Spindle * synchro_Ratio * (configIndex_Prime.synchro_M3_Percentage * 0.01);
				maxSpd_M3 = configIndex_Prime.maxSpd_M3 * (configIndex_Prime.speedPercent_M3 * .01);

				stepperId_2 = ID_AXIS_3;
				stepper2_dir = PIN_AXIS_3_DIR;
				stepper2_step = PIN_AXIS_3_STEP;
				SetEnable(ID_AXIS_3, true, true);
				stepperAxis_M3.setPosition(0);
				stepperAxis_M3.setMaxSpeed(maxSpd_M3);
				stepperAxis_M3.setAcceleration(configIndex_Prime.accel_M3);
				stepperAxis_M3.setTargetAbs(stepsToMoveSynchro);

				stepController.moveAsync(stepperSpindle, stepperAxis_M3);
			}
			else
			{
				stepController.moveAsync(stepperSpindle);
			}

			break;
		}
		case ID_AXIS_3:
		{
			//stepsToMove = 0;
			SetEnable(ID_AXIS_3, true, true);
			stepsPerRevolution_M3 = (int)round(configSetup.microsteps_M3 * configSetup.steps360_M3 * configSetup.gearRatio_M3);
			//maxSpeed
			maxSpeed = configIndex_Prime.maxSpd_M3 * (configIndex_Prime.speedPercent_M3 * .01);
			stepperAxis_M3.setMaxSpeed(maxSpeed);
			//accel
			accel = configIndex_Prime.accel_M3;
			stepperAxis_M3.setAcceleration(accel);

			if (degreesOrDivisions == BY_DEGREES) // Degrees
			{
				stepsToMove_M3 = stepsPerRevolution_M3 * (indexSize / 360) * directionAxis;
			}
			else
			{
				stepsToMove_M3 = stepsPerRevolution_M3 / (indexSize)*directionAxis;
			}

			stepperAxis_M3.setTargetAbs(stepsToMove_M3);

			stepController.moveAsync(stepperAxis_M3);
			break;
		}
		case ID_AXIS_4:
		{
			//stepsToMove = 0;
			SetEnable(ID_AXIS_4, true, true);
			stepsPerRevolution_M4 = (int)round(configSetup.microsteps_M4 * configSetup.steps360_M4 * configSetup.gearRatio_M4);
			//maxSpeed
			maxSpeed = configIndex_Prime.maxSpd_M4 * (configIndex_Prime.speedPercent_M4 * .01);
			stepperAxis_M4.setMaxSpeed(maxSpeed);
			//accel
			accel = configIndex_Prime.accel_M4;
			stepperAxis_M4.setAcceleration(accel);

			if (degreesOrDivisions == BY_DEGREES) // Degrees
			{
				stepsToMove_M4 = stepsPerRevolution_M4 * (indexSize / 360) * directionAxis;
			}
			else
			{
				stepsToMove_M4 = stepsPerRevolution_M4 / (indexSize)*directionAxis;
			}

			stepperAxis_M4.setTargetAbs(stepsToMove_M4);
#ifdef DEBUG
			Serial.print("stepsToMove_M4:  ");
			Serial.println(stepsToMove_M4);
#endif // DEBUG
			stepController.moveAsync(stepperAxis_M4);
			break;
		}
	}

	while (stepController.isRunning())
	{

		MilliDelay(100);
#ifdef ESTOP_ENABLED

		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop ");
#endif // DEBUG
				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_INDEX);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif //estop
		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);

			switch (incomingByte)
			{
				case 83: // - S
				{
#ifdef DEBUG
					Serial.print("incomingByte: ");
					Serial.println(incomingByte);
#endif // DEBUG
					stepController.stop();
	#ifdef VERBOSE
					Serial.println("-----------------Stopped---------------------------------");
	#endif // VERBOSE

					stopSteppers = true;
					break;
				}
			}
		}

		//Progress bar
		switch (configIndex_Prime.axisId)
		{
			case ID_SPINDLE:
			{
				currentPosition = stepperSpindle.getPosition();
				ProgressReport(stepsToMove_Spindle, currentPosition);
				break;
			}
			case ID_AXIS_3:
			{
				currentPosition = stepperAxis_M3.getPosition();
				ProgressReport(stepsToMove_M3, currentPosition);
				break;
			}
			case ID_AXIS_4:
			{
				currentPosition = stepperAxis_M4.getPosition();
				ProgressReport(stepsToMove_M4, currentPosition);
				break;
			}
		}



		MilliDelay(10);
	}
#ifdef DEBUG
	Serial.println("End loop");
#endif // DEBUG

	// Update Index flag on Nextion. 
	SerialPrint(pageIndex_va0_Char);
	SerialPrint(nextionEnd);
	SerialPrint(pageIndex_bt3_val_Char);
	SerialPrint(nextionEnd);
	SerialPrint(pageIndex_bt2_val_Char);
	SerialPrint(nextionEnd);
	SerialPrint(pageIndex_bt1_val_Char);
	SerialPrint(nextionEnd);

	// Update pageSync
	SerialPrint("pageSync.va0.val=0");
	SerialPrint(nextionEnd);
	SerialPrint("pageSync.bt1.val=0");
	SerialPrint(nextionEnd);

	// Update pageRec
	SerialPrint("pageRec.va0.val=0");
	SerialPrint(nextionEnd);
	SerialPrint("pageRec.bt1.val=0");
	SerialPrint(nextionEnd);

	endPosition_Spindle = stepperSpindle.getPosition();
	cumulative_Spindle = cumulative_Spindle + stepperSpindle.getPosition();
	SetEnable(ID_SPINDLE, false, true);

	endPosition_M3 = stepperAxis_M3.getPosition();
	cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	SetEnable(ID_AXIS_3, false, true);

	endPosition_M4 = stepperAxis_M4.getPosition();
	cumulative_M4 = cumulative_M4 + stepperAxis_M4.getPosition();
	SetEnable(ID_AXIS_4, false, true);

	if (checkedCount == 2)
	{
		stepperPosition_1 = - stepperSpindle.getPosition();
		stepperPosition_2 = - stepperAxis_M3.getPosition();
	}
	else
	{
		switch (configIndex_Prime.axisId)
		{
		case ID_SPINDLE:
		{
			stepperPosition_1 = - stepperSpindle.getPosition();
			break;
		}
		case ID_AXIS_3:
		{
			stepperPosition_1 = - stepperAxis_M3.getPosition();
			break;
		}
		case ID_AXIS_4:
		{
			stepperPosition_1 = - stepperAxis_M4.getPosition();
			break;
		}
		}
	}
	//stepperPosition_1 = stepper1.getPosition();
	//stepperPosition_2 = stepper2.getPosition();
	//stepperPosition_3 = stepper3.getPosition();
	//stepperPosition_4 = stepper4.getPosition();
	//stepperPosition_5 = stepper5.getPosition();


	// 0 = Change to disabled, 1 = keep enabled
	if (configSetup.keepSteppersEnabled == 0)
	{
		switch (configIndex_Prime.axisId)
		{
		case ID_SPINDLE:
		{
			SerialPrint("pageIndex.bt10.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageIndex.bt10.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		case ID_AXIS_3:
		case ID_AXIS_4:
		{
			SerialPrint("pageIndex.bt11.val=0"); // 0 = disabled
			SerialPrint("\xFF\xFF\xFF");
			SerialPrint("pageIndex.bt11.txt="); // 0 = disabled
			SerialPrint("\x22");
			SerialPrint("Disabled");
			SerialPrint("\x22\xFF\xFF\xFF");
			break;
		}
		}
	}

	SerialPrint("pageIndex.bt0.val=0");
	SerialPrint(nextionEnd);
	SerialPrint("pageIndex.bt1.val=0");
	SerialPrint(nextionEnd);
	SerialPrint("pageIndex.bt2.val=0");
	SerialPrint(nextionEnd);
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}


void IndexFromFile(int direction)
{
//	const char* indexId_Char = "Index ID:";
//	const char* index1_Char = "Index1";
//	const char* index2_Char = "Index2";
//	const char* index3_Char = "Index3";
//	const char* index4_Char = "Index4";
//	const char* index5_Char = "Index5";
//	const char* newIndexSize_Char = "New Index Size: ";
//	const char* indexSizeChar = " Size: ";
//	const char* fileOrFixed_Char = " File or Fixed: ";
//	const char* lineNumber_Char = "Line Number: ";
	const char* pageIndex_t7_Char = "pageIndex.t7.txt=";

	const char* pageIndex_va0_Char = "pageIndex.va0.val=0";
	const char* pageIndex_bt3_Char = "pageIndex.bt3.val=0";
	const char* pageIndex_bt2_Char = "pageIndex.bt2.val=0";
	const char* pageIndex_bt1_Char = "pageIndex.bt1.val=0";
	const char* pageSync_b6_Char = "pageSync.b6.pco=0";
	const char* pageSync_b5_Char = "pageSync.b5.pco=0";

	eStopTriggered = false;
	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	double newIndexSize = 0;
	int lineNumber = 0;
	badFilename = false;

	lineNumber = GetSerialInteger();
	if (lineNumber == 255)
	{
		lineNumber = 0;
	}

	GetFilenameFromSerial();

	newIndexSize = GetIndexDataFromSD(lineNumber);

	switch (configIndex_Prime.indexId)
	{
		case INDEX_1:
		{

			configIndex_1.sizeInUnits = newIndexSize;

			SerialPrint(pageIndex_t7_Char); // Nextion may not get the first packet
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);

			SerialPrint(pageIndex_t7_Char);
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);

			break;
		}
		case INDEX_2:
		{
			configIndex_2.sizeInUnits = newIndexSize;

			SerialPrint(pageIndex_t7_Char);
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);

			SerialPrint(pageIndex_t7_Char);
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);

			break;
		}
		case INDEX_3:
		{
			configIndex_3.sizeInUnits = newIndexSize;

			SerialPrint(pageIndex_t7_Char); // Nextion may not get the first packet
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);

			SerialPrint(pageIndex_t7_Char);
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);

			break;
		}
		case INDEX_4:
		{

			configIndex_4.sizeInUnits = newIndexSize;

			SerialPrint(pageIndex_t7_Char); // Nextion may not get the first packet
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);

			SerialPrint(pageIndex_t7_Char);
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);
			break;
		}
		case INDEX_5:
		{
			configIndex_5.sizeInUnits = newIndexSize;

			SerialPrint(pageIndex_t7_Char); // Nextion may not get the first packet
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);

			SerialPrint(pageIndex_t7_Char);
			SerialWrite(0x22);
			SerialPrint(newIndexSize, 4);
			SerialPrint(nextionQuoteEnd);

			break;
		}
	}

	if (!badFilename)
	{
		Index(direction);
	}
	else
	{
		// Update Index flag on Nextion. 
		SerialPrint(pageIndex_va0_Char);
		SerialPrint(nextionEnd);
		SerialPrint(pageIndex_bt3_Char);
		SerialPrint(nextionEnd);
		SerialPrint(pageIndex_bt2_Char);
		SerialPrint(nextionEnd);
		SerialPrint(pageIndex_bt1_Char);
		SerialPrint(nextionEnd);
		SerialPrint(pageSync_b6_Char);
		SerialPrint(nextionEnd);
		SerialPrint(pageSync_b5_Char);
		SerialPrint(nextionEnd);
	}
}

/// <summary>
/// Index Size
/// </summary>
/// <comment>
/// Converts unit size of index to steps
/// 
/// </comment>
/// <param name="newIndexSize">Unit size of index</param>
/// <returns></returns>
void IndexSize(float newIndexSize, int currentIndex)
{
//	const char* indexId_Char = "Index ID:";
//	const char* index1_Char = "Index1";
//	const char* index2_Char = "Index2";
//	const char* index3_Char = "Index3";
//	const char* index4_Char = "Index4";
//	const char* index5_Char = "Index5";
//	const char* indexSizeChar = " Size:";
	int stepsPerRevolution = (int)round(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);

	switch (currentIndex)
	{
		case INDEX_1:
		{
			configIndex_1.sizeInUnits = newIndexSize;

			// Default: Divisions
			if (configIndex_1.degreeOrDivision == BY_DEGREES) // Degrees
			{
				configIndex_1.sizeInSteps = stepsPerRevolution * (newIndexSize / 360);
			}
			else
			{
				configIndex_1.sizeInSteps = stepsPerRevolution / (newIndexSize);
			}

			EEPROM.put(eePromAddress_Ind_1, configIndex_1);
			break;
		}
		case INDEX_2:
		{
			configIndex_2.sizeInUnits = newIndexSize;

			// Default: Divisions
			if (configIndex_2.degreeOrDivision == BY_DEGREES) // Degrees
			{
				configIndex_2.sizeInSteps = stepsPerRevolution * (newIndexSize / 360);
			}
			else
			{
				configIndex_2.sizeInSteps = stepsPerRevolution / (newIndexSize);
			}

			EEPROM.put(eePromAddress_Ind_2, configIndex_2);
			break;
		}
		case INDEX_3:
		{
			configIndex_3.sizeInUnits = newIndexSize;

			// Default: Divisions
			if (configIndex_3.degreeOrDivision == BY_DEGREES) // Degrees
			{
				configIndex_3.sizeInSteps = stepsPerRevolution * (newIndexSize / 360);
			}
			else
			{
				configIndex_3.sizeInSteps = stepsPerRevolution / (newIndexSize);
			}

			EEPROM.put(eePromAddress_Ind_3, configIndex_3);
			break;
		}
		case INDEX_4:
		{
			configIndex_4.sizeInUnits = newIndexSize;

			// Default: Divisions
			if (configIndex_4.degreeOrDivision == BY_DEGREES) // Degrees
			{
				configIndex_4.sizeInSteps = stepsPerRevolution * (newIndexSize / 360);
			}
			else
			{
				configIndex_4.sizeInSteps = stepsPerRevolution / (newIndexSize);
			}

			EEPROM.put(eePromAddress_Ind_4, configIndex_4);
			break;
		}
		case INDEX_5:
		{
			configIndex_5.sizeInUnits = newIndexSize;

			// Default: Divisions
			if (configIndex_5.degreeOrDivision == BY_DEGREES) // Degrees
			{
				configIndex_5.sizeInSteps = stepsPerRevolution * (newIndexSize / 360);
			}
			else
			{
				configIndex_5.sizeInSteps = stepsPerRevolution / (newIndexSize);
			}

			EEPROM.put(eePromAddress_Ind_5, configIndex_5);
			break;
		}
	}

}

void GetSpindleRetroSteps()
{
	if (configRec.retro_AxisChange > 0)
	{
		if (retroSpindleSteps > fabsl(spindleSteps))
		{
			if (spindleSteps_Next > 0)
			{
				spindleSteps_Next += retroSpindleChangeSteps;
			}
			else
			{
				spindleSteps_Next -= retroSpindleChangeSteps;
			}
		}
		else
		{
			if (spindleSteps_Next < 0)
			{
				spindleSteps_Next -= retroSpindleChangeSteps;
			}
			else
			{
				spindleSteps_Next += retroSpindleChangeSteps;
			}
		}
	}
}


void GetAxisRetroSteps()
{
	if (configRec.retro_AxisChange > 0)
	{
		if (retroAxisSteps > fabsl(axisSteps))
		{
			if (axisSteps_Next > 0)
			{
				axisSteps_Next += retroAxisChangeSteps;
			}
			else
			{
				axisSteps_Next -= retroAxisChangeSteps;
			}

			if (spindleSteps_Next > 0)
			{
				spindleSteps_Next += retroSpindleChangeSteps;
			}
			else
			{
				spindleSteps_Next -= retroSpindleChangeSteps;
			}
		}
		else
		{
			if (axisSteps_Next > 0)
			{
				axisSteps_Next -= retroAxisChangeSteps;
			}
			else
			{
				axisSteps_Next += retroAxisChangeSteps;
			}
		}
	}
}

void GetRetroAxisSteps()
{
	if (configRec.retro_AxisChange != 0)
	{
		if (axisSteps_Next > 0)
		{
			axisSteps_Next += retroAxisSteps;
		}
		else
		{
			axisSteps_Next -= retroAxisSteps;
		}
	}
}

void GetRetroSpindleSteps()
{
	if (configRec.retro_SpindleChange != 0)
	{
		if (spindleSteps_Next > 0)
		{
			spindleSteps_Next += retroSpindleSteps;
		}
		else
		{
			spindleSteps_Next -= retroSpindleSteps;
		}
	}
}

double GetSineEnvelope(int32_t i, int32_t waveCount, int32_t rampInSegments, int32_t rampOutSegments)
{
	double envelope = 1.0;
	Serial.println("GetSineEnvelope.....");
	Serial.print("i: ");
	Serial.println(i);
	Serial.print("waveCount: ");
	Serial.println(waveCount);
	Serial.print("rampInSegments: ");
	Serial.println(rampInSegments);
	Serial.print("rampOutSegments: ");
	Serial.println(rampOutSegments);

	if (rampInSegments > 0 && i <= rampInSegments)
	{
		Serial.println("rampInSegments > 0 && i <= rampInSegments");
		// 0 -> 1 smoothly (half-cosine ramp, avoids a kink at envelope==1)
		envelope = 0.5 * (1.0 - cos(PI * ((double)i / rampInSegments)));
	}
	else if (rampOutSegments > 0 && i > (waveCount - rampOutSegments))
	{
		Serial.println("rampOutSegments > 0 && i > (waveCount - rampOutSegments)");
		int32_t segmentsFromEnd = waveCount - i;
		// 1 -> 0 smoothly
		envelope = 0.5 * (1.0 - cos(PI * ((double)segmentsFromEnd / rampOutSegments)));
	}


	Serial.print("envelope: ");
	Serial.println(envelope);

	return envelope;
}


void Reciprocate(int wavDir)
{
	int32_t currentPosition = 0;
	BeginMethodSettings();
	StepControl stepController;

	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;
	int32_t maxSpeed = 0;
	int32_t accel = 0;
	int32_t waves = 0;
	int32_t speedPercent = 0;
	int32_t spindlePosition = 0;

	float spindleDegrees = 0;
	long steps_Spindle = 0;
	long steps_Axis = 0;

	// ToDo: Verify on all pages
	//if (pageCallerId != PAGE_PROGRAM)
	//{
	cumulative_Spindle = 0;
	cumulative_Z = 0;
	cumulative_X = 0;
	cumulative_M3 = 0;
	cumulative_M4 = 0;
	//}

	// Set MaxSpd and Accel
	switch (configRec.axisId)
	{
		case ID_AXIS_Z:
		{
			stepPin = PIN_AXIS_Z_STEP;
			dirPin = PIN_AXIS_Z_DIR;
			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;
			maxSpeed = configRec.maxSpd_Z * configRec.speedPercent_Z * .01;
			accel = configRec.accel_Z;
			speedPercent = configRec.speedPercent_Z;
			Serial.print("speedPercent: ");
			Serial.println(speedPercent);

			stepperAxis_Z
				.setPullInOutSpeed(pullInSpeed, pullOutSpeed)
				.setMaxSpeed(maxSpeed)
				.setAcceleration(accel)
				.setTargetAbs(0);

			break;
		}
		case ID_AXIS_X:
		{
			stepPin = PIN_AXIS_X_STEP;
			dirPin = PIN_AXIS_X_DIR;
			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			maxSpeed = configRec.maxSpd_X * configRec.speedPercent_X * .01;
			accel = configRec.accel_X;
			speedPercent = configRec.speedPercent_X;

			stepperAxis_X
				.setPullInOutSpeed(pullInSpeed, pullOutSpeed)
				.setMaxSpeed(maxSpeed)
				.setAcceleration(accel)
				.setTargetAbs(0);
			break;
		}
		case ID_AXIS_3:
		{
			stepPin = PIN_AXIS_3_STEP;
			dirPin = PIN_AXIS_3_DIR;
			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			maxSpeed = configRec.maxSpd_M3 * configRec.speedPercent_M3 * .01;
			accel = configRec.accel_M3;
			speedPercent = configRec.speedPercent_M3;

			stepperAxis_M3
				.setPullInOutSpeed(pullInSpeed, pullOutSpeed)
				.setMaxSpeed(maxSpeed)
				.setAcceleration(accel)
				.setTargetAbs(0);
			break;
		}
		case ID_AXIS_4:
		{
			stepPin = PIN_AXIS_4_STEP;
			dirPin = PIN_AXIS_4_DIR;
			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			maxSpeed = configRec.maxSpd_M4 * configRec.speedPercent_M4 * .01;
			accel = configRec.accel_M4;
			speedPercent = configRec.speedPercent_M4;

			stepperAxis_M4
				.setPullInOutSpeed(pullInSpeed, pullOutSpeed)
				.setMaxSpeed(maxSpeed)
				.setAcceleration(accel)
				.setTargetAbs(0);
			break;
		}
	}

	stepperId_1 = ID_SPINDLE;
	stepper1_step = PIN_SPINDLE_STEP;
	stepper1_dir = PIN_SPINDLE_DIR;

	stepperId_2 = configRec.axisId;
	stepper2_step = stepPin;
	stepper2_dir = dirPin;

	// Set limit switches HIGH
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);

	////digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	////digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	// Set speed and acceleration
	stepperSpindle
		.setPullInOutSpeed(1500,500)
		.setMaxSpeed(configRec.maxSpd_Spindle * configRec.speedPercent_Spindle * .01)
		.setAcceleration(configRec.accel_Spindle);

	// Retro Change Steps
	retroSpindleChangeSteps = (configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle) * (configRec.retro_SpindleChange / 360);
	retroSpindleSteps = (configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle) * (configRec.retro_SpindleChange / 360);

	retroAxisSteps = DistanceToSteps_Axis(configRec.retro_AxisChange, configRec.axisId);
	retroAxisChangeSteps = DistanceToSteps_Axis(configRec.retro_AxisChange, configRec.axisId);
#ifdef DEBUG
	Serial.print("retroAxisChangeSteps: ");
	Serial.println(retroAxisChangeSteps);
	Serial.print("configRec.retro_AxisChange: ");
	Serial.println(configRec.retro_AxisChange);
#endif // DEBUG
	switch (configRec.radial_Axial)
	{
		case RADIAL:
		{
			waves = configRec.waves_Radial;
			switch (configRec.style)
			{
				case TRIANGLE_STYLE:
				case SQUARE_STYLE:
				{
					spindleDegrees = configRec.degrees_Radial_Spindle / (configRec.waves_Radial * 2);
					break;
				}
				case SAWTOOTH_STYLE:
				{
					spindleDegrees = configRec.degrees_Radial_Spindle / (configRec.waves_Radial);
					break;
				}
				case SINE_STYLE:
				{
					spindleDegrees = configRec.degrees_Radial_Spindle / (configRec.waves_Radial * SINE_SEGMENTS_PER_WAVE);   // steady advance per segment, total = degrees_Radial_Spindle
					break;
				}
			}
			spindleSteps = round((configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle) * (spindleDegrees / 360) * wavDir);
			axisSteps = (DistanceToSteps_Axis(configRec.amplitude_Radial_Axis, configRec.axisId)) * wavDir;
			break;
		}
		case AXIAL: // Axial
		{
			waves = configRec.waves_Axial;
			spindleSteps = (configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle) * (configRec.amplitude_Axial_Spindle / 360) * wavDir;

			switch (configRec.style)
			{
				case TRIANGLE_STYLE: // Triangle
				case SQUARE_STYLE: // Square
				{
					axisSteps = (DistanceToSteps_Axis(configRec.distance_Axial_Axis, configRec.axisId) / (configRec.waves_Axial * 2)) * wavDir;
					break;
				}
				case SAWTOOTH_STYLE: // Sawtooth
				{
					axisSteps = (DistanceToSteps_Axis(configRec.distance_Axial_Axis, configRec.axisId) / (configRec.waves_Axial)) * wavDir;
					break;
				}
				case SINE_STYLE:
				{
					axisSteps = (DistanceToSteps_Axis(configRec.distance_Axial_Axis, configRec.axisId) / (configRec.waves_Axial * SINE_SEGMENTS_PER_WAVE)) * wavDir;
					break;
				}
			}

			break;
		}
	}
	spindleSteps_Next = spindleSteps;
	axisSteps_Next = axisSteps;
	steps_Spindle = spindleSteps_Next;
	steps_Axis = axisSteps_Next;

	SetEnable(ID_SPINDLE, true, true);
	checkedCount = 2;
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepper3_step = PIN_AXIS_3_STEP;
		stepper3_dir = PIN_AXIS_3_DIR;
		SetEnable(ID_AXIS_3, true, true);
		stepperAxis_M3.setPosition(0);
		stepperAxis_M3
			.setPullInOutSpeed(pullInSpeed, pullOutSpeed)
			.setMaxSpeed((configRec.maxSpd_Spindle * configRec.speedPercent_Spindle * .01))
			.setAcceleration(configRec.accel_Spindle);
		MilliDelay(5);
	}

	// Enable Steppers
	switch (configRec.axisId)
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
	}

	int32_t i_mod_2 = 0;
	int32_t leg = 1;
	int32_t waveCount = waves * 2;

	double sinePhaseStep = (2.0 * PI) / SINE_SEGMENTS_PER_WAVE;
	double sinePhaseStartRad = 0.0;
	double sineOffset = 0.0; // keeps position continuous when growth/shrink changes the amplitude
	double sineAdvancePerSegment = 0.0; // steady advance per segment in fractional steps (spindle in Radial, axis in Axial)
	double sineAdvanceAccum = 0.0;      // exact advance accumulated so far
	long issuedSineAdvance = 0;         // whole steps already issued for the advance
	long issuedAxisSteps = 0;
	long issuedSpindleSteps = 0;

	switch (configRec.style)
	{
		case TRIANGLE_STYLE: // Triangle
		{
			waveCount = waves * 2;
	#ifdef DEBUG
			Serial.print("waveCount: ");
			Serial.print(waveCount);
	#endif // DEBUG
			break;
		}
		case SAWTOOTH_STYLE: // Sawtooth
		{
			waveCount = (waves * 2);// +2;

			// Double the distance
			switch (configRec.radial_Axial)
			{
			case RADIAL: // Radial
			{
				spindleSteps = spindleSteps;
				spindleSteps_Next = spindleSteps;
				break;
			}
			case AXIAL:
			{
				axisSteps = axisSteps;
				axisSteps_Next = axisSteps;
				break;
			}
			}


			break;
		}
		case SQUARE_STYLE: // Square
		{
			waveCount = ((waves * 4));// +4) * 2);
			break;
		}
		case SINE_STYLE:
		{
			waveCount = waves * SINE_SEGMENTS_PER_WAVE;

			// Phase window on the sine cycle, in degrees:
			//   start = sine_PhaseStartDegrees (uint32_t)
			//   stop  = sine_StartPhaseDegrees (float), absolute end phase (may exceed 360 for multiple waves)
			// If stop is not greater than start (or is invalid), sweep the original full waves.
			double startDeg = fmod((double)configRec.sine_PhaseStartDegrees, 360.0);
			//double stopDeg = (double)configRec.sine_StartPhaseDegrees;
			double stopDeg = startDeg;
#ifdef DEBUG
			Serial.print("1. sine startDeg: ");
			Serial.println(startDeg);
			Serial.print("1. sine stopDeg: ");
			Serial.println(stopDeg);
#endif // DEBUG
			if (!(stopDeg > startDeg) || stopDeg > 36000.0)
			{
				stopDeg = startDeg + (360.0 * waves);
			}
			sinePhaseStartRad = startDeg * PI / 180.0;

			// Steady advance per segment kept as a fraction; whole steps are issued by tracking the running total
			if (waveCount > 0)
			{
				if (configRec.radial_Axial == RADIAL)
				{
					sineAdvancePerSegment = ((double)configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle)
						* ((double)configRec.degrees_Radial_Spindle / 360.0) / waveCount * wavDir;
				}
				else
				{
					sineAdvancePerSegment = (double)DistanceToSteps_Axis(configRec.distance_Axial_Axis, configRec.axisId) / waveCount * wavDir;
				}
			}
			if (waveCount > 0)
			{
				// Spread the segments evenly across the start -> stop sweep
				sinePhaseStep = ((stopDeg - startDeg) * PI / 180.0) / waveCount;
			}
#ifdef DEBUG
			Serial.print("2. sine startDeg: ");
			Serial.println(startDeg);
			Serial.print("2. sine stopDeg: ");
			Serial.println(stopDeg);
#endif // DEBUG
			break;
		}
	}


	for (int i = 1; i <= waveCount; i++)
	{
		currentPosition = i;
		ProgressReport(waveCount, currentPosition);
#ifdef DEBUG
		Serial.print("................i:");
		Serial.println(i);
#endif // DEBUG
		switch (configRec.style)
		{
			case TRIANGLE_STYLE: // Triangle
			{
				if (i > 1)
				{
					if (i > 2) // Skip the first wave
					{
						if (i % 2 == 1)
						{
							if (configRec.retro_AxisChange != 0)
							{
								GetRetroAxisSteps();
							}

							if (configRec.retro_SpindleChange != 0)
							{
								GetRetroSpindleSteps();
							}
						}
					}

					// Change direction on each leg
					switch (configRec.radial_Axial)
					{
					case RADIAL: // Radial
					{
						axisSteps_Next *= -1;

						break;
					}
					case AXIAL: // Axial
					{
						spindleSteps_Next *= -1;
						break;
					}
					}
				}

				steps_Spindle = spindleSteps_Next;
				steps_Axis = axisSteps_Next;

				break;
			}

			case SQUARE_STYLE: // Square
			{
				leg = i % 4;
	#ifdef DEBUG
				Serial.print("leg: ");
				Serial.println(leg);
	#endif // DEBUG
				//if (i > 4)
				//{
				switch (leg)
				{
				case 1:
				{
					switch (configRec.radial_Axial)
					{
					case RADIAL: // Radial
					{
						if (i > 4)
						{
							GetRetroAxisSteps();
						}
						steps_Spindle = 0;
						steps_Axis = axisSteps_Next;
						break;
					}
					case AXIAL:
					{
						if (i > 4)
						{
							GetRetroSpindleSteps();
						}
						steps_Spindle = spindleSteps_Next;
						steps_Axis = 0;
						break;
					}
					}
					break;
				}
				case 2:
				{
					switch (configRec.radial_Axial)
					{
					case RADIAL: // Radial
					{
						if (i > 4)
						{
							GetRetroSpindleSteps();
						}
						steps_Spindle = spindleSteps_Next;
						steps_Axis = 0;
						break;
					}
					case AXIAL:
					{
						if (i > 4)
						{
							GetRetroAxisSteps();
						}

						steps_Spindle = 0;
						steps_Axis = axisSteps_Next;

						break;
					}
					}

					break;
				}

				case 3:
				{
					switch (configRec.radial_Axial)
					{
					case RADIAL: // Radial
					{
						//if (i > 1)
						//{
					//		GetRetroAxisSteps();
						//}
						steps_Spindle = 0;
						steps_Axis = -axisSteps_Next;

						break;
					}
					case AXIAL:
					{
						//if (i > 1)
						//{
						//	GetRetroSpindleSteps();
						//}
						steps_Spindle = -spindleSteps_Next;
						steps_Axis = 0;

						break;
					}
					}
					break;
				}

				case 0:
				{
					switch (configRec.radial_Axial)
					{
					case RADIAL: // Radial
					{
						//if (i > 1)
						//{
						//	GetRetroSpindleSteps();
						//}
						steps_Spindle = spindleSteps_Next;
						steps_Axis = 0;

						break;
					}
					case AXIAL:
					{
						//if (i > 1)
						//{
						//	GetRetroAxisSteps();
						//}
						steps_Spindle = 0;
						steps_Axis = axisSteps_Next;

						break;
					}
					}
					break;
				}
				}

				//}
	#ifdef DEBUG
				Serial.print("steps_Spindle: ");
				Serial.println(steps_Spindle);
				Serial.print("steps_Axis: ");
				Serial.println(steps_Axis);
	#endif // DEBUG
				break;
			}

			case SAWTOOTH_STYLE: // Sawtooth
			{
				i_mod_2 = i % 2;
				if (i > 1)
				{
					switch (i_mod_2)
					{
					case 0:
					{
						switch (configRec.radial_Axial)
						{
						case RADIAL: // Radial
						{
							steps_Spindle = 0;
							steps_Axis = -axisSteps_Next;
							MilliDelay(5);
							break;
						}
						case AXIAL:
						{
							steps_Spindle = -spindleSteps_Next;
							steps_Axis = 0;
							break;
						}
						}
	#ifdef DEBUG
						Serial.print("0. steps_Axis:");
						Serial.println(steps_Axis);
	#endif // DEBUG
						break;
					}
					default:
					{
						if (i > 1)
						{
							GetRetroAxisSteps();

							GetRetroSpindleSteps();
						}

						steps_Spindle = spindleSteps_Next;
						steps_Axis = axisSteps_Next;
	#ifdef DEBUG
						Serial.print("2. steps_Axis:");
						Serial.println(steps_Axis);
	#endif // DEBUG
						break;
					}
					}
				}
	#ifdef DEBUG
				Serial.print("steps_Spindle: ");
				Serial.println(steps_Spindle);
				Serial.print("steps_Axis: ");
				Serial.println(steps_Axis);
	#endif // DEBUG
				break;
			}

			case SINE_STYLE:
			{
				double phase = sinePhaseStartRad + (sinePhaseStep * i);
				double idealPos;

				// Growth / shrink: at the start of each wave after the first, apply the retro changes
				// (same helpers as Triangle/Square/Sawtooth). Positive values grow, negative values shrink.
				if (i > SINE_SEGMENTS_PER_WAVE && ((i - 1) % SINE_SEGMENTS_PER_WAVE) == 0)
				{
					// Radial: axis is the sine amplitude, spindle is the steady advance
					// Axial: spindle is the sine amplitude, axis is the steady advance
					double amplitudeBefore = (configRec.radial_Axial == RADIAL) ? (double)axisSteps_Next : (double)spindleSteps_Next;
					long advanceBefore = (configRec.radial_Axial == RADIAL) ? spindleSteps_Next : axisSteps_Next;

					if (configRec.retro_AxisChange != 0)
					{
						GetRetroAxisSteps();
					}

					if (configRec.retro_SpindleChange != 0)
					{
						GetRetroSpindleSteps();
					}

					double amplitudeAfter = (configRec.radial_Axial == RADIAL) ? (double)axisSteps_Next : (double)spindleSteps_Next;
					long advanceAfter = (configRec.radial_Axial == RADIAL) ? spindleSteps_Next : axisSteps_Next;

					// Growth/shrink of the advance changes the fractional per-segment value
					sineAdvancePerSegment += (double)(advanceAfter - advanceBefore);

					// Re-base so the position does not jump when the amplitude changes mid-sweep
					sineOffset += (amplitudeBefore - amplitudeAfter) * (sin(phase) - sin(sinePhaseStartRad));
				}

				switch (configRec.radial_Axial)
				{
					case RADIAL:
					{
						// axis wobbles sinusoidally; spindle advances at steady rate per segment
						// Offset by the start phase so the first segment begins at the current position
						idealPos = sineOffset + (axisSteps_Next * (sin(phase) - sin(sinePhaseStartRad)));
						steps_Axis = lround(idealPos) - issuedAxisSteps;
						issuedAxisSteps += steps_Axis;

						// Track the running total so rounding does not accumulate
						sineAdvanceAccum += sineAdvancePerSegment;
						steps_Spindle = lround(sineAdvanceAccum) - issuedSineAdvance;
						issuedSineAdvance += steps_Spindle;
						break;
					}
					case AXIAL:
					{
						// spindle wobbles sinusoidally; axis advances at steady rate per segment
						idealPos = sineOffset + (spindleSteps_Next * (sin(phase) - sin(sinePhaseStartRad)));
						steps_Spindle = lround(idealPos) - issuedSpindleSteps;
						issuedSpindleSteps += steps_Spindle;

						// Track the running total so rounding does not accumulate
						sineAdvanceAccum += sineAdvancePerSegment;
						steps_Axis = lround(sineAdvanceAccum) - issuedSineAdvance;
						issuedSineAdvance += steps_Axis;
						break;
					}
				}
				break;
			}
		}

		switch (configRec.axisId)
		{
			case ID_AXIS_Z:
			{
				stepperAxis_Z.setTargetRel(steps_Axis);
				break;
			}
			case ID_AXIS_X:
			{
				stepperAxis_X.setTargetRel(steps_Axis);
				break;
			}
			case ID_AXIS_3:
			{
				stepperAxis_M3.setTargetRel(steps_Axis);
				break;
			}
			case ID_AXIS_4:
			{
				stepperAxis_M4.setTargetRel(steps_Axis);
				break;
			}
		}

		stepperSpindle.setTargetRel(steps_Spindle);
#ifdef DEBUG
		Serial.print("spindleSteps_Next: ");
		Serial.println(spindleSteps_Next);

		Serial.print("axisSteps_Next: ");
		Serial.println(axisSteps_Next);
#endif // DEBUG
		if (configRec.style == SQUARE_STYLE && configRec.noLast == 1 && i == (waveCount))
		{
#ifdef DEBUG
			Serial.print("End Loop--------------------------------------: ");
			Serial.println(waveCount);
#endif // DEBUG
			goto endLoop;
		}


		if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
		{
			checkedCount = 3;
			stepperId_3 = ID_AXIS_3;
			stepper3_step = PIN_AXIS_3_STEP;
			stepper3_dir = PIN_AXIS_3_DIR;
			stepperAxis_M3.setPosition(0);
			stepperAxis_M3.setTargetRel(steps_Spindle * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01));
			MilliDelay(5);
#ifdef DEBUG
			Serial.print(">>steps_Spindle:");
			Serial.println(steps_Spindle);
			Serial.print(">>steps_Axis:");
			Serial.println(steps_Axis);
#endif // DEBUG

			switch (configRec.axisId)
			{
				case ID_AXIS_Z:
				{
					stepController.moveAsync(stepperSpindle, stepperAxis_Z, stepperAxis_M3);
					break;
				}
				case ID_AXIS_X:
				{
					stepController.moveAsync(stepperSpindle, stepperAxis_X, stepperAxis_M3);
					break;
				}
				case ID_AXIS_4:
				{
					stepController.moveAsync(stepperSpindle, stepperAxis_M4, stepperAxis_M3);
					break;
				}
			}
		}
		else
		{
			switch (configRec.axisId)
			{
				case ID_AXIS_Z:
				{
					stepController.moveAsync(stepperSpindle, stepperAxis_Z);
					break;
				}
				case ID_AXIS_X:
				{
					stepController.moveAsync(stepperSpindle, stepperAxis_X);
					break;
				}
				case ID_AXIS_3:
				{
					stepController.moveAsync(stepperSpindle, stepperAxis_M3);
					break;
				}
				case ID_AXIS_4:
				{
					stepController.moveAsync(stepperSpindle, stepperAxis_M4);
					break;
				}
			}

		}

		while (stepController.isRunning())
		{

			if (limitPin_Max > 9 && limitPin_Max < 40)
			{
				if ((digitalRead(limitPin_Max) != configSetup.limit_NCorNO))// && axisSteps > 0)
				{
#ifdef DEBUG
					Serial.println("                         limitPin_Max");
#endif // DEBUG
					if (axisSteps > 0)
					{
						stepController.emergencyStop();

						stopSteppers = true;
						limitTriggered = true;
						SetLimitColors(PAGE_REC, DIR_CW);
						goto endLoop;
					}
				}
			}
			if (limitPin_Min > 9 && limitPin_Min < 40)
			{
				if ((digitalRead(limitPin_Min) != configSetup.limit_NCorNO))// && axisSteps < 0)
				{
#ifdef DEBUG
					Serial.println("                          limitPin_Min");
#endif // DEBUG
					if (axisSteps < 0)
					{
						stepController.emergencyStop();

						stopSteppers = true;
						limitTriggered = true;
						SetLimitColors(PAGE_REC, DIR_CCW);
						goto endLoop;
					}
				}
			}
#ifdef ESTOP_ENABLED

			if (configSetup.eStop > 9 && configSetup.eStop < 40)
			{
				if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
				{
#ifdef DEBUG
					Serial.println("                          EStop ");
#endif // DEBUG
					stepController.emergencyStop();

					stopSteppers = true;
					// Disable all motors
					SetEnable(ID_SPINDLE, false, false);
					SetEnable(ID_AXIS_Z, false, false);
					SetEnable(ID_AXIS_X, false, false);
					SetEnable(ID_AXIS_3, false, false);
					SetEnable(ID_AXIS_4, false, false);
					SetEStopColors(PAGE_REC);
					if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
					{
						digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
					}
					return;
				}
			}
#endif // estop
			// Check for Cancel code  
			if (SerialAvailable() > 0)
			{
				incomingByte = SerialRead(serialId);
				switch (incomingByte)
				{
				case 83: // - S   Stop Spindle
				{
					stepController.stop();
					stopSteppers = true;
					goto endLoop;
					break;
				}
				case 99: // - c  Stop Axis
				{
					stepController.stop();
					stopSteppers = true;
					goto endLoop;
					break;
				}
				default:
				{
					break;
				}
				}
			}

			switch (configRec.axisId)
			{
				case ID_AXIS_Z:
				{
					//Serial.printf("%f\t%d\n", stepperSpindle.getPosition()* (TWO_PI / stepsPerRev_Spindle), stepperAxis_Z.getPosition());
					//Serial.printf("%f\t%d\n", stepperSpindle.getPosition(), stepperAxis_Z.getPosition());
					Serial.print("Spindle position: ");
					Serial.print(stepperSpindle.getPosition());
					Serial.print("  Z position: ");
					Serial.println(stepperAxis_Z.getPosition());
					//Serial.print("Spindle radians: ");
					//Serial.println(stepperSpindle.getPosition() * (TWO_PI / stepsPerRev_Spindle));
					//Serial.print("stepsPerRev_Spindle: ");
					//Serial.println( stepsPerRev_Spindle);
					//Serial.print("Z speed: ");
					//Serial.println(stepperAxis_Z.getSpeed());
					break;
				}
				case ID_AXIS_X:
				{
					//Serial.printf("%f\t%d\n", stepperSpindle.getPosition() * (TWO_PI / stepsPerRev_Spindle), stepperAxis_X.getPosition());
					Serial.print("Spindle position: ");
					Serial.print(stepperSpindle.getPosition());
					Serial.print("  X position: ");
					Serial.println(stepperAxis_X.getPosition());
					//Serial.print("X speed: ");
					//Serial.println(stepperAxis_X.getSpeed());
					break;
				}
				case ID_AXIS_3:
				{
					//Serial.printf("%f\t%d\n", stepperSpindle.getPosition()* (TWO_PI / stepsPerRev_Spindle), stepperAxis_M3.getPosition());
					Serial.print("Spindle position: ");
					Serial.print(stepperSpindle.getPosition());
					Serial.print("  M3 position: ");
					Serial.println(stepperAxis_M3.getPosition());
					//Serial.print("M3 speed: ");
					//Serial.println(stepperAxis_M3.getSpeed());
					break;
				}
				case ID_AXIS_4:
				{
					//Serial.printf("%f\t%d\n", stepperSpindle.getPosition()* (TWO_PI / stepsPerRev_Spindle), stepperAxis_M4.getPosition());
					Serial.print("Spindle position: ");
					Serial.print(stepperSpindle.getPosition());
					Serial.print("  M4 position: ");
					Serial.println(stepperAxis_M4.getPosition());
					//Serial.print("M4 speed: ");
					//Serial.println(stepperAxis_M4.getSpeed());
					break;
				}
			}

			MilliDelay(50);
		}



	}

endLoop:
	MilliDelay(50);
	endPosition_Spindle = stepperSpindle.getPosition();
	endPosition_Z = stepperAxis_Z.getPosition();
	endPosition_X = stepperAxis_X.getPosition();
	endPosition_M3 = stepperAxis_M3.getPosition();
	endPosition_M4 = stepperAxis_M4.getPosition();

	cumulative_Spindle = cumulative_Spindle + stepperSpindle.getPosition();
	cumulative_Z = cumulative_Z + stepperAxis_Z.getPosition();
	cumulative_X = cumulative_X + stepperAxis_X.getPosition();
	cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	cumulative_M4 = cumulative_M4 + stepperAxis_M4.getPosition();

#ifdef DEBUG
	Serial.print("stepperSpindle.getPosition(): ");
	Serial.println(stepperSpindle.getPosition());
	Serial.print("stepperAxis_Z.getPosition(): ");
	Serial.println(stepperAxis_Z.getPosition());

	Serial.print("cumulative_Spindle: ");
	Serial.println(cumulative_Spindle);
	Serial.print("cumulative_Z: ");
	Serial.println(cumulative_Z);
#endif // DEBUG

	switch (configRec.axisId)
	{
		case ID_AXIS_Z:
		{
			stepperPosition_2 = endPosition_Z * (-1);
			break;
		}
		case ID_AXIS_X:
		{
			stepperPosition_2 = endPosition_X * (-1);
			break;
		}
		case ID_AXIS_3:
		{
			stepperPosition_2 = endPosition_M3 * (-1);
			break;
		}
		case ID_AXIS_4:
		{
			stepperPosition_2 = endPosition_M4 * (-1);
			break;
		}
	}

	stepperPosition_1 = endPosition_Spindle * (-1);

	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
		stepperPosition_3 = stepperAxis_M3.getPosition() * (-1);
		//stepperPosition_3 = cumulative_M3 * (-1);
	}

#ifdef DEBUG
	Serial.print("stepperPosition_1: ");
	Serial.println(stepperPosition_1);
	Serial.print("stepperPosition_2: ");
	Serial.println(stepperPosition_2);
	Serial.print("stepperPosition_3: ");
	Serial.println(stepperPosition_3);
#endif // DEBUG
	// Update Nextion
	if (!limitTriggered)
	{
		SerialPrint("pageRec.va0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("pageRec.bt1.val=0");
		SerialPrint(nextionEnd);
	}

	MilliDelay(750);
	SerialPrint("pageRec.bt3.val=0");// The first one may be ignored by Nextion, so resend.
	SerialPrint(nextionEnd);
	SerialPrint("pageRec.bt2.val=0");
	SerialPrint(nextionEnd);
	SetEnable(ID_SPINDLE, false, true);
	SetEnable(configRec.axisId, false, true);

	// 0 = Change to disabled, 1 = keep enabled
	if (configSetup.keepSteppersEnabled == 1)
	{
		SerialPrint("pageRec.bt10.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageRec.bt11.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
	}
	else
	{
		SerialPrint("pageRec.bt10.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageRec.bt10.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");

		SerialPrint("pageRec.bt11.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageRec.bt11.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");
	}
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
	MilliDelay(250);
}


///<summary>
/// BeginMethod
/// </summary>
/// <comment>
/// Common begin method settings
/// </comment>
void BeginMethodSettings()
{
	Serial.println("Enter BeginMethodSettings");
	endPosition_Spindle = 0;
	endPosition_Z = 0;
	endPosition_X = 0;
	endPosition_M3 = 0;
	endPosition_M4 = 0;

	stepperAxis_Z.setPosition(0);
	stepperAxis_X.setPosition(0);
	stepperAxis_M3.setPosition(0);
	stepperAxis_M4.setPosition(0);
	stepperSpindle.setPosition(0);

	stepperPosition_1 = 0;
	stepperPosition_2 = 0;
	stepperPosition_3 = 0;
	stepperPosition_4 = 0;
	stepperPosition_5 = 0;


	stepPin = 0;
	dirPin = 0;
	startPositionAbs_Axis = 0;
	limitTriggered = false;
	eStopTriggered = false;

	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, LOW);  // Enable
		uint8_t auxState = digitalRead(configSetup.auxillaryPin);
#ifdef DEBUG


		Serial.print("auxState: ");
		Serial.println(auxState);
#endif // DEBUG
	}
#ifdef DEBUG
	Serial.print("AuxPin #: ");
	Serial.println(configSetup.auxillaryPin);
#endif // DEBUG
	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);
	////cumulative_Spindle = 0;
	////cumulative_Z = 0;
	////cumulative_X = 0;
	////cumulative_M3 = 0;
	////cumulative_M4 = 0;

	Serial.println("...................End BeginMethodSettings");
}

/// <summary>
/// Sync
/// </summary>
/// <comment>
/// </comment>
/// <param name="directionSpindle">Counterclockwise: -1, Clockwise: 1</param>
/// <param name = "directionAxis">Counterclockwise: -1, Clockwise : 1< /param>
/// <returns></returns>
void Sync_Org(int directionSpindle, int directionAxis)
{
	Serial.println(" Call BeginMethodSettings");
	BeginMethodSettings();
	Serial.println(" End BeginMethodSettings");
	int32_t currentPosition = 0;

//	const char* axisId_Char = "Axis ID:";
//	const char* spindle_Char = "Spindle: ";
//	const char* axis_Char = "Axis: ";
//	const char* targetSteps_Char = "Target Steps:";
//	const char* revolutions_Char = "Revolutions:";
//	const char* distance_Char = "Distance:";
	const char* pageSync_bt3_pco_Char = "pageSync.bt3.pco=0";
	const char* pageSync_bt3_val_Char = "pageSync.bt3.val=0";
	const char* pageSync_va0_val_Char = "pageSync.va0.val=0";
	const char* pageSync_bt1_val_Char = "pageSync.bt1.val=0";
	const char* pageSync_bt2_val_Char = "pageSync.bt2.val=0";

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	stepPin = 0;
	dirPin = 0;
	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;
	int32_t maxSpeed = 0;
	int32_t accel = 0;
	long axisSteps = 0;

	cumulative_Spindle = 0;
	cumulative_Z = 0;
	cumulative_X = 0;
	cumulative_M3 = 0;
	cumulative_M4 = 0;

	switch (configSync.axisId)
	{
		case ID_AXIS_Z:
		{
			stepPin = PIN_AXIS_Z_STEP;
			dirPin = PIN_AXIS_Z_DIR;
			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;
			maxSpeed = configSync.maxSpd_Z * configSync.speedPercent_Z * .01;
			accel = configSync.accel_Z;
			axisSteps = DistanceToSteps_Axis(configSync.distance, configSync.axisId) * directionAxis;
			SetEnable(ID_AXIS_Z, true, true);
			break;
		}
		case ID_AXIS_X:
		{
			stepPin = PIN_AXIS_X_STEP;
			dirPin = PIN_AXIS_X_DIR;
			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			maxSpeed = configSync.maxSpd_X * configSync.speedPercent_X * .01;
			accel = configSync.accel_X;
			axisSteps = DistanceToSteps_Axis(configSync.distance, configSync.axisId) * directionAxis;
			SetEnable(ID_AXIS_X, true, true);
			break;
		}
		case ID_AXIS_3:
		{
			stepPin = PIN_AXIS_3_STEP;
			dirPin = PIN_AXIS_3_DIR;
			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			maxSpeed = configSync.maxSpd_M3 * configSync.speedPercent_M3 * .01;
			accel = configSync.accel_M3;
			switch (configSetup.radialOrLinear_M3)
			{
				case RADIAL_M3:
				{
					axisSteps = DistanceToSteps_M3Radial(configSync.distance) * directionAxis;
					break;
				}
				case LINEAR_M3:
				{
					axisSteps = DistanceToSteps_M3Linear(configSync.distance) * directionAxis;// * (-1);
					break;
				}
			}

			SetEnable(ID_AXIS_3, true, true);
			break;
		}
		case ID_AXIS_4:
		{
			stepPin = PIN_AXIS_4_STEP;
			dirPin = PIN_AXIS_4_DIR;
			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			maxSpeed = configSync.maxSpd_M4 * configSync.speedPercent_M4 * .01;
			accel = configSync.accel_M4;
			switch (configSetup.radialOrLinear_M4)
			{
				case RADIAL_M3:
				{
					axisSteps = DistanceToSteps_M4Radial(configSync.distance) * directionAxis;
					break;
				}
				case LINEAR_M3:
				{
					axisSteps = DistanceToSteps_M4Linear(configSync.distance) * directionAxis;// *(-1);
					break;
				}
			}

			SetEnable(ID_AXIS_4, true, true);
			break;
		}
	}


	// Set limit switches HIGH
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);


	////digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	////digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	StepControl stepController;
	Stepper stepper_Axis(stepPin, dirPin);

	stepperId_1 = ID_SPINDLE;
	stepper1_step = PIN_SPINDLE_STEP;
	stepper1_dir = PIN_SPINDLE_DIR;

	stepperId_2 = configSync.axisId;
	stepper2_step = stepPin;
	stepper2_dir = dirPin;

	float targetSteps_Spindle = 0;
	float revolutions = configSync.startPitch;
	if (configSync.spindle_RevolutionsOrDegrees == 1)
	{
		revolutions = configSync.startPitch / 360 ;
	}
	targetSteps_Spindle = RevolutionsToSteps(revolutions, directionSpindle, ID_SPINDLE);
	stepperSpindle.setPosition(0);
	stepperSpindle
		.setMaxSpeed(configSync.maxSpd_Spindle * configSync.speedPercent_Spindle * .01)
		.setAcceleration(configSync.accel_Spindle);

	stepperSpindle.setTargetAbs(targetSteps_Spindle);

	switch (configSync.axisId)
	{
		case ID_AXIS_Z:
		{
			stepperAxis_Z.setPosition(0);
			stepperAxis_Z
				.setMaxSpeed(maxSpeed)
				.setAcceleration(accel);

			stepperAxis_Z.setTargetAbs(axisSteps);
			break;
		}
		case ID_AXIS_X:
		{
			stepperAxis_X.setPosition(0);
			stepperAxis_X
				.setMaxSpeed(maxSpeed)
				.setAcceleration(accel);

			stepperAxis_X.setTargetAbs(axisSteps);
			break;
		}
		case ID_AXIS_3:
		{
			stepperAxis_M3.setPosition(0);
			stepperAxis_M3
				.setMaxSpeed(maxSpeed)
				.setAcceleration(accel);

			stepperAxis_M3.setTargetAbs(axisSteps);
			
			break;
		}
		case ID_AXIS_4:
		{
			stepperAxis_M4.setPosition(0);
			stepperAxis_M4
				.setMaxSpeed(maxSpeed)
				.setAcceleration(accel);

			stepperAxis_M4.setTargetAbs(axisSteps);
			break;
		}
	}
	Serial.print("AxisSteps: ");
	Serial.println(axisSteps);

	SetEnable(ID_SPINDLE, true, true);
	SetEnable(configSync.axisId, true, true);

	checkedCount = 2;
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepper3_step = PIN_AXIS_3_STEP;
		stepper3_dir = PIN_AXIS_3_DIR;

		SetEnable(ID_AXIS_3, true, true);
		stepperAxis_M3.setPosition(0);
		stepperAxis_M3
			.setMaxSpeed((configSync.maxSpd_Spindle * configSync.speedPercent_Spindle * .01))
			.setAcceleration(configSync.accel_Spindle)
			.setTargetAbs(targetSteps_Spindle * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01));
		MilliDelay(5);


		switch (configSync.axisId)
		{
			case ID_AXIS_Z:
			{
				stepController.moveAsync(stepperSpindle, stepperAxis_Z, stepperAxis_M3);
				break;
			}
			case ID_AXIS_X:
			{
				stepController.moveAsync(stepperSpindle, stepperAxis_X, stepperAxis_M3);
				break;
			}
			case ID_AXIS_4:
			{
				stepController.moveAsync(stepperSpindle, stepperAxis_M4, stepperAxis_M3);
				break;
			}
		}

	}
	else
	{
		switch (configSync.axisId)
		{
			case ID_AXIS_Z:
			{
				stepController.moveAsync(stepperSpindle, stepperAxis_Z);
				break;
			}
			case ID_AXIS_X:
			{
				stepController.moveAsync(stepperSpindle, stepperAxis_X);
				break;
			}
			case ID_AXIS_3:
			{
				stepController.moveAsync(stepperSpindle, stepperAxis_M3);
				break;
			}
			case ID_AXIS_4:
			{
				stepController.moveAsync(stepperSpindle, stepperAxis_M4);
				break;
			}
		}
	}

	while (stepController.isRunning())
	{
		if (limitPin_Max > 9 && limitPin_Max < 40)
		{
			if ((digitalRead(limitPin_Max) != configSetup.limit_NCorNO))// && axisSteps > 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Max");
#endif // Debug
				if (axisSteps > 0)
				{
					stepController.emergencyStop();
					stopSteppers = true;
					SetLimitColors(PAGE_SYNC, DIR_CW);
					goto endLoop;
				}
			}
		}
		if (limitPin_Min > 9 && limitPin_Min < 40)
		{
			if ((digitalRead(limitPin_Min) != configSetup.limit_NCorNO))// && axisSteps < 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Min");
#endif // Debug
				if (axisSteps < 0)
				{
					stepController.emergencyStop();

					stopSteppers = true;
					SetLimitColors(PAGE_SYNC, DIR_CCW);
					goto endLoop;
				}
			}
		}

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop");
#endif // Debug
				stepController.emergencyStop();

				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_SYNC);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif // estop

////#ifdef VERBOSE
////		endPosition_Spindle = stepperSpindle.getPosition();
////
////		endPosition_Z = stepperAxis_Z.getPosition();
////		endPosition_X = stepperAxis_Z.getPosition();
////		endPosition_M3 = stepperAxis_M3.getPosition();
////		endPosition_M4 = stepperAxis_M4.getPosition();
////#endif // VERBOSE

		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
				case 83: // - S
				{
					stepController.stop();
					stopSteppers = true;
					break;
				}
			}
		}

		MilliDelay(100);
		currentPosition = stepperSpindle.getPosition();
		ProgressReport(targetSteps_Spindle, currentPosition);
		//Serial.print("Axis Position: ");
		//switch (configSync.axisId)
		//{
		//	case ID_AXIS_Z:
		//	{
		//		Serial.println(stepperAxis_Z.getPosition());
		//		break;
		//	}
		//	case ID_AXIS_X:
		//	{
		//		Serial.println(stepperAxis_X.getPosition());
		//		break;
		//	}
		//	case ID_AXIS_3:
		//	{
		//		Serial.println(stepperAxis_M3.getPosition());
		//		break;
		//	}
		//	case ID_AXIS_4:
		//	{
		//		Serial.println(stepperAxis_M4.getPosition());
		//		break;
		//	}
		//}

	}

endLoop:


	endPosition_Spindle = stepperSpindle.getPosition();
	endPosition_Z = stepperAxis_Z.getPosition();
	endPosition_X = stepperAxis_X.getPosition();
	endPosition_M3 = stepperAxis_M3.getPosition();
	endPosition_M4 = stepperAxis_M4.getPosition();



	switch (configSync.axisId)
	{
		case ID_AXIS_X:
		{
			stepperPosition_2 = stepperAxis_X.getPosition() * (-1);
			SerialPrint(pageSync_bt3_pco_Char);
			SerialPrint(nextionEnd);

			SerialPrint(pageSync_bt3_val_Char);// The first one may be ignored by Nextion, so resend.
			SerialPrint(nextionEnd);
			if (!limitTriggered)
			{
				SerialPrint(pageSync_va0_val_Char);
				SerialPrint(nextionEnd);
				SerialPrint(pageSync_bt1_val_Char);
				SerialPrint(nextionEnd);
			}
			SerialPrint(pageSync_bt2_val_Char);
			SerialPrint(nextionEnd);

			SetEnable(ID_AXIS_X, false, true);
			break;
		}
		case ID_AXIS_Z:
		{
			stepperPosition_2 = stepperAxis_Z.getPosition() * (-1);
			SerialPrint(pageSync_bt3_pco_Char);
			SerialPrint(nextionEnd);

			SerialPrint(pageSync_bt3_val_Char);
			SerialPrint(nextionEnd);
			SerialPrint(pageSync_bt2_val_Char);
			SerialPrint(nextionEnd);

			if (!limitTriggered)
			{
				SerialPrint(pageSync_va0_val_Char);
				SerialPrint(nextionEnd);
				SerialPrint(pageSync_bt1_val_Char);
				SerialPrint(nextionEnd);
			}

			SetEnable(ID_AXIS_Z, false, true);
			break;
		}
		case ID_AXIS_3:
		{
			stepperPosition_2 = stepperAxis_M3.getPosition() * (-1);
			SerialPrint(pageSync_bt3_pco_Char);
			SerialPrint(nextionEnd);

			SerialPrint(pageSync_bt3_val_Char);
			SerialPrint(nextionEnd);
			SerialPrint(pageSync_bt2_val_Char);
			SerialPrint(nextionEnd);
			if (!limitTriggered)
			{
				SerialPrint(pageSync_va0_val_Char);
				SerialPrint(nextionEnd);
				SerialPrint(pageSync_bt1_val_Char);
				SerialPrint(nextionEnd);
			}

			SetEnable(ID_AXIS_3, false, true);
			break;
		}
		case ID_AXIS_4:
		{
			stepperPosition_2 = stepperAxis_M4.getPosition() * (-1);
			SerialPrint(pageSync_bt3_pco_Char);
			SerialPrint(nextionEnd);

			SerialPrint(pageSync_bt3_val_Char);
			SerialPrint(nextionEnd);
			SerialPrint(pageSync_bt2_val_Char);
			SerialPrint(nextionEnd);
			if (!limitTriggered)
			{
				SerialPrint(pageSync_va0_val_Char);
				SerialPrint(nextionEnd);
				SerialPrint(pageSync_bt1_val_Char);
				SerialPrint(nextionEnd);
			}

			SetEnable(ID_AXIS_4, false, true);
			break;
		}
	}

	stepperPosition_1 = stepperSpindle.getPosition() * (-1);
#ifdef DEBUG
	Serial.print("stepperPosition_1: ");
	Serial.println(stepperPosition_1);
#endif // DEBUG
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
		stepperPosition_3 = stepperAxis_M3.getPosition() * (-1);
#ifdef DEBUG
		Serial.print("stepperPosition_3: ");
		Serial.println(stepperPosition_3);
#endif // DEBUG
		cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	}

	cumulative_Spindle = cumulative_Spindle + stepperSpindle.getPosition();
	cumulative_Z = cumulative_Z + stepperAxis_Z.getPosition();
	cumulative_X = cumulative_X + stepperAxis_X.getPosition();
	cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	cumulative_M4 = cumulative_M4 + stepperAxis_M4.getPosition();

	SetEnable(ID_SPINDLE, false, true);

	//if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	//{
	//	SetEnable(ID_AXIS_3, false, true);
	//	stepperPosition_3 = stepperAxis_M3.getPosition() * (-1);
	//	cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	//}

	// ToDo: check short distance
	////// Short distance for Spindle and synchro M3
	////stepsPerRev_Spindle = configSetup.gearRatio_Spindle * configSetup.microsteps_Spindle * configSetup.steps360_Spindle;
	////stepperPosition_1 = stepperSpindle.getPosition() % stepsPerRev_Spindle * (-1);

	////stepsPerRev_M3 = configSetup.gearRatio_AxisM3 * configSetup.microsteps_Axis_M3 * configSetup.steps360_Axis_M3;
	////stepperPosition_3 = stepperAxis_M3.getPosition() % stepsPerRev_M3 * (-1);

	// 0 = Change to disabled, 1 = keep enabled
	if (configSetup.keepSteppersEnabled == 1)
	{
		SerialPrint("pageSync.bt10.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageSync.bt11.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
	}
	else
	{
		SerialPrint("pageSync.bt10.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageSync.bt10.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");

		SerialPrint("pageSync.bt11.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageSync.bt11.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");
	}
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
		uint8_t auxState = digitalRead(configSetup.auxillaryPin);
#ifdef DEBUG
		Serial.print("auxState: ");
		Serial.println(auxState);
#endif // DEBUG
	}
}

struct PitchFeeder
{
	// Inputs, set by Sync() before the move starts
	float totalSpindleSteps;                   // spindle steps for the whole move (absolute value)
	float startAxisStepsPerSpindleStep;        // axis/spindle step ratio at the start of the move
	float endAxisStepsPerSpindleStep;          // axis/spindle step ratio at the end of the move
	float spindleMaxSpeed;                     // steps/s
	float spindleAcceleration;                 // steps/s^2
	float spindleDirectionSign;                // +1 or -1
	float axisDirectionSign;                   // +1 or -1
	bool  m3Synchronized = false;              // M3 is a third member of the group
	float m3StepsPerSpindleStep = 0;           // signed ratio of M3 steps to spindle steps
	int   segmentCount = 1;                    // number of chords the curve is split into

	// Progress, updated as segments are added
	int   segmentsAdded = 0;
	float previousSpindleSteps = 0;            // spindle position at the end of the last segment
	float previousAxisSteps = 0;               // axis position at the end of the last segment

	// Axis position (steps) that goes with a spindle position (steps), for a linear change of ratio
	float axisStepsAtSpindleStep(float spindleSteps) const
	{
		float fraction = spindleSteps / totalSpindleSteps;
		return totalSpindleSteps * (startAxisStepsPerSpindleStep * fraction
			+ 0.5f * (endAxisStepsPerSpindleStep - startAxisStepsPerSpindleStep) * fraction * fraction);
	}

	// Planned spindle speed at a spindle position: trapezoid, planned at 90% of the acceleration
	float spindleSpeedAtSpindleStep(float spindleSteps) const
	{
		float plannedAcceleration = 0.9f * spindleAcceleration;
		float speedFromStart = sqrtf(2 * plannedAcceleration * spindleSteps);
		float speedToEnd = sqrtf(2 * plannedAcceleration * (totalSpindleSteps - spindleSteps));
		return fminf(spindleMaxSpeed, fminf(speedFromStart, speedToEnd));
	}

	bool allSegmentsAdded() const { return segmentsAdded >= segmentCount; }

	errorCode addNextSegment(advanced::GroupPath& path)
	{
		int   segmentIndex = segmentsAdded + 1;
		bool  isLastSegment = (segmentIndex == segmentCount);
		float endSpindleSteps = totalSpindleSteps * segmentIndex / segmentCount;
		float endAxisSteps = axisStepsAtSpindleStep(endSpindleSteps);

		float spindleStepsInSegment = endSpindleSteps - previousSpindleSteps;
		float axisStepsInSegment = endAxisSteps - previousAxisSteps;
		float m3StepsInSegment = m3Synchronized ? spindleStepsInSegment * m3StepsPerSpindleStep : 0.0f;

		float segmentLength = sqrtf(spindleStepsInSegment * spindleStepsInSegment
			+ axisStepsInSegment * axisStepsInSegment
			+ m3StepsInSegment * m3StepsInSegment);
		float pathSpeedPerSpindleSpeed = segmentLength / spindleStepsInSegment;

		float spindleSpeedAtStart = spindleSpeedAtSpindleStep(previousSpindleSteps);
		float spindleSpeedAtEnd = spindleSpeedAtSpindleStep(endSpindleSteps);

		advanced::PathMove move{
			segmentLength,                                                             // length
			fmaxf(spindleSpeedAtStart, spindleSpeedAtEnd) * pathSpeedPerSpindleSpeed,  // cruise speed
			isLastSegment ? 0.0f : spindleSpeedAtEnd * pathSpeedPerSpindleSpeed,       // speed at target
			spindleAcceleration * pathSpeedPerSpindleSpeed                             // acceleration
		};

		int32_t targets[3] = {
			(int32_t)lroundf(spindleDirectionSign * endSpindleSteps),
			(int32_t)lroundf(axisDirectionSign * endAxisSteps),
			(int32_t)lroundf(spindleDirectionSign * endSpindleSteps * m3StepsPerSpindleStep)
		};

		errorCode code = path.add(targets, m3Synchronized ? 3 : 2, move);
		if (!isError(code))   // warnings are accepted
		{
			segmentsAdded = segmentIndex;
			previousSpindleSteps = endSpindleSteps;
			previousAxisSteps = endAxisSteps;
		}
		return code;
	}
};

void Sync(int directionSpindle, int directionAxis)
{
	Serial.println(" Call BeginMethodSettings");
	BeginMethodSettings();
	Serial.println(" End BeginMethodSettings");
	int32_t currentPosition = 0;

	const char* pageSync_bt3_pco_Char = "pageSync.bt3.pco=0";
	const char* pageSync_bt3_val_Char = "pageSync.bt3.val=0";
	const char* pageSync_va0_val_Char = "pageSync.va0.val=0";
	const char* pageSync_bt1_val_Char = "pageSync.bt1.val=0";
	const char* pageSync_bt2_val_Char = "pageSync.bt2.val=0";

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	stepPin = 0;
	dirPin = 0;
	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;
	int32_t maxSpeed = 0;
	int32_t accel = 0;
	long axisSteps = 0;

	cumulative_Spindle = 0;
	cumulative_Z = 0;
	cumulative_X = 0;
	cumulative_M3 = 0;
	cumulative_M4 = 0;

	switch (configSync.axisId)
	{
	case ID_AXIS_Z:
	{
		stepPin = PIN_AXIS_Z_STEP;
		dirPin = PIN_AXIS_Z_DIR;
		limitPin_Max = configSetup.limit_Max_Z;
		limitPin_Min = configSetup.limit_Min_Z;
		maxSpeed = configSync.maxSpd_Z * configSync.speedPercent_Z * .01;
		accel = configSync.accel_Z;
		axisSteps = DistanceToSteps_Axis(configSync.distance, configSync.axisId) * directionAxis;
		SetEnable(ID_AXIS_Z, true, true);
		break;
	}
	case ID_AXIS_X:
	{
		stepPin = PIN_AXIS_X_STEP;
		dirPin = PIN_AXIS_X_DIR;
		limitPin_Max = configSetup.limit_Max_X;
		limitPin_Min = configSetup.limit_Min_X;
		maxSpeed = configSync.maxSpd_X * configSync.speedPercent_X * .01;
		accel = configSync.accel_X;
		axisSteps = DistanceToSteps_Axis(configSync.distance, configSync.axisId) * directionAxis;
		SetEnable(ID_AXIS_X, true, true);
		break;
	}
	case ID_AXIS_3:
	{
		stepPin = PIN_AXIS_3_STEP;
		dirPin = PIN_AXIS_3_DIR;
		limitPin_Max = configSetup.limit_Max_M3;
		limitPin_Min = configSetup.limit_Min_M3;
		maxSpeed = configSync.maxSpd_M3 * configSync.speedPercent_M3 * .01;
		accel = configSync.accel_M3;
		switch (configSetup.radialOrLinear_M3)
		{
		case RADIAL_M3:
		{
			axisSteps = DistanceToSteps_M3Radial(configSync.distance) * directionAxis;
			break;
		}
		case LINEAR_M3:
		{
			axisSteps = DistanceToSteps_M3Linear(configSync.distance) * directionAxis;
			break;
		}
		}

		SetEnable(ID_AXIS_3, true, true);
		break;
	}
	case ID_AXIS_4:
	{
		stepPin = PIN_AXIS_4_STEP;
		dirPin = PIN_AXIS_4_DIR;
		limitPin_Max = configSetup.limit_Max_M4;
		limitPin_Min = configSetup.limit_Min_M4;
		maxSpeed = configSync.maxSpd_M4 * configSync.speedPercent_M4 * .01;
		accel = configSync.accel_M4;
		switch (configSetup.radialOrLinear_M4)
		{
		case RADIAL_M3:
		{
			axisSteps = DistanceToSteps_M4Radial(configSync.distance) * directionAxis;
			break;
		}
		case LINEAR_M3:
		{
			axisSteps = DistanceToSteps_M4Linear(configSync.distance) * directionAxis;
			break;
		}
		}

		SetEnable(ID_AXIS_4, true, true);
		break;
	}
	}

	stepperId_1 = ID_SPINDLE;
	stepper1_step = PIN_SPINDLE_STEP;
	stepper1_dir = PIN_SPINDLE_DIR;

	stepperId_2 = configSync.axisId;
	stepper2_step = stepPin;
	stepper2_dir = dirPin;

	// Spindle: revolutions or degrees, as in the original
	float revolutions = configSync.revolutions_Spindle;
	if (configSync.spindle_RevolutionsOrDegrees == 1)
	{
		revolutions = configSync.revolutions_Spindle / 360;
	}
	float targetSteps_Spindle = RevolutionsToSteps(revolutions, directionSpindle, ID_SPINDLE);

	bool useM3 = (configMain.synchro_M3_Spindle == 1 && configSync.axisId != ID_AXIS_3);
	checkedCount = useM3 ? 3 : 2;

	SetEnable(ID_SPINDLE, true, true);
	SetEnable(configSync.axisId, true, true);
	if (useM3) SetEnable(ID_AXIS_3, true, true);

	{
		Stepper* ax = nullptr;
		switch (configSync.axisId)
		{
		case ID_AXIS_Z: ax = &stepperAxis_Z; break;
		case ID_AXIS_X: ax = &stepperAxis_X; break;
		case ID_AXIS_3: ax = &stepperAxis_M3; break;
		case ID_AXIS_4: ax = &stepperAxis_M4; break;
		}

		PitchFeeder f;
		f.totalSpindleSteps = fabsf(targetSteps_Spindle);
		f.spindleDirectionSign = targetSteps_Spindle < 0 ? -1.f : 1.f;
		f.axisDirectionSign = directionAxis < 0 ? -1.f : 1.f;
		f.spindleMaxSpeed = configSync.maxSpd_Spindle * configSync.speedPercent_Spindle * .01f;
		f.spindleAcceleration = fmaxf(1.0f, (float)configSync.accel_Spindle);

		// Start and End give only the shape of the pitch change (their ratio).
		// Distance and spindle revolutions fix the average, so the travel is exactly Distance.
		float wStart = fabsf(configSync.startPitch);
		float wEnd = fabsf(configSync.endPitch);
		if (wStart + wEnd <= 0.0f) { wStart = 1.0f; wEnd = 1.0f; }   // nothing entered: constant pitch

		float avgRatio = (f.totalSpindleSteps >= 1.0f) ? fabsf((float)axisSteps) / f.totalSpindleSteps : 0.0f;
		f.startAxisStepsPerSpindleStep = 2.0f * avgRatio * wStart / (wStart + wEnd);
		f.endAxisStepsPerSpindleStep = 2.0f * avgRatio * wEnd / (wStart + wEnd);

		Serial.print("AxisSteps: ");
		Serial.println(axisSteps);
		Serial.print("startAxisStepsPerSpindleStep: ");
		Serial.println(f.startAxisStepsPerSpindleStep);
		Serial.print("endAxisStepsPerSpindleStep: ");
		Serial.println(f.endAxisStepsPerSpindleStep);

		// Let the axis keep up at the faster end of the pitch
		float rMax = fmaxf(fmaxf(f.startAxisStepsPerSpindleStep, f.endAxisStepsPerSpindleStep), 0.001f);
		f.spindleMaxSpeed = fminf(f.spindleMaxSpeed, maxSpeed / rMax);
		f.spindleAcceleration = fminf(f.spindleAcceleration, accel / rMax);

		f.m3Synchronized = useM3;
		f.m3StepsPerSpindleStep = useM3 ? (float)(synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01)) : 0.0f;

		bool failed = false, cancelled = false;

		if (f.totalSpindleSteps >= 1.0f && f.spindleMaxSpeed > 0.0f)
		{
			stepperSpindle.setPositionCounter(0);
			ax->setPositionCounter(0);
			stepperSpindle.setMaxSpeed(f.spindleMaxSpeed).setAcceleration(f.spindleAcceleration);
			ax->setMaxSpeed(maxSpeed).setAcceleration(accel);

			StepperGroup grp{ stepperSpindle, *ax };
			if (useM3)
			{
				float m3Ratio = fabsf(f.m3StepsPerSpindleStep);
				stepperAxis_M3.setPositionCounter(0);
				stepperAxis_M3.setMaxSpeed(f.spindleMaxSpeed * m3Ratio * 1.05f + 1)
					.setAcceleration(f.spindleAcceleration * m3Ratio * 1.05f + 1);
				grp.add(stepperAxis_M3);
			}
			advanced::GroupPath path(grp);

			f.segmentCount = constrain((int)((f.totalSpindleSteps / f.spindleMaxSpeed) / 0.025f), 4, 400);   // about 25 ms per chord

			uint32_t lastReport = 0;

			// Prime the two slots of the path
			while (!f.allSegmentsAdded() && path.room() > 0 && !failed) failed = isError(f.addNextSegment(path));

			while (!failed && !cancelled && path.movesDone() < (uint32_t)f.segmentCount)
			{
				// Keep one move waiting
				while (!f.allSegmentsAdded() && path.room() > 0 && !failed) failed = isError(f.addNextSegment(path));

				if (limitPin_Max > 9 && limitPin_Max < 40)
				{
					if (digitalRead(limitPin_Max) != configSetup.limit_NCorNO && axisSteps > 0)
					{
						grp.emergencyStop();
						stopSteppers = true;
						SetLimitColors(PAGE_SYNC, DIR_CW);
						goto endLoop;
					}
				}
				if (limitPin_Min > 9 && limitPin_Min < 40)
				{
					if (digitalRead(limitPin_Min) != configSetup.limit_NCorNO && axisSteps < 0)
					{
						grp.emergencyStop();
						stopSteppers = true;
						SetLimitColors(PAGE_SYNC, DIR_CCW);
						goto endLoop;
					}
				}
#ifdef ESTOP_ENABLED
				if (configSetup.eStop > 9 && configSetup.eStop < 40)
				{
					if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
					{
						grp.emergencyStop();
						stopSteppers = true;
						SetEnable(ID_SPINDLE, false, false);
						SetEnable(ID_AXIS_Z, false, false);
						SetEnable(ID_AXIS_X, false, false);
						SetEnable(ID_AXIS_3, false, false);
						SetEnable(ID_AXIS_4, false, false);
						SetEStopColors(PAGE_SYNC);
						if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
						{
							digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
						}
						return;
					}
				}
#endif // ESTOP_ENABLED

				// Check for Cancel code
				if (SerialAvailable() >= 0)
				{
					incomingByte = SerialRead(serialId);
					if (incomingByte == 83)   // 'S'
					{
						grp.stop();           // blocks until standstill, gives the path up
						stopSteppers = true;
						cancelled = true;
					}
				}

				if (millis() - lastReport >= 100)
				{
					lastReport = millis();
					currentPosition = stepperSpindle.getPosition();
					ProgressReport(targetSteps_Spindle, currentPosition);
				}
			}

			if (failed) { grp.emergencyStop(); stopSteppers = true; }
			while (grp.isMoving()) {}   // let the last move finish before reading end positions
		}
	}
endLoop:

	endPosition_Spindle = stepperSpindle.getPosition();
	endPosition_Z = stepperAxis_Z.getPosition();
	endPosition_X = stepperAxis_X.getPosition();
	endPosition_M3 = stepperAxis_M3.getPosition();
	endPosition_M4 = stepperAxis_M4.getPosition();

	switch (configSync.axisId)
	{
	case ID_AXIS_X:
	{
		stepperPosition_2 = stepperAxis_X.getPosition() * (-1);
		SerialPrint(pageSync_bt3_pco_Char);
		SerialPrint(nextionEnd);

		SerialPrint(pageSync_bt3_val_Char);// The first one may be ignored by Nextion, so resend.
		SerialPrint(nextionEnd);
		if (!limitTriggered)
		{
			SerialPrint(pageSync_va0_val_Char);
			SerialPrint(nextionEnd);
			SerialPrint(pageSync_bt1_val_Char);
			SerialPrint(nextionEnd);
		}
		SerialPrint(pageSync_bt2_val_Char);
		SerialPrint(nextionEnd);

		SetEnable(ID_AXIS_X, false, true);
		break;
	}
	case ID_AXIS_Z:
	{
		stepperPosition_2 = stepperAxis_Z.getPosition() * (-1);
		SerialPrint(pageSync_bt3_pco_Char);
		SerialPrint(nextionEnd);

		SerialPrint(pageSync_bt3_val_Char);
		SerialPrint(nextionEnd);
		SerialPrint(pageSync_bt2_val_Char);
		SerialPrint(nextionEnd);

		if (!limitTriggered)
		{
			SerialPrint(pageSync_va0_val_Char);
			SerialPrint(nextionEnd);
			SerialPrint(pageSync_bt1_val_Char);
			SerialPrint(nextionEnd);
		}

		SetEnable(ID_AXIS_Z, false, true);
		break;
	}
	case ID_AXIS_3:
	{
		stepperPosition_2 = stepperAxis_M3.getPosition() * (-1);
		SerialPrint(pageSync_bt3_pco_Char);
		SerialPrint(nextionEnd);

		SerialPrint(pageSync_bt3_val_Char);
		SerialPrint(nextionEnd);
		SerialPrint(pageSync_bt2_val_Char);
		SerialPrint(nextionEnd);
		if (!limitTriggered)
		{
			SerialPrint(pageSync_va0_val_Char);
			SerialPrint(nextionEnd);
			SerialPrint(pageSync_bt1_val_Char);
			SerialPrint(nextionEnd);
		}

		SetEnable(ID_AXIS_3, false, true);
		break;
	}
	case ID_AXIS_4:
	{
		stepperPosition_2 = stepperAxis_M4.getPosition() * (-1);
		SerialPrint(pageSync_bt3_pco_Char);
		SerialPrint(nextionEnd);

		SerialPrint(pageSync_bt3_val_Char);
		SerialPrint(nextionEnd);
		SerialPrint(pageSync_bt2_val_Char);
		SerialPrint(nextionEnd);
		if (!limitTriggered)
		{
			SerialPrint(pageSync_va0_val_Char);
			SerialPrint(nextionEnd);
			SerialPrint(pageSync_bt1_val_Char);
			SerialPrint(nextionEnd);
		}

		SetEnable(ID_AXIS_4, false, true);
		break;
	}
	}

	stepperPosition_1 = stepperSpindle.getPosition() * (-1);
#ifdef DEBUG
	Serial.print("stepperPosition_1: ");
	Serial.println(stepperPosition_1);
	Serial.print("stepperPosition_2: ");
	Serial.println(stepperPosition_2);
#endif // DEBUG
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
		stepperPosition_3 = stepperAxis_M3.getPosition() * (-1);
#ifdef DEBUG
		Serial.print("stepperPosition_3: ");
		Serial.println(stepperPosition_3);
#endif // DEBUG
		cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	}

	cumulative_Spindle = cumulative_Spindle + stepperSpindle.getPosition();
	cumulative_Z = cumulative_Z + stepperAxis_Z.getPosition();
	cumulative_X = cumulative_X + stepperAxis_X.getPosition();
	cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	cumulative_M4 = cumulative_M4 + stepperAxis_M4.getPosition();

	SetEnable(ID_SPINDLE, false, true);

	// 0 = Change to disabled, 1 = keep enabled
	if (configSetup.keepSteppersEnabled == 1)
	{
		SerialPrint("pageSync.bt10.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageSync.bt11.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
	}
	else
	{
		SerialPrint("pageSync.bt10.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageSync.bt10.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");

		SerialPrint("pageSync.bt11.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageSync.bt11.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");
	}
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
		uint8_t auxState = digitalRead(configSetup.auxillaryPin);
#ifdef DEBUG
		Serial.print("auxState: ");
		Serial.println(auxState);
#endif // DEBUG
	}
}

/// <summary>
/// StopGreekKey
/// </summary>
/// <comment>
/// </comment>
/// <returns>true or false</returns>
bool StopGreekKey()
{
	bool retVal = false;
	if (SerialAvailable() >= 0)
	{
		incomingByte = SerialRead(serialId);
		switch (incomingByte)
		{
			case 83: // - S
			{
				retVal = true;
				SetEnable(ID_SPINDLE, false, true);
				switch (configGreekKey.axisId)
				{
					case ID_AXIS_Z: // Z Axis
					{
						SetEnable(ID_AXIS_X, false, true);
					}
					case ID_AXIS_X: // X Axis
					{
						SetEnable(ID_AXIS_X, false, true);
					}
					case ID_AXIS_3: // M3 Axis
					{
						SetEnable(ID_AXIS_3, false, true);
					}
					case ID_AXIS_4: // M4 Axis
					{
						SetEnable(ID_AXIS_4, false, true);
					}
				}
				break;
			}
		}
	}

	return retVal;
}

/// <summary>
/// GreekKey_Pattern_4a
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void GreekKey_Pattern_4a()
{
	int32_t currentPosition = 0;
	bool stopAll = false;

	int totalSpindleSegments = 8;
	limitTriggered = false;
	eStopTriggered = false;

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);
	if (configGreekKey.radialOrAxial_Pattern == AXIAL)
	{
		totalSpindleSegments = 4;
	}
	GreekKeyPattern_Initial(totalSpindleSegments);

	for (uint32_t i = 1; i <= configGreekKey.patternCount_Pattern;i++)// / 2; i++)
	{
		if (eStopTriggered || limitTriggered)
		{
			Serial.println("GreekKey 4a eStop or limit triggered.......................");
			return;
		}
		SerialPrint("t200.txt=");
		SerialWrite(0x22);
		SerialPrint(i);
		SerialPrint(nextionQuoteEnd);
		switch (configGreekKey.radialOrAxial_Pattern)
		{
			case RADIAL: // Axis Left CCW
			{
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CW, true); //1 
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //2
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //3
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //4
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //5
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //6
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CW, true); // 7
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 4, reverseDirection * DIR_CW); //8
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 8, reverseDirection * DIR_CCW); //9
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //10
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CW); //11
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //12
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //13
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); // 14
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CW); //15
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //16
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 4, reverseDirection * DIR_CW); //17
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 8, reverseDirection * DIR_CCW); //18
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				break;
			}
			case AXIAL: // Spindle Up CCW
			{
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CW); //1
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //2
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //3
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //4
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //5
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //6
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CW); //7
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 4, reverseDirection * DIR_CW, true); //7
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 8, reverseDirection * DIR_CCW, true); //9
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //10
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CW, true); //11
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //12
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //13
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //14
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CW, true); //15
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //16
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 4, reverseDirection * DIR_CW, true); //17
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 8, reverseDirection * DIR_CCW, true); //18
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				break;
			}
		}

		MilliDelay(100);
		currentPosition = i;
		ProgressReport(configGreekKey.patternCount_Pattern, currentPosition);
	}

EndLoop:

	GreekKeyPattern_End();

	return;
}

/// <summary>
/// GreekKey_Pattern_4b
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void GreekKey_Pattern_4b()
{
	int32_t currentPosition = 0;
	bool stopAll = false;
	int totalSpindleSegments = 13;
	limitTriggered = false;

	eStopTriggered = false;

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	if (configGreekKey.radialOrAxial_Pattern == AXIAL)
	{
		totalSpindleSegments = 4;
	}

	GreekKeyPattern_Initial(totalSpindleSegments);

	for (uint32_t i = 1; i <= configGreekKey.patternCount_Pattern; i++)
	{
		if (eStopTriggered || limitTriggered)
		{
#ifdef DEBUG
			Serial.println("GreekKey 4b eStop or limit triggered.......................");
#endif // DEBUG
			return;
		}
		SerialPrint("t200.txt=");
		SerialWrite(0x22);
		SerialPrint(i);
		SerialPrint(nextionQuoteEnd);
		switch (configGreekKey.radialOrAxial_Pattern)
		{
			case RADIAL: // Axis Left CCW
			{
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //1-U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CW, true); //2-L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //3 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //4 R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //5 D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //6 R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //7 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); // 8 L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //9 D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //10 L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //11 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //12 R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 6, reverseDirection * DIR_CW); //13 D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 4, reverseDirection * DIR_CW, true); //14 L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 7, reverseDirection * DIR_CCW); //15 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //16 R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //17 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //18 L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //19 D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //20
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //21
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //22
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //23
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //24
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //25
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CW, true); //26
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 5, reverseDirection * DIR_CW); //27
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 6, reverseDirection * DIR_CCW); //28
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 4, reverseDirection * DIR_CCW, true); //29
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 7, reverseDirection * DIR_CW); //30
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 7, reverseDirection * DIR_CCW); //31
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				break;
			}
			case AXIAL: // Spindle Up CCW
			{
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //1-U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CW); //2-L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //3 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //4 R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //5 D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //6 R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //7 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); // 8 L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //9 D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //10 L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //11 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //12 R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 6, reverseDirection * DIR_CW, true); //13 D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 4, reverseDirection * DIR_CW); //14 L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 7, reverseDirection * DIR_CCW, true); //15 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //16 R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //17 U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //18 L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //19 D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //20
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;

				}
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //21
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //22
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //23
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //24
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //25
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CW); //26
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 5, reverseDirection * DIR_CW, true); //27
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 6, reverseDirection * DIR_CCW, true); //28
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 4, reverseDirection * DIR_CCW); //29
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 7, reverseDirection * DIR_CW, true); //30
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 7, reverseDirection * DIR_CCW, true); //31
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				break;
			}
		}

		MilliDelay(100);
		currentPosition = i;
		ProgressReport(configGreekKey.patternCount_Pattern, currentPosition);
	}

EndLoop:

	GreekKeyPattern_End();

	return;
}

/// <summary>
/// GreekKey_Pattern_3a
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void GreekKey_Pattern_3a()
{
	int32_t currentPosition = 0;
	bool stopAll = false;
	int totalSpindleSegments = 4;
	limitTriggered = false;
	eStopTriggered = false;

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	if (configGreekKey.radialOrAxial_Pattern == AXIAL)
	{
		totalSpindleSegments = 3;
	}

	GreekKeyPattern_Initial(totalSpindleSegments);

	for (uint32_t i = 1; i <= configGreekKey.patternCount_Pattern; i++)
	{
		if (eStopTriggered || limitTriggered)
		{
#ifdef DEBUG
			Serial.println("GreekKey 3a eStop or limit triggered.......................");
#endif // DEBUG
			return;
		}

		SerialPrint("t200.txt=");
		SerialWrite(0x22);
		SerialPrint(i);
		SerialPrint(nextionQuoteEnd);
		switch (configGreekKey.radialOrAxial_Pattern)
		{
			case RADIAL: // Axis Left CCW
			{
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CW, true); //1
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //2
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //3
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //4
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //5
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //6
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //7
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //8
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				break;
			}
			case AXIAL: // Spindle Up CCW
			{
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CW); //1
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //2
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //3
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //4
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //5
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //6
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //7
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //8
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;

				}

				break;
			}
		}

		MilliDelay(100);
		currentPosition = i;
		ProgressReport(configGreekKey.patternCount_Pattern, currentPosition);
	}

EndLoop:
	GreekKeyPattern_End();

	return;
}

/// <summary>
/// GreekKey_Pattern_3b
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void GreekKey_Pattern_3b()
{
	int32_t currentPosition = 0;
	bool stopAll = false;
	int totalSpindleSegments = 8;
	limitTriggered = false;
	eStopTriggered = false;

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	if (configGreekKey.radialOrAxial_Pattern == AXIAL)
	{
		totalSpindleSegments = 3;
	}
	GreekKeyPattern_Initial(totalSpindleSegments);

	for (uint32_t i = 1; i <= configGreekKey.patternCount_Pattern; i++)
	{
		if (eStopTriggered || limitTriggered)
		{
#ifdef DEBUG
			Serial.println("GreekKey 3b eStop or limit triggered.......................");
#endif // DEBUG
			return;
		}
		SerialPrint("t200.txt=");
		SerialWrite(0x22);
		SerialPrint(i);
		SerialPrint(nextionQuoteEnd);
		switch (configGreekKey.radialOrAxial_Pattern)
		{
			case RADIAL: // Axis Left CCW
			{
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CW, true); //1  3R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //2 3U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //3 2L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //4 1D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //5 1R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //6 1D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //7 2L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 5, reverseDirection * DIR_CCW); //8 5U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CW, true); //9 2R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //10 1D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //11 1L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //12 1D
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CW, true); //13 2R
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //14 3U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //15 3L
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //16 1U
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				break;
			}
			case AXIAL: // Spindle Up CCW
			{

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CW); //1
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
	
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //2
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //3
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //4
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //5
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //6
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //7
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 5, reverseDirection * DIR_CCW, true); //8
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CW); //9
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //10
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //11
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //12
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CW); //13
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //14
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //15
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //16
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				break;
			}
		}

		MilliDelay(100);
		currentPosition = i;
		ProgressReport(configGreekKey.patternCount_Pattern, currentPosition);
	}

EndLoop:

	GreekKeyPattern_End();
	return;
}

/// <summary>
/// GreekKey_Pattern_2a
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void GreekKey_Pattern_2a()
{
	//ToDo Verify stop
	int32_t currentPosition = 0;
	bool stopAll = false;
	int totalSpindleSegments = 3;
	limitTriggered = false;
	eStopTriggered = false;

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);
	if (configGreekKey.radialOrAxial_Pattern == AXIAL)
	{
		totalSpindleSegments = 2;
	}

	GreekKeyPattern_Initial(totalSpindleSegments);

	for (uint32_t i = 1; i <= configGreekKey.patternCount_Pattern; i++)
	{
		if (eStopTriggered || limitTriggered)
		{
#ifdef DEBUG
			Serial.println("GreekKey 2a eStop or limit triggered.......................");
#endif // DEBUG
			return;
		}
		SerialPrint("t200.txt=");
		SerialWrite(0x22);
		SerialPrint(i);
		SerialPrint(nextionQuoteEnd);

		switch (configGreekKey.radialOrAxial_Pattern)
		{
			case RADIAL: // Axis Left CCW
			{
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CW, true); //1
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //2

				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //3

				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //4

				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //5

				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //6

				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				break;
			}
			case AXIAL: // Spindle Up CCW
			{
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CW); //1
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;

				}
			
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //2
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;

				}
				Serial.println("DIR_CCW ");
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //3
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;

				}
			
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //4
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;

				}
				Serial.println("DIR_CCW ");
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //5
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;

				}
			
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //6
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				break;
			}
		}

		MilliDelay(100);
		currentPosition = i;
		ProgressReport(configGreekKey.patternCount_Pattern, currentPosition);
	}

EndLoop:

	GreekKeyPattern_End();
	return;
}

/// <summary>
/// GreekKey_Pattern_2b
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void GreekKey_Pattern_2b()
{
	int32_t currentPosition = 0;
	bool stopAll = false;
	int totalSpindleSegments = 6;
	limitTriggered = false;
	eStopTriggered = false;

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	if (configGreekKey.radialOrAxial_Pattern == AXIAL)
	{
		totalSpindleSegments = 2;
	}

	GreekKeyPattern_Initial(totalSpindleSegments);

	for (uint32_t i = 1; i <= configGreekKey.patternCount_Pattern; i++)
	{
		if (eStopTriggered || limitTriggered)
		{
#ifdef DEBUG
			Serial.println("GreekKey 2b eStop or limit triggered.......................");
#endif // DEBUG
			return;
		}

		SerialPrint("t200.txt=");
		SerialWrite(0x22);
		SerialPrint(i);
		SerialPrint(nextionQuoteEnd);
		switch (configGreekKey.radialOrAxial_Pattern)
		{
			case RADIAL: // Axis Left CCW
			{
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //0a
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //0b
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CW, true); //1
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //2
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //3
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //4
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //5
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 3, reverseDirection * DIR_CCW); //6
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); // 7
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;	
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //8
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //9
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;			
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //10
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //11
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //12
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;		
				}

				break;
			}
			case AXIAL: // Spindle Up CCW
			{
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //0a
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //0b
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //1
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //2
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //3
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); //4
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CCW); //5
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 3, reverseDirection * DIR_CCW, true); //6
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //7
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CW, true); // 8
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 1, reverseDirection * DIR_CW); //9
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 2, reverseDirection * DIR_CCW, true); //10
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}

				stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, 2, reverseDirection * DIR_CCW); //11
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				
				stopAll = GreekKey_Move_Axis(axisShortLegSteps, 1, reverseDirection * DIR_CCW, true); //12
				if (StopGreekKey() || stopAll)
				{
					goto EndLoop;
				}
				break;
			}
		}

		MilliDelay(100);
		currentPosition = i;
		ProgressReport(configGreekKey.patternCount_Pattern, currentPosition);
	} // End For

EndLoop:

	GreekKeyPattern_End();
	return;
}

/// <summary>
/// GreekKeyPattern_Initial
/// </summary>
/// <comment>
/// </comment>
/// <param name="segmentCount">Segment count</param>
/// <returns></returns>
void GreekKeyPattern_Initial(int segmentCount)
{
#ifdef VERBOSE
	Serial.println("Enter GreekKeyPattern_Initial");
#endif // VERBOSE
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, LOW);  // Enable
	}
	// Reset end positions
	endPosition_Spindle = 0;
	endPosition_Axis = 0;
	endPosition_M3 = 0;

	cumulative_Spindle = 0;
	cumulative_Axis = 0;
	cumulative_M3 = 0;
	cumulative_M4 = 0;
	cumulative_Z = 0;
	cumulative_X = 0;

	// Set spindle segment steps
	float revolutions_Spindle = configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle;
	spindleShortLegSteps = (int)round((revolutions_Spindle) / (configGreekKey.countPatternPer360_Pattern) / segmentCount);
#ifdef DEBUG
	Serial.print("revolutions_Spindle: ");
	Serial.println(revolutions_Spindle);
	Serial.print("configGreekKey.countPatternPer360_Pattern: ");
	Serial.println(configGreekKey.countPatternPer360_Pattern);
	Serial.print("segmentCount: ");
	Serial.println(segmentCount);
	Serial.print("spindleShortLegSteps: ");
	Serial.println(spindleShortLegSteps);
#endif // DEBUG
	// Set axis segment steps
	float distance_Axis = 0;
	switch (configGreekKey.axisId)
	{
		case ID_AXIS_Z: // Z Axis
		{
			distance_Axis = configGreekKey.segmentLength_Pattern / configSetup.distancePerRev_Z;
			axisShortLegSteps = (int)round(distance_Axis * configSetup.steps360_Z * configSetup.microsteps_Z);
			break;
		}
		case ID_AXIS_X: // X Axis
		{
			if (configSetup.xAltX == 0)
			{
				distance_Axis = configGreekKey.segmentLength_Pattern / configSetup.distancePerRev_X;
				axisShortLegSteps = (int)round(distance_Axis * configSetup.steps360_X * configSetup.microsteps_X);
			}
			else
			{
				distance_Axis = configGreekKey.segmentLength_Pattern / configSetup.distancePerRev_XAlt;
				axisShortLegSteps = (int)round(distance_Axis * configSetup.steps360_XAlt * configSetup.microsteps_XAlt);
			}

			break;
		}
		case ID_AXIS_3: // M3 Axis
		{
			distance_Axis = configGreekKey.segmentLength_Pattern;// / configSetup.distancePerRev_AxisB;

			switch (configSetup.radialOrLinear_M3)
			{
				case RADIAL_M3: // Radial
				{
					axisShortLegSteps = DistanceToSteps_M3Radial(distance_Axis);
					break;
				}
				case LINEAR_M3: // Linear
				{
					axisShortLegSteps = DistanceToSteps_M3Linear(distance_Axis);
					break;
				}
			}

			break;
		}
		case ID_AXIS_4: // M4 Axis
		{
			distance_Axis = configGreekKey.segmentLength_Pattern;

			switch (configSetup.radialOrLinear_M4)
			{
				case RADIAL_M4: // Radial
				{
					axisShortLegSteps = DistanceToSteps_M4Radial(distance_Axis);
					break;
				}
				case LINEAR_M4: // Linear
				{
					axisShortLegSteps = DistanceToSteps_M4Linear(distance_Axis);

					break;
				}
			}
			break;
		}
	}
}

/// <summary>
/// GreekKeyPattern_End
/// </summary>
/// <comment>
/// </comment>
/// <param name=""></param>
/// <returns></returns>
void GreekKeyPattern_End()
{
#ifdef VERBOSE
	Serial.print("limitTriggered: ");
#endif // VERBOSE

	if(limitTriggered || eStopTriggered)
	{ 
#ifdef DEBUG
		Serial.print(limitTriggered);
		Serial.print("  ");
		Serial.println(eStopTriggered);
#endif // DEBUG
	}
	else
	{
#ifdef DEBUG
		Serial.print(limitTriggered);
		Serial.print("  ");
		Serial.println(eStopTriggered);
#endif // DEBUG
		SerialPrint("pageGrk.va0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("pageGrk.bt1.val=0");
		SerialPrint(nextionEnd);
	}
	SerialPrint("pageGrk.bt3.val=0");
	SerialPrint(nextionEnd);
	SerialPrint("pageGrk.bt2.val=0");
	SerialPrint(nextionEnd);


	degrees_Spindle = StepsToDegrees(endPosition_Spindle, ID_SPINDLE);
	switch (configGreekKey.axisId)
	{
		case ID_AXIS_Z: // Z Axis
		{
			distance_Axis = StepsToDistance_Axis(endPosition_Axis, ID_AXIS_Z);
			SetEnable(ID_AXIS_Z, false, true);
			break;
		}
		case ID_AXIS_X: // X Axis
		{
			distance_Axis = StepsToDistance_Axis(endPosition_Axis, ID_AXIS_X);
			SetEnable(ID_AXIS_X, false, true);
			break;
		}
		case ID_AXIS_3: // M3 Axis
		{
			distance_Axis = StepsToDistance_Axis(endPosition_Axis, ID_AXIS_3);
			SetEnable(ID_AXIS_3, false, true);
			break;
		}
		case ID_AXIS_4: // M4 Axis
		{
			distance_Axis = StepsToDistance_Axis(endPosition_Axis, ID_AXIS_4);
			SetEnable(ID_AXIS_4, false, true);
			break;
		}
	}
	startPositionAbs_Axis = 0;
	stepperPosition_1 = endPosition_Spindle * (-1);
	stepperPosition_2 = endPosition_Axis * (-1);
	stepperPosition_3 = endPosition_M3 * (-1);

	SetEnable(ID_SPINDLE, false, true);
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}

/// <summary>
/// GreekKey_Move_Axis
/// </summary>
/// <comment>
/// Selects axis to move
/// </comment>
/// <param name="shortLegLength">Segment(leg) length</param>
/// <param name="multiplier">Number of segments</param>
/// <param name="direction">Direction to move</param>
/// <returns></returns>
bool GreekKey_Move_Axis(float segmentSteps, float multiplier, int direction, bool updatePosition)
{
	bool retVal = false;
	String axisName = "";
	stepPin = 0;
	dirPin = 0;
	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;
	int maxSpeed = 0;
	int accel = 0;
	int speedPercentage = 0;
	int actualSpeed = 0;
	int currentAxis = configGreekKey.axisId;
	limitTriggered = false;
#ifdef VERBOSE
	Serial.println("Enter GreekKey_Move_Axis.......................");
	Serial.print("segmentSteps: ");
	Serial.println(segmentSteps);
	Serial.print("multiplier: ");
	Serial.println(multiplier);
	Serial.print("TargetSteps: ");
	Serial.println(multiplier * segmentSteps);
	Serial.println("=======================");
#endif // VERBOSE

	// When updatePosition is false, the cutter is moved in or out of the workpiece and the distance is not accumulated.
	if (!updatePosition)
	{
		switch (configGreekKey.axisId)
		{
			case ID_AXIS_Z:
			{
				currentAxis = ID_AXIS_X;
				break;
			}
			case ID_AXIS_X:
			{
				currentAxis = ID_AXIS_Z;
				break;
			}
			case ID_AXIS_3: // Assumes the toolpath is on the outside of the workpiece generally moving in Z axis
			{
				currentAxis = ID_AXIS_X;
				break;
			}
			case ID_AXIS_4: // Assumes the toolpath is on the outside of the workpiece generally moving in Z axis
			{
				currentAxis = ID_AXIS_X;
				break;
			}
		}
	}

	switch (currentAxis)
	{
		case ID_AXIS_Z:
		{
			axisName = "Z";
			stepPin = PIN_AXIS_Z_STEP;
			dirPin = PIN_AXIS_Z_DIR;
			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;
			//digitalWrite(configSetup.limit_Max_Z, HIGH);
			//digitalWrite(configSetup.limit_Min_Z, HIGH);
			SetEnable(ID_AXIS_Z, true, true);
			maxSpeed = configGreekKey.maxSpd_Z;
			accel = configGreekKey.accel_Z;
			speedPercentage = configGreekKey.speedPercent_Z;
			break;
		}
		case ID_AXIS_X:
		{
			axisName = "X";
			stepPin = PIN_AXIS_X_STEP;
			dirPin = PIN_AXIS_X_DIR;
			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			//digitalWrite(configSetup.limit_Max_X, HIGH);
			//digitalWrite(configSetup.limit_Min_X, HIGH);
			SetEnable(ID_AXIS_X, true, true);
			maxSpeed = configGreekKey.maxSpd_X;
			accel = configGreekKey.accel_X;
			speedPercentage = configGreekKey.speedPercent_X;
			break;
		}
		case ID_AXIS_3:
		{
			axisName = "M3";
			stepPin = PIN_AXIS_3_STEP;
			dirPin = PIN_AXIS_3_DIR;
			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			//digitalWrite(configSetup.limit_Max_M3, HIGH);
			//digitalWrite(configSetup.limit_Min_M3, HIGH);
			SetEnable(ID_AXIS_3, true, true);
			maxSpeed = configGreekKey.maxSpd_M3;
			accel = configGreekKey.accel_M3;
			speedPercentage = configGreekKey.speedPercent_M3;
			break;
		}
		case ID_AXIS_4:
		{
			axisName = "M4";
			stepPin = PIN_AXIS_4_STEP;
			dirPin = PIN_AXIS_4_DIR;
			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			//digitalWrite(configSetup.limit_Max_M4, HIGH);
			//digitalWrite(configSetup.limit_Min_M4, HIGH);
			SetEnable(ID_AXIS_4, true, true);
			maxSpeed = configGreekKey.maxSpd_M4;

			accel = configGreekKey.accel_M4;
			speedPercentage = configGreekKey.speedPercent_M4;
			break;
		}
	}

	stepperId_2 = configGreekKey.axisId;
	stepper2_step = stepPin;
	stepper2_dir = dirPin;

	// Set limit switches HIGH
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);

	////digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	////digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	actualSpeed = maxSpeed * speedPercentage * .01;
	StepControl stepControllerAxis;
	Stepper stepperAxis(stepPin, dirPin);
	float targetSteps = (segmentSteps * multiplier * direction);
	targetSteps = round(targetSteps);

	checkedCount = 2;
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepper3_step = PIN_AXIS_3_STEP;
		stepper3_dir = PIN_AXIS_3_DIR;
	}

	stepperAxis
		.setMaxSpeed(actualSpeed)
		.setAcceleration(accel)
		.setTargetRel(targetSteps);

	stepperAxis.setPosition(0);

	stepControllerAxis.moveAsync(stepperAxis);
	while (stepControllerAxis.isRunning())
	{
		if (limitPin_Max > 9 && limitPin_Max < 40)
		{
			if ((digitalRead(limitPin_Max) != configSetup.limit_NCorNO))// && axisSteps > 0)
			{
#ifdef DEBUG
				Serial.println("          limitPin_Max");
#endif // DEBUG

				if (targetSteps > 0)
				{
					stepControllerAxis.emergencyStop();
					stopSteppers = true;
					SetEnable(ID_SPINDLE, false, true);
					SetEnable(ID_AXIS_Z, false, true);
					SetEnable(ID_AXIS_X, false, true);
					SetEnable(ID_AXIS_3, false, true);
					SetEnable(ID_AXIS_4, false, true);
					SetLimitColors(PAGE_GRK, DIR_CW);
					if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
					{
						digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
					}

					return true;
				}
			}
		}
		if (limitPin_Min > 9 && limitPin_Min < 40)
		{
			if ((digitalRead(limitPin_Min) != configSetup.limit_NCorNO))// && axisSteps < 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Min");
#endif // DEBUG

				if (targetSteps < 0)
				{
					stepControllerAxis.emergencyStop();
					stopSteppers = true;
					SetEnable(ID_SPINDLE, false, true);
					SetEnable(ID_AXIS_Z, false, true);
					SetEnable(ID_AXIS_X, false, true);
					SetEnable(ID_AXIS_3, false, true);
					SetEnable(ID_AXIS_4, false, true);
					SetLimitColors(PAGE_GRK, DIR_CCW);
					if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
					{
						digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
					}

					return true;
				}
			}
		}

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("  GreekKey_Move                        EStop ");
#endif // DEBUG
				stepControllerAxis.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_GRK);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return true;
			}
		}
#endif // estop
		if (StopGreekKey())
		{
#ifdef VERBOSE
			Serial.println("StopGreekKey() is true:");
#endif // VERBOSE

			currentSpeed = stepControllerAxis.getCurrentSpeed();
#ifdef VERBOSE
			Serial.print("currentSpeed: ");
			Serial.println(currentSpeed);
#endif // VERBOSE
			if (currentSpeed < MIN_SPEED)
			{
				stepControllerAxis.emergencyStop();
			}
			else
			{
				stepControllerAxis.stop();
			}

			// Disable all motors
			switch (configGreekKey.axisId)
			{
			case ID_AXIS_Z:
			{
				SetEnable(ID_AXIS_Z, false, true);
			}
			case ID_AXIS_X:
			{
				SetEnable(ID_AXIS_X, false, true);
			}
			case ID_AXIS_3:
			{
				SetEnable(ID_AXIS_3, false, true);
			}
			case ID_AXIS_4:
			{
				SetEnable(ID_AXIS_4, false, true);
			}
			}

			retVal = true;
			goto EndLoops;
			break;
		}
		else
		{
			//Serial.println("StopGreekKey() is false:");
		}

	}

EndLoops:

	if (updatePosition)
	{
		// Update position only for R(ight) and L(eft), not O(ut) or I(n).
		endPosition_Axis = endPosition_Axis + stepperAxis.getPosition();
		cumulative_Axis = cumulative_Axis + stepperAxis.getPosition();
	}
#ifdef DEBUG
	Serial.print("Axis position: ");
	Serial.println(stepperAxis.getPosition());
#endif // DEBUG
	return retVal;
}

/// <summary>
/// GreekKey_Angular_AxisAndSpindle
/// </summary>
/// <comment>
/// </comment>
/// <param name="shortLegLength">Segment(leg) length</param>
/// <param name="multiplier">Number of segments</param>
/// <param name="direction">Direction to move</param>
/// <returns>True if stop button touched otherwise false</returns>
bool GreekKey_Angular_AxisAndSpindle_Org(
	float shortLegLength_Axis, 
	float multiplier_Axis, 
	float shortLegLength_Spindle, 
	float multiplier_Spindle)
{
	int stepPin_Axis = PIN_AXIS_Z_STEP;
	int dirPin_Axis = PIN_AXIS_Z_DIR;
	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;

	int maxSpd_Axis = 0;
	int accel_Axis = 0;
	float speedPercent_Axis = 0;
	float currentSpeedPercent_Axis = 0;

	int maxSpd_Spindle = 0;
	int accel_Spindle = 0;
	float speedPercent_Spindle = 0;
	float currentSpeedPercent_Spindle = 0;

	int32_t target_M3 = 0;

	bool retVal = false;
	//ToDo: Synchro endPosition

	stepperAxis_M3.setPosition(0);

	maxSpd_Spindle = configGreekKey.maxSpd_Spindle;
	accel_Spindle = configGreekKey.accel_Spindle;
	speedPercent_Spindle = configGreekKey.speedPercent_Spindle;
	switch (configGreekKey.axisId)
	{
		case ID_AXIS_Z:
		{
			stepPin_Axis = PIN_AXIS_Z_STEP;
			dirPin_Axis = PIN_AXIS_Z_DIR;
			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;
			SetEnable(ID_AXIS_Z, true, true);

			maxSpd_Axis = configGreekKey.maxSpd_Z;
			accel_Axis = configGreekKey.accel_Z;
			speedPercent_Axis = configGreekKey.speedPercent_Z;

			break;
		}
		case ID_AXIS_X:
		{
			stepPin_Axis = PIN_AXIS_X_STEP;
			dirPin_Axis = PIN_AXIS_X_DIR;
			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			SetEnable(ID_AXIS_X, true, true);

			maxSpd_Axis = configGreekKey.maxSpd_X;
			accel_Axis = configGreekKey.accel_X;
			speedPercent_Axis = configGreekKey.speedPercent_X;

			break;
		}
		case ID_AXIS_3:
		{
			stepPin_Axis = PIN_AXIS_3_STEP;
			dirPin_Axis = PIN_AXIS_3_DIR;
			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			SetEnable(ID_AXIS_3, true, true);

			maxSpd_Axis = configGreekKey.maxSpd_M3;

			accel_Axis = configGreekKey.accel_M3;
			speedPercent_Axis = configGreekKey.speedPercent_M3;

			break;
		}
		case ID_AXIS_4:
		{
			stepPin_Axis = PIN_AXIS_4_STEP;
			dirPin_Axis = PIN_AXIS_4_DIR;
			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			SetEnable(ID_AXIS_4, true, true);

			maxSpd_Axis = configGreekKey.maxSpd_M4;

			accel_Axis = configGreekKey.accel_M4;
			speedPercent_Axis = configGreekKey.speedPercent_M4;
			break;
		}
	}

	stepperId_2 = configGreekKey.axisId;
	stepper2_step = stepPin_Axis;
	stepper2_dir = dirPin_Axis;

	// Set limit switches HIGH
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);

	////digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	////digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	// ToDo:
	AngularLengthAndMaxSpeed(maxSpd_Spindle, maxSpd_Axis);

	SetEnable(ID_SPINDLE, true, true);
	currentSpeedPercent_Axis = speedPercent_Axis * .01;
	currentSpeedPercent_Spindle = speedPercent_Spindle * .01;
	
	StepControl stepController;
	Stepper stepper_Axis(stepPin_Axis, dirPin_Axis);
	stepper_Axis
		.setMaxSpeed(maxSpd_Axis * currentSpeedPercent_Axis)
		.setAcceleration(accel_Axis);
	stepper_Axis.setPosition(0);

	int32_t targetSteps_Axis = round((shortLegLength_Axis) * multiplier_Axis);

	stepperId_1 = ID_SPINDLE;
	stepper1_step = PIN_SPINDLE_STEP;
	stepper1_dir = PIN_SPINDLE_DIR;

	stepper_Axis.setTargetRel(targetSteps_Axis);

	stepperSpindle
		.setMaxSpeed(maxSpd_Spindle * currentSpeedPercent_Spindle)
		.setAcceleration(accel_Spindle);
	stepperSpindle.setPosition(0);

	float spindleSteps = (shortLegLength_Spindle) * multiplier_Spindle;
	int32_t targetSteps_Spindle = (int32_t)round(spindleSteps);

	stepperSpindle.setTargetRel(targetSteps_Spindle);

	checkedCount = 2;
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepper3_step = PIN_AXIS_3_STEP;
		stepper3_dir = PIN_AXIS_3_DIR;

		target_M3 = targetSteps_Spindle * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01);

		stepperAxis_M3.setPosition(0);
		stepperAxis_M3.setTargetRel(target_M3);
		stepperAxis_M3.setMaxSpeed(configGreekKey.maxSpd_M3* configGreekKey.speedPercent_M3 * .01);
		stepperAxis_M3.setAcceleration(configGreekKey.accel_M3);
		SetEnable(ID_AXIS_3, true, true);
		MilliDelay(5);

		stepController.moveAsync(stepperSpindle, stepper_Axis, stepperAxis_M3);
	}
	else
	{
		stepController.moveAsync(stepperSpindle, stepper_Axis);
	}

	MilliDelay(500);

	while (stepController.isRunning())
	{
		currentSpeed = stepController.getCurrentSpeed();

		// Teensy crashes when Spindle and M3 are syncronized
		if (currentSpeed < MIN_SPEED)
		{
			MilliDelay(500);
#ifdef DEBUG
			Serial.println(">>>>>>>>>>>>>>>>MinSpeed Stop<<<<<<<<<<<<<<< ");
#endif // Debug
			stepController.stop();
			goto endLoop;
		}

		if (limitPin_Max > 9 && limitPin_Max < 40)
		{
			if (digitalRead(limitPin_Max) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          limitPin");
#endif // DEBUG

				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, true);
				SetEnable(ID_AXIS_Z, false, true);
				SetEnable(ID_AXIS_X, false, true);
				SetEnable(ID_AXIS_3, false, true);
				SetEnable(ID_AXIS_4, false, true);
				SetLimitColors(PAGE_GRK, DIR_CW);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}
		if (limitPin_Min > 9 && limitPin_Min < 40)
		{
			if (digitalRead(limitPin_Min) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          limitPin");
#endif // DEBUG

				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, true);
				SetEnable(ID_AXIS_Z, false, true);
				SetEnable(ID_AXIS_X, false, true);
				SetEnable(ID_AXIS_3, false, true);
				SetEnable(ID_AXIS_4, false, true);
				SetLimitColors(PAGE_GRK, DIR_CCW);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop");
#endif // DEBUG
				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_GRK);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}
#endif // estop
		if (StopGreekKey())
		{
#ifdef VERBOSE
			Serial.println("StopGreekKey() is true:");
#endif // VERBOSE
			currentSpeed = stepController.getCurrentSpeed();
#ifdef VERBOSE
			Serial.print("currentSpeed: ");
			Serial.println(currentSpeed);
#endif // VERBOSE
			if (currentSpeed < MIN_SPEED)
			{
				stepController.emergencyStop();
			}
			else
			{
				stepController.stop();
			}
			retVal = true;
			break;
		}
		MilliDelay(5);
	}
endLoop:
	SetEnable(ID_SPINDLE, false, true);

	switch (configGreekKey.axisId)
	{
		case ID_AXIS_Z:
		{
			SetEnable(ID_AXIS_Z, false, true);
		}
		case ID_AXIS_X:
		{
			SetEnable(ID_AXIS_X, false, true);
		}
		case ID_AXIS_3:
		{
			SetEnable(ID_AXIS_3, false, true);
		}
		case ID_AXIS_4:
		{
			SetEnable(ID_AXIS_4, false, true);
		}
	}

	endPosition_Axis = endPosition_Axis + stepper_Axis.getPosition();	
	endPosition_Spindle = endPosition_Spindle + stepperSpindle.getPosition();
	cumulative_Spindle = cumulative_Spindle + stepperSpindle.getPosition();
	cumulative_Axis = cumulative_Axis + stepper_Axis.getPosition();

	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
		endPosition_M3 = endPosition_M3 + stepperAxis_M3.getPosition();
		cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	}

	return retVal;
}

/// <summary>
/// GreekKey_Angular_AxisAndSpindle
/// </summary>
/// <comment>
/// </comment>
/// <param name="shortLegLength">Segment(leg) length</param>
/// <param name="multiplier">Number of segments</param>
/// <param name="direction">Direction to move</param>
/// <returns>True if stop button touched otherwise false</returns>
bool GreekKey_Angular_AxisAndSpindle(
	float shortLegLength_Axis,
	float multiplier_Axis,
	float shortLegLength_Spindle,
	float multiplier_Spindle)
{
	int stepPin_Axis = PIN_AXIS_Z_STEP;
	int dirPin_Axis = PIN_AXIS_Z_DIR;
	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;

	int maxSpd_Axis = 0;
	int accel_Axis = 0;
	float speedPercent_Axis = 0;
	float currentSpeedPercent_Axis = 0;

	int maxSpd_Spindle = 0;
	int accel_Spindle = 0;
	float speedPercent_Spindle = 0;
	float currentSpeedPercent_Spindle = 0;

	int32_t target_M3 = 0;
	int32_t m3MxSpeed = configGreekKey.maxSpd_M3 * configGreekKey.speedPercent_M3 * .01;

	bool retVal = false;
	//ToDo: Synchro endPosition

	stepperAxis_M3.setPosition(0);

	maxSpd_Spindle = configGreekKey.maxSpd_Spindle;
	accel_Spindle = configGreekKey.accel_Spindle;
	speedPercent_Spindle = configGreekKey.speedPercent_Spindle;
	switch (configGreekKey.axisId)
	{
		case ID_AXIS_Z:
		{
			stepPin_Axis = PIN_AXIS_Z_STEP;
			dirPin_Axis = PIN_AXIS_Z_DIR;
			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;
			SetEnable(ID_AXIS_Z, true, true);

			maxSpd_Axis = configGreekKey.maxSpd_Z;
			accel_Axis = configGreekKey.accel_Z;
			speedPercent_Axis = configGreekKey.speedPercent_Z;

			break;
		}
		case ID_AXIS_X:
		{
			stepPin_Axis = PIN_AXIS_X_STEP;
			dirPin_Axis = PIN_AXIS_X_DIR;
			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			SetEnable(ID_AXIS_X, true, true);

			maxSpd_Axis = configGreekKey.maxSpd_X;
			accel_Axis = configGreekKey.accel_X;
			speedPercent_Axis = configGreekKey.speedPercent_X;

			break;
		}
		case ID_AXIS_3:
		{
			stepPin_Axis = PIN_AXIS_3_STEP;
			dirPin_Axis = PIN_AXIS_3_DIR;
			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			SetEnable(ID_AXIS_3, true, true);

			maxSpd_Axis = configGreekKey.maxSpd_M3;

			accel_Axis = configGreekKey.accel_M3;
			speedPercent_Axis = configGreekKey.speedPercent_M3;

			break;
		}
		case ID_AXIS_4:
		{
			stepPin_Axis = PIN_AXIS_4_STEP;
			dirPin_Axis = PIN_AXIS_4_DIR;
			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			SetEnable(ID_AXIS_4, true, true);

			maxSpd_Axis = configGreekKey.maxSpd_M4;

			accel_Axis = configGreekKey.accel_M4;
			speedPercent_Axis = configGreekKey.speedPercent_M4;
			break;
		}
	}

	stepperId_2 = configGreekKey.axisId;
	stepper2_step = stepPin_Axis;
	stepper2_dir = dirPin_Axis;

	// Set limit switches HIGH
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);

	////digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	////digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	// ToDo:
	AngularLengthAndMaxSpeed(maxSpd_Spindle, maxSpd_Axis);

	SetEnable(ID_SPINDLE, true, true);
	currentSpeedPercent_Axis = speedPercent_Axis * .01;
	currentSpeedPercent_Spindle = speedPercent_Spindle * .01;

	StepControl stepController;
	Stepper stepper_Axis(stepPin_Axis, dirPin_Axis);

	stepper_Axis.setPosition(0);

	int32_t targetSteps_Axis = round((shortLegLength_Axis)*multiplier_Axis);

	stepperId_1 = ID_SPINDLE;
	stepper1_step = PIN_SPINDLE_STEP;
	stepper1_dir = PIN_SPINDLE_DIR;

	float spindleSteps = (shortLegLength_Spindle) * multiplier_Spindle;
	int32_t targetSteps_Spindle = (int32_t)round(spindleSteps);

	stepper_Axis
		.setMaxSpeed(maxSpd_Axis * currentSpeedPercent_Axis)
		.setAcceleration(accel_Axis)
		.setTargetAbs(targetSteps_Axis);

	stepperSpindle
		.setMaxSpeed(maxSpd_Spindle * currentSpeedPercent_Spindle)
		.setAcceleration(accel_Spindle);
	stepperSpindle.setPosition(0);

	stepperSpindle.setTargetAbs(targetSteps_Spindle);

	checkedCount = 2;
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepper3_step = PIN_AXIS_3_STEP;
		stepper3_dir = PIN_AXIS_3_DIR;

		target_M3 = targetSteps_Spindle * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01);

		stepperAxis_M3.setPosition(0);
		stepperAxis_M3.setTargetAbs(target_M3);
		stepperAxis_M3.setMaxSpeed(m3MxSpeed);
		stepperAxis_M3.setAcceleration(configGreekKey.accel_M3);
		SetEnable(ID_AXIS_3, true, true);
		MilliDelay(5);

		stepController.moveAsync(stepperSpindle, stepper_Axis, stepperAxis_M3);
	}
	else
	{
		stepController.moveAsync(stepperSpindle, stepper_Axis);
	}

	MilliDelay(500);

	while (stepController.isRunning())
	{
		currentSpeed = stepController.getCurrentSpeed();

		// Teensy may crash when Spindle and M3 are syncronized so call stop when current speed is less than MIN_SPEED
		if (currentSpeed < MIN_SPEED)
		{
			MilliDelay(500);
			stepController.stop();
			goto endLoop;
		}

		if (limitPin_Max > 9 && limitPin_Max < 40)
		{
			if (digitalRead(limitPin_Max) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          limitPin");
#endif // DEBUG

				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, true);
				SetEnable(ID_AXIS_Z, false, true);
				SetEnable(ID_AXIS_X, false, true);
				SetEnable(ID_AXIS_3, false, true);
				SetEnable(ID_AXIS_4, false, true);
				SetLimitColors(PAGE_PROGRAM, DIR_CW);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}
		if (limitPin_Min > 9 && limitPin_Min < 40)
		{
			if (digitalRead(limitPin_Min) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          limitPin");
#endif // DEBUG

				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, true);
				SetEnable(ID_AXIS_Z, false, true);
				SetEnable(ID_AXIS_X, false, true);
				SetEnable(ID_AXIS_3, false, true);
				SetEnable(ID_AXIS_4, false, true);
				SetLimitColors(PAGE_PROGRAM, DIR_CCW);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop");
#endif // DEBUG
				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_PROGRAM);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}
#endif // estop
		if (StopGreekKey())
		{
#ifdef VERBOSE
			Serial.println("StopGreekKey() is true:");
#endif // VERBOSE
			currentSpeed = stepController.getCurrentSpeed();
#ifdef VERBOSE
			Serial.print("currentSpeed: ");
			Serial.println(currentSpeed);
#endif // VERBOSE
			if (currentSpeed < MIN_SPEED)
			{
				stepController.emergencyStop();
			}
			else
			{
				stepController.stop();
			}
			retVal = true;
			break;
		}
		MilliDelay(5);
	}
endLoop:
	SetEnable(ID_SPINDLE, false, true);

	switch (configGreekKey.axisId)
	{
		case ID_AXIS_Z:
		{
			SetEnable(ID_AXIS_Z, false, true);
			break;
		}
		case ID_AXIS_X:
		{
			SetEnable(ID_AXIS_X, false, true);
			break;
		}
		case ID_AXIS_3:
		{
			SetEnable(ID_AXIS_3, false, true);
			break;
		}
		case ID_AXIS_4:
		{
			SetEnable(ID_AXIS_4, false, true);
			break;
		}
	}

	endPosition_Axis = endPosition_Axis + stepper_Axis.getPosition();
	endPosition_Spindle = endPosition_Spindle + stepperSpindle.getPosition();
	cumulative_Spindle = cumulative_Spindle + stepperSpindle.getPosition();
	cumulative_Axis = cumulative_Axis + stepper_Axis.getPosition();

	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
		endPosition_M3 = endPosition_M3 + stepperAxis_M3.getPosition();
		cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	}

	return retVal;
}

/// <summary>
/// GreekKey_Angular_TwoAxes
/// </summary>
/// <comment>
/// </comment>
/// <param name-"direction">direction</param>
/// <returns>True if stop button touched otherwise false</returns>
bool GreekKey_Angular_TwoAxes(int direction)
{
	int stepPin_Primary = 40;
	int dirPin_Primary = 41;
	int limitPin_Max_Primary = 55;
	int limitPin_Min_Primary = 55;
	int maxSpd_Primary = 0;
	int accel_Primary = 0;
	float speedPercent_Primary = 0;
	float currentSpeedPercent_Primary = 0;
	int32_t shortLegLength_Primary = 0;


	int stepPin_Secondary = 40;
	int dirPin_Secondary = 41;
	int limitPin_Max_Secondary = 55;
	int limitPin_Min_Secondary = 55;
	int maxSpd_Secondary = 0;
	int accel_Secondary = 0;
	float speedPercent_Secondary = 0;
	float currentSpeedPercent_Secondary = 0;
	int32_t shortLegLength_Secondary = 0;

	bool retVal = false;
	stepperAxis_M3.setPosition(0);

	switch (primaryAxisId)
	{
		case ID_AXIS_Z:
		{
			stepPin_Primary = PIN_AXIS_Z_STEP;
			dirPin_Primary = PIN_AXIS_Z_DIR;
			limitPin_Max_Primary = configSetup.limit_Max_Z;
			limitPin_Min_Primary = configSetup.limit_Min_Z;
			maxSpd_Primary = configGreekKey.maxSpd_Z;
			accel_Primary = configGreekKey.accel_Z;
			speedPercent_Primary = configGreekKey.speedPercent_Z;
			currentSpeedPercent_Primary = speedPercent_Primary * .01;
			shortLegLength_Primary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z)));
			SetEnable(ID_AXIS_Z, true, true);
			break;
		}
		case ID_AXIS_X:
		{
			stepPin_Primary = PIN_AXIS_X_STEP;
			dirPin_Primary = PIN_AXIS_X_DIR;
			limitPin_Max_Primary = configSetup.limit_Max_X;
			limitPin_Min_Primary = configSetup.limit_Min_X;
			maxSpd_Primary = configGreekKey.maxSpd_X;
			accel_Primary = configGreekKey.accel_X;
			speedPercent_Primary = configGreekKey.speedPercent_X;
			currentSpeedPercent_Primary = speedPercent_Primary * .01;
			shortLegLength_Primary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X)));

			SetEnable(ID_AXIS_X, true, true);
			break;
		}
		case ID_AXIS_3:
		{
			stepPin_Primary = PIN_AXIS_3_STEP;
			dirPin_Primary = PIN_AXIS_3_DIR;
			limitPin_Max_Primary = configSetup.limit_Max_M3;
			limitPin_Min_Primary = configSetup.limit_Min_M3;
			maxSpd_Primary = configGreekKey.maxSpd_M3;
			accel_Primary = configGreekKey.accel_M3;
			speedPercent_Primary = configGreekKey.speedPercent_M3;
			currentSpeedPercent_Primary = speedPercent_Primary * .01;
			shortLegLength_Primary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3)));
			switch (configSetup.radialOrLinear_M3)
			{
				case RADIAL_M3:
				{
					shortLegLength_Primary = m3Radial_ShortLegSteps;
					break;
				}
				case LINEAR_M3:
				{
					shortLegLength_Primary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3)));
					break;
				}
			}

			SetEnable(ID_AXIS_3, true, true);
			break;
		}
		case ID_AXIS_4:
		{
			stepPin_Primary = PIN_AXIS_4_STEP;
			dirPin_Primary = PIN_AXIS_4_DIR;
			limitPin_Max_Primary = configSetup.limit_Max_M4;
			limitPin_Min_Primary = configSetup.limit_Min_M4;
			maxSpd_Primary = configGreekKey.maxSpd_M4;
			accel_Primary = configGreekKey.accel_M4;
			speedPercent_Primary = configGreekKey.speedPercent_M4;
			currentSpeedPercent_Primary = speedPercent_Primary * .01;

			switch (configSetup.radialOrLinear_M3)
			{
				case RADIAL_M3:
				{
					shortLegLength_Primary = m4Radial_ShortLegSteps;
					break;
				}
				case LINEAR_M3:
				{
					shortLegLength_Primary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)));
					break;
				}
			}

			SetEnable(ID_AXIS_4, true, true);
			break;
		}
		case ID_SPINDLE:
		{
			stepPin_Primary = PIN_SPINDLE_STEP;
			dirPin_Primary = PIN_SPINDLE_DIR;
			maxSpd_Primary = configGreekKey.maxSpd_Spindle;
			accel_Primary = configGreekKey.accel_Spindle;
			speedPercent_Primary = configGreekKey.speedPercent_Spindle;
			currentSpeedPercent_Primary = speedPercent_Primary * .01;
			shortLegLength_Primary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.gearRatio_Spindle) * (configSetup.steps360_Spindle * configSetup.microsteps_Spindle)));
			SetEnable(ID_SPINDLE, true, true);
			break;
		}
	}
	switch (secondaryAxisId)
	{
		case ID_AXIS_Z:
		{
			stepPin_Secondary = PIN_AXIS_Z_STEP;
			dirPin_Secondary = PIN_AXIS_Z_DIR;
			limitPin_Max_Secondary = configSetup.limit_Max_Z;
			limitPin_Min_Secondary = configSetup.limit_Min_Z;
			maxSpd_Secondary = configGreekKey.maxSpd_Z;
			accel_Secondary = configGreekKey.accel_Z;
			speedPercent_Secondary = configGreekKey.speedPercent_Z;
			currentSpeedPercent_Secondary = speedPercent_Secondary * .01;
			shortLegLength_Secondary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z)));
			SetEnable(ID_AXIS_Z, true, true);
			break;
		}
		case ID_AXIS_X:
		{
			stepPin_Secondary = PIN_AXIS_X_STEP;
			dirPin_Secondary = PIN_AXIS_X_DIR;
			limitPin_Max_Secondary = configSetup.limit_Max_X;
			limitPin_Min_Secondary = configSetup.limit_Min_X;
			maxSpd_Secondary = configGreekKey.maxSpd_X;
			accel_Secondary = configGreekKey.accel_X;
			speedPercent_Secondary = configGreekKey.speedPercent_X;
			currentSpeedPercent_Secondary = speedPercent_Secondary * .01;
			shortLegLength_Secondary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X)));

			SetEnable(ID_AXIS_X, true, true);
			break;
		}
		case ID_AXIS_3:
		{
			stepPin_Secondary = PIN_AXIS_3_STEP;
			dirPin_Secondary = PIN_AXIS_3_DIR;
			limitPin_Max_Secondary = configSetup.limit_Max_M3;
			limitPin_Min_Secondary = configSetup.limit_Min_M3;
			maxSpd_Secondary = configGreekKey.maxSpd_M3;
			accel_Secondary = configGreekKey.accel_M3;
			speedPercent_Secondary = configGreekKey.speedPercent_M3;
			currentSpeedPercent_Secondary = speedPercent_Secondary * .01;
			shortLegLength_Secondary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_M3) * (configSetup.steps360_M3 * configSetup.microsteps_M3)));

			SetEnable(ID_AXIS_3, true, true);
			break;
		}
		case ID_AXIS_4:
		{
			stepPin_Secondary = PIN_AXIS_4_STEP;
			dirPin_Secondary = PIN_AXIS_4_DIR;
			limitPin_Max_Secondary = configSetup.limit_Max_M4;
			limitPin_Min_Secondary = configSetup.limit_Min_M4;
			maxSpd_Secondary = configGreekKey.maxSpd_M4;
			accel_Secondary = configGreekKey.accel_M4;
			speedPercent_Secondary = configGreekKey.speedPercent_M4;
			currentSpeedPercent_Secondary = speedPercent_Secondary * .01;
			shortLegLength_Secondary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_M4) * (configSetup.steps360_M4 * configSetup.microsteps_M4)));

			SetEnable(ID_AXIS_4, true, true);
			break;
		}
		case ID_SPINDLE:
		{
			stepPin_Secondary = PIN_SPINDLE_STEP;
			dirPin_Secondary = PIN_SPINDLE_DIR;
			maxSpd_Secondary = configGreekKey.maxSpd_Spindle;
			accel_Secondary = configGreekKey.accel_Spindle;
			speedPercent_Secondary = configGreekKey.speedPercent_Spindle;
			currentSpeedPercent_Secondary = speedPercent_Secondary * .01;
			shortLegLength_Secondary = (int32_t)(((configGreekKey.segmentLength_File / configSetup.gearRatio_Spindle) * (configSetup.steps360_Spindle * configSetup.microsteps_Spindle)));

			SetEnable(ID_SPINDLE, true, true);
			break;
		}
	}

	stepperId_1 = primaryAxisId;
	stepper1_step = stepPin_Primary;
	stepper1_dir = dirPin_Primary;

	stepperId_2 = secondaryAxisId;
	stepper2_step = stepPin_Secondary;
	stepper2_dir = dirPin_Secondary;

	// Set limit switches HIGH
	//digitalWrite(limitPin_Max_Primary, HIGH);
	//digitalWrite(limitPin_Min_Primary, HIGH);
	//digitalWrite(limitPin_Max_Secondary, HIGH);
	//digitalWrite(limitPin_Min_Secondary, HIGH);

	digitalWrite(limitPin_Max_Primary, configSetup.limit_NCorNO);
	digitalWrite(limitPin_Min_Primary, configSetup.limit_NCorNO);
	digitalWrite(limitPin_Max_Secondary, configSetup.limit_NCorNO);
	digitalWrite(limitPin_Min_Secondary, configSetup.limit_NCorNO);

	// ToDo:
	//AngularLengthAndMaxSpeed(maxSpd_Secondary, maxSpd_Primary);

	StepControl stepController;
	Stepper stepper_Primary(stepPin_Primary, dirPin_Primary);
	int32_t targetSteps_Primary = round((shortLegLength_Primary) * multiplier_Primary * direction);

	stepper_Primary.setPosition(0);
	stepper_Primary
		.setMaxSpeed(maxSpd_Primary * currentSpeedPercent_Primary)
		.setAcceleration(accel_Primary)
		.setTargetRel(targetSteps_Primary);

	Stepper stepper_Secondary(stepPin_Secondary, dirPin_Secondary);
	int32_t targetSteps_Secondary = round((shortLegLength_Secondary) * multiplier_Secondary * direction);

	stepper_Secondary.setPosition(0);
	stepper_Secondary
		.setMaxSpeed(maxSpd_Secondary * currentSpeedPercent_Secondary)
		.setAcceleration(accel_Secondary)
		.setTargetRel(targetSteps_Secondary);

	int32_t targetSteps_SynchroM3 = 0;

	checkedCount = 2;
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle. M3 is radial
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepper3_step = PIN_AXIS_3_STEP;
		stepper3_dir = PIN_AXIS_3_DIR;

		if (primaryAxisId == ID_SPINDLE)
		{
			targetSteps_SynchroM3 = targetSteps_Primary;
		}
		else if (secondaryAxisId == ID_SPINDLE)
		{
			targetSteps_SynchroM3 = targetSteps_Secondary;
		}

		stepperAxis_M3.setPosition(0);
		stepperAxis_M3.setTargetRel(targetSteps_SynchroM3 * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01));
		stepperAxis_M3.setMaxSpeed(configGreekKey.maxSpd_M3 * configGreekKey.speedPercent_M3 * .01);
		stepperAxis_M3.setAcceleration(configGreekKey.accel_M3);
		SetEnable(ID_AXIS_3, true, true);
		MilliDelay(5);

		stepController.moveAsync(stepper_Secondary, stepper_Primary, stepperAxis_M3);
	}
	else
	{
		stepController.moveAsync(stepper_Secondary, stepper_Primary);
	}

	MilliDelay(500);

	while (stepController.isRunning())
	{
		currentSpeed = stepController.getCurrentSpeed();
		// Teensy crashes when Spindle and M3 are syncronized
		if (currentSpeed < MIN_SPEED)
		{
			MilliDelay(500);
#ifdef DEBUG
			Serial.println(">>>>>>>>>>>>>>>>MinSpeed Stop<<<<<<<<<<<<<<< ");
#endif // Debug
			stepController.stop();
			goto endLoop;
		}

		if (limitPin_Max_Primary > 9 && limitPin_Max_Primary < 40)
		{
			if (digitalRead(limitPin_Max_Primary) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          limitPin");
#endif // DEBUG

				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, true);
				SetEnable(ID_AXIS_Z, false, true);
				SetEnable(ID_AXIS_X, false, true);
				SetEnable(ID_AXIS_3, false, true);
				SetEnable(ID_AXIS_4, false, true);
				SetLimitColors(PAGE_PROGRAM, DIR_CW);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}

		if (limitPin_Min_Primary > 9 && limitPin_Min_Primary < 40)
		{
			if (digitalRead(limitPin_Min_Primary) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          limitPin");
#endif // DEBUG

				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, true);
				SetEnable(ID_AXIS_Z, false, true);
				SetEnable(ID_AXIS_X, false, true);
				SetEnable(ID_AXIS_3, false, true);
				SetEnable(ID_AXIS_4, false, true);
				SetLimitColors(PAGE_PROGRAM, DIR_CCW);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}


		if (limitPin_Max_Secondary > 9 && limitPin_Max_Secondary < 40)
		{
			if (digitalRead(limitPin_Max_Secondary) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          limitPin");
#endif // DEBUG

				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, true);
				SetEnable(ID_AXIS_Z, false, true);
				SetEnable(ID_AXIS_X, false, true);
				SetEnable(ID_AXIS_3, false, true);
				SetEnable(ID_AXIS_4, false, true);
				SetLimitColors(PAGE_PROGRAM, DIR_CW);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}

		if (limitPin_Min_Secondary > 9 && limitPin_Min_Secondary < 40)
		{
			if (digitalRead(limitPin_Min_Secondary) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          limitPin");
#endif // DEBUG

				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, true);
				SetEnable(ID_AXIS_Z, false, true);
				SetEnable(ID_AXIS_X, false, true);
				SetEnable(ID_AXIS_3, false, true);
				SetEnable(ID_AXIS_4, false, true);
				SetLimitColors(PAGE_PROGRAM, DIR_CCW);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop");
#endif // DEBUG
				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_PROGRAM);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}

				return true;
			}
		}
#endif // estop
		if (StopGreekKey())
		{
#ifdef VERBOSE
			Serial.println("StopGreekKey() is true:");
#endif // VERBOSE
			currentSpeed = stepController.getCurrentSpeed();
#ifdef VERBOSE
			Serial.print("currentSpeed: ");
			Serial.println(currentSpeed);
#endif // VERBOSE
			if (currentSpeed < MIN_SPEED)
			{
				stepController.emergencyStop();
			}
			else
			{
				stepController.stop();
			}
			retVal = true;
			break;
		}
		MilliDelay(5);
	}
endLoop:

	switch (primaryAxisId)
	{
		case ID_AXIS_Z:
		{
			SetEnable(ID_AXIS_Z, false, true);
			break;
		}
		case ID_AXIS_X:
		{
			SetEnable(ID_AXIS_X, false, true);
			break;
		}
		case ID_AXIS_3:
		{
			SetEnable(ID_AXIS_3, false, true);
			break;
		}
		case ID_AXIS_4:
		{
			SetEnable(ID_AXIS_4, false, true);
			break;
		}
		case ID_SPINDLE:
		{
			SetEnable(ID_SPINDLE, false, true);
			break;
		}
	}

	switch (secondaryAxisId)
	{
		case ID_AXIS_Z:
		{
				SetEnable(ID_AXIS_Z, false, true);
				break;
		}
		case ID_AXIS_X:
		{
			SetEnable(ID_AXIS_X, false, true);
			break;
		}
		case ID_AXIS_3:
		{
			SetEnable(ID_AXIS_3, false, true);
			break;
		}
		case ID_AXIS_4:
		{
			SetEnable(ID_AXIS_4, false, true);
			break;
		}
		case ID_SPINDLE:
		{
			SetEnable(ID_SPINDLE, false, true);
			break;
		}
	}
	endPosition_Axis = endPosition_Axis + stepper_Primary.getPosition();
	cumulative_Axis = cumulative_Axis + stepper_Primary.getPosition();

	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
		endPosition_M3 = endPosition_M3 + stepperAxis_M3.getPosition();
		cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	}

	return retVal;
}



/// <summary>
/// GreekKey_Move_Spindle
/// </summary>
/// <comment>
/// Uses TeensyStep
/// </comment>
/// <param name="segmentSteps">Segment(leg) length</param>
/// <param name="multiplier">Number of segments</param>
/// <param name="direction">Direction to move</param>
/// <returns>True if stop button touched otherwise false</returns>
bool GreekKey_Move_Spindle(float segmentSteps, float multiplier, int direction)
{
#ifdef VERBOSE
	Serial.println("Enter GreekKey_Move_Spindle.......................");
	Serial.print("segmentSteps: ");
	Serial.println(segmentSteps);
	Serial.print("multiplier: ");
	Serial.println(multiplier);
	Serial.print("TargetSteps: ");
	Serial.println(multiplier * segmentSteps);
	Serial.println("=======================");
#endif // VERBOSE

	bool retVal = false;

	SetEnable(ID_SPINDLE, true, true);
	StepControl stepControllerSpindle;

	stepperId_1 = ID_SPINDLE;
	stepper1_step = PIN_SPINDLE_STEP;
	stepper1_dir = PIN_SPINDLE_DIR;
	Stepper stepper_1(stepper1_step, stepper1_dir);
	int32_t spindleMxSpeed = configGreekKey.maxSpd_Spindle * (configGreekKey.speedPercent_Spindle * .01);// *direction);

	stepperId_3 = ID_AXIS_3;
	stepper3_step = PIN_AXIS_3_STEP;
	stepper3_dir = PIN_AXIS_3_DIR;
	Stepper stepper_3(stepper3_step, stepper3_dir);

	stepperAxis_M3.setPosition(0);
	stepper_1.setPosition(0);

	float targetSteps = segmentSteps * multiplier * direction;
	int32_t targetStepsRounded = round(targetSteps);
	float targetSteps_M3Synchro = round(targetStepsRounded * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01));
	int32_t targetSteps_M3Synchro_Rounded = round(targetSteps_M3Synchro);
	int32_t m3MxSpeed = configGreekKey.maxSpd_M3 * (configGreekKey.speedPercent_M3 * .01);// *direction;
#ifdef DEBUG
	Serial.print("TargetSteps: ");
	Serial.println(targetSteps);
	Serial.print("targetStepsRounded: ");
	Serial.println(targetStepsRounded);
#endif // DEBUG
	// Set direction in Speed instead of Position
	if (targetSteps < 0)
	{
		targetSteps = targetSteps * -1;
		spindleMxSpeed = spindleMxSpeed * -1;
		targetSteps_M3Synchro_Rounded = targetSteps_M3Synchro_Rounded * -1;
		m3MxSpeed = m3MxSpeed * -1;
	}

	stepper_1.setAcceleration(configGreekKey.accel_Spindle);
	stepper_1.setMaxSpeed(spindleMxSpeed);

	stepper_1.setTargetRel(targetStepsRounded);
#ifdef DEBUG
	Serial.println("-0--------------------------------");
	Serial.print("TargetSteps: ");
	Serial.println(targetSteps);
	Serial.print("targetStepsRounded: ");
	Serial.println(targetStepsRounded);
	Serial.print("stepper_1 position: ");
	Serial.println(stepper_1.getPosition());
	Serial.print("endPosition_Spindle: ");
	Serial.println(endPosition_Spindle);
	Serial.print("cumulative_Spindle: ");
	Serial.println(cumulative_Spindle);
	Serial.println("-0--------------------------------");
#endif // DEBUG
	checkedCount = 2;
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepperAxis_M3.setPosition(0);
		MilliDelay(5);
		stepperAxis_M3.setTargetRel(targetSteps_M3Synchro_Rounded);
		stepperAxis_M3.setMaxSpeed(m3MxSpeed);
		stepperAxis_M3.setAcceleration(configGreekKey.accel_M3);
		SetEnable(ID_AXIS_3, true, true);

		MilliDelay(5);

		stepControllerSpindle.moveAsync(stepper_1, stepperAxis_M3);
	}
	else
	{
#ifdef DEBUG
		Serial.print("TargetSteps: ");
		Serial.println(targetSteps);
		Serial.print("targetStepsRounded: ");
		Serial.println(targetStepsRounded);
#endif // DEBUG
		stepControllerSpindle.moveAsync(stepper_1);
	}

	MilliDelay(500);
	while (stepControllerSpindle.isRunning())
	{
		currentSpeed = stepControllerSpindle.getCurrentSpeed();

		// Teensy crashes when Spindle and M3 are syncronized
		if (currentSpeed < MIN_SPEED)
		{
			MilliDelay(500);

			stepControllerSpindle.stop();
			goto endLoop;
		}

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop");
#endif // DEBUG
				stepControllerSpindle.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEStopColors(PAGE_GRK);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return true;
			}
		}
#endif // estop
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);

			switch (incomingByte)
			{
				case 83: // - S
				{
					currentSpeed = stepControllerSpindle.getCurrentSpeed();
					if (currentSpeed < MIN_SPEED)
					{
						stepControllerSpindle.stopAsync();
					}

					SetEnable(ID_SPINDLE, false, true);

					retVal = true;
					break;
				}
			}
		}

		MilliDelay(5);
	}

endLoop:


	endPosition_Spindle = endPosition_Spindle + stepper_1.getPosition();
	cumulative_Spindle = cumulative_Spindle + stepper_1.getPosition();
#ifdef DEBUG
	Serial.println("-1--------------------------------");
	Serial.print("stepper_1 position: ");
	Serial.println(stepper_1.getPosition());
	Serial.print("endPosition_Spindle: ");
	Serial.println(endPosition_Spindle);
	Serial.print("cumulative_Spindle: ");
	Serial.println(cumulative_Spindle);
	Serial.println("^^^^^^^^^^^^^^^^^^^^^^^^^^^");
#endif // DEBUG
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
		endPosition_M3 = endPosition_M3 + stepperAxis_M3.getPosition();
		cumulative_M3 = cumulative_M3 + stepperAxis_M3.getPosition();
	}

	stepper_1.setPosition(0);
	stepperAxis_M3.setPosition(0);
	return retVal;
}

/// <summary>
/// GreekKeyFromFile
/// </summary>
/// <comment>
/// Move spindle and axis independently from values stored in file
/// </comment>
/// <returns></returns>
void Program_FromFile(int direction)
{
//	int32_t currentPosition = 0;
//	int32_t progressProgram = 0;
	limitTriggered = false;
	eStopTriggered = false;

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	int eePromAddress = 0;

#ifdef VERBOSE
	Serial.println("Enter ProgramFromFile");
#endif // VERBOSE
	bool stopAll = false;
	bool exitInnerForLoop = false;

	int lineCounter = 0;
	int fileLineCount = 2100;// 500
	float segmentMultiplier = 0;
	int dirInt = 0;

	int shortSegmentStepsAxis = 0;
	int shortSegmentStepsAxisZ = 0;
	int shortSegmentStepsAxisX = 0;
	int shortSegmentStepsAxisM3 = 0;
	int shortSegmentStepsAxisM4 = 0;
	int axisSteps = 0;

	int spindleShortLegSteps = 0;
	int spindleSegmentCount = 0;
	int spindleSteps = 0;

	int m3SegmentCount = 0;
	int m4SegmentCount = 0;

	float stepsPer360 = 0;
	float patternDivisor = 0;

	int selectedAxis = 0;

	// Reset start and end positions
	startPositionAbs_Axis = 0;

	endPosition_Spindle = 0;
	endPosition_M3 = 0;
	endPosition_M4 = 0;
	endPosition_Axis = 0;

	cumulative_Spindle = 0;
	cumulative_Axis = 0;
	cumulative_M3 = 0;
	stepperPosition_Cumulative_4 = 0;
	stepperPosition_Cumulative_5 = 0;

	// Reset stopSteppers
	stopSteppers = false;

	// String variables
//	const char* pageBE_t3 = "pageBE.t3.txt="; // Spindle Begin
//	const char* pageBE_t1 = "pageBE.t1.txt="; // Spindle End
//	const char* pageBE_t4 = "pageBE.t3.txt="; // Axis Begin
//	const char* pageBE_t2 = "pageBE.t1.txt="; // Axis End
	const char* pageProgram_t15 = "pageProgram.t15.txt="; // Segments
	const char* pageProgram_t21 = "pageProgram.t21.txt="; // Direction
	const char* pageProgram_t22 = "pageProgram.t22.txt="; // Line Number

	// Get Spindle segment count and line count from file :
	badFilename = false;
	badCommand = false;
	if (configGreekKey.segmentOrActual == 2) // 2: Segment 
	{
		for (lineCounter = 0; lineCounter <= fileLineCount; lineCounter++)
		{
			segmentMultiplier = GetGreekKeyDataFromSD(lineCounter);

			if (badFilename)
			{
#ifdef VERBOSE
				Serial.println("Exit Greek Key: File not found");
#endif // VERBOSE
				SerialPrint("pageProgram.tFileName.txt=");
				SerialWrite(0x22);
				SerialPrint("File not found");
				SerialPrint(nextionQuoteEnd);

				goto EndLoops;
			}

			if (badCommand)
			{
#ifdef VERBOSE
				Serial.println("Exit Greek Key: Bad Command");
#endif // VERBOSE
				SerialPrint("pageProgram.tFileName.txt=");
				SerialWrite(0x22);
				SerialPrint("Bad Command");
				SerialPrint(nextionQuoteEnd);

				SerialPrint(pageProgram_t22);
				SerialWrite(0x22);
				SerialPrint(lineCounter);
				SerialPrint(nextionQuoteEnd);

				SerialPrint(pageProgram_t21);
				SerialWrite(0x22);
				SerialPrint(currentCommand);
				SerialPrint(nextionQuoteEnd);

				goto EndLoops;
			}

			switch (moveType)
			{
				case 1: // WS Spindle segment count (Axial and Spindle segments reverse when Axial is selected.)
				{
					if (configGreekKey.radialOrAxial_File == RADIAL)
					{
						spindleSegmentCount = segmentMultiplier;
					}
					break;
				}
				case 2: // WA Axis segment count (Axial and Spindle segments reverse when Axial is selected.)
				{
					if (configGreekKey.radialOrAxial_File == AXIAL)
					{
						spindleSegmentCount = segmentMultiplier;
					}
					break;
				}
				case 3: // WB M3 radial segment count (Axial and Spindle segments reverse when Axial is selected.)
				{
					if (configGreekKey.radialOrAxial_File == RADIAL)
					{
						m3SegmentCount = segmentMultiplier;

					}

					break;
				}
				case 4: // WD  M4 radial segment count (Axial and Spindle segments reverse when Axial is selected.)
				{
					if (configGreekKey.radialOrAxial_File == RADIAL)
					{
						m4SegmentCount = segmentMultiplier;
					}
					break;
				}
				case 69: // E - Exit
				case 101: // e
				{
					// Store total line count in file
					goto EndSegmentCount;

					break;
				}

			}
#ifdef DEBUG
			//Serial.print("spindleSegmentCount:");
			//Serial.println(spindleSegmentCount);
#endif // DEBUG
		}
		
EndSegmentCount:
		fileLineCount = lineCounter;

		int stepsPerRevolution_Spindle = (int)((configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle));
		patternDivisor = ((float)configGreekKey.countPatternPer360_File * (float)spindleSegmentCount);
		spindleShortLegSteps = (int)(((stepsPerRevolution_Spindle)) / (patternDivisor));
	}

	// Calculate axis steps
	shortSegmentStepsAxisZ = (int)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z)));
#ifdef VERBOSE
	Serial.print("configGreekKey.segmentLength_File:");
	Serial.println(configGreekKey.segmentLength_File);
	
	Serial.print("configSetup.distancePerRev_AxisZ:");
	Serial.println(configSetup.distancePerRev_Z);
		
	Serial.print("configSetup.steps360_Axis_Z:");
	Serial.println(configSetup.steps360_Z);
		
	Serial.print("configSetup.microsteps_Axis_Z:");
	Serial.println(configSetup.microsteps_Z);
		
	Serial.print("configSetup.microsteps_Axis_Z:");
	Serial.println(configSetup.microsteps_Z);

	Serial.print("shortSegmentStepsAxisZ:");
	Serial.println(shortSegmentStepsAxisZ);

#endif // VERBOSE
	if (configSetup.xAltX == 0)
	{
		shortSegmentStepsAxisX = (int)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X)));
	}
	else
	{
		shortSegmentStepsAxisX = (int)(((configGreekKey.segmentLength_File / configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt)));
	}

	switch (configSetup.radialOrLinear_M3)
	{
		case RADIAL_M3:
		{
			if (m3SegmentCount == 0)
			{
				shortSegmentStepsAxisM3 = (int)((DistanceToSteps_M3Radial(configGreekKey.segmentLength_File)));
			}
			else
			{
				stepsPer360 = configSetup.steps360_M3 * configSetup.microsteps_M3 * configSetup.gearRatio_M3;
				patternDivisor = ((float)configGreekKey.countPatternPer360_File * (float)m3SegmentCount);
				m3Radial_ShortLegSteps = stepsPer360 / patternDivisor;
				shortSegmentStepsAxisM3 = m3Radial_ShortLegSteps;
			}

			break;

		}
		case LINEAR_M3:
		{
			shortSegmentStepsAxisM3 = (int)((DistanceToSteps_M3Linear(configGreekKey.segmentLength_File)));
			break;
		}
	}

	switch (configSetup.radialOrLinear_M4)
	{
		case RADIAL_M4:
		{
			if (m4SegmentCount == 0)
			{
				shortSegmentStepsAxisM4 = (int)((DistanceToSteps_M4Radial(configGreekKey.segmentLength_File)));
			}
			else
			{
				stepsPer360 = configSetup.steps360_M4 * configSetup.microsteps_M4 * configSetup.gearRatio_M4;
				patternDivisor = ((float)configGreekKey.countPatternPer360_File * (float)m4SegmentCount);
				m4Radial_ShortLegSteps = stepsPer360 / patternDivisor;
				shortSegmentStepsAxisM4 = m4Radial_ShortLegSteps;
			}
			break;
		}
		case LINEAR_M4:
		{
			shortSegmentStepsAxisM4 = (int)((DistanceToSteps_M4Linear(configGreekKey.segmentLength_File)));
			break;
		}
	}

	switch (configGreekKey.axisId)
	{
		case ID_AXIS_Z: // Z Axis
		{	
			shortSegmentStepsAxis = shortSegmentStepsAxisZ;
			break;
		}
		case ID_AXIS_X: // X Axis
		{
			shortSegmentStepsAxis = shortSegmentStepsAxisX;
			break;
		}
		case ID_AXIS_3: // M3 Axis
		{
			shortSegmentStepsAxis = shortSegmentStepsAxisM3;
			break;
		}
		case ID_AXIS_4: // M4 Axis
		{
			shortSegmentStepsAxis = shortSegmentStepsAxisM4;
			break;
		}
	}

	for (uint32_t j = 1; j <= configGreekKey.patternCount_File; j++)
	{ 
		exitInnerForLoop = false;

		SerialPrint("t200.txt=");
		SerialWrite(0x22);
		SerialPrint(j);
		SerialPrint(nextionQuoteEnd);
		ProgressReport(configGreekKey.patternCount_File, j);
		// Inner loop
		for (int i = 0; i <= fileLineCount; i++)
		{
			// Index or Move page stop pressed.
			if (stopSteppers)
			{
				goto EndLoops;
			}

			// Reset hVal and vVal
			hv_AxisLegLength = 0;
			hv_SpindleLegLength = 0;

			// Get data
			segmentMultiplier = GetGreekKeyDataFromSD(i);
#ifdef VERBOSE
			Serial.print(">>>>>badCommand Value:  ");
			Serial.println(badCommand);
#endif // VERBOSE
			if (badCommand)
			{
#ifdef DEBUG
				Serial.println("Exit Greek Key: Bad Command");
#endif // DEBUG
				SerialPrint("pageProgram.tFileName.txt=");
				SerialWrite(0x22);
				SerialPrint("Bad Command");
				SerialPrint(nextionQuoteEnd);

				SerialPrint(pageProgram_t22);
				SerialWrite(0x22);
				SerialPrint(lineCounter);
				SerialPrint(nextionQuoteEnd);

				SerialPrint(pageProgram_t21);
				SerialWrite(0x22);
				SerialPrint(currentCommand);
				SerialPrint(nextionQuoteEnd);

				goto EndLoops;
			}

			int moveDirection = direction;
			int moveDirection_H = direction;
			int moveDirection_V = direction;

			SerialPrint(pageProgram_t22);
			SerialWrite(0x22);
			SerialPrint(i);
			SerialPrint(nextionQuoteEnd);

			SerialPrint(pageProgram_t21);
			SerialWrite(0x22);
			SerialPrint(currentCommand);
			SerialPrint(nextionQuoteEnd);

			SerialPrint(pageProgram_t15);
			SerialWrite(0x22);
			SerialPrint(segmentMultiplier);
			SerialPrint(nextionQuoteEnd);

			Serial.print("^^^^MoveType: ");
			Serial.println(moveType);

			switch (moveType)
			{
				case 65: // A - Axis
				{

					switch (configGreekKey.radialOrAxial_File)
					{
						case RADIAL: // Axis: Negative move direction is CCW
						{
							if (configGreekKey.segmentOrActual == 2) // 2: Segment  
							{
								stopAll = GreekKey_Move_Axis(shortSegmentStepsAxis, segmentMultiplier, moveDirection, true);
							}
							else //3: Actual
							{
								switch (configGreekKey.axisId)
								{
								case ID_AXIS_Z: // Z Axis
								{
									axisSteps = round((segmentMultiplier / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));
									break;
								}
								case ID_AXIS_X: // X Axis
								{
									if (configSetup.xAltX == 0)
									{
										axisSteps = round((segmentMultiplier / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X));
									}
									else
									{
										axisSteps = round((segmentMultiplier / configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt));
									}
									break;
								}
								case ID_AXIS_3: // M3 Axis
								{
									switch (configSetup.radialOrLinear_M3)
									{
									case RADIAL_M3:
									{
										axisSteps = DistanceToSteps_M3Radial(segmentMultiplier);
										break;
									}
									case LINEAR_M3:
									{
										axisSteps = DistanceToSteps_M3Linear(segmentMultiplier);
										break;
									}
									}
									break;
								}
								case ID_AXIS_4: // M4 Axis
								{
									switch (configSetup.radialOrLinear_M4)
									{
									case RADIAL_M4:
									{
										axisSteps = DistanceToSteps_M4Radial(segmentMultiplier);
										break;
									}
									case LINEAR_M4:
									{
										axisSteps = DistanceToSteps_M4Linear(segmentMultiplier);
										break;
									}
									}
									break;
								}
								}

								stopAll = GreekKey_Move_Axis(axisSteps, 1, moveDirection, true);
							}
							break;
						}
						case AXIAL: // Spindle
						{
							if (configGreekKey.segmentOrActual == 2) // 2: Segment 
							{
								stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, segmentMultiplier, moveDirection);
							}
							else  //3: Actual
							{
								spindleSteps = round((configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle) * (segmentMultiplier / 360));
								stopAll = GreekKey_Move_Spindle(spindleSteps, 1, moveDirection);
							}
							break;
						}
					}

					if (!stopAll)
					{
						if (StopGreekKey())
						{
							goto EndLoops;
						}
					}
					else
					{
						goto EndLoops;
					}

					break;
				}
				case 66: // B - M3 axis
				{
					selectedAxis = configGreekKey.axisId;
					configGreekKey.axisId = ID_AXIS_3;

					if (configGreekKey.segmentOrActual == 2) // 2: Segment  
					{
						if (m3SegmentCount == 0)
						{
							stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisM3, segmentMultiplier, moveDirection, true);
						}
						else
						{
							switch (configSetup.radialOrLinear_M3)
							{
								case RADIAL_M3:
								{
									stopAll = GreekKey_Move_Axis(m3Radial_ShortLegSteps, segmentMultiplier, moveDirection, true);
									break;
								}
								case LINEAR_M3:
								{
									stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisM3, segmentMultiplier, moveDirection, true);
									break;
								}
							}
						}		
					}
					else  //3: Actual
					{
						switch (configSetup.radialOrLinear_M3)
						{
							case RADIAL_M3:
							{
								axisSteps = DistanceToSteps_M3Radial(segmentMultiplier);
								break;
							}
							case LINEAR_M3:
							{
								axisSteps = DistanceToSteps_M3Linear(segmentMultiplier);
								break;
							}
						}

						// Negative axisSteps will move CCW
						stopAll = GreekKey_Move_Axis(axisSteps, 1, moveDirection, true);
					}

					configGreekKey.axisId = selectedAxis;
					if (stopAll)
					{
						goto EndLoops;
					}
					break;
				}
				case 67: // C - Spindle
				case 83: // S - Spindle
				{
					switch (configGreekKey.radialOrAxial_File)
					{
						case RADIAL: // Spindle Down CW
						{
							// Negative steps move CCW
							if (configGreekKey.segmentOrActual == 2) // 2: Segment 
							{

								stopAll = GreekKey_Move_Spindle(spindleShortLegSteps, segmentMultiplier, moveDirection);
							}
							else  //3: Actual
							{
								spindleSteps = round((configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle) * (segmentMultiplier / 360));
								stopAll = GreekKey_Move_Spindle(spindleSteps, 1, moveDirection);
							}
							break;
						}
						case AXIAL: // Move Axis instead of Spindle
						{
							if (configGreekKey.segmentOrActual == 2) // 2: Segment  
							{

								stopAll = GreekKey_Move_Axis(shortSegmentStepsAxis, segmentMultiplier, moveDirection, true);
							}
							else  //3: Actual
							{
								switch (configGreekKey.axisId)
								{
								case ID_AXIS_Z: // Z Axis
								{
									axisSteps = round((segmentMultiplier / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));
									break;
								}
								case ID_AXIS_X: // X Axis
								{
									axisSteps = round((segmentMultiplier / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X));
									break;
								}
								case ID_AXIS_3: // M3 Axis
								{
									switch (configSetup.radialOrLinear_M3)
									{
										case RADIAL_M3:
										{
											axisSteps = round(DistanceToSteps_M3Radial(segmentMultiplier));
										}
										case LINEAR_M3:
										{
											axisSteps = round(DistanceToSteps_M3Linear(segmentMultiplier));
										}
									}

									break;
								}
								case ID_AXIS_4: // M4 Axis
								{
									switch (configSetup.radialOrLinear_M4)
									{
									case RADIAL_M4:
									{
										axisSteps = round(DistanceToSteps_M4Radial(segmentMultiplier));
									}
									case LINEAR_M4:
									{
										axisSteps = round(DistanceToSteps_M4Linear(segmentMultiplier));
									}
									}

									break;
								}
								}

								stopAll = GreekKey_Move_Axis(axisSteps, 1, DIR_CW, true);
							}
						}
					}
					if (stopAll)
					{
						goto EndLoops;
					}
					break;
				}
				case 68: // D - M4 axis
				{
					selectedAxis = configGreekKey.axisId;
					configGreekKey.axisId = ID_AXIS_4;
					if (configGreekKey.segmentOrActual == 2) // 2: Segment  
					{
						if (m4SegmentCount == 0)
						{
							stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisM4, segmentMultiplier, moveDirection, true);
						}
						else
						{
							switch (configSetup.radialOrLinear_M4)
							{
								case RADIAL_M4:
								{
									stopAll = GreekKey_Move_Axis(m4Radial_ShortLegSteps, segmentMultiplier, moveDirection, true);
									break;
								}
								case LINEAR_M4:
								{
									stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisM4, segmentMultiplier, moveDirection, true);
									break;
								}
							}
						}
					}
					else  //3: Actual
					{
						switch (configSetup.radialOrLinear_M4)
						{
							case RADIAL_M3:
							{
								axisSteps = DistanceToSteps_M4Radial(segmentMultiplier);
								break;
							}
							case LINEAR_M3:
							{
								axisSteps = DistanceToSteps_M4Linear(segmentMultiplier);
								break;
							}
						}

						// Negative axisSteps will move CCW
						stopAll = GreekKey_Move_Axis(axisSteps, 1, moveDirection, true);
					}

					configGreekKey.axisId = selectedAxis;
					if (stopAll)
					{
						goto EndLoops;
					}
					break;
				}
				case 69: // E - Exit
				{
					exitInnerForLoop = true;
					break;
				}

				case 70:  // F - Move page command
				{

					if (commandMove == "D")
					{ 
						switch (configMove.axisId)
						{
							case ID_MOVE_AXIS_Z1:
							{
								configMove.distance_MoveZ1 = segmentMultiplier;
								eePromAddress = 168;
								break;
							}
							case ID_MOVE_AXIS_Z2:
							{
								configMove.distance_MoveZ2 = segmentMultiplier;
								eePromAddress = 396;
								break;
							}
							case ID_MOVE_AXIS_X1:
							{
								configMove.distance_MoveX1 = segmentMultiplier;
								eePromAddress = 340;
								break;
							}
							case ID_MOVE_AXIS_X2:
							{
								configMove.distance_MoveX2 = segmentMultiplier;
								eePromAddress = 316;
								break;
							}
							case ID_MOVE_AXIS_M3_1:
							{
								configMove.distance_MoveM3_1 = segmentMultiplier;
								eePromAddress = 332;
								break;
							}
							case ID_MOVE_AXIS_M3_2:
							{
								configMove.distance_MoveM3_2 = segmentMultiplier;
								eePromAddress = 500;
								break;
							}

							case ID_MOVE_AXIS_M4_1:
							{
								configMove.distance_MoveM4_1 = segmentMultiplier;
								eePromAddress = 12;
								break;
							}
							case ID_MOVE_AXIS_M4_2:
							{
								configMove.distance_MoveM4_2 = segmentMultiplier;
								eePromAddress = 36;
								break;
							}


						}

						SerialPrint("wepo ");
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						SerialPrint(",");
						SerialPrint(eePromAddress);
						SerialPrint(nextionEnd);
						MilliDelay(20);

						const char* pageMove_t10 = "pageMove.t10.txt=";
						SerialPrint(pageMove_t10);
						SerialPrint("\x22");
						SerialPrint(segmentMultiplier);
						SerialPrint(nextionQuoteEnd);
					}
					else if (commandMove == "F") // Run Move page
					{
						if (segmentMultiplier < 0)
						{
							MoveAxis(configMove.axisId, DIR_CCW);
						}
						else
						{
							MoveAxis(configMove.axisId, DIR_CW);
						}
					}
					else if (commandMove == "A") // Make M3-2 active
					{
						// 13
						SerialPrint("wepo ");
						SerialWrite(0x22);
						SerialPrint(13);
						SerialWrite(0x22);
						SerialPrint(",");
						SerialPrint(436);
						SerialPrint(nextionEnd);
						MilliDelay(20);

						configMove.axisId = 13;
						EEPROM.put(eePromAddress_Mov, configMove);

					}
					else if (commandMove == "B")// Make M3-1 active
					{
						// 3
						SerialPrint("wepo ");
						SerialWrite(0x22);
						SerialPrint(3);
						SerialWrite(0x22);
						SerialPrint(",");
						SerialPrint(436);
						SerialPrint(nextionEnd);
						MilliDelay(20);

						configMove.axisId = 3;
						EEPROM.put(eePromAddress_Mov, configMove);

					}
					else if (commandMove == "L") // Make M4-2 active
					{
						// 14
						SerialPrint("wepo ");
						SerialWrite(0x22);
						SerialPrint(14);
						SerialWrite(0x22);
						SerialPrint(",");
						SerialPrint(436);
						SerialPrint(nextionEnd);
						MilliDelay(20);

						configMove.axisId = 14;
						EEPROM.put(eePromAddress_Mov, configMove);

					}
					else if (commandMove == "M")// Make M4-1 active
					{
						// 4
						SerialPrint("wepo ");
						SerialWrite(0x22);
						SerialPrint(4);
						SerialWrite(0x22);
						SerialPrint(",");
						SerialPrint(436);
						SerialPrint(nextionEnd);
						MilliDelay(20);

						configMove.axisId = 4;
						EEPROM.put(eePromAddress_Mov, configMove);
					}
					else if (commandMove == "W")// Make X-2 active
					{
						//12
						SerialPrint("wepo ");
						SerialWrite(0x22);
						SerialPrint(12);
						SerialWrite(0x22);
						SerialPrint(",");
						SerialPrint(436);
						SerialPrint(nextionEnd);
						MilliDelay(20);

						configMove.axisId = 12;
						EEPROM.put(eePromAddress_Mov, configMove);
					}
					else if (commandMove == "X")// Make X-1 active
					{
						// 2
						SerialPrint("wepo ");
						SerialWrite(0x22);
						SerialPrint(2);
						SerialWrite(0x22);
						SerialPrint(",");
						SerialPrint(436);
						SerialPrint(nextionEnd);
						MilliDelay(20);

						configMove.axisId = 2;
						EEPROM.put(eePromAddress_Mov, configMove);
					}
					else if (commandMove == "Y")// Make Z2 active
					{
						// 11
						SerialPrint("wepo ");
						SerialWrite(0x22);
						SerialPrint(11);
						SerialWrite(0x22);
						SerialPrint(",");
						SerialPrint(436);
						SerialPrint(nextionEnd);
						MilliDelay(20);

						configMove.axisId = 11;
						EEPROM.put(eePromAddress_Mov, configMove);
					}
					else if (commandMove == "Z")// Make Z1 active
					{
						// 1
						SerialPrint("wepo ");
						SerialWrite(0x22);
						SerialPrint(1);
						SerialWrite(0x22);
						SerialPrint(",");
						SerialPrint(436);
						SerialPrint(nextionEnd);
						MilliDelay(20);

						configMove.axisId = 1;
						EEPROM.put(eePromAddress_Mov, configMove);
					}

					break;
				}

				case 71:  // G - Sync page command
				{
					SerialPrint("wepo ");
					if (commandSync == "H")
					{
						// 0 = Left, 1 = Right
						configSync.helixType = segmentMultiplier;
						SerialPrint(segmentMultiplier);
						eePromAddress = 420;
					}
					else if (commandSync == "D")
					{
						configSync.distance = segmentMultiplier;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 628;
					}
					else if (commandSync == "G") // Run Sync page
					{
						int directionSpindle = 1;
						int directionAxis = 1;
						if (segmentMultiplier < 0)
						{
							if (configSync.helixType == 1) // Right hand
							{
								directionSpindle = DIR_CW; //CW
								directionAxis = DIR_CCW; // CCW
							}
							else // Left hand
							{
								directionSpindle = DIR_CCW;// 0; //CCW
								directionAxis = DIR_CCW;// 0; // CCW	
							}

						}
						else // Move out (away from headstock).
						{
							if (configSync.helixType == 1) // Right hand
							{
								directionSpindle = DIR_CCW; // CW
								directionAxis = DIR_CW; // CW
							}
							else // Left hand
							{
								directionSpindle = DIR_CW;//0; // CCW
								directionAxis = DIR_CW; // CW
							}
						}

						Sync(directionSpindle, directionAxis);

					}
					else if (commandSync == "R")
					{
						configSync.revolutions_Spindle = segmentMultiplier;
						//configSync.startPitch = segmentMultiplier;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 612;
					}
					else if (commandSync == "B")
					{
						configSync.startPitch = segmentMultiplier;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 696;
					}

					else if (commandSync == "E")
					{
						configSync.endPitch = segmentMultiplier;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 476;
					}

					else if (commandSync == "S")
					{
						configSync.spindle_RevolutionsOrDegrees = segmentMultiplier;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						//ToDo: Verify Combined eeprom address 
						//eePromAddress = 88;
						//vaRevOrDeg.val=sys1&0xFF000000>>24 // Revolutions or degrees
						//vaShift_16.val = sys2 & 0x00FF0000 >> 16  // MultiAxesIDs
						//vaShift_8.val = sys2 & 0x0000FF00 >> 8    // Multi  AxisId
						//vaShift_0.val = sys2 & 0x000000FF  // Spindle speed percentage
						value0 = (uint8_t)configMulti.speedPercent_Spindle;
						value8 = (uint8_t)configMulti.axisId;
						value16 = 0;
						value24 = (uint8_t)configSync.spindle_RevolutionsOrDegrees;

						// Send to Nextion
						SendPackedData(88);
					}

					SerialPrint(",");
					SerialPrint(eePromAddress);
					SerialPrint(nextionEnd);
					break;
				}

				case 72: // H  - Angular Move. Line must also contain V
				{
					switch (configGreekKey.radialOrAxial_File)
					{
						case RADIAL: // 
						{
							if (configGreekKey.segmentOrActual == 2) // 2: Segment  
							{
								switch (configGreekKey.axisId)
								{
									case ID_AXIS_Z: // Z Axis is primary
									{
										stopAll = GreekKey_Angular_AxisAndSpindle((shortSegmentStepsAxisZ), (hv_AxisLegLength) * moveDirection_H, (spindleShortLegSteps), (hv_SpindleLegLength) * moveDirection_V);
										break;
									}
									case ID_AXIS_X: // X Axis is primary
									{
										stopAll = GreekKey_Angular_AxisAndSpindle(shortSegmentStepsAxisX, (hv_AxisLegLength) * moveDirection_H, spindleShortLegSteps, (hv_SpindleLegLength) * moveDirection_V);
										break;
									}
									case ID_AXIS_3: // M3 Axis is primary
									{
										stopAll = GreekKey_Angular_AxisAndSpindle(shortSegmentStepsAxisM3, (hv_AxisLegLength) * moveDirection_H, spindleShortLegSteps, (hv_SpindleLegLength) * moveDirection_V);
										break;
									}
									case ID_AXIS_4: // M4 Axis is primary
									{
										stopAll = GreekKey_Angular_AxisAndSpindle(shortSegmentStepsAxisM4, (hv_AxisLegLength)*moveDirection_H, spindleShortLegSteps, (hv_SpindleLegLength)*moveDirection_V);
										break;
									}
								}
							}
							else  // Actual
							{
								switch (configGreekKey.axisId)
								{
									case ID_AXIS_Z: // Z Axis
									{
										axisSteps = (int)(round((hv_AxisLegLength / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z)));
										break;
									}
									case ID_AXIS_X: // X Axis
									{
										if (configSetup.xAltX == 0)
										{
											axisSteps = (int)(round((hv_AxisLegLength / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X)));
										}
										else
										{
											axisSteps = (int)(round((hv_AxisLegLength / configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt)));
										}
										break;
									}
									case ID_AXIS_3: // M3 Axis
									{
										switch (configSetup.radialOrLinear_M3)
										{
											case RADIAL_M3:
											{
												axisSteps = (int)(DistanceToSteps_M3Radial(hv_AxisLegLength));
												break;
											}
											case LINEAR_M3:
											{
												axisSteps = (int)(DistanceToSteps_M3Linear(hv_AxisLegLength));
												break;
											}
										}
										break;
									}
									case ID_AXIS_4: // M4 Axis
									{
										switch (configSetup.radialOrLinear_M4)
										{
											case RADIAL_M4:
											{
												axisSteps = (int)(DistanceToSteps_M4Radial(hv_AxisLegLength));
												break;
											}
											case LINEAR_M4:
											{
												axisSteps = (int)(DistanceToSteps_M4Linear(hv_AxisLegLength));
												break;
											}
										}
										break;
									}

								}

								axisSteps = axisSteps * direction;
								spindleSteps = round((configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle) * (hv_SpindleLegLength / 360));
								stopAll = GreekKey_Angular_AxisAndSpindle(axisSteps, 1, spindleSteps, 1);
							}
							break;
						}
						case AXIAL: // Switch spindle and axis
						{
							if (configGreekKey.segmentOrActual == 2) // 2: Segment  
							{
								switch (configGreekKey.axisId)
								{
									case ID_AXIS_Z: //
									{
										stopAll = GreekKey_Angular_AxisAndSpindle(shortSegmentStepsAxisZ, (hv_SpindleLegLength) * moveDirection_V, (spindleShortLegSteps), (hv_AxisLegLength) * moveDirection_H);
										break;
									}
									case ID_AXIS_X: // 
									{
										stopAll = GreekKey_Angular_AxisAndSpindle(shortSegmentStepsAxisX, hv_SpindleLegLength * direction, spindleShortLegSteps, hv_AxisLegLength);
										break;
									}
									case ID_AXIS_3: // 
									{
										stopAll = GreekKey_Angular_AxisAndSpindle(shortSegmentStepsAxisM3, hv_SpindleLegLength * direction, spindleShortLegSteps, hv_AxisLegLength);
										break;
									}
									case ID_AXIS_4: // 
									{
										stopAll = GreekKey_Angular_AxisAndSpindle(shortSegmentStepsAxisM4, hv_SpindleLegLength * direction, spindleShortLegSteps, hv_AxisLegLength);
										break;
									}
								}
							}
							else  // Actual
							{
								switch (configGreekKey.axisId)
								{
									case ID_AXIS_Z: // Z Axis
									{
										axisSteps = round((hv_SpindleLegLength / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));
										break;
									}
									case ID_AXIS_X: // X Axis
									{
										if (configSetup.xAltX == 0)
										{
											axisSteps = round((hv_SpindleLegLength / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X));
										}
										else
										{
											axisSteps = round((hv_SpindleLegLength / configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt));
										}
										break;
									}
									case ID_AXIS_3: // M3 Axis
									{
										switch (configSetup.radialOrLinear_M3)
										{
											case RADIAL_M3:
											{
												axisSteps = DistanceToSteps_M3Radial(hv_SpindleLegLength);
												break;
											}
											case LINEAR_M3:
											{
												axisSteps = DistanceToSteps_M3Linear(hv_SpindleLegLength);
												break;
											}
										}
										break;
									}
									case ID_AXIS_4: // M4 Axis
									{
										switch (configSetup.radialOrLinear_M4)
										{
										case RADIAL_M4:
										{
											axisSteps = DistanceToSteps_M4Radial(hv_SpindleLegLength);
											break;
										}
										case LINEAR_M3:
										{
											axisSteps = DistanceToSteps_M4Linear(hv_SpindleLegLength);
											break;
										}
										}
										break;
									}
								}

								axisSteps = axisSteps * direction;
								spindleSteps = round((configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle) * (hv_AxisLegLength / 360));
								stopAll = GreekKey_Angular_AxisAndSpindle(axisSteps, 1, spindleSteps, 1);
							}

							break;
						}
					}

					if (!stopAll)
					{
						if (StopGreekKey())
						{
							goto EndLoops;
						}
					}
					else
					{
						goto EndLoops;
					}
					break;
				}
				case 73: // I - Move alternate axis in (Doesn't change for Radial or Axial)
				{
					if (configGreekKey.segmentOrActual == 2) // 2: Segment  
					{
						switch (configGreekKey.axisId)
						{
							case ID_AXIS_Z: // Z Axis is primary
							{
								stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisX, segmentMultiplier, DIR_CCW, false);
								SetEnable(ID_AXIS_X, false, true); // Allow depth of cut to be changed
								break;
							}
							case ID_AXIS_X: // X Axis is primary
							{
								stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisZ, segmentMultiplier, DIR_CCW, false);
								SetEnable(ID_AXIS_Z, false, true); // Allow depth of cut to be changed
								break;
							}
							case ID_AXIS_3: // M3 Axis is primary
							{
								stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisX, segmentMultiplier, DIR_CCW, false);
								SetEnable(ID_AXIS_X, false, true); // Allow depth of cut to be changed
								break;
							}
							case ID_AXIS_4: // M4 Axis is primary
							{
								stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisX, segmentMultiplier, DIR_CCW, false);
								SetEnable(ID_AXIS_X, false, true); // Allow depth of cut to be changed
								break;
							}
						}
					}
					else // Actual
					{
						switch (configGreekKey.axisId)
						{
							case ID_AXIS_Z: // Z Axis is primary
							{
								if (configSetup.xAltX == 0)
								{
									axisSteps = round((segmentMultiplier / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X));
								}
								else
								{
									axisSteps = round((segmentMultiplier / configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt));
								}
								break;
							}
							case ID_AXIS_X: // X Axis is primary
							{
								axisSteps = round((segmentMultiplier / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));
								break;
							}
							case ID_AXIS_3: // M3 Axis
							{
								switch (configSetup.radialOrLinear_M3)
								{
									case RADIAL_M3:
									{
										axisSteps = DistanceToSteps_M3Radial(segmentMultiplier);
										break;
									}
									case LINEAR_M3:
									{
										axisSteps = DistanceToSteps_M3Linear(segmentMultiplier);
										break;
									}
								}
								break;
							}
							case ID_AXIS_4: // M4 Axis
							{
								switch (configSetup.radialOrLinear_M4)
								{
								case RADIAL_M4:
								{
									axisSteps = DistanceToSteps_M4Radial(segmentMultiplier);
									break;
								}
								case LINEAR_M4:
								{
									axisSteps = DistanceToSteps_M4Linear(segmentMultiplier);
									break;
								}
								}
								break;
							}
						}

						// Uses actual value
						stopAll = GreekKey_Move_Axis(axisSteps, 1, DIR_CCW, false);
					}

					if (!stopAll)
					{
						if (StopGreekKey())
						{
							goto EndLoops;
						}
					}
					else
					{
						goto EndLoops;
					}

					break;
				}
				case 74: // J - Set M3Radius 
				{
					configSetup.radiusM3 = segmentMultiplier;
					SerialPrint("wepo ");
					SerialWrite(0x22);
					SerialPrint(segmentMultiplier);
					SerialWrite(0x22);
					eePromAddress = 688;
					SerialPrint(",");
					SerialPrint(eePromAddress);
					SerialPrint(nextionEnd);

					if (configGreekKey.axisId == ID_AXIS_3)
					{
						SerialPrint("pageProgram.t40.txt=");
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						SerialPrint(nextionEnd);
					}
					break;
				}
				case 75:// K - Enable/DisableStepper
				{
					if(enableDisableStepperID=="S")
					{ 
						if (segmentMultiplier == 0)
						{
							SetEnable(ID_SPINDLE, false, false);
						}
						else
						{
							SetEnable(ID_SPINDLE, true, false);
						}

					}
					else if (enableDisableStepperID == "X")
					{
						if (segmentMultiplier == 0)
						{
							SetEnable(ID_AXIS_X, false, false);
						}
						else
						{
							SetEnable(ID_AXIS_X, true, false);
						}
					}
					else if (enableDisableStepperID == "Z")
					{
						if (segmentMultiplier == 0)
						{
							SetEnable(ID_AXIS_Z, false, false);
						}
						else
						{
							SetEnable(ID_AXIS_Z, true, false);
						}
					}
					else if (enableDisableStepperID == "B") // ToDo Verify
					{
						if (segmentMultiplier == 0)
						{
							SetEnable(ID_AXIS_3, false, false);
						}
						else
						{
							SetEnable(ID_AXIS_3, true, false);
						}
					}
					else if (enableDisableStepperID == "D")// ToDo Verify
					{
						if (segmentMultiplier == 0)
						{
							SetEnable(ID_AXIS_4, false, false);
						}
						else
						{
							SetEnable(ID_AXIS_4, true, false);
						}
					}
					else if (enableDisableStepperID == "A")
					{
						switch (configGreekKey.axisId)
						{
							case ID_AXIS_Z: // Z Axis
							{
								if (segmentMultiplier == 0)
								{
									SetEnable(ID_AXIS_Z, false, false);
								}
								else
								{
									SetEnable(ID_AXIS_Z, true, false);
								}
								break;
							}
							case ID_AXIS_X: // Z Axis
							{
								if (segmentMultiplier == 0)
								{
									SetEnable(ID_AXIS_X, false, false);
								}
								else
								{
									SetEnable(ID_AXIS_X, true, false);
								}
								break;
							}
							case ID_AXIS_3: // M3 Axis
							{
								if (segmentMultiplier == 0)
								{
									SetEnable(ID_AXIS_3, false, false);
								}
								else
								{
									SetEnable(ID_AXIS_3, true, false);
								}

								break;
							}
							case ID_AXIS_4: // M4 Axis
							{
								if (segmentMultiplier == 0)
								{
									SetEnable(ID_AXIS_4, false, false);
								}
								else
								{
									SetEnable(ID_AXIS_4, true, false);
								}

								break;
							}
						}
					}

					break;
				}
				case 76: // L - Set M4Radius 
				{
					configSetup.radiusM4 = segmentMultiplier;
					SerialPrint("wepo ");
					SerialWrite(0x22);
					SerialPrint(segmentMultiplier);
					SerialWrite(0x22);
					eePromAddress = 664;
					SerialPrint(",");
					SerialPrint(eePromAddress);
					SerialPrint(nextionEnd);

					if (configGreekKey.axisId == ID_AXIS_4)
					{
						SerialPrint("pageProgram.t40.txt=");
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						SerialPrint(nextionEnd);
					}

					break;
				}
				case 78:  // N - Index page command
				{
					SerialPrint("wepo ");
					if (commandIndex == "J")
					{
						configIndex_Prime.indexId = segmentMultiplier;
						SerialPrint(segmentMultiplier);
						eePromAddress = 368;
					}
					else if (commandIndex == "N")
					{
						if (segmentMultiplier < 0)
						{						
							Index(DIR_CCW);
						}
						else
						{
							Index(DIR_CW);
						}

					}
					else if (commandIndex == "T")
					{
						// 1 = Divisions, 2 = Degrees
						switch (configIndex_Prime.indexId)
						{
							case 1:
							{
								configIndex_1.degreeOrDivision = segmentMultiplier;
								SerialPrint(segmentMultiplier);
								eePromAddress = 192;
								break;
							}
							case 2:
							{
								configIndex_2.degreeOrDivision = segmentMultiplier;
								SerialPrint(segmentMultiplier);
								eePromAddress = 160;
								break;
							}
							case 3:
							{
								configIndex_3.degreeOrDivision = segmentMultiplier;
								SerialPrint(segmentMultiplier);
								eePromAddress = 152;
								break;
							}
							case 4:
							{
								configIndex_4.degreeOrDivision = segmentMultiplier;
								SerialPrint(segmentMultiplier);
								eePromAddress = 428;
								break;
							}
							case 5:
							{
								configIndex_5.degreeOrDivision = segmentMultiplier;
								SerialPrint(segmentMultiplier);
								eePromAddress = 440;
								break;
							}
						}
						//ToDo: Update Nextion and EEPROM
					}
					else if (commandIndex == "D") // Size
					{
						int stepsPerRevolution = (int)(configSetup.microsteps_Spindle * configSetup.steps360_Spindle * configSetup.gearRatio_Spindle);
						double sizeInSteps_Degrees = stepsPerRevolution * (segmentMultiplier / 360);
						int32_t sizeInSteps_Divisions = stepsPerRevolution / segmentMultiplier;

						switch (configIndex_Prime.indexId)
						{
							case 1:
							{
								configIndex_1.sizeInUnits = segmentMultiplier;
								configIndex_1.sizeInSteps = sizeInSteps_Divisions;
								if (configIndex_1.degreeOrDivision == BY_DEGREES) // Degrees
								{

									configIndex_1.sizeInSteps = sizeInSteps_Degrees;
								}

								SerialWrite(0x22);
								SerialPrint(segmentMultiplier);
								SerialWrite(0x22);
								eePromAddress = 352;
								break;
							}
							case 2:
							{
								configIndex_2.sizeInUnits = segmentMultiplier;
								configIndex_2.sizeInSteps = sizeInSteps_Divisions;
								if (configIndex_2.degreeOrDivision == BY_DEGREES) // Degrees
								{

									configIndex_2.sizeInSteps = sizeInSteps_Degrees;
								}

								SerialWrite(0x22);
								SerialPrint(segmentMultiplier);
								SerialWrite(0x22);
								eePromAddress = 360;
								break;
							}
							case 3:
							{
								configIndex_3.sizeInUnits = segmentMultiplier;
								configIndex_3.sizeInSteps = sizeInSteps_Divisions;
								if (configIndex_3.degreeOrDivision == BY_DEGREES) // Degrees
								{

									configIndex_3.sizeInSteps = sizeInSteps_Degrees;
								}

								SerialWrite(0x22);
								SerialPrint(segmentMultiplier);
								SerialWrite(0x22);
								eePromAddress = 580;
								break;
							}
							case 4:
							{
								configIndex_4.sizeInUnits = segmentMultiplier;
								configIndex_4.sizeInSteps = sizeInSteps_Divisions;
								if (configIndex_4.degreeOrDivision == BY_DEGREES) // Degrees
								{

									configIndex_4.sizeInSteps = sizeInSteps_Degrees;
								}

								SerialWrite(0x22);
								SerialPrint(segmentMultiplier);
								SerialWrite(0x22);
								eePromAddress = 672;
								break;
							}
							case 5:
							{
								configIndex_5.sizeInUnits = segmentMultiplier;
								configIndex_5.sizeInSteps = sizeInSteps_Divisions;
								if (configIndex_5.degreeOrDivision == BY_DEGREES) // Degrees
								{

									configIndex_5.sizeInSteps = sizeInSteps_Degrees;
								}

								SerialWrite(0x22);
								SerialPrint(segmentMultiplier);
								SerialWrite(0x22);
								eePromAddress = 680;
								break;
							}
						}
						
					}
					// Active Axis
					else if (commandIndex == "B") // M3 active
					{
						configIndex_Prime.axisId = segmentMultiplier;
						SerialPrint(segmentMultiplier);
						eePromAddress = 192;

					}
					else if (commandIndex == "M") // M4 active
					{

					}
					else if (commandIndex == "S") // Spindle active
					{

					}


					SerialPrint(",");
					SerialPrint(eePromAddress);
					SerialPrint(nextionEnd);
					break;
				}
				case 79: // O - Move alternate axis out (Doesn't change for Radial or Axial)
				{
					if (configGreekKey.segmentOrActual == 2) // 2: Segment  
					{
						switch (configGreekKey.axisId)
						{
							case ID_AXIS_Z: // Z Axis is primary, so use X to move cutter away from workpiece
							case ID_AXIS_3: // Assumes toolpath is on the outside of the workpiece
							case ID_AXIS_4: // Assumes toolpath is on the outside of the workpiece
							{
								stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisX, segmentMultiplier, DIR_CW, false);
								break;
							}
							case ID_AXIS_X: // X Axis is primary, so use Z to move cutter away from workpiece
							{
								stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisZ, segmentMultiplier, DIR_CW, false);
								break;
							}
						}
					}
					else // Actual
					{
						switch (configGreekKey.axisId)
						{
							case ID_AXIS_Z: // Z Axis is primary
							case ID_AXIS_3:
							case ID_AXIS_4:
							{
								if (configSetup.xAltX == 0)
								{
									axisSteps = round((segmentMultiplier / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X));
								}
								else
								{
									axisSteps = round((segmentMultiplier / configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt));
								}
								break;
							}
							case ID_AXIS_X: // X Axis is primary
							{
								axisSteps = round((segmentMultiplier / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));
								break;
							}
						}

						// Uses actual value
						stopAll = GreekKey_Move_Axis(axisSteps, 1, DIR_CW, false);
					}

					if (!stopAll)
					{
						if (StopGreekKey())
						{
							goto EndLoops;
						}
					}
					else
					{
						goto EndLoops;
					}

					break;
				}
				case 80: // P - Pause in seconds
				{
					MilliDelay(segmentMultiplier * 1000);
					break;
				}
				case 81: //Q - MultiSync page 
				{
					Serial.print("^^^^Q: ");
					Serial.println(commandMultiSync);
					Serial.print("segmentMultiplier: ");
					Serial.println(segmentMultiplier);

					int direction = 0;
					int multiAxisChecked = 0;
					////const char* iniValue = "SpeedPercentage_Spindle";
					////int eePromAddress_Nextion = 88;

					Serial.print("++++++++++++commandMultiSync: ");
					Serial.println(commandMultiSync);

					SerialPrint("wepo ");

					if (commandMultiSync == "Q")
					{
						Serial.println("Execute MultiSync page");

						Multi_Sync();
					}
					else if (commandMultiSync == "A")
					{
						// X target
						configMulti.targetDistance_X = segmentMultiplier;
						EEPROM.put(eePromAddress_Multi, configMulti);

						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 140;



#ifdef DEBUG
						Serial.print("2.configMulti.targetDistance_X: ");
						Serial.println(configMulti.targetDistance_X);
#endif // DEBUG
					}
					else if (commandMultiSync == "B")
					{
						// X waves
						configMulti.waves_X = segmentMultiplier;
#ifdef DEBUG
						Serial.print("configMulti.waves_X: ");
						Serial.println(configMulti.waves_X);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);

						//SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						//SerialWrite(0x22);
						eePromAddress = 56;
					}
					else if (commandMultiSync == "C")
					{
						//  X direction
						if (segmentMultiplier == 3)
						{
							direction = (-1);
						}
						else
						{
							direction = (1);
						}

						configMulti.direction_X = direction;

						dirInt = static_cast<int>(segmentMultiplier);
						SerialPrint(dirInt);
						eePromAddress = 720;
#ifdef DEBUG
						Serial.print("X ");
#endif // DEBUG
					}
					else if (commandMultiSync == "D")
					{
						Serial.print("			segmentMultiplier: ");
						Serial.println(segmentMultiplier);
						Serial.print("			configMulti.multiAxesIDs: ");
						Serial.println(configMulti.multiAxesIDs);

						configMulti.checked_X = segmentMultiplier;
						configMulti.multiAxesIDs = configMulti.checked_Z + configMulti.checked_X + configMulti.checked_M3 + configMulti.checked_M4 + configMulti.checked_Spindle;

						//////  X checked
						////multiAxisChecked = 2 & configMulti.multiAxesIDs; // X
						////if (multiAxisChecked == 2) // X currently checked
						////{
						////	if (segmentMultiplier != 1) // Uncheck X
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs-2;
						////	}

						////}
						////else // X currently unchecked
						////{
						////	if (segmentMultiplier == 1) // Check X
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs+2;
						////	}

						////}

						Serial.print("			multiAxisChecked: ");
						Serial.println(multiAxisChecked);
						Serial.print("			configMulti.multiAxesIDs: ");
						Serial.println(configMulti.multiAxesIDs);

#ifdef DEBUG
						Serial.print("configMulti.multiAxesIDs:  ");
						Serial.println(configMulti.multiAxesIDs);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);

						SerialPrint(segmentMultiplier);
						eePromAddress = 164;

						///*value0 = configMulti.speedPercent_Spindle;
						//value8 = configMulti.axisId;
						//value16 = configMulti.multiAxesIDs;
						//value24 = 0;
						//SendPackedData(eePromAddress_Nextion);*/

					}
					else if (commandMultiSync == "E")
					{
						// Z target
						configMulti.targetDistance_Z = segmentMultiplier;
						EEPROM.put(eePromAddress_Multi, configMulti);

						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 652;
					}
					else if (commandMultiSync == "F")
					{
						// Z waves
						configMulti.waves_Z = segmentMultiplier;
#ifdef DEBUG
						Serial.print("configMulti.waves_Z: ");
						Serial.println(configMulti.waves_Z);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);

						//SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						//SerialWrite(0x22);
						eePromAddress = 44;
					}
					else if (commandMultiSync == "G")
					{
						// Z direction
						if (segmentMultiplier == 3)
						{
							direction = (-1);
						}
						else
						{
							direction = (1);
						}

						configMulti.direction_Z = direction;

						dirInt = static_cast<int>(segmentMultiplier);
						SerialPrint(dirInt);
						eePromAddress = 716;
#ifdef DEBUG
						Serial.print("Z ");
#endif // DEBUG
					}
					else if (commandMultiSync == "H")
					{
						//  Z checked
						Serial.print("			segmentMultiplier: ");
						Serial.println(segmentMultiplier);
						////Serial.print("			configMulti.multiAxesIDs: ");
						////Serial.println(configMulti.multiAxesIDs);

						////multiAxisChecked = 1 & configMulti.multiAxesIDs; // Z
						////if (multiAxisChecked == 1) // Z currently checked
						////{
						////	if (segmentMultiplier != 1) // Uncheck Z
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs - 1;
						////	}

						////}
						////else // Z currently unchecked
						////{
						////	if (segmentMultiplier == 1) // Check Z
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs + 1;
						////	}

						////}
						////Serial.print("			multiAxisChecked: ");
						////Serial.println(multiAxisChecked);
						////Serial.print("			configMulti.multiAxesIDs: ");
						////Serial.println(configMulti.multiAxesIDs);

						configMulti.checked_Z = segmentMultiplier;
						configMulti.multiAxesIDs = configMulti.checked_Z + configMulti.checked_X + configMulti.checked_M3 + configMulti.checked_M4 + configMulti.checked_Spindle;


#ifdef DEBUG
						Serial.print("configMulti.multiAxesIDs:  ");
						Serial.println(configMulti.multiAxesIDs);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);
						SerialPrint(segmentMultiplier);
						eePromAddress = 208;

						////value0 = configMulti.speedPercent_Spindle;
						////value8 = configMulti.axisId;
						////value16 = configMulti.multiAxesIDs;
						////value24 = 0;
						////SendPackedData(eePromAddress_Nextion);
					}
					else if (commandMultiSync == "I")
					{
						// M3 target
						configMulti.targetDistance_M3 = segmentMultiplier;
						EEPROM.put(eePromAddress_Multi, configMulti);

						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 244;
					}
					else if (commandMultiSync == "J")
					{
						// M3 waves
						configMulti.waves_M3 = segmentMultiplier;
#ifdef DEBUG
						Serial.print("configMulti.waves_M3: ");
						Serial.println(configMulti.waves_M3);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);

						//SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						//SerialWrite(0x22);
						eePromAddress = 84;
					}
					else if (commandMultiSync == "K")
					{
						// M3 direction
						if (segmentMultiplier == 3)
						{
							direction = (-1);
						}
						else
						{
							direction = (1);
						}

						configMulti.direction_M3 = direction;

						dirInt = static_cast<int>(segmentMultiplier);
						SerialPrint(dirInt);
						eePromAddress = 724;
#ifdef DEBUG
						Serial.print("M3 ");
#endif // DEBUG
					}
					else if (commandMultiSync == "L")
					{
						//  M3 checked
						Serial.print("			segmentMultiplier: ");
						Serial.println(segmentMultiplier);
						////Serial.print("			configMulti.multiAxesIDs: ");
						////Serial.println(configMulti.multiAxesIDs);

						////multiAxisChecked = 4 & configMulti.multiAxesIDs; // M3
						////if (multiAxisChecked == 4) // M3 currently checked
						////{
						////	if (segmentMultiplier != 1) // Uncheck M3
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs - 4;
						////	}

						////}
						////else // M3 currently unchecked
						////{
						////	if (segmentMultiplier == 1) // Check M3
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs + 4;
						////	}

						////}
						////Serial.print("			multiAxisChecked: ");
						////Serial.println(multiAxisChecked);
						////Serial.print("			configMulti.multiAxesIDs: ");
						////Serial.println(configMulti.multiAxesIDs);

						configMulti.checked_M3 = segmentMultiplier;
						configMulti.multiAxesIDs = configMulti.checked_Z + configMulti.checked_X + configMulti.checked_M3 + configMulti.checked_M4 + configMulti.checked_Spindle;


#ifdef DEBUG
						Serial.print("configMulti.multiAxesIDs:  ");
						Serial.println(configMulti.multiAxesIDs);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);
						SerialPrint(segmentMultiplier);
						eePromAddress = 212;
						////value0 = configMulti.speedPercent_Spindle;
						////value8 = configMulti.axisId;
						////value16 = configMulti.multiAxesIDs;
						////value24 = 0;
						////SendPackedData(eePromAddress_Nextion);
					}
					else if (commandMultiSync == "M")
					{
						// M4 target
						configMulti.targetDistance_M4 = segmentMultiplier;
						EEPROM.put(eePromAddress_Multi, configMulti);

						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 256;
					}
					else if (commandMultiSync == "N")
					{
						// M4 waves
						configMulti.waves_M4 = segmentMultiplier;
#ifdef DEBUG
						Serial.print("configMulti.waves_M4: ");
						Serial.println(configMulti.waves_M4);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);

						//SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						//SerialWrite(0x22);
						eePromAddress = 108;
					}
					else if (commandMultiSync == "O")
					{
						//  M4 direction
						if (segmentMultiplier == 3)
						{
							direction = (-1);
						}
						else
						{
							direction = (1);
						}

						configMulti.direction_M4 = direction;

						dirInt = static_cast<int>(segmentMultiplier);
						SerialPrint(dirInt);
						eePromAddress = 728;
#ifdef DEBUG
						Serial.print("M4 ");
#endif // DEBUG
					}
					else if (commandMultiSync == "P")
					{
						//  M4 checked
						Serial.print("			segmentMultiplier: ");
						Serial.println(segmentMultiplier);
						////Serial.print("			configMulti.multiAxesIDs: ");
						////Serial.println(configMulti.multiAxesIDs);

						////multiAxisChecked = 8 & configMulti.multiAxesIDs; // M4
						////if (multiAxisChecked == 8) // M4 currently checked
						////{
						////	if (segmentMultiplier != 1) // Uncheck M4
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs - 8;
						////	}

						////}
						////else // M4 currently unchecked
						////{
						////	if (segmentMultiplier == 1) // Check M4
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs + 8;
						////	}

						////}
						////Serial.print("			multiAxisChecked: ");
						////Serial.println(multiAxisChecked);
						////Serial.print("			configMulti.multiAxesIDs: ");
						////Serial.println(configMulti.multiAxesIDs);

						configMulti.checked_M4 = segmentMultiplier;
						configMulti.multiAxesIDs = configMulti.checked_Z + configMulti.checked_X + configMulti.checked_M3 + configMulti.checked_M4 + configMulti.checked_Spindle;


#ifdef DEBUG
						Serial.print("configMulti.multiAxesIDs:  ");
						Serial.println(configMulti.multiAxesIDs);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);
						SerialPrint(segmentMultiplier);
						eePromAddress = 376;
						////value0 = configMulti.speedPercent_Spindle;
						////value8 = configMulti.axisId;
						////value16 = configMulti.multiAxesIDs;
						////value24 = 0;
						////SendPackedData(eePromAddress_Nextion);
					}
					else if (commandMultiSync == "R")
					{
						// Run MultiSync return
						ReturnToStartPosition_Multi();

					}
					else if (commandMultiSync == "S")
					{
						// Spindle target
						configMulti.targetDistance_Spindle = segmentMultiplier;
#ifdef DEBUG
						Serial.print("targetDistance_Spindle:");
						Serial.println(configMulti.targetDistance_Spindle);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);

						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 388;
					}
					else if (commandMultiSync == "T")
					{
						// Spindle waves
						configMulti.waves_Spindle = segmentMultiplier;
#ifdef DEBUG
						Serial.print("configMulti.waves_Spindle: ");
						Serial.println(configMulti.waves_Spindle);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);

						//SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						//SerialWrite(0x22);
						eePromAddress = 148;
					}
					else if (commandMultiSync == "U")
					{
						//  Spindle direction
						if (segmentMultiplier == 3)
						{
							direction = (-1);
						}
						else
						{
							direction = (1);
						}

						configMulti.direction_Spindle = direction;

						dirInt = static_cast<int>(segmentMultiplier);
						SerialPrint(dirInt);
						eePromAddress = 712;
#ifdef DEBUG
						Serial.print("Spindle ");
#endif // DEBUG
					}
					else if (commandMultiSync == "V")
					{
						//  Spindle checked
						Serial.print("			segmentMultiplier: ");
						Serial.println(segmentMultiplier);
						////Serial.print("			configMulti.multiAxesIDs: ");
						////Serial.println(configMulti.multiAxesIDs);

						////multiAxisChecked = 16 & configMulti.multiAxesIDs; // Spindle
						////if (multiAxisChecked == 16) // Spindle currently checked
						////{
						////	if (segmentMultiplier != 1) // Uncheck Spindle
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs - 16;
						////	}

						////}
						////else // Spindle currently unchecked
						////{
						////	if (segmentMultiplier == 1) // Check Spindle
						////	{
						////		configMulti.multiAxesIDs = configMulti.multiAxesIDs + 16;
						////	}

						////}
						////Serial.print("			multiAxisChecked: ");
						////Serial.println(multiAxisChecked);
						////Serial.print("			configMulti.multiAxesIDs: ");
						////Serial.println(configMulti.multiAxesIDs);

						configMulti.checked_Spindle = segmentMultiplier;
						configMulti.multiAxesIDs = configMulti.checked_Z + configMulti.checked_X + configMulti.checked_M3 + configMulti.checked_M4 + configMulti.checked_Spindle;


#ifdef DEBUG
						Serial.print("configMulti.multiAxesIDs:  ");
						Serial.println(configMulti.multiAxesIDs);
#endif // DEBUG
						EEPROM.put(eePromAddress_Multi, configMulti);
						SerialPrint(segmentMultiplier);
						eePromAddress = 420;
						////value0 = configMulti.speedPercent_Spindle;
						////value8 = configMulti.axisId;
						////value16 = configMulti.multiAxesIDs;
						////value24 = 0;
						////SendPackedData(eePromAddress_Nextion);
					}
				}
				case 82: // R - Rose page command
				{
					SerialPrint("wepo ");
					if (commandRose == "R") // Run Rose page
					{
						if (segmentMultiplier < 0)
						{
							RoseRadial(DIR_CCW);
						}
						else
						{
							RoseRadial(DIR_CW);
						}

					}
					else if (commandRose == "N") // Set n
					{
						configRose.n = segmentMultiplier;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 644;
					}
					else if (commandRose == "D") // Set d
					{
						configRose.d = segmentMultiplier;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 468;
					}
					else if (commandRose == "S") // Set spindle revolutions
					{
						configRose.spindleRevolutions = segmentMultiplier;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						eePromAddress = 600;

						Serial.print("wepo ");
						Serial.print(segmentMultiplier);
						Serial.print(",");
						Serial.print(eePromAddress);
					}
					else if (commandRose == "A") // Set axis distance
					{
						SerialWrite(0x22);
						switch (configRose.axisId)
						{
							case ID_AXIS_Z:
							{
								configRose.amplitude_Z = segmentMultiplier;
								SerialPrint(segmentMultiplier);
								SerialWrite(0x22);
								eePromAddress = 276;
								break;
							}
							case ID_AXIS_X:
							{
								configRose.amplitude_X = segmentMultiplier;
								SerialPrint(segmentMultiplier);
								SerialWrite(0x22);
								eePromAddress = 284;
								break;
							}
							case ID_AXIS_3:
							{
								configRose.amplitude_M3 = segmentMultiplier;
								SerialPrint(segmentMultiplier);
								SerialWrite(0x22);
								eePromAddress = 520;
								break;
							}
							case ID_AXIS_4:
							{
								configRose.amplitude_M4 = segmentMultiplier;
								SerialPrint(segmentMultiplier);
								SerialWrite(0x22);
								eePromAddress = 68;
								break;
							}
						}

					}
					SerialPrint(",");
					SerialPrint(eePromAddress);
					SerialPrint(nextionEnd);
					break;
				}
				case 84:  // T - Two axes synchronized
				{
					stopAll = GreekKey_Angular_TwoAxes(moveDirection);
					if (!stopAll)
					{
						if (StopGreekKey())
						{
							goto EndLoops;
						}
					}
					else
					{
						goto EndLoops;
					}
					break;
				}
				case 86:  // V - Recip page command
				{
					SerialPrint("wepo ");
					if (commandRecip == "T") // Radial or Axial
					{
						// 0 = Radial, 1 = Axial
						configRec.radial_Axial = segmentMultiplier;
						SerialPrint(segmentMultiplier);
						eePromAddress = 560;
					}
					else if (commandRecip == "K") // Style
					{
						// 1 = V, 2 = sawtooth, 3 = square wave
						configRec.style = segmentMultiplier;
						SerialPrint(segmentMultiplier);
						eePromAddress = 564;
					}
					else if (commandRecip == "V") // Run Recip page
					{

						int waveDir = DIR_CW;
						if (segmentMultiplier < 0)
						{
							waveDir = DIR_CCW;
						}

						Reciprocate(waveDir);
					}
					else if (commandRecip == "W")
					{
						if (configRec.radial_Axial == 0)//Radial
						{
							configRec.waves_Radial = segmentMultiplier;
							SerialPrint(segmentMultiplier);
							eePromAddress = 556;
						}
						else
						{
							configRec.waves_Axial = segmentMultiplier;
							SerialPrint(segmentMultiplier);
							eePromAddress = 740;
						}
						
						//ToDo: Update Nextion and EEPROM
					}
					else if (commandRecip == "S") // Spindle degrees/amplitude
					{
						if (configRec.radial_Axial == 0)//Radial
						{
							configRec.degrees_Radial_Spindle = segmentMultiplier;
							eePromAddress = 308;
							SerialWrite(0x22);
							SerialPrint(segmentMultiplier);
							SerialWrite(0x22);
						}
						else
						{
							configRec.amplitude_Axial_Spindle = segmentMultiplier;
							eePromAddress = 744;
							SerialWrite(0x22);
							SerialPrint(segmentMultiplier);
							SerialWrite(0x22);
						}
						//ToDo: Update Nextion and EEPROM
					}
					else if (commandRecip == "A") // Axis distance/amplitude
					{
						if (configRec.radial_Axial == 0)//Radial
						{
							configRec.amplitude_Radial_Axis = segmentMultiplier;
							eePromAddress = 232;
							SerialWrite(0x22);
							SerialPrint(segmentMultiplier);
							SerialWrite(0x22);
						}
						else
						{
							configRec.distance_Axial_Axis = segmentMultiplier;
							eePromAddress = 324;
							SerialWrite(0x22);
							SerialPrint(segmentMultiplier);
							SerialWrite(0x22);
						}	
					}

					else if (commandRecip == "C") // Spindle Change
					{
							configRec.retro_SpindleChange = segmentMultiplier;
							eePromAddress = 704;
							SerialWrite(0x22);
							SerialPrint(segmentMultiplier);
							SerialWrite(0x22);
					}
					else if (commandRecip == "H") // Axis Change
					{
						configRec.retro_AxisChange = segmentMultiplier;
						eePromAddress = 908;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
					}
					else if (commandRecip == "P") // Phase Start
					{
						configRec.sine_PhaseStartDegrees = segmentMultiplier;
						eePromAddress = 508;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
					}
					else if (commandRecip == "G") // Segments
					{
						configRec.sine_SegmentsPerWave = segmentMultiplier;
						eePromAddress = 432;
						SerialWrite(0x22);
						SerialPrint(segmentMultiplier);
						SerialWrite(0x22);
						}
					SerialPrint(",");
					SerialPrint(eePromAddress);
					SerialPrint(nextionEnd);
					break;
				}
				case 87: // W - Count identifier
				{
					// Count identifier
					break;
				}
				case 88: // X - X axis
				{
					selectedAxis = configGreekKey.axisId;
					configGreekKey.axisId = ID_AXIS_X;
					if (configGreekKey.segmentOrActual == 2) // 2: Segment  
					{
						stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisX, segmentMultiplier, DIR_CW, true);
					}
					else  //3: Actual
					{
						if (configSetup.xAltX == 0)
						{
							axisSteps = round((segmentMultiplier / configSetup.distancePerRev_X) * (configSetup.steps360_X * configSetup.microsteps_X));
						}
						else
						{
							axisSteps = round((segmentMultiplier / configSetup.distancePerRev_XAlt) * (configSetup.steps360_XAlt * configSetup.microsteps_XAlt));
						}

						// Negative axisSteps will move CCW
						stopAll = GreekKey_Move_Axis(axisSteps, 1, DIR_CW, true);
					}

					configGreekKey.axisId = selectedAxis;
					if (stopAll)
					{
						goto EndLoops;
					}
					break;
				}
				case 90: // Z - Z axis
				{
					selectedAxis = configGreekKey.axisId;
					configGreekKey.axisId = ID_AXIS_Z;
					if (configGreekKey.segmentOrActual == 2) // 2: Segment  
					{
						stopAll = GreekKey_Move_Axis(shortSegmentStepsAxisZ, segmentMultiplier, DIR_CW, true);
					}
					else  //3: Actual
					{

						axisSteps = round((segmentMultiplier / configSetup.distancePerRev_Z) * (configSetup.steps360_Z * configSetup.microsteps_Z));
						// Negative axisSteps will move CCW
						stopAll = GreekKey_Move_Axis(axisSteps, 1, DIR_CW, true);
					}

					configGreekKey.axisId = selectedAxis;
					if (stopAll)
					{
						goto EndLoops;
					}

					break;
				}


			} // End Switch(moveType)

			stopAll = StopGreekKey();

			if (stopAll)
			{
				goto EndLoops;
			}

			if (exitInnerForLoop)
			{
#ifdef VERBOSE
				Serial.println("ExitInnerForLoop>>>>>>>>");
#endif // VERBOSE

				break;
			}
		}// End Inner loop

		MilliDelay(100);

	}

EndLoops:
		// Update Nextion


	if (limitTriggered || eStopTriggered)
	{
#ifdef VERBOSE
		Serial.print("limitTriggered: ");
		Serial.print(limitTriggered);
		Serial.print("  ");
		Serial.println(eStopTriggered);
#endif // VERBOSE
	}
	else
	{
#ifdef VERBOSE
		Serial.print("limitTriggered: ");
		Serial.print(limitTriggered);
		Serial.print("  ");
		Serial.println(eStopTriggered);
#endif // VERBOSE

		SerialPrint("pageProgram.va0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("pageProgram.bt1.val=0");
		SerialPrint(nextionEnd);
	}

	SerialPrint("pageProgram.bt3.val=0");
	SerialPrint(nextionEnd);
	SerialPrint("pageProgram.bt2.val=0");
	SerialPrint(nextionEnd);


	degrees_Spindle = StepsToDegrees(endPosition_Spindle, ID_SPINDLE);
	switch (configGreekKey.axisId)
	{
		case ID_AXIS_Z: // Z Axis
		{
			distance_Axis = StepsToDistance_Axis(endPosition_Axis, ID_AXIS_Z);
			break;
		}
		case ID_AXIS_X: // X Axis
		{
			distance_Axis = StepsToDistance_Axis(endPosition_Axis, ID_AXIS_X);
			break;
		}
		case ID_AXIS_3: // M3 Axis
		{
			// ToDo: Verify Linear
			distance_Axis = StepsToDistance_Axis(endPosition_Axis, ID_AXIS_3);
			break;
		}
		case ID_AXIS_4: // M4 Axis
		{
			// ToDo: 
			distance_Axis = StepsToDistance_Axis(endPosition_Axis, ID_AXIS_4);
			break;
		}
	}

	SetEnable(ID_SPINDLE, false, true);
	SetEnable(ID_AXIS_Z, false, true);
	SetEnable(ID_AXIS_X, false, true);
	SetEnable(ID_AXIS_3, false, true);
	SetEnable(ID_AXIS_4, false, true);

	// 0 = Change to disabled, 1 = keep enabled
	if (configSetup.keepSteppersEnabled == 1)
	{
		SerialPrint("pageProgram.bt10.val=1"); // 0 = enabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageProgram.bt11.val=1"); // 0 = enabled
		SerialPrint("\xFF\xFF\xFF");
	}
	else
	{
		SerialPrint("pageProgram.bt10.val=0"); // 1 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageProgram.bt10.txt="); // 1 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");

		SerialPrint("pageProgram.bt11.val=0"); // 1 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageProgram.bt11.txt="); // 1 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");
	}
}

/// <summary>
/// GreekKey_Pause
/// </summary>
/// <comment>
/// Pauses Greek Key based on setting in a Greek Key file
/// </comment>
/// <param name="timeout">Pause in seconds</param>
/// <returns></returns>
void GreekKey_Pause(unsigned long timeout)
{
	MilliDelay(timeout*1000);
}

/// <summary>
/// Serial Print
/// </summary>
/// <comment>
/// Prints data to USB and Bluetooth serial ports.  Only one will be active.
/// </comment>
/// <param name="text">Text to send</param>
/// <returns></returns>
void SerialPrint(String text, int decimalPlaces)
{
	switch (serialId)
	{
		case 0:
		{
			Serial.print(text);
			break;
		}
		case 1:
		{
				Serial1.print(text);
			break;
		}
		//case 2:
		//{
		//	Serial2.print(text);
		//	break;
		//}
		case 3:
		{
			Serial3.print(text);
			break;
		}
#ifndef TEENSY_32

		case 4:
		{
			Serial4.print(text);
			break;
		}
#endif // !TEENSY_32
	}
}

/// <summary>
/// Serial Print
/// </summary>
/// <comment>
/// Prints data to USB and Bluetooth serial ports.  Only one will be active.
/// </comment>
/// <param name="number">Float to send</param>
/// <returns></returns>
void SerialPrint(float number, int decimalPlaces)
{
	int trim = PrintFloat(number);
	switch (serialId)
	{
	case 0:
	{
		Serial.print(number, trim);
		break;
	}
	case 1:
	{
		Serial1.print(number, trim);
		break;
	}
	//case 2:
	//{
	//	Serial2.print(number, trim);
	//	break;
	//}
	case 3:
	{
		Serial3.print(number, trim);
		break;
	}
#ifndef TEENSY_32
	case 4:
	{
		Serial4.print(number, trim);
		break;
	}
#endif // Teensy_32
	}
}

/// <summary>
/// PrintFloat
/// </summary>
/// <comment>
/// Gets decimal place of a float
/// </comment>
/// <param name="floatValue">Float</param>
/// <returns>Decimal places</returns>
int PrintFloat(float floatValue) {
	int decimalPlaces;
	float tempValue = floatValue;

	for (decimalPlaces = 0; decimalPlaces < 6; decimalPlaces++) 
	{

		if (tempValue == (long)tempValue)
		{ 
			break;
		}
		tempValue *= 10.0;  // Shift left one decimal digit
	}

	return decimalPlaces;
}


/// <summary>
/// Serial Write
/// </summary>
/// <comment>
/// Writes data to USB and Bluetooth serial ports.  Only one will be active.
/// </comment>
/// <param name="text">Char to send</param>
/// <returns></returns>
void SerialWrite(char text)
{
	switch (serialId)
	{
		case 0:
		{
			Serial.write(text);
			break;
		}
		case 1:
		{
			Serial1.write(text);
			break;
		}
		//case 2:
		//{
		//	Serial2.write(text);
		//	break;
		//}
		case 3:
		{
			Serial3.write(text);
			break;
		}
#ifndef TEENSY_32
		case 4:
		{
			Serial4.write(text);
			break;
		}
#endif //Teensy 32
	}
}

/// <summary>
/// Serial Print Line
/// </summary>
/// <comment>
/// Prints data to USB and Bluetooth serial ports.  Only one will be active.
/// </comment>
/// <param name="text">Text to send</param>
/// <returns></returns>
void SerialPrintln(String text)
{
	Serial.println(text);
	Serial1.println(text);
	//Serial2.println(text);
	Serial3.println(text);
#ifndef TEENSY_32
	Serial4.println(text);
#endif // Teensy 32
}

/// <summary>
/// Serial Read
/// </summary>
/// <comment>
/// Gets data from USB or Bluetooth serial ports.  Only one will be active.
/// </comment>
/// <param name="serialId">Id of serial port</param>
/// <returns>Integer</returns>
int SerialRead(int serialPortId)
{
	int incomingData = 0;

	switch (serialPortId)
	{
		case 0:
		{
			incomingData = Serial.read();
			break;
		}
		case 1:
		{
			incomingData = Serial1.read();
			break;
		}
		//case 2:
		//{
		//	incomingData = Serial2.read();
		//	break;
		//}
		case 3:
		{
			incomingData = Serial3.read();
			break;
		}
#ifndef TEENSY_32
		case 4:
		{
			incomingData = Serial4.read();
			break;
		}
#endif // Teensy_32
	}

	return incomingData;
}

void SerialInitialize()
{
	//Serial1.begin(512000);
	Serial1.begin(921600);
	MilliDelay(15);
	Serial1.print("bauds=921600");
	//Serial1.print("bauds=512000");
	Serial1.print(nextionEnd);
	MilliDelay(15);

	if (Serial1.available() > 0)
	{
		serialId = 1;
#ifdef DEBUG
		Serial.print("1-serialId: ");
		Serial.println(serialId);
#endif // Debug

		Serial1.print("bkcmd=0");  // Set Nextion to return NO replies to each command
		Serial1.print(nextionEnd);
	}
	else
	{
		Serial.println("Serial1: Not found.");
	}
			
	if(serialId !=1)
	{ 
		//Serial2.begin(512000);
		Serial2.begin(921600);
		MilliDelay(15);
		Serial2.print("bauds=921600");
		//Serial2.print("bauds=512000");
		Serial2.print(nextionEnd);
		MilliDelay(15);

		if (Serial2.available() > 0)
		{
			serialId = 2;
#ifdef DEBUG
			Serial.print("2-serialId: ");
			Serial.println(serialId);
#endif // Debug

			Serial2.print("bkcmd=0");  // Set Nextion to return NO replies to each command
			Serial2.print(nextionEnd);
		}
		else
		{
			Serial.println("Serial2: Not found.");
		}

	}

	// Serial 3
	if (serialId > 4)
	{
		//Serial3.begin(512000);
		Serial3.begin(921600);
		//Serial3.begin(512000);
		MilliDelay(15);
		Serial3.print("bauds=921600");
		//Serial3.print("bauds=512000");
		Serial3.print(nextionEnd);
		MilliDelay(15);

		if (Serial3.available() > 0)
		{
			serialId = 3;
#ifdef DEBUG
			Serial.print("3-serialId: ");
			Serial.println(serialId);
#endif // Debug

			Serial3.print("bkcmd=0");  // Set Nextion to return NO replies to each command
			Serial3.print(nextionEnd);
		}
		else
		{
			Serial.println("Serial3: Not found.");
		}
	}

#ifdef DEBUG
	Serial.print("serialId: ");
	Serial.println(serialId);
#endif // Debug
}

/// <summary>
/// Serial Available
/// </summary>
/// <comment>
/// Verifies a Serial port is active
/// Serial is USB connected to PC
/// Serial3 is connected to pins 0 and 1 (Nextion LCD)
/// </comment>
/// <returns>SerialId. -1 if no serial port is active</returns>
int SerialAvailable()
{
	int serialId = 0;// -1;

	if (Serial1.available() > 0)
	{
		serialId = 1;
	}
	//else if (Serial2.available() > 0)
	//{
	//	serialId = 2;
	//}
	else if (Serial3.available() > 0)
	{
		serialId = 3;
	}
#ifndef TEENSY_32
	else if (Serial4.available() > 0)
	{
		serialId = 4;
	}
#endif // Teensy 32
	return serialId;
}

/// <summary>
/// Get a filename from serial
/// </summary>
/// <returns></returns>
void GetFilenameFromSerial()
{
	const int bufferLength = 13;
	char input = 0;
	int i;

#ifdef DEBUG
	Serial.println("Enter GetFilenameFromSerial ");
	Serial.print("pageCallerId: ");
	Serial.println(pageCallerId);
#endif // DEBUG

	switch (pageCallerId)
	{
		case PAGE_INDEX:
		{
			// Clear fileNameIndex
			memset(fileNameIndex, 0, sizeof(fileNameIndex));
			break;
		}
		case PAGE_PROGRAM:
		{
			// Clear fileNameProgram
			memset(fileNameProgram, 0, sizeof(fileNameProgram));
			//memset(fileNameProgram, 0, 12);
			break;
		}
		case PAGE_INI:
		{
			// Clear fileNameIni
			memset(fileNameIni, 0, sizeof(fileNameIni));
			break;
		}
	}

	for (i = 0; i < bufferLength; i++)
	{
		input = SerialRead(serialId);
#ifdef DEBUG
		Serial.print("input: ");
		Serial.println(input);
#endif // DEBUG

		// Use 255 as end chars
		if (input == 255)
		{
#ifdef DEBUG
			Serial.print("i: ");
			Serial.println(i);
#endif // DEBUG

			break;
		}
		// Store filename
		switch (pageCallerId)
		{
			case PAGE_INDEX:
			{
				fileNameIndex[i] = input;
				break;
			}
			case PAGE_PROGRAM:
			{
				fileNameProgram[i] = input;
#ifdef DEBUG
				Serial.print("fileNameProgram: ");
				Serial.println(fileNameProgram);
				Serial.print("sizeof(fileNameProgram):  ");
				Serial.println(sizeof(fileNameProgram));
#endif // DEBUG
				break;
			}
			case PAGE_INI:
			{
				fileNameIni[i] = input;
#ifdef DEBUG
				Serial.print("fileNameIni: ");
				Serial.println(fileNameIni);
#endif // DEBUG
				break;
			}
		}
	}

#ifdef DEBUG
		Serial.print("input: ");
		Serial.println(input);
#endif // DEBUG

}

/// <summary>
/// GetIndexDataFromSD
/// </summary>
/// <comment>
/// Get a value from file on SD card
/// </comment>
/// <param name="lineNumber">Line containing data</param>
/// <returns>Double value</returns>
double GetIndexDataFromSD(int lineNumber)
{
	String newSizeString = "";
	currentLineNumber = 0;
	//// int filename_Length;

	// Open file
	File sdFile = SD.open(fileNameIndex, FILE_READ);
	if (!sdFile)
	{
		badFilename = true;
#ifdef DEBUG
		Serial.println("File not found-01.");
		Serial.println("Exit Index.");
#endif // DEBUG
		
		SerialPrint("pageIndex.tFileName.txt=");
		SerialWrite(0x22);
		SerialPrint("File not found-02");
		SerialPrint(nextionQuoteEnd);
		return 0;
	}

	MilliDelay(100);
	while (sdFile.available())
	{
		newSizeString = sdFile.readStringUntil('\n');

		if (currentLineNumber == lineNumber)
		{
#ifdef DEBUG
			Serial.print("==------------=LineNumber :  ");
			Serial.println(lineNumber);

#endif // DEBUG
			break;
		}
		currentLineNumber++; // Increment the line number
	}

	// Close the file
	sdFile.close();

	// Return size string as double
	const char *newSizeChar = static_cast<const char*>(newSizeString.c_str());
#ifdef DEBUG
	Serial.print("^^^^newSizeChar :  ");
	Serial.println(newSizeChar);

#endif // DEBUG
	return atof(newSizeChar);
}

void GetFileList_SD(int fileIndex)
{
	char fullFileList[100][13];
	String iniExtension = ".ini";
	String tftExtension = ".tft";
	const char* pageFileList_t21 = "pageFileList.t21.txt=";
	const char* pageFileList_t22 = "pageFileList.t22.txt=";
	const char* pageFileList_t23 = "pageFileList.t23.txt=";
	const char* pageFileList_t24 = "pageFileList.t24.txt=";
	const char* pageFileList_t25 = "pageFileList.t25.txt=";
	const char* pageFileList_t26 = "pageFileList.t26.txt=";
	const char* pageFileList_t27 = "pageFileList.t27.txt=";

	// Clear fullFileList memory
	memset(fullFileList, 0, sizeof(fullFileList));
	File root = SD.open("/");
	int iCounter = 0;

	while (true) 
	{
		File entry = root.openNextFile();
		String fileFullName = String(entry.name());
		if (!entry) 
		{
#ifdef VERBOSE
			Serial.println("** no more files **");
#endif // VERBOSE
			break;
		}

		if (entry.isDirectory()) 
		{
#ifdef VERBOSE
			Serial.println("/");
#endif // VERBOSE
		}
		else if (fileFullName.indexOf(iniExtension) >= 0 || fileFullName.indexOf(tftExtension) >= 0)
		{

#ifdef VERBOSE
			Serial.println("File is .ini or .tft ");
#endif // VERBOSE
		}
		else
		{
#ifdef DEBUG
			Serial.print(entry.name());
			Serial.println();
#endif // DEBUG

			// Populate file list array
			if (iCounter >= 0 && iCounter < 99)
			{
				strncpy(fullFileList[iCounter], entry.name(), 13);

			}
			iCounter++;
		}
		entry.close();
	}

	SerialPrint("pageFileList.vaFileCount.val=");
	SerialPrint(iCounter);
	SerialPrint(nextionEnd);

	SerialPrint("pageFileList.n2.val=");
	SerialPrint(iCounter);
	SerialPrint(nextionEnd);
#ifdef DEBUG
	Serial.print("File Count: ");
	Serial.println(iCounter);
#endif // DEBUG

	for (int i = 0; i < iCounter+1; i++)
	{
#ifdef DEBUG
		Serial.println(fullFileList[i]);
		Serial.println("----------");
#endif // DEBUG
	}

	int curIndex = 0;
	for (int j = 0; j < 7; j++)
	{
#ifdef VERBOSE
		Serial.print("j: ");
		Serial.print(j);
		Serial.print(" : ");
		Serial.print(fullFileList[j]);
		Serial.print("    fileIndex + j: ");
		Serial.println(fileIndex + j);
#endif // VERBOSE
		// Copy filenames to Nextion
		curIndex = j + fileIndex;
		switch (j)
		{
			case 0:
			{
				SerialPrint(pageFileList_t21);
				SerialPrint("\x22");
				SerialPrint(fullFileList[curIndex]);
				Serial.println(fullFileList[curIndex]);
				SerialPrint(nextionQuoteEnd);
				break;
			}
			case 1:
			{ 
				
				SerialPrint(pageFileList_t22);
				SerialPrint("\x22");
				SerialPrint(fullFileList[curIndex]);
				Serial.println(fullFileList[curIndex]);
				SerialPrint(nextionQuoteEnd);

				SerialPrint("pageFileList.t13.txt=");
				SerialPrint("\x22");
				SerialPrint(fullFileList[curIndex]);
				Serial.println(fullFileList[curIndex]);
				SerialPrint(nextionQuoteEnd);
				break;
			}
			case 2:
			{
				SerialPrint(pageFileList_t23);
				SerialPrint("\x22");
				SerialPrint(fullFileList[curIndex]);
				Serial.println(fullFileList[curIndex]);
				SerialPrint(nextionQuoteEnd);
				break;
			}
			case 3:
			{
				SerialPrint(pageFileList_t24);
				SerialPrint("\x22");
				SerialPrint(fullFileList[curIndex]);
				Serial.println(fullFileList[curIndex]);
				SerialPrint(nextionQuoteEnd);
				break;
			}
			case 4:
			{

				SerialPrint(pageFileList_t25);
				SerialPrint("\x22");
				SerialPrint(fullFileList[curIndex]);
				Serial.println(fullFileList[curIndex]);
				SerialPrint(nextionQuoteEnd);
				break;
			}
			case 5:
			{

				SerialPrint(pageFileList_t26);
				SerialPrint("\x22");
				SerialPrint(fullFileList[curIndex]);
				Serial.println(fullFileList[curIndex]);
				SerialPrint(nextionQuoteEnd);
				break;
			}
			case 6:
			{
				SerialPrint(pageFileList_t27);
				SerialPrint("\x22");
				SerialPrint(fullFileList[curIndex]);
				Serial.println(fullFileList[curIndex]);
				SerialPrint(nextionQuoteEnd);
				break;
			}

		}
	}
}

/// <summary>
/// GetFileListFromSD
/// </summary>
/// <comment>
/// Gets file list from microSD card
/// </comment>
/// <param name="fileIndex">Index of file</param>
/// <returns></returns>
void GetIniFileListFromSD(int fileIndex)
{
	File dir;
	const char* pageFileList_t21 = "pageFileList.t21.txt=";
	const char* pageFileList_t22 = "pageFileList.t22.txt=";
	const char* pageFileList_t23 = "pageFileList.t23.txt=";
	const char* pageFileList_t24 = "pageFileList.t24.txt=";
	const char* pageFileList_t25 = "pageFileList.t25.txt=";
	const char* pageFileList_t26 = "pageFileList.t26.txt=";
	const char* pageFileList_t27 = "pageFileList.t27.txt=";

	//String iniExtension = ".ini";
	String iniExtension = ".ini";
	String iniExtensionCaps = ".INI";
	int fileArrayIndex = 0;
	String* fileNames = NULL;

	fileNames = new String[8];
#ifdef DEBUG
	Serial.println("Enter GetIniFileListFromSD");
#endif // DEBUG

	dir = SD.open("/");

	// Verify card exists
	if (dir)
	{
		uint32_t dirSize = dir.size();
#ifdef DEBUG
		Serial.print("Dir Size: ");
		Serial.println(dirSize);
#endif // DEBUG
	}
	else
	{
#ifdef DEBUG
		// print "Card not found"
		Serial.print("Card not found");
#endif // DEBUG
		return;
	}

#ifdef DEBUG
	Serial.print("fileIndex");
	Serial.println(fileIndex);
	Serial.print("1, lastFileIndex");
	Serial.println(lastFileIndex);
#endif // DEBUG

	// Reset lastFileIndex
	// fileIndex is set to 0 when file dropdown is first opened
	// Up and Down arrows reset the fileIndex 
	if (fileIndex == 0)
	{
		// Default maximum files is 100
		lastFileIndex = 100;
	}

#ifdef DEBUG
	Serial.print("2. lastFileIndex");
	Serial.println(lastFileIndex);
#endif // DEBUG

	// Only 7 files can be shown at one time
	for (int iCounter = 0; iCounter < fileIndex + 7; iCounter++)
	{
		File entry = dir.openNextFile();
#ifdef DEBUG
		Serial.print(iCounter);
		Serial.print(": ");
		Serial.println(entry.name());
#endif // DEBUG
		if (entry.isDirectory())
		{
			iCounter--;
#ifdef DEBUG
			Serial.println("entry.isDirectory");
#endif // DEBUG

		}
		else
		{
			String fileFullName = String(entry.name());
#ifdef VERBOSE
			Serial.print("fileFullName: ");
			Serial.println(fileFullName);
			Serial.print("   IndexOf .ini:  ");
			Serial.println(fileFullName.indexOf(iniExtension));
#endif // VERBOSE


			if(fileFullName.indexOf(iniExtension) >= 0 || fileFullName.indexOf(iniExtensionCaps) >= 0)
			{ 
				if (iCounter >= fileIndex)
				{
					fileNames[fileArrayIndex] = entry.name();
					fileArrayIndex++;
				}
			}

			// fileIndex is the top line in the dropdown list on the Nextion
#ifdef DEBUG
			Serial.print("iCounter: ");
			Serial.print(iCounter);
			Serial.print(" : ");
			Serial.print(entry.name());
			Serial.print(" : ");
#endif // DEBUG

		}

		// Exit when last file found
		if (!entry)
		{
			// no more files
#ifdef VERBOSE
			Serial.println("");
			Serial.print("No More Files: ");
			Serial.print(iCounter);
			Serial.print(" : ");
			Serial.print(lastFileIndex);
#endif // VERBOSE
			lastFileIndex = iCounter + 8;
#ifdef VERBOSE
			Serial.print(" : ");
			Serial.println(lastFileIndex);
#endif // VERBOSE

			SerialPrint("pageSplash.t13.txt=");
			SerialWrite(0x22);
			SerialPrint(iCounter-1);
			SerialPrint(nextionQuoteEnd);
			break;
		}
//IniFileFound:
		entry.close();
	}

		for (int j=0; j < 7; j++)
		{
#ifdef VERBOSE
			Serial.print("j: ");
			Serial.print(j);
			Serial.print(" : ");
			Serial.println(fileNames[j]);
#endif // VERBOSE
			// Copy filenames to Nextion
			switch (j)
			{
				case 0:
				{
					SerialPrint(pageFileList_t21);
					SerialPrint("\x22");
					SerialPrint(fileNames[j]);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 1:
				{
					SerialPrint(pageFileList_t22);
					SerialPrint("\x22");
					SerialPrint(fileNames[j]);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 2:
				{
					SerialPrint(pageFileList_t23);
					SerialPrint("\x22");
					SerialPrint(fileNames[j]);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 3:
				{
					SerialPrint(pageFileList_t24);
					SerialPrint("\x22");
					SerialPrint(fileNames[j]);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 4:
				{

					SerialPrint(pageFileList_t25);
					SerialPrint("\x22");
					SerialPrint(fileNames[j]);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 5:
				{

					SerialPrint(pageFileList_t26);
					SerialPrint("\x22");
					SerialPrint(fileNames[j]);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 6:
				{
					SerialPrint(pageFileList_t27);
					SerialPrint("\x22");
					SerialPrint(fileNames[j]);
					SerialPrint(nextionQuoteEnd);
					break;
				}

			}
		}


	return;
}

/// <summary>
/// GetGreekKeyDataFromSD
/// </summary>
/// <comment>
/// Get a value from file on SD card
/// </comment>
/// <param name="lineNumber">Line containing data</param>
/// <returns>Double value</returns>
double GetGreekKeyDataFromSD(int lineNumber)
{
	double retVal = 0;
	currentLineNumber = 0;
	String newSizeString = "";
	////int filename_Length;

	String nStr;
	String nStrA;

	// Open file
#ifdef VERBOSE
	Serial.print("fileNameProgram:  ");
	Serial.println(fileNameProgram);
#endif // VERBOSE
	File sdFile = SD.open(fileNameProgram, FILE_READ);
	if (!sdFile)
	{
		badFilename = true;
#ifdef DEBUG
		Serial.println("File not found.");
#endif // DEBUG

		return -1;
	}

	MilliDelay(20);
	while (sdFile.available())
	{
		// Apple/Unix only has linefeed, no carriage return.
		newSizeString = sdFile.readStringUntil('\n');

		if (currentLineNumber == lineNumber)
		{
			break;
		}
	
		currentLineNumber++; // Increment the line number
	}

	// Close the file
	sdFile.close();

	// Parse the output
	moveType = newSizeString[0];
	nStr = newSizeString.substring(1);
	currentCommand = newSizeString;
#ifdef DEBUG
	Serial.print("**********************************1.Line#+1: ");
	Serial.println(currentLineNumber);
	Serial.print("1.moveType: ");
	Serial.println(moveType);
	Serial.print("1.currentCommand: ");
	Serial.println(currentCommand);
	Serial.print("1.nStr: ");
	Serial.println(nStr);
#endif

	switch (moveType)
	{	
		case 59:// ; - Comment
		{
	#ifdef DEBUG
			Serial.println("MoveType 59");
	#endif // DEBUG

			comment = nStr;
			return 0;
			break;
		}
		case 13: // Empty line
		case 65: // A
		case 66: // B - M3
		case 67: // C
		case 68: // D - M4
		case 69: // E
		case 73: // I
		case 79: // O
		case 80: // P
//		case 81: // Q
		case 83: // S
		case 88: // X
		case 90: // Z
		{
			// Valid entries
			break;
		}
		case 70:// F - Move page settings
		{
			commandMove = newSizeString[1];

			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print("page 70: ");
			Serial.println(commandMove);
			Serial.print("nStr 70: ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		} 

		case 71:// G - Sync page settings
		{
			commandSync = newSizeString[1];

			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print("page 71: ");
			Serial.println(commandSync);
			Serial.print("nStr 71: ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		}

		case 72:// H and V
		{
			// Horizontal and Vertical move combined.
			char* val;
			char charBuf[20];
			nStr.toCharArray(charBuf, 20);
			val = strtok(charBuf, "V");
			hv_AxisLegLength = atof(val);
			val = strtok(NULL, "\n");
			hv_SpindleLegLength = atof(val);
#ifdef DEBUG
			Serial.print("nStr: ");
			Serial.print(nStr);
			Serial.print("   hVal: ");
			Serial.print(hv_AxisLegLength);
			Serial.print("   vVal: ");
			Serial.println(hv_SpindleLegLength);
#endif // DEBUG
			break;
		}

		case 74:// J - M4Radius
		{
			commandM3Radius = newSizeString[1];
			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print("page 74: ");
			Serial.println(commandSync);
			Serial.print("nStr 74: ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		}

		case 75:// K - Enable/DisableStepper
		{
			enableDisableStepperID = newSizeString[1];

			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print("enable/disable stepper ID: ");
			Serial.println(enableDisableStepperID);
			Serial.print("nStr value: ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		}

		case 76:// L - M4Radius
		{
			enableDisableStepperID = newSizeString[1];

			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print("enable/disable stepper ID: ");
			Serial.println(enableDisableStepperID);
			Serial.print("nStr value: ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		}

		case 78:// N - Index page settings
		{
			commandIndex = newSizeString[1];

			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print("page 78: ");
			Serial.println(commandIndex);
			Serial.print("nStr 78: ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		}

		case 81:// Q - MultiSync page settings
		{
			commandMultiSync = newSizeString[1];

			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print("page 81: ");
			Serial.println(commandMultiSync);
			Serial.print("nStr 81: ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		}

		case 82:// R - Rose page settings
		{
			commandRose = newSizeString[1];

			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print("page 82: ");
			Serial.println(commandRose);
			Serial.print("nStr 82: ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		}

		case 84:// T - Two axes synchronized move.
		{
			////char* val;
			char charBuf[20];
			char charSizePrimary[10];
			
			char charSizeSecondary[10];
			String strPrimaryId = newSizeString[1];
			nStr = newSizeString.substring(2);
			nStr.toCharArray(charBuf, 20);
#ifdef DEBUG
			Serial.print("nStr: ");
			Serial.println(nStr);
#endif // DEBUG
			char keys[] = "BDSXZ";
			int i;
			i = strcspn(charBuf, keys);

			String sizePrimary = nStr.substring(0, i);
			String newStr = nStr.substring(i);
#ifdef DEBUG
			Serial.print("newStr: ");
			Serial.println(newStr);
#endif // DEBUG

			String strSecondaryId = newStr.substring(0, 1);

#ifdef DEBUG
			Serial.print("newStr: ");
			Serial.println(newStr);
#endif // DEBUG

			String sizeSecondary = newStr.substring(1);

#ifdef DEBUG
			Serial.print("primaryId:      ");
			Serial.println(strPrimaryId);
			Serial.print("sizePrimary:    ");
			Serial.println(sizePrimary);

			Serial.print("secondaryId:    ");
			Serial.println(strSecondaryId);
			Serial.print("sizeSecondary:  ");
			Serial.println(sizeSecondary);
#endif // DEBUG

			if (strPrimaryId == "S")
			{
				primaryAxisId = ID_SPINDLE;
			}
			else if (strPrimaryId == "Z")
			{
				primaryAxisId = ID_AXIS_Z;
			}
			else if (strPrimaryId == "X")
			{
				primaryAxisId = ID_AXIS_X;
			}
			else if (strPrimaryId == "B")
			{
				primaryAxisId = ID_AXIS_3;
			}
			else if (strPrimaryId == "D")
			{
				primaryAxisId = ID_AXIS_4;
			}


			if (strSecondaryId == "S")
			{
				secondaryAxisId = ID_SPINDLE;
			}
			else if (strSecondaryId == "Z")
			{
				secondaryAxisId = ID_AXIS_Z;
			}
			else if (strSecondaryId == "X")
			{
				secondaryAxisId = ID_AXIS_X;
			}
			else if (strSecondaryId == "B")
			{
				secondaryAxisId = ID_AXIS_3;
			}
			else if (strSecondaryId == "D")
			{
				secondaryAxisId = ID_AXIS_4;
			}

			sizePrimary.toCharArray(charSizePrimary, 10);
			multiplier_Primary = atof(charSizePrimary);

			sizeSecondary.toCharArray(charSizeSecondary, 10);
			multiplier_Secondary = atof(charSizeSecondary);

#ifdef DEBUG
			Serial.print("charSizePrimary:   ");
			Serial.println(charSizePrimary);
			Serial.print("multiplier_Primary:   ");
			Serial.println(multiplier_Primary);

			Serial.print("charSizeSecondary: ");
			Serial.println(charSizeSecondary);
			Serial.print("multiplier_Secondary: ");
			Serial.println(multiplier_Secondary);
#endif // DEBUG
			break;
		}
		case 86:// V - Recip page settings
		{

			commandRecip = newSizeString[1];

			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print("page 86: ");
			Serial.println(commandRecip);
			Serial.print("nStr 86: ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		}

		case 87:// W - Spindle and Axis segment count
		{
			String countType = newSizeString[1];
			if (countType == "S")
			{
				moveType = 1;
#ifdef DEBUG
				Serial.print("countType S: ");
#endif // DEBUG
			}
			else if (countType == "A")
			{
				moveType = 2;

#ifdef DEBUG
				Serial.print("countType A: ");
#endif // DEBUG
			}
			else if (countType == "B")
			{
				moveType = 3;
			}
			else if (countType == "D")
			{
				moveType = 4;
			}
			nStr = newSizeString.substring(2);
#ifdef DEBUG
			Serial.print(moveType);
			Serial.print("  -  ");
			Serial.println(nStr);
#endif // DEBUG
			break;
		}

		default:
		{
			badCommand = true;
			Serial.print("================================Bad Command2: ");
			Serial.println(badCommand);
			return 0;
		}
	}

	// Return size string as double
	const char *newSizeChar = static_cast<const char*>(nStr.c_str());

	retVal = atof(newSizeChar);

#ifdef DEBUG
	Serial.print("atof(nStr):");
	Serial.println(nStr);
	Serial.print("newSizeChar:");
	Serial.println(newSizeChar);
	Serial.print("retVal:");
	Serial.println(retVal);
	Serial.println("Exit GetGreekKeyDataFromSD");
#endif
	return retVal;
}

/// <summary>
/// PageMulti: Return Spindle and/or axes to start position
/// </summary>
/// <comment>
/// </comment>
/// <param name="axisId">Id of axis to move</param>
void ReturnToStartPosition_Multi()
{
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, LOW);  // Enable
	}
	eStopTriggered = false;
	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	int32_t maxSpeed_1 = 10000;
	int32_t maxSpeed_2 = 10000;
	int32_t maxSpeed_3 = 10000;
	int32_t maxSpeed_4 = 10000;
	int32_t maxSpeed_5 = 10000;
	int32_t accel_1 = 10000;
	int32_t accel_2 = 10000;
	int32_t accel_3 = 10000;
	int32_t accel_4 = 10000;
	int32_t accel_5 = 10000;
	////int curPosition = 0;
#ifdef DEBUG
	Serial.print("stepper1_step:  ");
	Serial.println(stepper1_step);
	Serial.print("stepper1_dir:  ");
	Serial.println(stepper1_dir);

	Serial.print("stepper2_step:  ");
	Serial.println(stepper2_step);
	Serial.print("stepper2_dir:  ");
	Serial.println(stepper2_dir);

	Serial.print("stepper3_step:  ");
	Serial.println(stepper3_step);
	Serial.print("stepper3_dir:  ");
	Serial.println(stepper3_dir);

	Serial.print("stepper4_step:  ");
	Serial.println(stepper4_step);
	Serial.print("stepper4_dir:  ");
	Serial.println(stepper4_dir);

	Serial.print("stepper5_step:  ");
	Serial.println(stepper5_step);
	Serial.print("stepper5_dir:  ");
	Serial.println(stepper5_dir);
#endif // DEBUG
	StepControl stepController;
	Stepper stepper_1(stepper1_step, stepper1_dir);
	Serial.println("stepper1");
	Stepper stepper_2(stepper2_step, stepper2_dir);
	Serial.println("stepper2");
	Stepper stepper_3(stepper3_step, stepper3_dir);
	Serial.println("stepper3");

	Stepper stepper_4(stepper4_step, stepper4_dir);
	Serial.println("stepper4");
	Stepper stepper_5(stepper5_step, stepper5_dir);
	Serial.println("stepper5");
	stepper_1.setPosition(0);
	stepper_2.setPosition(0);
	stepper_3.setPosition(0);
	stepper_4.setPosition(0);
	stepper_5.setPosition(0);
	Serial.println("stepper_5.setPosition(0);");

	// Set unused stepper values
	switch (checkedCount)
	{
		case 1:
		{
			stepperId_2 = 144;
			stepperId_3 = 145;
			stepperId_4 = 146;
			stepperId_5 = 147;

			stepper2_step = 41;
			stepper2_dir = 42;

			stepper3_step = 43;
			stepper3_dir = 44;

			stepper4_step = 45;
			stepper4_dir = 46;

			stepper5_step = 47;
			stepper5_dir = 48;

			break;
		}
		case 2:
		{
			stepperId_3 = 145;
			stepperId_4 = 146;
			stepperId_5 = 147;

			stepper3_step = 43;
			stepper3_dir = 44;

			stepper4_step = 45;
			stepper4_dir = 46;

			stepper5_step = 47;
			stepper5_dir = 48;

			break;
		}
		case 3:
		{
			stepperId_4 = 146;
			stepperId_5 = 147;

			stepper4_step = 45;
			stepper4_dir = 46;

			stepper5_step = 47;
			stepper5_dir = 48;

			break;
		}
		case 4:
		{
			stepperId_5 = 147;

			stepper5_step = 47;
			stepper5_dir = 48;

			break;
		}
	}

#ifdef VERBOSE
	Serial.print("stepperId_1:  ");
	Serial.println(stepperId_1);
	Serial.print("stepper1_step:  ");
	Serial.println(stepper1_step);
	Serial.print("stepper1_dir:  ");
	Serial.println(stepper1_dir);

	Serial.print("stepperId_2:  ");
	Serial.println(stepperId_2);
	Serial.print("stepper2_step:  ");
	Serial.println(stepper2_step);
	Serial.print("stepper2_dir:  ");
	Serial.println(stepper2_dir);

	Serial.print("stepperId_3:  ");
	Serial.println(stepperId_3);
	Serial.print("stepper3_step:  ");
	Serial.println(stepper3_step);
	Serial.print("stepper3_dir:  ");
	Serial.println(stepper3_dir);

	Serial.print("stepperId_4:  ");
	Serial.println(stepperId_4);
	Serial.print("stepper4_step:  ");
	Serial.println(stepper4_step);
	Serial.print("stepper4_dir:  ");
	Serial.println(stepper4_dir);

	Serial.print("stepperId_5:  ");
	Serial.println(stepperId_5);
	Serial.print("stepper5_step:  ");
	Serial.println(stepper5_step);
	Serial.print("stepper5_dir:  ");
	Serial.println(stepper5_dir);
#endif // VERBOSE

	// Set Speed and Accel
	switch (stepperId_1)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_X;
			accel_1 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_M3;
			accel_1 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_M4;
			accel_1 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Spindle;
			accel_1 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}
	switch (stepperId_2)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_Z;
			accel_2 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_X;
			accel_2 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M3;
			accel_2 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M4;
			accel_2 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_Spindle;
			accel_2 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}
	switch (stepperId_3)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_Z;
			accel_3 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_X;
			accel_3 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_M3;
			accel_3 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_M4;
			accel_3 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_Spindle;
			accel_3 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}
	switch (stepperId_4)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_4 = configSetup.maxSpd_Return_Z;
			accel_4 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_4 = configSetup.maxSpd_Return_X;
			accel_4 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_4 = configSetup.maxSpd_Return_M3;
			accel_4 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_4 = configSetup.maxSpd_Return_M4;
			accel_4 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_4 = configSetup.maxSpd_Return_Spindle;
			accel_4 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}

	}
	switch (stepperId_5)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_5 = configSetup.maxSpd_Return_Z;
			accel_5 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_5 = configSetup.maxSpd_Return_X;
			accel_5 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_5 = configSetup.maxSpd_Return_M3;
			accel_5 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_5 = configSetup.maxSpd_Return_M4;
			accel_5 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_5 = configSetup.maxSpd_Return_Spindle;
			accel_5 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}

	stepper_1
		.setMaxSpeed(maxSpeed_1)
		.setAcceleration(accel_1)
		.setTargetAbs(stepperPosition_1);

	stepper_2
		.setMaxSpeed(maxSpeed_2)
		.setAcceleration(accel_2)
		.setTargetAbs(stepperPosition_2);

	stepper_3
		.setMaxSpeed(maxSpeed_3)
		.setAcceleration(accel_3)
		.setTargetAbs(stepperPosition_3);

	stepper_4
		.setMaxSpeed(maxSpeed_4)
		.setAcceleration(accel_4)
		.setTargetAbs(stepperPosition_4);

	stepper_5
		.setMaxSpeed(maxSpeed_5)
		.setAcceleration(accel_5)
		.setTargetAbs(stepperPosition_5);

	switch (checkedCount)
	{
		case 1:
		{
			SetEnable(stepperId_1, true, true);
			stepController.moveAsync(stepper_1);
			break;
		}
		case 2:
		{
			SetEnable(stepperId_1, true, true);
			SetEnable(stepperId_2, true, true);

			stepController.moveAsync(stepper_1, stepper_2);
			break;
		}
		case 3:
		{
			SetEnable(stepperId_1, true, true);
			SetEnable(stepperId_2, true, true);
			SetEnable(stepperId_3, true, true);

			stepController.moveAsync(stepper_1, stepper_2, stepper_3);

			break;
		}
		case 4:
		{
			SetEnable(stepperId_1, true, true);
			SetEnable(stepperId_2, true, true);
			SetEnable(stepperId_3, true, true);
			SetEnable(stepperId_4, true, true);
			stepController.moveAsync(stepper_1, stepper_2, stepper_3, stepper_4);
			break;
		}
		case 5:
		{
			SetEnable(stepperId_1, true, true);
			SetEnable(stepperId_2, true, true);
			SetEnable(stepperId_3, true, true);
			SetEnable(stepperId_4, true, true);
			SetEnable(stepperId_5, true, true);
			stepController.moveAsync(stepper_1, stepper_2, stepper_3, stepper_4, stepper_5);
			break;
		}
	}

	while (stepController.isRunning())
	{

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop");
#endif // DEBUG


				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_RETURNS);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif // estop
		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
				case 83: // - S
				{
					currentSpeed = stepController.getCurrentSpeed();
	#ifdef VERBOSE
					Serial.print("currentSpeed: ");
					Serial.println(currentSpeed);
	#endif // VERBOSE
					if (currentSpeed < MIN_SPEED)
					{
						stepController.emergencyStop();
					}
					else
					{
						stepController.stop();
					}
					checkedCount = 0;
					break;
				}
			}
		}

		MilliDelay(10);
	}
#ifdef DEBUG
	Serial.print("pageCallerId: ");
	Serial.println(pageCallerId);
#endif // DEBUG
	switch (pageCallerId)
	{
		case PAGE_MULTI:
		{
			SerialPrint("pageMulti.bt0.val=0");
			SerialPrint(nextionEnd);

			SerialPrint("pageMulti.bt1.val=0");
			SerialPrint(nextionEnd);

			SerialPrint("pageMulti.bt1.val=0");
			SerialPrint(nextionEnd);

			SerialPrint("pageMulti.bt2.val=0");
			SerialPrint(nextionEnd);

			SerialPrint("pageMulti.va0.val=0");
			SerialPrint(nextionEnd);
	#ifdef VERBOSE
			Serial.print("configMulti.axisId: ");
			Serial.println(configMulti.axisId);
	#endif // VERBOSE
			if (configSetup.keepSteppersEnabled != 1)
			{
	#ifdef VERBOSE
				Serial.print("stepper1 axisId:  ");
				Serial.println(stepperId_1);
	#endif // VERBOSE
				switch (stepperId_1)
				{
					case ID_AXIS_Z:
					{
						SetEnable(ID_AXIS_Z, false, true);

						SerialPrint("pageMulti.bt1301.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1301.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
#ifdef DEBUG
						Serial.print("Disable Z:  ");
#endif // DEBUG
						break;
					}
					case ID_AXIS_X:
					{
						SetEnable(ID_AXIS_X, false, true);

						SerialPrint("pageMulti.bt1302.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1302.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_3:
					{
						SetEnable(ID_AXIS_3, false, true);

						SerialPrint("pageMulti.bt1303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_4:
					{
						SetEnable(ID_AXIS_4, false, true);
						SerialPrint("pageMulti.bt1304.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1304.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_SPINDLE:
					{
						SetEnable(ID_SPINDLE, false, true);

						SerialPrint("pageMulti.bt1300.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1300.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
				switch (stepperId_2)
				{
					case ID_AXIS_Z:
					{
						SetEnable(ID_AXIS_Z, false, true);

						SerialPrint("pageMulti.bt1301.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1301.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
#ifdef DEBUG
						Serial.print("Disable Z:  ");
#endif // DEBUG

						break;
					}
					case ID_AXIS_X:
					{
						SetEnable(ID_AXIS_X, false, true);

						SerialPrint("pageMulti.bt1302.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1302.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_3:
					{
						SetEnable(ID_AXIS_3, false, true);

						SerialPrint("pageMulti.bt1303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_4:
					{
						SetEnable(ID_AXIS_4, false, true);
						SerialPrint("pageMulti.bt1304.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1304.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_SPINDLE:
					{
						SetEnable(ID_SPINDLE, false, true);

						SerialPrint("pageMulti.bt1300.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1300.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
				switch (stepperId_3)
				{
					case ID_AXIS_Z:
					{
						SetEnable(ID_AXIS_Z, false, true);

						SerialPrint("pageMulti.bt1301.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1301.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
#ifdef DEBUG
						Serial.print("Disable Z:  ");
#endif // DEBUG
						break;
					}
					case ID_AXIS_X:
					{
						SetEnable(ID_AXIS_X, false, true);

						SerialPrint("pageMulti.bt1302.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1302.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_3:
					{
						SetEnable(ID_AXIS_3, false, true);
						SerialPrint("pageMulti.bt1303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_4:
					{
						SetEnable(ID_AXIS_4, false, true);
						SerialPrint("pageMulti.bt1304.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1304.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_SPINDLE:
					{
						SetEnable(ID_SPINDLE, false, true);

						SerialPrint("pageMulti.bt1300.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1300.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
				switch (stepperId_4)
				{
					case ID_AXIS_Z:
					{
						SetEnable(ID_AXIS_Z, false, true);

						SerialPrint("pageMulti.bt1301.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1301.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
#ifdef DEBUG
						Serial.print("Disable Z:  ");
#endif // DEBUG
						break;
					}
					case ID_AXIS_X:
					{
						SetEnable(ID_AXIS_X, false, true);

						SerialPrint("pageMulti.bt1302.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1302.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_3:
					{
						SetEnable(ID_AXIS_3, false, true);
						SerialPrint("pageMulti.bt1303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_4:
					{
						SetEnable(ID_AXIS_4, false, true);
						SerialPrint("pageMulti.bt1304.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1304.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_SPINDLE:
					{
						SetEnable(ID_SPINDLE, false, true);

						SerialPrint("pageMulti.bt1300.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1300.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
				switch (stepperId_5)
				{
					case ID_AXIS_Z:
					{
						SetEnable(ID_AXIS_Z, false, true);

						SerialPrint("pageMulti.bt1301.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1301.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
#ifdef DEBUG
						Serial.print("Disable Z:  ");
#endif // DEBUG
						break;
					}
					case ID_AXIS_X:
					{
						SetEnable(ID_AXIS_X, false, true);

						SerialPrint("pageMulti.bt1302.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1302.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_3:
					{
						SetEnable(ID_AXIS_3, false, true);
						SerialPrint("pageMulti.bt1303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_4:
					{
						SetEnable(ID_AXIS_4, false, true);
						SerialPrint("pageMulti.bt1304.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1304.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_SPINDLE:
					{
						SetEnable(ID_SPINDLE, false, true);

						SerialPrint("pageMulti.bt1300.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMulti.bt1300.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
			}
			else
			{
	#ifdef DEBUG
				Serial.print("keepSteppersEnabled:  ");
				Serial.println(configSetup.keepSteppersEnabled);
	#endif // DEBUG
			}
			break;
		}
		case PAGE_ONE:
		{

			SerialPrint("pageOne.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageOne.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageOne.va0.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageOne.bt0.val=0");
			SerialPrint(nextionEnd);

			if (configSetup.keepSteppersEnabled != 1)
			{
				switch (stepperId_1)
				{
					case ID_AXIS_Z:
					{
						SetEnable(ID_AXIS_Z, false, true);

						SerialPrint("pageOne.bt301.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt301.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
#ifdef DEBUG
						Serial.print("Disable Z:  ");
#endif // DEBUG
						break;
					}
					case ID_AXIS_X:
					{
						SetEnable(ID_AXIS_X, false, true);

						SerialPrint("pageOne.bt302.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt302.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_3:
					{
						SetEnable(ID_AXIS_3, false, true);

						SerialPrint("pageOne.bt303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_AXIS_4:
					{
						SetEnable(ID_AXIS_4, false, true);
						SerialPrint("pageOne.bt304.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt304.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
					case ID_SPINDLE:
					{
						SetEnable(ID_SPINDLE, false, true);

						SerialPrint("pageOne.bt300.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt300.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
				switch (stepperId_2)
				{
					case ID_AXIS_3:
					{
						SetEnable(ID_AXIS_3, false, true);

						SerialPrint("pageOne.bt303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
			}
			else
			{
	#ifdef DEBUG
				Serial.print("keepSteppersEnabled:  ");
				Serial.println(configSetup.keepSteppersEnabled);
	#endif // DEBUG
			}
			break;
		}
		case PAGE_MAIN:
		{
			// See ReturnToStartPosition_MultiMain
			switch (returnType)
			{
				case RETURN_SPINDLE:
				case RETURN_SPINDLE_M3:
				{
					SerialPrint("pageMain.bt1.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.bt1.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.va0.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.bt0.val=0");
					SerialPrint(nextionEnd);
					break;
				}
				case RETURN_AXIS:
				{
					SerialPrint("pageMain.bt4.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.bt4.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.va0.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.bt7.val=0");
					SerialPrint(nextionEnd);
					break;
				}
			}

			if (configSetup.keepSteppersEnabled != 1)
			{
				switch (stepperId_1)
				{
					case ID_AXIS_Z:
					case ID_AXIS_X:
					case ID_AXIS_3:
					case ID_AXIS_4:
					{
						SetEnable(stepperId_1, false, true);

						SerialPrint("pageMain.bt11.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMain.bt11.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
#ifdef DEBUG
						Serial.print("Disable Axis:  ");
#endif // DEBUG
						break;
					}
					case ID_SPINDLE:
					{
						SetEnable(stepperId_1, false, true);
						if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
						{
							SetEnable(stepperId_3, false, true);
						}

						SerialPrint("pageOne.bt10.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt10.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
				switch (stepperId_2)
				{
					case ID_AXIS_3:
					{
						// M3 is not the active axis, so set Enabled/Disabled for other pages
						SetEnable(stepperId_2, false, true);

						SerialPrint("pageOne.bt303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
			}
			else
			{
	#ifdef DEBUG
				Serial.print("keepSteppersEnabled:  ");
				Serial.println(configSetup.keepSteppersEnabled);
	#endif // DEBUG
			}
			break;
		}
		case PAGE_INDEX:
		{
			SerialPrint("pageIndex.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageIndex.va0.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageIndex.bt0.val=0");
			SerialPrint(nextionEnd);

			if (configSetup.keepSteppersEnabled != 1)
			{
				SetEnable(configIndex_Prime.axisId, false, true);
				switch (configIndex_Prime.axisId)
				{
				case ID_SPINDLE:
				{
					SerialPrint("pageIndex.bt10.val=0"); // 1 = disabled
					SerialPrint("\xFF\xFF\xFF");
					SerialPrint("pageIndex.bt10.txt="); // 1 = disabled
					SerialPrint("\x22");
					SerialPrint("Disabled");
					SerialPrint("\x22\xFF\xFF\xFF");
					break;
				}
				case ID_AXIS_3:
				case ID_AXIS_4:
				{
					SerialPrint("pageIndex.bt11.val=0"); // 1 = disabled
					SerialPrint("\xFF\xFF\xFF");
					SerialPrint("pageIndex.bt11.txt="); // 1 = disabled
					SerialPrint("\x22");
					SerialPrint("Disabled");
					SerialPrint("\x22\xFF\xFF\xFF");
					break;
				}
				}
			}

			break;
		}
		case PAGE_ROSE:
		{
			SerialPrint("pageRose.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageRose.va0.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageRose.bt0.val=0");
			SerialPrint(nextionEnd);

			SetEnable(configRose.axisId, false, true);
			SetEnable(ID_SPINDLE, false, true);
			if (configSetup.keepSteppersEnabled != 1)
			{
				SerialPrint("pageRose.bt10.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageRose.bt10.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");

				SerialPrint("pageRose.bt11.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageRose.bt11.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
			}

			break;
		}
		case PAGE_SYNC:
		{
			SerialPrint("pageSync.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageSync.va0.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageSync.bt0.val=0");
			SerialPrint(nextionEnd);

			SetEnable(configSync.axisId, false, true);
			SetEnable(ID_SPINDLE, false, true);
			if (configSetup.keepSteppersEnabled != 1)
			{
				SerialPrint("pageSync.bt10.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageSync.bt10.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");

				SerialPrint("pageSync.bt11.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageSync.bt11.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
			}

			break;
		}
		case PAGE_REC:
		{
			SerialPrint("pageRec.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageRec.va0.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageRec.bt0.val=0");
			SerialPrint(nextionEnd);

			SetEnable(configRec.axisId, false, true);
			SetEnable(ID_SPINDLE, false, true);
			if (configSetup.keepSteppersEnabled != 1)
			{
				SerialPrint("pageRec.bt10.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageRec.bt10.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");

				SerialPrint("pageRec.bt11.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageRec.bt11.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
			}

			break;
		}
		case PAGE_GRK:
		{
			SerialPrint("pageGrk.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageGrk.va0.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageGrk.bt0.val=0");
			SerialPrint(nextionEnd);

			SetEnable(configGreekKey.axisId, false, true);
			SetEnable(ID_SPINDLE, false, true);
			if (configSetup.keepSteppersEnabled != 1)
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
		case PAGE_PROGRAM:
		{
			SerialPrint("pageProgram.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageProgram.va0.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageProgram.bt0.val=0");
			SerialPrint(nextionEnd);

			SetEnable(configGreekKey.axisId, false, true);
			SetEnable(ID_SPINDLE, false, true);
			if (configSetup.keepSteppersEnabled != 1)
			{
				SerialPrint("pageProgram.bt10.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageProgram.bt10.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");

				SerialPrint("pageProgram.bt11.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageProgram.bt11.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
			}

			break;
		}
	}

	SerialPrint("pageBE.t1.txt=");
	SerialWrite(0x22);
	SerialPrint(endPosition_Spindle);
	SerialPrint(nextionQuoteEnd);

	SerialPrint("pageBE.t2.txt=");
	SerialWrite(0x22);
	SerialPrint(endPosition_Axis);
	SerialPrint(nextionQuoteEnd);

	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
	}

	checkedCount = 0;
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}

/// <summary>
/// pageProgram and pageGrk: Return Spindle and/or axes to start position
/// </summary>
/// <comment>
/// </comment>
/// <param name="axisId">Id of axis to move</param>
void ReturnToStartPosition_Cumulative()
{
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, LOW);  // Enable
	}
	eStopTriggered = false;
	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	int32_t maxSpeed_1 = 100000;
	int32_t maxSpeed_2 = 100000;
	int32_t maxSpeed_3 = 100000;
	int32_t maxSpeed_4 = 100000;
	int32_t maxSpeed_5 = 100000;
	int32_t accel_1 = 100000;
	int32_t accel_2 = 100000;
	int32_t accel_3 = 100000;
	int32_t accel_4 = 100000;
	int32_t accel_5 = 100000;
	////int curPosition = 0;

	StepControl stepController;
	Stepper stepper_1(stepper1_step, stepper1_dir);
	Stepper stepper_2(stepper2_step, stepper2_dir);
	Stepper stepper_3(stepper3_step, stepper3_dir);
	Stepper stepper_4(stepper4_step, stepper4_dir);
	Stepper stepper_5(stepper5_step, stepper5_dir);
	stepper_1.setPosition(0);
	stepper_2.setPosition(0);
	stepper_3.setPosition(0);
	stepper_4.setPosition(0);
	stepper_5.setPosition(0);

	// Set unused stepper values
	switch (checkedCount)
	{
		case 1:
		{
#ifdef DEBUG
			Serial.print("   Case 1");
#endif // DEBUG
			stepperId_2 = 44;
			stepperId_3 = 45;
			stepperId_4 = 46;
			stepperId_5 = 47;

			stepper2_step = 50;
			stepper2_dir = 51;

			stepper3_step = 52;
			stepper3_dir = 53;

			stepper4_step = 54;
			stepper4_dir = 55;

			stepper5_step = 56;
			stepper5_dir = 57;

			break;
		}
		case 2:
		{
#ifdef DEBUG
			Serial.print("   Case 2");
#endif // DEBUG
			stepperId_3 = 45;
			stepperId_4 = 46;
			stepperId_5 = 47;

			stepper3_step = 52;
			stepper3_dir = 53;

			stepper4_step = 54;
			stepper4_dir = 55;

			stepper5_step = 56;
			stepper5_dir = 57;

			break;
		}
		case 3:
		{
#ifdef DEBUG
			Serial.print("   Case 3");
#endif // DEBUG
			stepperId_4 = 46;
			stepperId_5 = 47;

			stepper4_step = 54;
			stepper4_dir = 55;

			stepper5_step = 56;
			stepper5_dir = 57;

			break;
		}
		case 4:
		{
#ifdef DEBUG
			Serial.print("   Case 4");
#endif // DEBUG
			stepperId_5 = 47;

			stepper5_step = 56;
			stepper5_dir = 57;

			break;
		}
	}

	// Set Speed and Accel
	switch (stepperId_1)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_X;
			accel_1 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_M3;
			accel_1 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_M4;
			accel_1 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Spindle;
			accel_1 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}
	switch (stepperId_2)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_X;
			accel_2 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M3;
			accel_2 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M4;
			accel_2 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_Spindle;
			accel_2 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}
	switch (stepperId_3)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_X;
			accel_2 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_M3;
			accel_3 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_M4;
			accel_3 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_Spindle;
			accel_3 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}
	switch (stepperId_4)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_X;
			accel_2 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_M3;
			accel_3 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_4 = configSetup.maxSpd_Return_M4;
			accel_4 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_4 = configSetup.maxSpd_Return_Spindle;
			accel_4 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}
	switch (stepperId_5)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_X;
			accel_2 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_3 = configSetup.maxSpd_Return_M3;
			accel_3 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_4 = configSetup.maxSpd_Return_M4;
			accel_4 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_4 = configSetup.maxSpd_Return_Spindle;
			accel_4 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}

	stepper_1
		.setMaxSpeed(maxSpeed_1)
		.setAcceleration(accel_1)
		.setTargetAbs(cumulative_Spindle);

	stepper_2
		.setMaxSpeed(maxSpeed_2)
		.setAcceleration(accel_2)
		.setTargetAbs(cumulative_Axis);

	stepper_3
		.setMaxSpeed(maxSpeed_3)
		.setAcceleration(accel_3)
		.setTargetAbs(cumulative_M3);

	stepper_4
		.setMaxSpeed(maxSpeed_4)
		.setAcceleration(accel_4)
		.setTargetAbs(stepperPosition_4);

	stepper_5
		.setMaxSpeed(maxSpeed_5)
		.setAcceleration(accel_5)
		.setTargetAbs(stepperPosition_5);

	SetEnable(stepperId_1, true, true);
	if (stepperId_2 < 40)
	{
		SetEnable(stepperId_2, true, true);
	}
	if (stepperId_3 < 40)
	{
		SetEnable(stepperId_3, true, true);
	}
	
	stepController.moveAsync(stepper_1, stepper_2, stepper_3);

	while (stepController.isRunning())
	{

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop");
#endif // DEBUG


				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_RETURNS);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif // estop
		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
			case 83: // - S
			{
				currentSpeed = stepController.getCurrentSpeed();
#ifdef DEBUG
				Serial.print("currentSpeed: ");
				Serial.println(currentSpeed);
#endif // Debug
				if (currentSpeed < MIN_SPEED)
				{
					stepController.emergencyStop();
				}
				else
				{
					stepController.stop();
				}
				checkedCount = 0;
				break;
			}
			}
		}

		MilliDelay(10);
	}


	switch (pageCallerId)
	{
		case PAGE_GRK:
		{
			SerialPrint("pageGrk.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageGrk.va0.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageGrk.bt0.val=0");
			SerialPrint(nextionEnd);

			SetEnable(configGreekKey.axisId, false, true);
			SetEnable(ID_SPINDLE, false, true);
			if (configSetup.keepSteppersEnabled != 1)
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
		case PAGE_PROGRAM:
		{
			SerialPrint("pageProgram.bt1.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageProgram.va0.val=0");
			SerialPrint(nextionEnd);
			SerialPrint("pageProgram.bt0.val=0");
			SerialPrint(nextionEnd);

			SetEnable(configGreekKey.axisId, false, true);
			SetEnable(ID_SPINDLE, false, true);
			if (configSetup.keepSteppersEnabled != 1)
			{
				SerialPrint("pageProgram.bt10.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageProgram.bt10.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");

				SerialPrint("pageProgram.bt11.val=0"); // 1 = disabled
				SerialPrint("\xFF\xFF\xFF");
				SerialPrint("pageProgram.bt11.txt="); // 1 = disabled
				SerialPrint("\x22");
				SerialPrint("Disabled");
				SerialPrint("\x22\xFF\xFF\xFF");
			}

			break;
		}
	}

	SerialPrint("pageBE.t1.txt=");
	SerialWrite(0x22);
	SerialPrint(endPosition_Spindle);
	SerialPrint(nextionQuoteEnd);

	SerialPrint("pageBE.t2.txt=");
	SerialWrite(0x22);
	SerialPrint(endPosition_Axis);
	SerialPrint(nextionQuoteEnd);

	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
	}

	checkedCount = 0;
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}

/// <summary>
/// PageMain: Return Spindle and/or axes to start position
/// </summary>
/// <comment>
/// </comment>
/// <param name="axisId">Id of axis to move</param>
void ReturnToStartPosition_MainPage()
{
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, LOW);  // Enable
	}
	eStopTriggered = false;
	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	int32_t maxSpeed_1 = 100000;
	int32_t maxSpeed_2 = 100000;
	int32_t maxSpeed_3 = 100000;
	int32_t maxSpeed_4 = 100000;
	int32_t maxSpeed_5 = 100000;
	int32_t accel_1 = 100000;
	int32_t accel_2 = 100000;
	int32_t accel_3 = 100000;
	int32_t accel_4 = 100000;
	int32_t accel_5 = 100000;
	////int curPosition = 0;
	int dirPin_Reset = 55;

	StepControl stepController;
	Stepper stepper_1(stepper1_step, stepper1_dir);
	Stepper stepper_2(stepper2_step, stepper2_dir);
	Stepper stepper_3(stepper3_step, stepper3_dir);
	Stepper stepper_4(stepper4_step, stepper4_dir);
	Stepper stepper_5(stepper5_step, stepper5_dir);
	stepper_1.setPosition(stepperPosition_1);
	stepper_2.setPosition(stepperPosition_2);
	stepper_3.setPosition(stepperPosition_3);
	stepper_4.setPosition(stepperPosition_4);
	stepper_5.setPosition(stepperPosition_5);
#ifdef DEBUG
	Serial.print("checkedCount : ");
	Serial.println(checkedCount);
#endif // DEBUG
	// Set unused stepper values
	switch (checkedCount)
	{
		case 1:
		{
#ifdef VERBOSE
			Serial.print("   Case 1");
#endif // VERBOSE
			stepperId_2 = 44;
			stepperId_3 = 45;
			stepperId_4 = 46;
			stepperId_5 = 47;

			stepper2_step = 50;
			stepper2_dir = 51;

			stepper3_step = 52;
			stepper3_dir = 53;

			stepper4_step = 54;
			stepper4_dir = 55;

			stepper5_step = 56;
			stepper5_dir = 57;

			break;
		}
		case 2:
		{
#ifdef VERBOSE
			Serial.print("   Case 2");
#endif // VERBOSE
			stepperId_3 = 45;
			stepperId_4 = 46;
			stepperId_5 = 47;

			stepper3_step = 52;
			stepper3_dir = 53;

			stepper4_step = 54;
			stepper4_dir = 55;

			stepper5_step = 56;
			stepper5_dir = 57;

			break;
		}
		case 3:
		{
#ifdef VERBOSE
			Serial.print("   Case 3");
#endif // VERBOSE
			stepperId_4 = 46;
			stepperId_5 = 47;

			stepper4_step = 54;
			stepper4_dir = 55;

			stepper5_step = 56;
			stepper5_dir = 57;

			break;
		}
		case 4:
		{
#ifdef VERBOSE
			Serial.print("   Case 4");
#endif // VERBOSE
			stepperId_5 = 47;

			stepper5_step = 56;
			stepper5_dir = 57;

			break;
		}
	}

	switch (stepperId_1)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_X;
			accel_1 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_M3;
			accel_1 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_M4;
			accel_1 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Spindle;
			accel_1 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}

	switch (stepperId_2)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_X;
			accel_2 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M3;
			accel_2 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M4;
			accel_2 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_Spindle;
			accel_2 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}

	}
	switch (stepperId_3)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_X;
			accel_2 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M3;
			accel_2 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M4;
			accel_2 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_Spindle;
			accel_2 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}
	switch (stepperId_4)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_X;
			accel_2 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M3;
			accel_2 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M4;
			accel_2 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_Spindle;
			accel_2 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}
	switch (stepperId_5)
	{
		case ID_AXIS_Z:
		{
			maxSpeed_1 = configSetup.maxSpd_Return_Z;
			accel_1 = configSetup.accel_Return_Z;
			break;
		}
		case ID_AXIS_X:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_X;
			accel_2 = configSetup.accel_Return_X;
			break;
		}
		case ID_AXIS_3:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M3;
			accel_2 = configSetup.accel_Return_M3;
			break;
		}
		case ID_AXIS_4:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_M4;
			accel_2 = configSetup.accel_Return_M4;
			break;
		}
		case ID_SPINDLE:
		{
			maxSpeed_2 = configSetup.maxSpd_Return_Spindle;
			accel_2 = configSetup.accel_Return_Spindle;
			MilliDelay(15);
			break;
		}
	}

	stepper_1
		.setMaxSpeed(maxSpeed_1)
		.setAcceleration(accel_1)
		.setTargetAbs(0);

	stepper_2
		.setMaxSpeed(maxSpeed_2)
		.setAcceleration(accel_2)
		.setTargetAbs(0);

	stepper_3
		.setMaxSpeed(maxSpeed_3)
		.setAcceleration(accel_3)
		.setTargetAbs(0);

	stepper_4
		.setMaxSpeed(maxSpeed_4)
		.setAcceleration(accel_4)
		.setTargetAbs(0);

	stepper_5
		.setMaxSpeed(maxSpeed_5)
		.setAcceleration(accel_5)
		.setTargetAbs(0);

	dirPin_Reset = digitalReadFast(PIN_AXIS_3_DIR);
	Serial.print("dirPin_Reset: ");
	Serial.println(dirPin_Reset);

	if (stepperPosition_1 > 0)
	{
		switch (stepperId_1)
		{
			case ID_AXIS_Z:
			{
				digitalWriteFast(PIN_AXIS_Z_DIR, LOW);
				break;
			}
			case ID_AXIS_X:
			{
				digitalWriteFast(PIN_AXIS_X_DIR, LOW);
				break;
			}
			case ID_AXIS_3:
			{
				digitalWriteFast(PIN_AXIS_3_DIR, LOW);
				break;
			}
			case ID_AXIS_4:
			{
				digitalWriteFast(PIN_AXIS_4_DIR, LOW);
				break;
			}
		}
	}

	if (stepperPosition_2 > 0) // Only valid on main page when synchro engaged
	{

		digitalWriteFast(PIN_AXIS_3_DIR, LOW);
	}

	dirPin_Reset = digitalReadFast(PIN_SPINDLE_DIR);

	switch(checkedCount)
	{
		case 1:
		{
			SetEnable(stepperId_1, true, true);
			stepController.moveAsync(stepper_1);
			break;
		}
		case 2:
		{
			SetEnable(stepperId_1, true, true);
			SetEnable(stepperId_2, true, true);
			stepController.moveAsync(stepper_1, stepper_2);
			break;
		}
		case 3:
		{
			SetEnable(stepperId_1, true, true);
			SetEnable(stepperId_2, true, true);
			SetEnable(stepperId_3, true, true);

			stepController.moveAsync(stepper_1, stepper_2, stepper_3);
			break;
		}
		case 4:
		{
			SetEnable(stepperId_1, true, true);
			SetEnable(stepperId_2, true, true);
			SetEnable(stepperId_3, true, true);
			SetEnable(stepperId_4, true, true);
			stepController.moveAsync(stepper_1, stepper_2, stepper_3, stepper_4);
			break;
		}
		case 5:
		{
			SetEnable(stepperId_1, true, true);
			SetEnable(stepperId_2, true, true);
			SetEnable(stepperId_3, true, true);
			SetEnable(stepperId_4, true, true);
			SetEnable(stepperId_5, true, true);
			stepController.moveAsync(stepper_1, stepper_2, stepper_3, stepper_4, stepper_5);
			break;
		}
	}

	while (stepController.isRunning())
	{

#ifdef ESTOP_ENABLED
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop");
#endif // DEBUG

				
				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_RETURNS);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif // estop
		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
				case 83: // - S
				{
					currentSpeed = stepController.getCurrentSpeed();
#ifdef VERBOSE
					Serial.print("currentSpeed: ");
					Serial.println(currentSpeed);
#endif // VERBOSE
					if (currentSpeed < MIN_SPEED)
					{
						stepController.emergencyStop();
					}
					else
					{
						stepController.stop();
					}
					checkedCount = 0;
					break;
				}
			}
		}

		MilliDelay(10);
	}

	switch (pageCallerId)
	{
		case PAGE_MAIN:
		{

			switch (returnType)
			{
				case RETURN_SPINDLE:
				case RETURN_SPINDLE_M3:
				{
					SerialPrint("pageMain.bt1.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.bt1.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.va0.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.bt0.val=0");
					SerialPrint(nextionEnd);
					break;
				}
				case RETURN_AXIS:
				{
					SerialPrint("pageMain.bt4.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.bt4.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.va0.val=0");
					SerialPrint(nextionEnd);
					SerialPrint("pageMain.bt7.val=0");
					SerialPrint(nextionEnd);
					break;
				}
			}

#ifdef VERBOSE
			Serial.print("configMain.axisId: ");
			Serial.println(configMain.axisId);
#endif // VERBOSE
			if (configSetup.keepSteppersEnabled != 1)
			{
#ifdef VERBOSE
				Serial.print("stepper1 axisId:  ");
				Serial.println(stepperId_1);
#endif // VERBOSEVERBOSE
				switch (stepperId_1)
				{
					case ID_AXIS_Z:
					case ID_AXIS_X:
					case ID_AXIS_3:
					case ID_AXIS_4:
					{
						SetEnable(stepperId_1, false, true);

						SerialPrint("pageMain.bt11.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageMain.bt11.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
#ifdef DEBUG
						Serial.print("Disable Axis:  ");
#endif // DEBUG
						break;
					}
					case ID_SPINDLE:
					{
						SetEnable(stepperId_1, false, true);
						if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
						{
							SetEnable(stepperId_3, false, true);
						}

						SerialPrint("pageOne.bt10.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt10.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
				switch (stepperId_2)
				{
					case ID_AXIS_3:
					{
						SetEnable(stepperId_2, false, true);

						SerialPrint("pageOne.bt303.val=0"); // 1 = disabled
						SerialPrint("\xFF\xFF\xFF");
						SerialPrint("pageOne.bt303.txt="); // 1 = disabled
						SerialPrint("\x22");
						SerialPrint("Disabled");
						SerialPrint("\x22\xFF\xFF\xFF");
						break;
					}
				}
			}
			else
			{
#ifdef VERBOSE
				Serial.print("keepSteppersEnabled:  ");
				Serial.println(configSetup.keepSteppersEnabled);
#endif // VERBOSE
			}
			break;
		}
	}

	SerialPrint("pageBE.t1.txt=");
	SerialWrite(0x22);
	SerialPrint(endPosition_Spindle);
	SerialPrint(nextionQuoteEnd);

	SerialPrint("pageBE.t2.txt=");
	SerialWrite(0x22);
	SerialPrint(endPosition_Axis);
	SerialPrint(nextionQuoteEnd);

	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		SetEnable(ID_AXIS_3, false, true);
	}

	checkedCount = 0;
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}

/// <summary>
/// Return Spindle and/or axes to start position
/// </summary>
/// <comment>
/// </comment>
/// <param name="axisId">Id of axis to move</param>
void ReturnToStartPosition_MovePage(int axisId)
{
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, LOW);  // Enable
	}
	eStopTriggered = false;
	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=0");
	SerialPrint(nextionEnd);

	StepControl stepController;
	Stepper stepper_Z(PIN_AXIS_Z_STEP, PIN_AXIS_Z_DIR);
	Stepper stepper_X(PIN_AXIS_X_STEP, PIN_AXIS_X_DIR);
	Stepper stepper_M3(PIN_AXIS_3_STEP, PIN_AXIS_3_DIR);
	Stepper stepper_M4(PIN_AXIS_4_STEP, PIN_AXIS_4_DIR);

#ifdef DEBUG
	Serial.println("Begin ReturnToStartPosition()");
	Serial.print("startPositionAbs_Axis: ");
	Serial.println(startPositionAbs_Axis);
	Serial.print("endPosition_Axis: ");
	Serial.println(endPosition_Axis);
#endif // DEBUG

	switch (axisId)
	{
		case ID_MOVE_AXIS_Z2:
		case ID_AXIS_Z:
		{
			// Axis uses absolute position
			// Ensure axis position is set to end position of last routine.
			stepper_Z.setPosition(endPosition_Axis);

			MilliDelay(20);
#ifdef DEBUG
			Serial.print("Z position: ");
			Serial.println(stepper_Z.getPosition());
#endif // DEBUG
			stepper_Z
				.setMaxSpeed(configSetup.maxSpd_Return_Z)
				.setAcceleration(configSetup.accel_Return_Z)
				.setTargetAbs(0);

	#ifdef DEBUG
			Serial.print("maxSpd_Return_Axis_Z: ");
			Serial.println(configSetup.accel_Return_Z);
	#endif // DEBUG
			SetEnable(ID_AXIS_Z, true, true);

				// Only move the Z Axis
				stepController.moveAsync(stepper_Z);

			break;
		}
		case ID_MOVE_AXIS_X2:
		case ID_AXIS_X:
		{
			// Axis uses absolute position
			// Ensure axis position is set to end position of last routine.
			stepper_X.setPosition(endPosition_Axis);
			MilliDelay(20);
	#ifdef DEBUG
			Serial.print("X position: ");
			Serial.println(stepper_X.getPosition());
	#endif // Debug
			stepper_X
				.setMaxSpeed(configSetup.maxSpd_Return_X)
				.setAcceleration(configSetup.accel_Return_X)
				.setTargetAbs(0);

			SetEnable(ID_AXIS_X, true, true);

				// Only move the X Axis
				stepController.moveAsync(stepper_X);

			break;
		}
		case ID_MOVE_AXIS_M3_2:
		case ID_AXIS_3:
		{
			// Axis uses absolute position
			// Ensure axis position is set to end position of last routine.
			stepper_M3.setPosition(endPosition_Axis);

			MilliDelay(20);
			stepper_M3
				.setMaxSpeed(configSetup.maxSpd_Return_M3)
				.setAcceleration(configSetup.accel_Return_M3)
				.setTargetAbs(0);

			SetEnable(ID_AXIS_3, true, true);
				stepController.moveAsync(stepper_M3);

			break;
		}
		case ID_MOVE_AXIS_M4_2:
		case ID_AXIS_4:
		{
			// Axis uses absolute position
			// Ensure axis position is set to end position of last routine.
			stepper_M4.setPosition(endPosition_Axis);

			MilliDelay(20);
			stepper_M4
				.setMaxSpeed(configSetup.maxSpd_Return_M4)
				.setAcceleration(configSetup.accel_Return_M4)
				.setTargetAbs(0);

			SetEnable(ID_AXIS_4, true, true);
			stepController.moveAsync(stepper_M4);

			break;
		}
	}

	while (stepController.isRunning())
	{
#ifdef ESTOP_ENABLED
		//if (configSetup.eStop != 0)
		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
				Serial.println("                          EStop");
				stepController.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_RETURNS);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif // estop
		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
			case 83: // - S
			{
				currentSpeed = stepController.getCurrentSpeed();
#ifdef DEBUG
				Serial.print("currentSpeed: ");
				Serial.println(currentSpeed);
#endif // Debug
				if (currentSpeed < MIN_SPEED)
				{
					stepController.emergencyStop();
				}
				else
				{
					stepController.stop();
				}
				break;
			}
			}
		}

		MilliDelay(10);
	}

	switch (axisId)
	{
		case ID_MOVE_AXIS_Z2:
		case ID_AXIS_Z:
		{
			endPosition_Axis = stepper_Z.getPosition();
			SetEnable(ID_AXIS_Z, false, true);
			break;
		}
		case ID_MOVE_AXIS_X2:
		case ID_AXIS_X:
		{
			endPosition_Axis = stepper_X.getPosition();
			SetEnable(ID_AXIS_X, false, true);
			break;
		}
		case ID_MOVE_AXIS_M3_2:
		case ID_AXIS_3:
		{
			endPosition_Axis = stepper_M3.getPosition();
			SetEnable(ID_AXIS_3, false, true);
			break;
		}
		case ID_MOVE_AXIS_M4_2:
		case ID_AXIS_4:
		{
			endPosition_Axis = stepper_M4.getPosition();
			SetEnable(ID_AXIS_4, false, true);
			break;
		}
	}


		SerialPrint("pageMove.bt1.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("pageMove.bt1.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("pageMove.va0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("pageMove.bt0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("pageBE.t2.txt=");
		SerialWrite(0x22);
		SerialPrint(endPosition_Axis);
		SerialPrint(nextionQuoteEnd);

		stepper_X.setPosition(0);
		stepper_Z.setPosition(0);
		stepper_M3.setPosition(0);
		stepper_M4.setPosition(0);
		endPosition_Axis = 0;
		if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
		{
			digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
		}
}

void Return_Main()
{
	switch (returnType)
	{
	case RETURN_SPINDLE: // Spindle only
	{
		checkedCount = 1;
		stepperId_1 = ID_SPINDLE;
		stepper1_step = PIN_SPINDLE_STEP;
		stepper1_dir = PIN_SPINDLE_DIR;
		stepperPosition_1 = spindle_Position;// *(-1);
		break;
	}
	case RETURN_SPINDLE_M3: // Spindle and M3-Synchro
	{
		checkedCount = 2;
		stepperId_1 = ID_SPINDLE;
		stepper1_step = PIN_SPINDLE_STEP;
		stepper1_dir = PIN_SPINDLE_DIR;
		stepperPosition_1 = spindle_Position;// *(-1);

		stepperId_2 = ID_AXIS_3;
		stepper2_step = PIN_AXIS_3_STEP;
		stepper2_dir = PIN_AXIS_3_DIR;

		stepperPosition_2 = m3_Position;// *(-1);

		break;
	}
	case RETURN_AXIS: // Axis only
	{
		switch (configMain.axisId)
		{
		case ID_AXIS_Z:
		{
			stepperId_1 = ID_AXIS_Z;
			stepper1_step = PIN_AXIS_Z_STEP;
			stepper1_dir = PIN_AXIS_Z_DIR;
			break;
		}
		case ID_AXIS_X:
		{
			stepperId_1 = ID_AXIS_X;
			stepper1_step = PIN_AXIS_X_STEP;
			stepper1_dir = PIN_AXIS_X_DIR;
			break;
		}
		case ID_AXIS_3:
		{
			stepperId_1 = ID_AXIS_3;
			stepper1_step = PIN_AXIS_3_STEP;
			stepper1_dir = PIN_AXIS_3_DIR;
			break;
		}
		case ID_AXIS_4:
		{
			stepperId_1 = ID_AXIS_4;
			stepper1_step = PIN_AXIS_4_STEP;
			stepper1_dir = PIN_AXIS_4_DIR;
			break;
		}
		}

		checkedCount = 1;

		stepperPosition_1 = axis_Position;// *(-1);

		break;
	}
	}

	ReturnToStartPosition_MainPage();
}


// ================================================================================= 
// Rose Patterns
// ================================================================================= 
// Adapted from code written by Lutz Niggl: https://github.com/luni64/TeensyStep

/// <summary>
/// slideFunc_Axis
/// </summary>
/// <comment>
/// Calculate axis positon relative to spindle
/// </comment>
/// <param name="spindleAngle">Spindle Angle</param>
/// <returns>float</returns>
float SlideFunc_Axis(float spindleAngle)
{
	float phi = fmodf(spindleAngle * kRatio, TWO_PI);
	//return slideStepsAmplitude * cosf(phi);
	float retVal = slideStepsAmplitude * cosf(phi);
	//float retVal = slideStepsAmplitude * (pow(sin(2.8 * spindleAngle * kRatio), 2) + cos(pow(2 * spindleAngle * kRatio, 2)));
	//Serial.println(altVal);

	Serial.print("phi: ");
	Serial.print(phi);
	Serial.print("  slideStepsAmplitude: ");
	Serial.println(slideStepsAmplitude);
	Serial.print("  retVal: ");
	Serial.println(retVal);
	return retVal;
}

//------------------------------------------------------------------------------------
// tick()
//
// This function is called periodically with period recalcPeriod. 
// It calculates 
//  1) a new target value for the slide depending on the spindle angle
//  2) the new speed for the spindle so that it will reach the target until it is called again
void tick()
{
	float spindleAngle = stepperSpindle.getPosition() * (TWO_PI / stepsPerRev_Spindle); //convert steps to angle
	float slidePosition = 0;
	switch (configRose.axisId)
	{
		case ID_AXIS_Z:
		{
			slidePosition = stepperAxis_Z.getPosition();
			break;
		}
		case ID_AXIS_X:
		{
			slidePosition = stepperAxis_X.getPosition();
			break;
		}
		case ID_AXIS_3:
		{
			slidePosition = stepperAxis_M3.getPosition();
			break;
		}
		case ID_AXIS_4:
		{
			slidePosition = stepperAxis_M4.getPosition();
			break;
		}
	}

	//Serial.print("spindleAngle: ");
	//Serial.print(spindleAngle);
	//Serial.print("  slidePosition: ");
	//Serial.println(slidePosition);
	//float phi = fmodf(spindleAngle * kRatio, TWO_PI);
	float slideTarget = SlideFunc_Axis(spindleAngle);//slideStepsAmplitude * cosf(phi);//

	float newSpeed = (slideTarget - slidePosition) / dtRose; // speed to reach target in given delta t (neglecting acceleration)
	float speedFac = newSpeed / newMaxSpd_RoseAxis;              // transform in relative factor (-1.0 .. 1.0)
	controllerAxis.overrideSpeed(speedFac);             // set new speed
}


void RoseRadial(int direction)
{
	BeginMethodSettings();
	int32_t currentPosition = 0;
	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;
	bool runPattern = true;
	int32_t spindleCurrentPosition = 0;
	IntervalTimer tickTimer;

	kRatio = (float)configRose.n / configRose.d;
	slideStepsAmplitude = 0;


	// Get spindle steps per revolution and max speed
	stepsPerRev_Spindle = configSetup.gearRatio_Spindle * configSetup.microsteps_Spindle * configSetup.steps360_Spindle;
	int32_t spindleMaxRotation = configRose.spindleRevolutions * stepsPerRev_Spindle;
	newMaxSpd_RoseSpindle = configRose.maxSpd_Spindle * configRose.speedPercent_Spindle * .01;//* direction;
	volatile int32_t spindleTarget = 214700000 * direction; //2147000000 * direction;

	stepperId_1 = ID_SPINDLE;
	stepper1_step = PIN_SPINDLE_STEP;
	stepper1_dir = PIN_SPINDLE_DIR;
	// Set spindle max speed and acceleration
	stepperSpindle
		.setMaxSpeed(newMaxSpd_RoseSpindle)
		.setAcceleration(configRose.accel_Spindle)
		.setPosition(0);
	stepperSpindle.setTargetAbs(spindleTarget);
	SetEnable(ID_SPINDLE, true, true);

	checkedCount = 2;
	float targetSteps_M3Synchro = spindleTarget * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01);
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepper3_step = PIN_AXIS_3_STEP;
		stepper3_dir = PIN_AXIS_3_DIR;
		stepperAxis_M3.setPosition(0);

		newMaxSpd_M3 = newMaxSpd_RoseSpindle * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01);

		stepperAxis_M3
			.setMaxSpeed(newMaxSpd_M3)
			
			.setAcceleration(configGreekKey.accel_M3)
			.setTargetAbs(targetSteps_M3Synchro);

		//.setMaxSpeed(newMaxSpd_RoseSpindle)
		//.setMaxSpeed(maxSpd_Spindle * direction_Spindle * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01))

		SetEnable(ID_AXIS_3, true, true);
		MilliDelay(5);
	}

	Serial.print("Spindle Max Speed: ");
	Serial.println(newMaxSpd_RoseSpindle);
	Serial.print("spindleTarget: ");
	Serial.println(spindleTarget);

	Serial.print("M3 Max Speed: ");
	Serial.println(newMaxSpd_M3);
	Serial.print("targetSteps_M3Synchro: ");
	Serial.println(targetSteps_M3Synchro);


	stepperId_2 = configRose.axisId;

	switch (configRose.axisId)
	{
		case ID_AXIS_Z:
		{
			stepper2_step = PIN_AXIS_Z_STEP;
			stepper2_dir = PIN_AXIS_Z_DIR;
			limitPin_Max = configSetup.limit_Max_Z;
			limitPin_Min = configSetup.limit_Min_Z;

			// Get Z axis amplitude steps and max speed
			slideStepsAmplitude = direction * (((configRose.amplitude_Z / (configSetup.distancePerRev_Z)) * configSetup.steps360_Z * configSetup.microsteps_Z) / 2);  // Amplitude is normally measured from the middle to the top
			newMaxSpd_RoseAxis = configRose.maxSpd_Z * configRose.speedPercent_Z * .01;
			stepperAxis_Z.setPosition(0);
	#ifdef VERBOSE
			Serial.print("Z Initial position:  ");
			Serial.println(stepperAxis_Z.getPosition());
			Serial.print("Z Max position:  ");
			Serial.println(slideStepsAmplitude);

			// Use Absolute position for Return function
			// slideFunc_Axis initial call sets axis position to max amplitude (slideStepsAmplitude).
			Serial.print("startPositionAbs_Axis:  ");
	#endif // VERBOSE
			startPositionAbs_Axis = slideStepsAmplitude;
	#ifdef VERBOSE
			Serial.println(startPositionAbs_Axis);
	#endif // VERBOSE
			// Set Z axis max speed and acceleration
			stepperAxis_Z
				.setMaxSpeed(newMaxSpd_RoseAxis)
				.setAcceleration(configRose.accel_Z)
				.setPosition(SlideFunc_Axis(0));
	#ifdef VERBOSE
			Serial.print("Z Initial position_2:  ");
			Serial.println(stepperAxis_Z.getPosition());
	#endif // VERBOSE
			SetEnable(ID_AXIS_Z, true, true);

			break;
		}
		case ID_AXIS_X:
		{
			stepper2_step = PIN_AXIS_X_STEP;
			stepper2_dir = PIN_AXIS_X_DIR;
			limitPin_Max = configSetup.limit_Max_X;
			limitPin_Min = configSetup.limit_Min_X;
			if (configSetup.xAltX == 0)
			{
				slideStepsAmplitude = direction * (((configRose.amplitude_X / (configSetup.distancePerRev_X)) * configSetup.steps360_X * configSetup.microsteps_X) / 2);  // Amplitude is normally measured from the middle to the top
			}
			else
			{
				slideStepsAmplitude = direction * (((configRose.amplitude_X / (configSetup.distancePerRev_XAlt)) * configSetup.steps360_XAlt * configSetup.microsteps_XAlt) / 2);  // Amplitude is normally measured from the middle to the top
			}
			newMaxSpd_RoseAxis = configRose.maxSpd_X * configRose.speedPercent_X * .01;

			// Use Absolute position for Return function
			// slideFunc_Axis initial call sets axis position to max amplitude (slideStepsAmplitude).
			startPositionAbs_Axis = slideStepsAmplitude;
	#ifdef VERBOSE
			Serial.print("returnPositionAbs_Axis:  ");
			Serial.print(startPositionAbs_Axis);
	#endif // VERBOSE
			stepperAxis_X
				.setMaxSpeed(newMaxSpd_RoseAxis)
				.setAcceleration(configRose.accel_X)
				.setPosition(SlideFunc_Axis(0)); // set start position of counter	
			SetEnable(ID_AXIS_X, true, true);
			break;
		}
		case ID_AXIS_3:
		{
			stepper2_step = PIN_AXIS_3_STEP;
			stepper2_dir = PIN_AXIS_3_DIR;
			limitPin_Max = configSetup.limit_Max_M3;
			limitPin_Min = configSetup.limit_Min_M3;
			switch (configSetup.radialOrLinear_M3)
			{
			case RADIAL_M3:
			{
				slideStepsAmplitude = direction * (DistanceToSteps_M3Radial(configRose.amplitude_M3) / 2);
				break;
			}
			case LINEAR_M3:
			{
				slideStepsAmplitude = direction * (DistanceToSteps_M3Linear(configRose.amplitude_M3) / 2);
				break;
			}
			}

			newMaxSpd_RoseAxis = configRose.maxSpd_M3 * configRose.speedPercent_M3 * .01;

			// Use Absolute position for Return function
			// slideFunc_Axis initial call sets axis position to max amplitude (slideStepsAmplitude).
			startPositionAbs_Axis = slideStepsAmplitude;
	#ifdef VERBOSE
			Serial.print("returnPositionAbs_Axis:  ");
			Serial.print(startPositionAbs_Axis);
	#endif // VERBOSE
			stepperAxis_M3
				.setMaxSpeed(newMaxSpd_RoseAxis)
				.setAcceleration(configRose.accel_M3)
				.setPosition(SlideFunc_Axis(0)); // set start position of counter
			SetEnable(ID_AXIS_3, true, true);
			break;
		}
		case ID_AXIS_4:
		{
			stepper2_step = PIN_AXIS_4_STEP;
			stepper2_dir = PIN_AXIS_4_DIR;
			limitPin_Max = configSetup.limit_Max_M4;
			limitPin_Min = configSetup.limit_Min_M4;
			switch (configSetup.radialOrLinear_M4)
			{
			case RADIAL_M4:
			{
				slideStepsAmplitude = direction * (DistanceToSteps_M4Radial(configRose.amplitude_M4) / 2);
				break;
			}
			case LINEAR_M4:
			{
				slideStepsAmplitude = direction * (DistanceToSteps_M4Linear(configRose.amplitude_M4) / 2);
				break;
			}
			}

			newMaxSpd_RoseAxis = configRose.maxSpd_M4 * configRose.speedPercent_M4 * .01;

			// Use Absolute position for Return function
			// slideFunc_Axis initial call sets axis position to max amplitude (slideStepsAmplitude).
			startPositionAbs_Axis = slideStepsAmplitude;
	#ifdef VERBOSE
			Serial.print("returnPositionAbs_Axis:  ");
			Serial.print(startPositionAbs_Axis);
	#endif // VERBOSE
			stepperAxis_M4
				.setMaxSpeed(newMaxSpd_RoseAxis)
				.setAcceleration(configRose.accel_M4)
				.setPosition(SlideFunc_Axis(0)); // set start position of counter
			SetEnable(ID_AXIS_4, true, true);

			break;
		}
	}
	// Set limit switches HIGH
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);


	digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	ProgressReport(spindleMaxRotation, 0);
	Serial.println("Spindle Move Async");
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		controllerSpindle.rotateAsync(stepperSpindle, stepperAxis_M3);
	}
	else
	{
		controllerSpindle.rotateAsync(stepperSpindle);
	}

	switch (configRose.axisId)
	{
		case ID_AXIS_Z:
		{
			Serial.println("Z axis''''''''''''''': ");
			controllerAxis.rotateAsync(stepperAxis_Z);
			break;
		}
		case ID_AXIS_X:
		{
			controllerAxis.rotateAsync(stepperAxis_X);
			break;
		}
		case ID_AXIS_3:
		{
			controllerAxis.rotateAsync(stepperAxis_M3);
			break;
		}
		case ID_AXIS_4:
		{
			controllerAxis.rotateAsync(stepperAxis_M4);
			break;
		}
	}


	tick();

	// use a timer to periodically calculate new targets for the slide
	tickTimer.begin(tick, recalcPeriod);
	tickTimer.priority(priorityLevel); // lowest priority, potentially long caclulations need to be interruptable by TeensyStep

#ifdef VERBOSE
	Serial.print("spindleMaxRotation: ");
	Serial.println(spindleMaxRotation);
#endif // VERBOSE
	while (runPattern)
	{
		spindleCurrentPosition = stepperSpindle.getPosition();
		if (spindleCurrentPosition < 0)
		{
			spindleCurrentPosition *= (-1);
		}

		if (spindleMaxRotation > 0)
		{
			MilliDelay(100);
			currentPosition = stepperSpindle.getPosition();
			ProgressReport(spindleMaxRotation, currentPosition);


			if (spindleCurrentPosition >= spindleMaxRotation)
			{
				tickTimer.end();
				controllerAxis.stopAsync();
				controllerSpindle.stop();

				MilliDelay(500);
				runPattern = false;
			}
		}

		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
			case 83: // - S
			{
				tickTimer.end();

				controllerAxis.stopAsync();
				controllerSpindle.stop();
				MilliDelay(500);
				runPattern = false;
				break;
			}
			}
		}

		if (limitPin_Max > 9 && limitPin_Max < 40)
		{
			if ((digitalRead(limitPin_Max) != configSetup.limit_NCorNO))// && axisSteps > 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Max");
#endif // DEBUG
				tickTimer.end();
				controllerAxis.emergencyStop();
				controllerSpindle.emergencyStop();
				SetLimitColors(PAGE_ROSE, DIR_CW);
				MilliDelay(500);
				runPattern = false;
			}
		}
		if (limitPin_Min > 9 && limitPin_Min < 40)
		{
			if ((digitalRead(limitPin_Min) != configSetup.limit_NCorNO))// && axisSteps < 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Min");
#endif // DEBUG
				tickTimer.end();

				controllerAxis.emergencyStop();
				controllerSpindle.emergencyStop();
				SetLimitColors(PAGE_ROSE, DIR_CCW);
				MilliDelay(500);
				runPattern = false;
			}
		}
#ifdef ESTOP_ENABLED

		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop ");
#endif // DEBUG
				controllerAxis.emergencyStop();
				controllerSpindle.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_ROSE);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif // estop
		MilliDelay(50);
	} // End while

	// Disable spindle
	//SetEnable(configRose.axisId, false, true);
	SetEnable(ID_SPINDLE, false, true);
	SetEnable(ID_AXIS_Z, false, true);
	SetEnable(ID_AXIS_X, false, true);
	SetEnable(ID_AXIS_3, false, true);
	SetEnable(ID_AXIS_4, false, true);

	endPosition_Z = stepperAxis_Z.getPosition();
	endPosition_X = stepperAxis_X.getPosition();
	endPosition_M3 = stepperAxis_M3.getPosition();
	endPosition_M4 = stepperAxis_M4.getPosition();
	int32_t relativeEndPosition = slideStepsAmplitude - endPosition_Axis;
#ifdef DEBUG
	Serial.print("slideStepsAmplitude - endPosition_Axis: ");
	Serial.println(relativeEndPosition);
#endif // DEBUG
	endPosition_Axis = relativeEndPosition;
	stepperPosition_2 = endPosition_Axis;// *(-1);

	endPosition_Spindle = stepperSpindle.getPosition();
	stepperPosition_1 = endPosition_Spindle * (-1);
	stepperPosition_3 = endPosition_M3 * (-1);

	// Update Nextion
	SerialPrint("pageRose.bt3.val=0");// The first one may be ignored by Nextion, so resend.
	SerialPrint(nextionEnd);
	SerialPrint("pageRose.bt2.val=0");
	SerialPrint(nextionEnd);

	if (!limitTriggered)
	{
		SerialPrint("pageRose.va0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("pageRose.bt1.val=0");
		SerialPrint(nextionEnd);
	}

#ifdef DEBUG
	Serial.print("endPosition_Spindle:");
	Serial.println(endPosition_Spindle);
	Serial.print("endPosition_Axis: ");
	Serial.println(endPosition_Axis);
	Serial.println("---------------");
#endif // DEBUG
	// 0 = Change to disabled, 1 = keep enabled
	if (configSetup.keepSteppersEnabled == 1)
	{
		SerialPrint("pageRose.bt10.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageRose.bt11.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
	}
	else
	{
		SerialPrint("pageRose.bt10.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageRose.bt10.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");

		SerialPrint("pageRose.bt11.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageRose.bt11.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");
	}
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}
void RoseRadial_C(int direction)
{
	BeginMethodSettings();
	int32_t currentPosition = 0;
	int limitPin_Max = configSetup.limit_Max_Z;
	int limitPin_Min = configSetup.limit_Min_Z;
	bool runPattern = true;
	int32_t spindleCurrentPosition = 0;
	IntervalTimer tickTimer;

	kRatio = (float)configRose.n / configRose.d;
	slideStepsAmplitude = 0;


	// Get spindle steps per revolution and max speed
	stepsPerRev_Spindle = configSetup.gearRatio_Spindle * configSetup.microsteps_Spindle * configSetup.steps360_Spindle;
	int32_t spindleMaxRotation = configRose.spindleRevolutions * stepsPerRev_Spindle;
	newMaxSpd_RoseSpindle = configRose.maxSpd_Spindle * configRose.speedPercent_Spindle * .01;//* direction;
	volatile int32_t spindleTarget = 214700000 * direction; //2147000000 * direction;

	stepperId_1 = ID_SPINDLE;
	stepper1_step = PIN_SPINDLE_STEP;
	stepper1_dir = PIN_SPINDLE_DIR;
	// Set spindle max speed and acceleration
	stepperSpindle
		.setMaxSpeed(newMaxSpd_RoseSpindle)
		.setAcceleration(configRose.accel_Spindle)
		.setPosition(0);
	stepperSpindle.setTargetAbs(spindleTarget);
	SetEnable(ID_SPINDLE, true, true);

	checkedCount = 2;
	float targetSteps_M3Synchro = spindleTarget * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01);
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		checkedCount = 3;
		stepperId_3 = ID_AXIS_3;
		stepper3_step = PIN_AXIS_3_STEP;
		stepper3_dir = PIN_AXIS_3_DIR;
		stepperAxis_M3.setPosition(0);

		newMaxSpd_M3 = newMaxSpd_RoseSpindle * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01);

		stepperAxis_M3
			.setMaxSpeed(newMaxSpd_M3)

			.setAcceleration(configGreekKey.accel_M3)
			.setTargetAbs(targetSteps_M3Synchro);

		//.setMaxSpeed(newMaxSpd_RoseSpindle)
		//.setMaxSpeed(maxSpd_Spindle * direction_Spindle * synchro_Ratio * (configMain.synchro_M3_Percentage * 0.01))

		SetEnable(ID_AXIS_3, true, true);
		MilliDelay(5);
	}

	Serial.print("Spindle Max Speed: ");
	Serial.println(newMaxSpd_RoseSpindle);
	Serial.print("spindleTarget: ");
	Serial.println(spindleTarget);

	Serial.print("M3 Max Speed: ");
	Serial.println(newMaxSpd_M3);
	Serial.print("targetSteps_M3Synchro: ");
	Serial.println(targetSteps_M3Synchro);


	stepperId_2 = configRose.axisId;

	switch (configRose.axisId)
	{
	case ID_AXIS_Z:
	{
		stepper2_step = PIN_AXIS_Z_STEP;
		stepper2_dir = PIN_AXIS_Z_DIR;
		limitPin_Max = configSetup.limit_Max_Z;
		limitPin_Min = configSetup.limit_Min_Z;

		// Get Z axis amplitude steps and max speed
		slideStepsAmplitude = direction * (((configRose.amplitude_Z / (configSetup.distancePerRev_Z)) * configSetup.steps360_Z * configSetup.microsteps_Z) / 2);  // Amplitude is normally measured from the middle to the top
		newMaxSpd_RoseAxis = configRose.maxSpd_Z * configRose.speedPercent_Z * .01;
		stepperAxis_Z.setPosition(0);
#ifdef VERBOSE
		Serial.print("Z Initial position:  ");
		Serial.println(stepperAxis_Z.getPosition());
		Serial.print("Z Max position:  ");
		Serial.println(slideStepsAmplitude);

		// Use Absolute position for Return function
		// slideFunc_Axis initial call sets axis position to max amplitude (slideStepsAmplitude).
		Serial.print("startPositionAbs_Axis:  ");
#endif // VERBOSE
		startPositionAbs_Axis = slideStepsAmplitude;
#ifdef VERBOSE
		Serial.print(startPositionAbs_Axis);
#endif // VERBOSE
		// Set Z axis max speed and acceleration
		stepperAxis_Z
			.setMaxSpeed(newMaxSpd_RoseAxis)
			.setAcceleration(configRose.accel_Z)
			.setPosition(SlideFunc_Axis(0));
#ifdef VERBOSE
		Serial.print("Z Initial position_2:  ");
		Serial.println(stepperAxis_Z.getPosition());
#endif // VERBOSE
		SetEnable(ID_AXIS_Z, true, true);

		break;
	}
	case ID_AXIS_X:
	{
		stepper2_step = PIN_AXIS_X_STEP;
		stepper2_dir = PIN_AXIS_X_DIR;
		limitPin_Max = configSetup.limit_Max_X;
		limitPin_Min = configSetup.limit_Min_X;
		if (configSetup.xAltX == 0)
		{
			slideStepsAmplitude = direction * (((configRose.amplitude_X / (configSetup.distancePerRev_X)) * configSetup.steps360_X * configSetup.microsteps_X) / 2);  // Amplitude is normally measured from the middle to the top
		}
		else
		{
			slideStepsAmplitude = direction * (((configRose.amplitude_X / (configSetup.distancePerRev_XAlt)) * configSetup.steps360_XAlt * configSetup.microsteps_XAlt) / 2);  // Amplitude is normally measured from the middle to the top
		}
		newMaxSpd_RoseAxis = configRose.maxSpd_X * configRose.speedPercent_X * .01;

		// Use Absolute position for Return function
		// slideFunc_Axis initial call sets axis position to max amplitude (slideStepsAmplitude).
		startPositionAbs_Axis = slideStepsAmplitude;
#ifdef VERBOSE
		Serial.print("returnPositionAbs_Axis:  ");
		Serial.print(startPositionAbs_Axis);
#endif // VERBOSE
		stepperAxis_X
			.setMaxSpeed(newMaxSpd_RoseAxis)
			.setAcceleration(configRose.accel_X)
			.setPosition(SlideFunc_Axis(0)); // set start position of counter	
		SetEnable(ID_AXIS_X, true, true);
		break;
	}
	case ID_AXIS_3:
	{
		stepper2_step = PIN_AXIS_3_STEP;
		stepper2_dir = PIN_AXIS_3_DIR;
		limitPin_Max = configSetup.limit_Max_M3;
		limitPin_Min = configSetup.limit_Min_M3;
		switch (configSetup.radialOrLinear_M3)
		{
		case RADIAL_M3:
		{
			slideStepsAmplitude = direction * (DistanceToSteps_M3Radial(configRose.amplitude_M3) / 2);
			break;
		}
		case LINEAR_M3:
		{
			slideStepsAmplitude = direction * (DistanceToSteps_M3Linear(configRose.amplitude_M3) / 2);
			break;
		}
		}

		newMaxSpd_RoseAxis = configRose.maxSpd_M3 * configRose.speedPercent_M3 * .01;

		// Use Absolute position for Return function
		// slideFunc_Axis initial call sets axis position to max amplitude (slideStepsAmplitude).
		startPositionAbs_Axis = slideStepsAmplitude;
#ifdef VERBOSE
		Serial.print("returnPositionAbs_Axis:  ");
		Serial.print(startPositionAbs_Axis);
#endif // VERBOSE
		stepperAxis_M3
			.setMaxSpeed(newMaxSpd_RoseAxis)
			.setAcceleration(configRose.accel_M3)
			.setPosition(SlideFunc_Axis(0)); // set start position of counter
		SetEnable(ID_AXIS_3, true, true);
		break;
	}
	case ID_AXIS_4:
	{
		stepper2_step = PIN_AXIS_4_STEP;
		stepper2_dir = PIN_AXIS_4_DIR;
		limitPin_Max = configSetup.limit_Max_M4;
		limitPin_Min = configSetup.limit_Min_M4;
		switch (configSetup.radialOrLinear_M4)
		{
		case RADIAL_M4:
		{
			slideStepsAmplitude = direction * (DistanceToSteps_M4Radial(configRose.amplitude_M4) / 2);
			break;
		}
		case LINEAR_M4:
		{
			slideStepsAmplitude = direction * (DistanceToSteps_M4Linear(configRose.amplitude_M4) / 2);
			break;
		}
		}

		newMaxSpd_RoseAxis = configRose.maxSpd_M4 * configRose.speedPercent_M4 * .01;

		// Use Absolute position for Return function
		// slideFunc_Axis initial call sets axis position to max amplitude (slideStepsAmplitude).
		startPositionAbs_Axis = slideStepsAmplitude;
#ifdef VERBOSE
		Serial.print("returnPositionAbs_Axis:  ");
		Serial.print(startPositionAbs_Axis);
#endif // VERBOSE
		stepperAxis_M4
			.setMaxSpeed(newMaxSpd_RoseAxis)
			.setAcceleration(configRose.accel_M4)
			.setPosition(SlideFunc_Axis(0)); // set start position of counter
		SetEnable(ID_AXIS_4, true, true);

		break;
	}
	}
	// Set limit switches HIGH
	//digitalWrite(limitPin_Max, HIGH);
	//digitalWrite(limitPin_Min, HIGH);


	////digitalWrite(limitPin_Max, configSetup.limit_NCorNO);
	////digitalWrite(limitPin_Min, configSetup.limit_NCorNO);

	ProgressReport(spindleMaxRotation, 0);
	Serial.println("Spindle Move Async");
	if (configMain.synchro_M3_Spindle == 1)//Synchronized M3 and Spindle
	{
		controllerSpindle.rotateAsync(stepperSpindle, stepperAxis_M3);
	}
	else
	{
		controllerSpindle.rotateAsync(stepperSpindle);
	}

	switch (configRose.axisId)
	{
	case ID_AXIS_Z:
	{
		controllerAxis.rotateAsync(stepperAxis_Z);
		break;
	}
	case ID_AXIS_X:
	{
		controllerAxis.rotateAsync(stepperAxis_X);
		break;
	}
	case ID_AXIS_3:
	{
		controllerAxis.rotateAsync(stepperAxis_M3);
		break;
	}
	case ID_AXIS_4:
	{
		controllerAxis.rotateAsync(stepperAxis_M4);
		break;
	}
	}


	tick();

	// use a timer to periodically calculate new targets for the slide
	tickTimer.begin(tick, recalcPeriod);
	tickTimer.priority(priorityLevel); // lowest priority, potentially long caclulations need to be interruptable by TeensyStep

#ifdef VERBOSE
	Serial.print("spindleMaxRotation:");
	Serial.println(spindleMaxRotation);
#endif // VERBOSE
	while (runPattern)
	{
		spindleCurrentPosition = stepperSpindle.getPosition();
		if (spindleCurrentPosition < 0)
		{
			spindleCurrentPosition *= (-1);
		}

		if (spindleMaxRotation > 0)
		{
			MilliDelay(100);
			currentPosition = stepperSpindle.getPosition();
			ProgressReport(spindleMaxRotation, currentPosition);


			if (spindleCurrentPosition >= spindleMaxRotation)
			{
				tickTimer.end();
				controllerAxis.stopAsync();
				controllerSpindle.stop();

				MilliDelay(500);
				runPattern = false;
			}
		}

		// Check for Cancel code  
		if (SerialAvailable() >= 0)
		{
			incomingByte = SerialRead(serialId);
			switch (incomingByte)
			{
			case 83: // - S
			{
				tickTimer.end();

				controllerAxis.stopAsync();
				controllerSpindle.stop();
				MilliDelay(500);
				runPattern = false;
				break;
			}
			}
		}

		if (limitPin_Max > 9 && limitPin_Max < 40)
		{
			if ((digitalRead(limitPin_Max) != configSetup.limit_NCorNO))// && axisSteps > 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Max");
#endif // DEBUG
				tickTimer.end();
				controllerAxis.emergencyStop();
				controllerSpindle.emergencyStop();
				SetLimitColors(PAGE_ROSE, DIR_CW);
				MilliDelay(500);
				runPattern = false;
			}
		}
		if (limitPin_Min > 9 && limitPin_Min < 40)
		{
			if ((digitalRead(limitPin_Min) != configSetup.limit_NCorNO))// && axisSteps < 0)
			{
#ifdef DEBUG
				Serial.println("                          limitPin_Min");
#endif // DEBUG
				tickTimer.end();

				controllerAxis.emergencyStop();
				controllerSpindle.emergencyStop();
				SetLimitColors(PAGE_ROSE, DIR_CCW);
				MilliDelay(500);
				runPattern = false;
			}
		}
#ifdef ESTOP_ENABLED

		if (configSetup.eStop > 9 && configSetup.eStop < 40)
		{
			if (digitalRead(configSetup.eStop) != configSetup.limit_NCorNO)
			{
#ifdef DEBUG
				Serial.println("                          EStop ");
#endif // DEBUG
				controllerAxis.emergencyStop();
				controllerSpindle.emergencyStop();
				stopSteppers = true;
				// Disable all motors
				SetEnable(ID_SPINDLE, false, false);
				SetEnable(ID_AXIS_Z, false, false);
				SetEnable(ID_AXIS_X, false, false);
				SetEnable(ID_AXIS_3, false, false);
				SetEnable(ID_AXIS_4, false, false);
				SetEStopColors(PAGE_ROSE);
				if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
				{
					digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
				}
				return;
			}
		}
#endif // estop
		MilliDelay(50);
	} // End while

	// Disable spindle
	//SetEnable(configRose.axisId, false, true);
	SetEnable(ID_SPINDLE, false, true);
	SetEnable(ID_AXIS_Z, false, true);
	SetEnable(ID_AXIS_X, false, true);
	SetEnable(ID_AXIS_3, false, true);
	SetEnable(ID_AXIS_4, false, true);

	endPosition_Z = stepperAxis_Z.getPosition();
	endPosition_X = stepperAxis_X.getPosition();
	endPosition_M3 = stepperAxis_M3.getPosition();
	endPosition_M4 = stepperAxis_M4.getPosition();
	int32_t relativeEndPosition = slideStepsAmplitude - endPosition_Axis;
#ifdef DEBUG
	Serial.print("slideStepsAmplitude - endPosition_Axis: ");
	Serial.println(relativeEndPosition);
#endif // DEBUG
	endPosition_Axis = relativeEndPosition;
	stepperPosition_2 = endPosition_Axis;// *(-1);

	endPosition_Spindle = stepperSpindle.getPosition();
	stepperPosition_1 = endPosition_Spindle * (-1);
	stepperPosition_3 = endPosition_M3 * (-1);

	// Update Nextion
	SerialPrint("pageRose.bt3.val=0");// The first one may be ignored by Nextion, so resend.
	SerialPrint(nextionEnd);
	SerialPrint("pageRose.bt2.val=0");
	SerialPrint(nextionEnd);

	if (!limitTriggered)
	{
		SerialPrint("pageRose.va0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("pageRose.bt1.val=0");
		SerialPrint(nextionEnd);
	}

#ifdef DEBUG
	Serial.print("endPosition_Spindle:");
	Serial.println(endPosition_Spindle);
	Serial.print("endPosition_Axis: ");
	Serial.println(endPosition_Axis);
	Serial.println("---------------");
#endif // DEBUG
	// 0 = Change to disabled, 1 = keep enabled
	if (configSetup.keepSteppersEnabled == 1)
	{
		SerialPrint("pageRose.bt10.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageRose.bt11.val=1"); // 1 = enabled
		SerialPrint("\xFF\xFF\xFF");
	}
	else
	{
		SerialPrint("pageRose.bt10.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageRose.bt10.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");

		SerialPrint("pageRose.bt11.val=0"); // 0 = disabled
		SerialPrint("\xFF\xFF\xFF");
		SerialPrint("pageRose.bt11.txt="); // 0 = disabled
		SerialPrint("\x22");
		SerialPrint("Disabled");
		SerialPrint("\x22\xFF\xFF\xFF");
	}
	if (configSetup.auxillaryPin > 9 && configSetup.auxillaryPin < 40)
	{
		digitalWrite(configSetup.auxillaryPin, HIGH);  // Disable
	}
}

/// <summary>
/// Write current Setup screen eeprom values to Nextion
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void TestEEPROMSetup()  
{
	const char* pageSpindle_t42 = "pageSpindle.t42.txt=";
	const char* pageSpindle_t43 = "pageSpindle.t43.txt=";
	const char* pageSpindle_t44 = "pageSpindle.t44.txt=";
	const char* pageSpindle_t45 = "pageSpindle.t45.txt=";

	const char* pageZ_t46 = "pageZ.t46.txt=";
	const char* pageZ_t47 = "pageZ.t47.txt=";
	const char* pageZ_t48 = "pageZ.t48.txt=";
	const char* pageZ_t49 = "pageZ.t49.txt=";

	const char* pageMotor_3_t56 = "pageMotor_3.t56.txt=";
	const char* pageMotor_3_t57 = "pageMotor_3.t57.txt=";
	const char* pageMotor_3_t58 = "pageMotor_3.t58.txt=";
	const char* pageMotor_3_t59 = "pageMotor_3.t59.txt=";
	const char* pageMotor_3_t64 = "pageMotor_3.t64.txt=";

	const char* pageMotor_4_t56 = "pageMotor_4.t56.txt=";
	const char* pageMotor_4_t57 = "pageMotor_4.t57.txt=";
	const char* pageMotor_4_t58 = "pageMotor_4.t58.txt=";
	const char* pageMotor_4_t59 = "pageMotor_4.t59.txt=";
	const char* pageMotor_4_t64 = "pageMotor_4.t64.txt=";

	// Radial
	const char* pageMotor_3_c0_0 = "pageMotor_3.c0.val=0";
	const char* pageMotor_3_c0_1 = "pageMotor_3.c0.val=1";

	const char* pageMotor_4_c0_0 = "pageMotor_4.c0.val=0";
	const char* pageMotor_4_c0_1 = "pageMotor_4.c0.val=1";

	// Linear
	const char* pageMotor_3_c1_0 = "pageMotor_3.c1.val=0";
	const char* pageMotor_3_c1_1 = "pageMotor_3.c1.val=1";

	const char* pageMotor_4_c1_0 = "pageMotor_4.c1.val=0";
	const char* pageMotor_4_c1_1 = "pageMotor_4.c1.val=1";

	const char* pageX_t60 = "pageX.t60.txt=";
	const char* pageX_t61 = "pageX.t61.txt=";
	const char* pageX_t62 = "pageX.t62.txt=";
	const char* pageX_t63 = "pageX.t63.txt=";
	const char* pageX_c2_0 = "pageX.c2.val=0";
	const char* pageX_c2_1 = "pageX.c2.val=1";
	const char* pageX_c3_0 = "pageX.c3.val=0";
	const char* pageX_c3_1 = "pageX.c3.val=1";

	const char* pageAlternateX_c2_0 = "pageAlternateX.c2.val=0";
	const char* pageAlternateX_c2_1 = "pageAlternateX.c2.val=1";
	const char* pageAlternateX_c3_0 = "pageAlternateX.c3.val=0";
	const char* pageAlternateX_c3_1 = "pageAlternateX.c3.val=1";

	const char* pageAlternateX_t60 = "pageAlternateX.t60.txt=";
	const char* pageAlternateX_t61 = "pageAlternateX.t61.txt=";
	const char* pageAlternateX_t62 = "pageAlternateX.t62.txt=";
	const char* pageAlternateX_t63 = "pageAlternateX.t63.txt=";

	// More
	const char* pageMore_c1_0 = "pageMore.c1.val=0";
	const char* pageMore_c1_1 = "pageMore.c1.val=1";
	const char* pageMore_c3_0 = "pageMore.c3.val=0";
	const char* pageMore_c3_1 = "pageMore.c3.val=1";
	const char* pageMore_c5_0 = "pageMore.c5.val=0";
	const char* pageMore_c5_1 = "pageMore.c5.val=1";
	const char* pageMore_c7_0 = "pageMore.c7.val=0";
	const char* pageMore_c7_1 = "pageMore.c7.val=1";
	const char* pageMore_c9_0 = "pageMore.c9.val=0";
	const char* pageMore_c9_1 = "pageMore.c9.val=1";
	const char* pageMore_c11_0 = "pageMore.c11.val=0";
	const char* pageMore_c11_1 = "pageMore.c11.val=1";

	const char* pageMore_t8 = "pageMore.t8.txt=";

	const char* lowChar = "Low";
	const char* highChar = "High";

	configPageSetup eePromPageSetup;
	EEPROM.get(eePromAddress_Setup, eePromPageSetup);


	// Write the settings to Nextion LCD
	SerialPrint(pageSpindle_t42);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.microsteps_Spindle);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageSpindle_t43);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.steps360_Spindle);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageSpindle_t44);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.gearRatio_Spindle,4);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageSpindle_t45);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.polarity_Spindle ? lowChar : highChar);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageZ_t46);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.microsteps_Z);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageZ_t47);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.steps360_Z);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageZ_t48);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.distancePerRev_Z, 6);
	SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
	Serial.print("configSetup.distancePerRev_AxisZ:  ");
	Serial.println(configSetup.distancePerRev_Z,8);
	Serial.print("eePromPageSetup.distancePerRev_AxisZ:  ");
	Serial.println(eePromPageSetup.distancePerRev_Z,8);
#endif // DEBUG
	SerialPrint(pageZ_t49);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.polarity_Z ? lowChar : highChar);
	SerialPrint(nextionQuoteEnd);

	// Page X
	SerialPrint(pageX_t60);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.microsteps_X);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageX_t61);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.steps360_X);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageX_t62);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.distancePerRev_X, 5);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageX_t63);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.polarity_X ? lowChar : highChar);
	SerialPrint(nextionQuoteEnd);

	// Page AlternateX
	SerialPrint(pageAlternateX_t60);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.microsteps_XAlt);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageAlternateX_t61);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.steps360_XAlt);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageAlternateX_t62);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.distancePerRev_XAlt, 5);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageAlternateX_t63);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.polarity_XAlt ? lowChar : highChar);
	SerialPrint(nextionQuoteEnd);

	if (eePromPageSetup.xAltX == 1) // X axis
	{
		SerialPrint(pageX_c2_0);
		SerialPrint(nextionEnd);
		SerialPrint(pageX_c3_1);
		SerialPrint(nextionEnd);

		SerialPrint(pageAlternateX_c2_0);
		SerialPrint(nextionEnd);
		SerialPrint(pageAlternateX_c3_1);
		SerialPrint(nextionEnd);
	}
	else  // AltX axis
	{
		SerialPrint(pageX_c2_1);
		SerialPrint(nextionEnd);
		SerialPrint(pageX_c3_0);
		SerialPrint(nextionEnd);

		SerialPrint(pageAlternateX_c2_1);
		SerialPrint(nextionEnd);
		SerialPrint(pageAlternateX_c3_0);
		SerialPrint(nextionEnd);
	}

	// pageMotor_3
	SerialPrint(pageMotor_3_t56);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.microsteps_M3);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageMotor_3_t57);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.steps360_M3);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageMotor_3_t58);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.gearRatio_M3, 4);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageMotor_3_t59);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.polarity_M3 ? lowChar : highChar);
	SerialPrint(nextionQuoteEnd);

	// True=Linear, False = Radial
	if (eePromPageSetup.radialOrLinear_M3) 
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

	SerialPrint(pageMotor_3_t64);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.distancePerRev_M3, 4);
	SerialPrint(nextionQuoteEnd);

	// pageMotor_4
	SerialPrint(pageMotor_4_t56);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.microsteps_M4);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageMotor_4_t57);
	SerialWrite(0x22);
	SerialPrint(configSetup.steps360_M4);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageMotor_4_t58);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.gearRatio_M4, 5);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageMotor_4_t59);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.polarity_M4 ? lowChar : highChar);
	SerialPrint(nextionQuoteEnd);

	// True=Linear, False = Radial
	if (eePromPageSetup.radialOrLinear_M4)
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

	SerialPrint(pageMotor_4_t64);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.distancePerRev_M4, 4);
	SerialPrint(nextionQuoteEnd);

	// pageMore
	SerialPrint(pageMore_t8);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.auxillaryPin);
	SerialPrint(nextionQuoteEnd);



	// 0 = Disabled, 1 = Enabled
	if (eePromPageSetup.keepSteppersEnabled == 0)
	{
		SerialPrint(pageMore_c1_0);
		SerialPrint(nextionEnd);
	}
	else
	{
		SerialPrint(pageMore_c1_1);
		SerialPrint(nextionEnd);
	}

	if (eePromPageSetup.keepSpindleEnabled == 0)
	{
		SerialPrint(pageMore_c3_0);
		SerialPrint(nextionEnd);

		SerialPrint("gkSpindleEnable=0");
		SerialPrint(nextionEnd);
	}
	else
	{
		SerialPrint(pageMore_c3_1);
		SerialPrint(nextionEnd);

		SerialPrint("gkSpindleEnable=1");
		SerialPrint(nextionEnd);
	}

	if (eePromPageSetup.keepZEnabled == 0)
	{
		SerialPrint(pageMore_c5_0);
		SerialPrint(nextionEnd);

		SerialPrint("gkZEnable=0");
		SerialPrint(nextionEnd);
	}
	else
	{
		SerialPrint(pageMore_c5_1);
		SerialPrint(nextionEnd);

		SerialPrint("gkZEnable=1");
		SerialPrint(nextionEnd);
	}

	if (eePromPageSetup.keepXEnabled == 0)
	{
		SerialPrint(pageMore_c7_0);
		SerialPrint(nextionEnd);

		SerialPrint("gkXEnable=0");
		SerialPrint(nextionEnd);
	}
	else
	{
		SerialPrint(pageMore_c7_1);
		SerialPrint(nextionEnd);

		SerialPrint("gkXEnable=1");
		SerialPrint(nextionEnd);
	}

	if (eePromPageSetup.keepM3Enabled == 0)
	{
		SerialPrint(pageMore_c9_0);
		SerialPrint(nextionEnd);

		SerialPrint("gkM3Enable=0");
		SerialPrint(nextionEnd);
	}
	else
	{
		SerialPrint(pageMore_c9_1);
		SerialPrint(nextionEnd);

		SerialPrint("gkM3Enable=1");
		SerialPrint(nextionEnd);
	}

	if (eePromPageSetup.keepM4Enabled == 0)
	{
		SerialPrint(pageMore_c11_0);
		SerialPrint(nextionEnd);

		SerialPrint("gkM4Enable=0");
		SerialPrint(nextionEnd);
	}
	else
	{
		SerialPrint(pageMore_c11_1);
		SerialPrint(nextionEnd);

		SerialPrint("gkM4Enable=1");
		SerialPrint(nextionEnd);
	}




	// Update Nextion
	SerialPrint("pageSetup.bt1.bco=23964");
	SerialPrint(nextionEnd);
	SerialPrint("pageSetup.bt1.val=0");
	SerialPrint(nextionEnd);
}

/// <summary>
/// Write current Limits screen eeprom values to Nextion
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void TestEEPROM_Limits() 
{
	const char* pageLimits_t0 = "pageLimits.t0.txt=";
	const char* pageLimits_t1 = "pageLimits.t1.txt=";
	const char* pageLimits_t2 = "pageLimits.t2.txt=";
	const char* pageLimits_t3 = "pageLimits.t3.txt=";
	const char* pageLimits_t4 = "pageLimits.t4.txt=";
	const char* pageLimits_t5 = "pageLimits.t5.txt=";

	const char* pageLimits_t6 = "pageLimits.t6.txt="; //M4 Max
	const char* pageLimits_t7 = "pageLimits.t7.txt="; //M4 Min

	const char* pageLimits_t13 = "pageLimits.t13.txt=";

	const char* pageLimits_c1_0 = "pageLimits.c1.val=0";
	const char* pageLimits_c1_1 = "pageLimits.c1.val=1";
	const char* pageLimits_c2_0 = "pageLimits.c2.val=0";
	const char* pageLimits_c2_1 = "pageLimits.c2.val=1";
	const char* pageLimits_c3_0 = "pageLimits.c3.val=0";
	const char* pageLimits_c3_1 = "pageLimits.c3.val=1";

	configPageSetup eePromPageSetup;
	EEPROM.get(eePromAddress_Setup, eePromPageSetup);

	MilliDelay(200);
	SerialPrint(pageLimits_t0);
	SerialWrite(0x22);
	SerialPrint(configSetup.limit_Min_Z);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageLimits_t1);
	SerialWrite(0x22);
	SerialPrint(configSetup.limit_Max_Z);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageLimits_t2);
	SerialWrite(0x22);
	SerialPrint(configSetup.limit_Min_X);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageLimits_t3);
	SerialWrite(0x22);
	SerialPrint(configSetup.limit_Max_X);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageLimits_t4);
	SerialWrite(0x22);
	SerialPrint(configSetup.limit_Min_M3);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageLimits_t5);
	SerialWrite(0x22);
	SerialPrint(configSetup.limit_Max_M3);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageLimits_t7);
	SerialWrite(0x22);
	SerialPrint(configSetup.limit_Min_M4);
	SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
	Serial.print("M4 Min:  ");
	Serial.println(configSetup.limit_Min_M4);
#endif // DEBUG
	SerialPrint(pageLimits_t6);
	SerialWrite(0x22);
	SerialPrint(configSetup.limit_Max_M4);
	SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
	Serial.print("M4 Max:  ");
	Serial.println(configSetup.limit_Max_M4);
#endif // DEBUG
	SerialPrint(pageLimits_t13);
	SerialWrite(0x22);
	SerialPrint(configSetup.eStop);
	SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
	Serial.print("StopSpindle: ");
	Serial.println(configSetup.limit_StopSpindle);
#endif // DEBUG
	if(configSetup.limit_StopSpindle)
	{ 
		SerialPrint(pageLimits_c1_1);
	}
	else
	{
		SerialPrint(pageLimits_c1_0);
	}
	SerialPrint(nextionEnd);

	if(configSetup.limit_NCorNO == 0)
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

	// Update Nextion
	SerialPrint("pageLimits.bt1.bco=23964");
	SerialPrint(nextionEnd);
	SerialPrint("pageLimits.bt1.val=0");
	SerialPrint(nextionEnd);
}

/// <summary>
/// Write current Returns screen eeprom values to Nextion
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void TestEEPROM_Returns() 
{
	const char * pageReturns_t0 = "pageReturns.t0.txt=";
	const char * pageReturns_t1 = "pageReturns.t1.txt=";
	const char * pageReturns_t2 = "pageReturns.t2.txt=";
	const char * pageReturns_t3 = "pageReturns.t3.txt=";
	const char* pageReturns_t7 = "pageReturns.t7.txt=";
	const char* pageReturns_t8 = "pageReturns.t8.txt=";
	const char* pageReturns_t9 = "pageReturns.t9.txt=";
	const char* pageReturns_t10 = "pageReturns.t10.txt=";
	const char* pageReturns_t15 = "pageReturns.t15.txt=";
	const char* pageReturns_t16 = "pageReturns.t16.txt=";

	configPageSetup eePromPageSetup;
	EEPROM.get(eePromAddress_Setup, eePromPageSetup);

	SerialPrint(pageReturns_t0);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.maxSpd_Return_Spindle);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageReturns_t1);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.accel_Return_Spindle);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageReturns_t2);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.maxSpd_Return_Z);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageReturns_t3);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.accel_Return_Z);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageReturns_t7);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.maxSpd_Return_X);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageReturns_t8);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.accel_Return_X);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageReturns_t9);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.maxSpd_Return_M3);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageReturns_t10);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.accel_Return_M3);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageReturns_t15);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.maxSpd_Return_M4);
	SerialPrint(nextionQuoteEnd);

	SerialPrint(pageReturns_t16);
	SerialWrite(0x22);
	SerialPrint(eePromPageSetup.accel_Return_M4);
	SerialPrint(nextionQuoteEnd);

	// Update Nextion
	SerialPrint("pageReturns.bt1.bco=23964");
	SerialPrint(nextionEnd);
	SerialPrint("pageReturns.bt1.val=0");
	SerialPrint(nextionEnd);
}

/// <summary>
/// Write current page eeprom values to Nextion
/// </summary>
/// <comment>
/// </comment>
/// <returns></returns>
void TestAllTeensyEEPROMValues() 
{
	Serial.print("pageCallerId: ");
	Serial.println(pageCallerId);
	switch (pageCallerId)
	{
		case PAGE_MAIN:
		{
			value24 = motorCount;
			value16 = configSetup.vendorId;
			value8 = configMain.axisId;
			value0 = configMain.speedPercent_Spindle;

			packedValue = (value24 << 24) | (value16 << 16) | (value8 << 8) | (value0);

			SerialPrint("pageEEPROM.t301.txt=");
			SerialWrite(0x22);
			SerialPrint(configMain.maxSpd_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t302.txt=");
			SerialWrite(0x22);
			SerialPrint(configMain.accel_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t300.txt=");
			SerialWrite(0x22);
			SerialPrint(configMain.speedPercent_Spindle);
			SerialPrint(nextionQuoteEnd);

			switch (configMain.axisId)
			{
				case ID_AXIS_Z:
				{
#ifdef DEBUG
					Serial.print("axisId=Z:  ");
					Serial.println(configMain.axisId);
#endif // DEBUG
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("Z");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.speedPercent_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.maxSpd_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.accel_Z);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_X: // X Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("X");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.speedPercent_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.maxSpd_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.accel_X);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_3: // M3 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M3");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.accel_M3);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_4: // M4 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M4");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.accel_M4);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				default:
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMain.axisId);
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}

			SerialPrint("pageEEPROM.t313.txt=");
			SerialWrite(0x22);
			if (configMain.synchro_M3_Spindle == 0)
			{
				SerialPrint("No");
			}
			else
			{
				SerialPrint("Yes");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t314.txt=");
			SerialWrite(0x22);
			SerialPrint(configMain.synchro_M3_Percentage);
			SerialPrint(nextionQuoteEnd);

			/*SerialPrint("pageEEPROM.t313.txt=");
			SerialWrite(0x22);
			SerialPrint(configSetup.motorCount);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t314.txt=");
			SerialWrite(0x22);
			SerialPrint(configSetup.vendorId);
			SerialPrint(nextionQuoteEnd);*/

			break;
		}

		case PAGE_ONE:
		{
			switch (configMulti.axisId)
			{
				case ID_SPINDLE:
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("Spindle");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.accel_Spindle);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.maxSpd_Spindle);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.speedPercent_Spindle);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_Z:
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("Z");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.speedPercent_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.maxSpd_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.accel_Z);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_X: // X Axis
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("X");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.speedPercent_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.maxSpd_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.accel_X);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case ID_AXIS_3: // M3 Axis
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("M3");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.accel_M3);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case ID_AXIS_4: // M4 Axis
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("M4");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMulti.accel_M4);
					SerialPrint(nextionQuoteEnd);

					break;
				}
			}
			SerialPrint("pageEEPROM.t313.txt=");
			SerialWrite(0x22);
			if (configMain.synchro_M3_Spindle == 0)
			{
				SerialPrint("No");
			}
			else
			{
				SerialPrint("Yes");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t314.txt=");
			SerialWrite(0x22);
			SerialPrint(configMain.synchro_M3_Percentage);
			SerialPrint(nextionQuoteEnd);
			break;
		}

		case PAGE_MULTI:
		{
			// Axis checked
			//vMultiAxesChk.val = sys1 & 0x00FF0000 >> 16
			//int checkedAxis = configMulti.multiAxesIDs;// &0x00FF0000 >> 16;
			//int zAxisChecked = 1 & checkedAxis;
			//int xAxisChecked = 2 & checkedAxis;
			//int m3AxisChecked = 4 & checkedAxis;
			//int m4AxisChecked = 8 & checkedAxis;
			//int spindleChecked = 16 & checkedAxis;

			//int axesDirection = configMulti.direction;
			//int zAxisDirection = 1 & axesDirection;
			//int xAxisDirection = 2 & axesDirection;
			//int m3AxisDirection = 4 & axesDirection;
			//int m4AxisDirection = 8 & axesDirection;
			
			//int spindleDirection = 16 & axesDirection; // Spindle
			//////int idAndChecked = 0;
			int dirAndChecked = 0;

			// Spindle
			SerialPrint("pageEEPROM.t306.txt=");
			SerialWrite(0x22);
			SerialPrint("Spindle");
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t305.txt=");
			SerialWrite(0x22);

			if(configMulti.direction_Spindle== (1))
			{ 
				SerialPrint("CW");
			}
			else
			{
				SerialPrint("CCW");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t304.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.targetDistance_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t303.txt=");
			SerialWrite(0x22);
			if(configMulti.checked_Spindle == 1)
			{ 
				SerialPrint("Yes");
			}
			else
			{
				SerialPrint("No");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t302.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.accel_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t301.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.maxSpd_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t300.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.speedPercent_Spindle);
			SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
			Serial.print("configMulti.direction");
			Serial.println(configMulti.direction);
#endif // DEBUG

			SerialPrint("pageEEPROM.t316.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.waves_Spindle);
			SerialPrint(nextionQuoteEnd);
			// Z Axis
			SerialPrint("pageEEPROM.t306.txt=");
			SerialWrite(0x22);
			SerialPrint("Z");
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t307.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.speedPercent_Z);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t308.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.maxSpd_Z);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t309.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.accel_Z);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t310.txt=");
			SerialWrite(0x22);
			//////idAndChecked = 1 & configMulti.multiAxesIDs;
			if (configMulti.checked_Z==1)
			{
				SerialPrint("Yes");
			}
			else
			{
				SerialPrint("No");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t311.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.targetDistance_Z);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t312.txt=");
			SerialWrite(0x22);

			if(configMulti.direction_Z == (1))
			{
				SerialPrint("Right");
			}
			else
			{
				SerialPrint("Left");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t317.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.waves_Z);
			SerialPrint(nextionQuoteEnd);
			// X Axis

			SerialPrint("pageEEPROM.t506.txt=");
			SerialWrite(0x22);
			SerialPrint("X");
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t507.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.speedPercent_X);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t508.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.maxSpd_X);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t509.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.accel_X);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t510.txt=");
			SerialWrite(0x22);
			if (configMulti.checked_X == 1)
			{
				SerialPrint("Yes");
			}
			else
			{
				SerialPrint("No");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t511.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.targetDistance_X);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t512.txt=");
			SerialWrite(0x22);
			dirAndChecked = 2 & configMulti.direction;

			if (configMulti.direction_X == (1))
			{
				SerialPrint("Right");
			}
			else
			{
				SerialPrint("Left");
			}
			SerialPrint(nextionQuoteEnd);
			SerialPrint("pageEEPROM.t517.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.waves_X);
			SerialPrint(nextionQuoteEnd);

		// M3 Axis

			SerialPrint("pageEEPROM.t706.txt=");
			SerialWrite(0x22);
			SerialPrint("M3");
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t707.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.speedPercent_M3);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t708.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.maxSpd_M3);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t709.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.accel_M3);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t710.txt=");
			SerialWrite(0x22);
			if (configMulti.checked_M3 == 1)
			{
				SerialPrint("Yes");
			}
			else
			{
				SerialPrint("No");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t711.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.targetDistance_M3);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t712.txt=");
			SerialWrite(0x22);
			dirAndChecked = 4 & configMulti.direction;
			if (configSetup.radialOrLinear_M3 != 0)
			{
				if (configMulti.direction_M3 == (1))
				{
					SerialPrint("Right");
				}
				else
				{
					SerialPrint("Left");
				}
			}
			else
			{
				if (configMulti.direction_M3 == (1))
				{
					SerialPrint("CW");
				}
				else
				{
					SerialPrint("CCW");
				}

			}
			SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
			Serial.print("Radial/Linear M3: ");
			Serial.println(configSetup.radialOrLinear_M3);
			Serial.print("  dirAndChecked:  ");
			Serial.println(dirAndChecked);
#endif // DEBUG
			SerialPrint("pageEEPROM.t717.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.waves_M3);
			SerialPrint(nextionQuoteEnd);
		// M4 Axis
			SerialPrint("pageEEPROM.t906.txt=");
			SerialWrite(0x22);
			SerialPrint("M4");
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t907.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.speedPercent_M4);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t908.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.maxSpd_M4);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t909.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.accel_M4);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t910.txt=");
			SerialWrite(0x22);
			if (configMulti.checked_M4 == 1)
			{
				SerialPrint("Yes");
			}
			else
			{
				SerialPrint("No");
			}
			SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
			Serial.print("Radial/Linear M4: ");
			Serial.println(configSetup.radialOrLinear_M4);
			Serial.print("  dirAndChecked:  ");
			Serial.println(dirAndChecked);
#endif // DEBUG
			SerialPrint("pageEEPROM.t911.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.targetDistance_M4);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t912.txt=");
			SerialWrite(0x22);
			dirAndChecked = 8 & configMulti.direction;
			if (configSetup.radialOrLinear_M4 != 0)
			{
				if (configMulti.direction_M4 == (1))
				{
					SerialPrint("Right");
				}
				else
				{
					SerialPrint("Left");
				}
			}
			else
			{
				if (configMulti.direction_M4 == (1))
				{
					SerialPrint("CW");
				}
				else
				{
					SerialPrint("CCW");
				}

			}
			SerialPrint(nextionQuoteEnd);
			SerialPrint("pageEEPROM.t917.txt=");
			SerialWrite(0x22);
			SerialPrint(configMulti.waves_M4);
			SerialPrint(nextionQuoteEnd);

			break;
		}
		case PAGE_INDEX:
		{
			//value24 = configSetup.cutterMotorPin;
			//value16 = configIndex_Prime.indexId;
			//value8 = configIndex_Prime.axisId;
			//value0 = configIndex_Prime.speedPercent_Spindle;

			//packedValue = (value24 << 24) | (value16 << 16) | (value8 << 8) | (value0);
#ifdef DEBUG
			Serial.print("EEPROM Index axisId: ");
			Serial.println(configIndex_Prime.axisId);
			Serial.print("configIndex_Main.speedPercent_Spindle: ");
			Serial.println(configIndex_Prime.speedPercent_Spindle);
#endif // DEBUG
			switch (configIndex_Prime.axisId)
			{
				case ID_SPINDLE:
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("Spindle");
					SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
					Serial.print("configIndex_Main.speedPercent_Spindle  2: ");
					Serial.println(configIndex_Prime.speedPercent_Spindle);
#endif // DEBUG
					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_Prime.speedPercent_Spindle);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_Prime.maxSpd_Spindle);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_Prime.accel_Spindle);
					SerialPrint(nextionQuoteEnd);
					break;
				}

				case ID_AXIS_3:
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("M3");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_Prime.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_Prime.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_Prime.accel_M3);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_4:
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("M4");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_Prime.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_Prime.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_Prime.accel_M4);
					SerialPrint(nextionQuoteEnd);
					break;
				}

			}

			switch (configIndex_Prime.indexId)
			{
				case ID_INDEX_1:
				{
					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint("1");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					if (configIndex_1.degreeOrDivision == 0)
					{
						SerialPrint("Divisions");
					}
					else
					{
						SerialPrint("Degrees");
					}
					SerialPrint(nextionQuoteEnd);
					
					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_1.sizeInUnits,5);
					SerialPrint(nextionQuoteEnd);

					switch (configIndex_1.fileOrFixed)
					{
						case 0:
						case 48:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("Fixed");
							SerialPrint(nextionQuoteEnd);
							break;
						}
						case 1:
						case 49:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("File");
							SerialPrint(nextionQuoteEnd);
							break;
						}
					}
					break;
				}
				case ID_INDEX_2: 
				{
					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint("2");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					if (configIndex_2.degreeOrDivision == 0)
					{
						SerialPrint("Divisions");
					}
					else
					{
						SerialPrint("Degrees");
					}
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_2.sizeInUnits);
					SerialPrint(nextionQuoteEnd);

					switch (configIndex_2.fileOrFixed)
					{
						case 0:
						case 48:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("Fixed");
							SerialPrint(nextionQuoteEnd);
							break;
						}
						case 1:
						case 49:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("File");
							SerialPrint(nextionQuoteEnd);
							break;
						}
					}
					break;
				}
				case ID_INDEX_3: 
				{
					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint("3");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					if (configIndex_3.degreeOrDivision == 0)
					{
						SerialPrint("Divisions");
					}
					else
					{
						SerialPrint("Degrees");
					}
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_3.sizeInUnits);
					SerialPrint(nextionQuoteEnd);

					switch (configIndex_3.fileOrFixed)
					{
						case 0:
						case 48:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("Fixed");
							SerialPrint(nextionQuoteEnd);
							break;
						}
						case 1:
						case 49:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("File");
							SerialPrint(nextionQuoteEnd);
							break;
						}
					}
					break;
				}

				case ID_INDEX_4:
				{
					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint("4");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					if (configIndex_4.degreeOrDivision == 0)
					{
						SerialPrint("Divisions");
					}
					else
					{
						SerialPrint("Degrees");
					}
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_4.sizeInUnits,4);
					SerialPrint(nextionQuoteEnd);

					switch (configIndex_4.fileOrFixed)
					{
						case 0:
						case 48:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("Fixed");
							SerialPrint(nextionQuoteEnd);
							break;
						}
						case 1:
						case 49:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("File");
							SerialPrint(nextionQuoteEnd);
							break;
						}
					}
					break;
				}

				case ID_INDEX_5:
				{
					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint("5");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					if (configIndex_5.degreeOrDivision == 0)
					{
						SerialPrint("Divisions");
					}
					else
					{
						SerialPrint("Degrees");
					}
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configIndex_5.sizeInUnits);
					SerialPrint(nextionQuoteEnd);

					switch (configIndex_5.fileOrFixed)
					{
						case 0:
						case 48:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("Fixed");
							SerialPrint(nextionQuoteEnd);
							break;
						}
						case 1:
						case 49:
						{
							SerialPrint("pageEEPROM.t306.txt=");
							SerialWrite(0x22);
							SerialPrint("File");
							SerialPrint(nextionQuoteEnd);
							break;
						}
					}
					break;
				}
			}

			SerialPrint("pageEEPROM.t313.txt=");
			SerialWrite(0x22);
			if (configIndex_Prime.synchro_M3_Spindle == 0)
			{
				SerialPrint("No");
			}
			else
			{
				SerialPrint("Yes");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t314.txt=");
			SerialWrite(0x22);
			SerialPrint(configIndex_Prime.synchro_M3_Percentage);
			SerialPrint(nextionQuoteEnd);
			break;
		}

		case PAGE_MOVE:
		{
			switch (configMove.axisId)
			{
				case ID_MOVE_AXIS_Z1:
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("Z-1");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.maxSpd_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.accel_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.speedPercent_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.distance_MoveZ1);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_MOVE_AXIS_Z2:
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("Z-2");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.maxSpd_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.accel_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.speedPercent_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.distance_MoveZ2);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_MOVE_AXIS_X1: // X Axis
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("X-1");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.maxSpd_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.accel_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.speedPercent_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.distance_MoveX1);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case ID_MOVE_AXIS_X2: // X Axis
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("X-2");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.maxSpd_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.accel_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.speedPercent_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.distance_MoveX2);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case ID_MOVE_AXIS_M3_1: // M3 Axis
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("M3-1");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.accel_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.distance_MoveM3_1);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_MOVE_AXIS_M3_2: // M3 Axis
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("M3-2");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.accel_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.distance_MoveM3_2);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_MOVE_AXIS_M4_1: // M3 Axis
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("M4-1");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.accel_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.distance_MoveM4_1);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_MOVE_AXIS_M4_2: // M4 Axis
				{
					SerialPrint("pageEEPROM.t300.txt=");
					SerialWrite(0x22);
					SerialPrint("M4-2");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t302.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.accel_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t301.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configMove.distance_MoveM4_2);
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}
			break;
		}

		case PAGE_SYNC:
		{
			SerialPrint("pageEEPROM.t300.txt=");
			SerialWrite(0x22);
			SerialPrint(configSync.speedPercent_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t301.txt=");
			SerialWrite(0x22);
			SerialPrint(configSync.maxSpd_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t302.txt=");
			SerialWrite(0x22);
			SerialPrint(configSync.accel_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t313.txt=");
			SerialWrite(0x22);
			if (configMain.synchro_M3_Spindle == 0)
			{
				SerialPrint("No");
			}
			else
			{
				SerialPrint("Yes");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t314.txt=");
			SerialWrite(0x22);
			SerialPrint(configMain.synchro_M3_Percentage);
			SerialPrint(nextionQuoteEnd);

			switch (configSync.helixType)
			{
				case 0: //Left
				case 48:
				{
					SerialPrint("pageEEPROM.t306.txt=");
					SerialWrite(0x22);
					SerialPrint("Left");
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case 1: //Right
				case 49:
				{
					SerialPrint("pageEEPROM.t306.txt=");
					SerialWrite(0x22);
					SerialPrint("Right");
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}

			SerialPrint("pageEEPROM.t307.txt=");
			SerialWrite(0x22);
			if (configSync.spindle_RevolutionsOrDegrees == 0)
			{
				SerialPrint("Rev");
			}
			else
			{
				SerialPrint("Deg");
			}
			SerialPrint(nextionQuoteEnd);


			//SerialPrint("pageEEPROM.t308.txt=");
			//SerialWrite(0x22);
			//if (configSync.variablePitch == 0)
			//{
			//	SerialPrint("No");
			//}
			//else
			//{
			//	SerialPrint("Yes");
			//}
			//SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t308.txt=");
			SerialWrite(0x22);
			SerialPrint(configSync.revolutions_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t309.txt=");
			SerialWrite(0x22);
			SerialPrint(configSync.startPitch);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t310.txt=");
			SerialWrite(0x22);
			SerialPrint(configSync.endPitch);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t311.txt=");
			SerialWrite(0x22);
			SerialPrint(configSync.distance);
			SerialPrint(nextionQuoteEnd);
			switch (configSync.axisId)
			{
				case ID_AXIS_Z:
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("Z");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.maxSpd_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.accel_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.speedPercent_Z);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_X: // X Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("X");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.maxSpd_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.accel_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.speedPercent_X);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case ID_AXIS_3: // M3 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M3");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.accel_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_4: // M4 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M4");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.accel_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configSync.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}

			break;
		}
		case PAGE_REC:
		{
			SerialPrint("pageEEPROM.t301.txt=");
			SerialWrite(0x22);
			SerialPrint(configRec.maxSpd_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t302.txt=");
			SerialWrite(0x22);
			SerialPrint(configRec.accel_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t300.txt=");
			SerialWrite(0x22);
			SerialPrint(configRec.speedPercent_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t310.txt=");
			SerialWrite(0x22);
			SerialPrint(configRec.style);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t311.txt=");
			SerialWrite(0x22);
			SerialPrint(configRec.retro_SpindleChange);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t312.txt=");
			SerialWrite(0x22);
			SerialPrint(configRec.retro_AxisChange);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t317.txt=");
			SerialWrite(0x22);
			SerialPrint(configRec.noLast);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t318.txt=");
			SerialWrite(0x22);
			SerialPrint(configRec.sine_SegmentsPerWave);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t319.txt=");
			SerialWrite(0x22);
			SerialPrint(configRec.sine_PhaseStartDegrees);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t313.txt=");
			SerialWrite(0x22);
			if (configMain.synchro_M3_Spindle == 0)
			{
				SerialPrint("No");
			}
			else
			{
				SerialPrint("Yes");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t314.txt=");
			SerialWrite(0x22);
			SerialPrint(configMain.synchro_M3_Percentage);
			SerialPrint(nextionQuoteEnd);


			switch (configRec.radial_Axial)
			{
				case RADIAL: //Radial
				{
					SerialPrint("pageEEPROM.t306.txt=");
					SerialWrite(0x22);
					SerialPrint("Radial");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t307.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.waves_Radial);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t308.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.degrees_Radial_Spindle);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.amplitude_Radial_Axis);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case AXIAL: //Axial
				{
					SerialPrint("pageEEPROM.t306.txt=");
					SerialWrite(0x22);
					SerialPrint("Axial");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t307.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.waves_Axial);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t308.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.amplitude_Axial_Spindle);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.distance_Axial_Axis);
					SerialPrint(nextionQuoteEnd);
					break;
				}

			}
			switch (configRec.axisId)
			{
				case ID_AXIS_Z:
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("Z");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.maxSpd_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.accel_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.speedPercent_Z);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_X: // X Axis
				{
					configPageRec eePromRecPage;
					EEPROM.get(eePromAddress_Rec, eePromRecPage);
#ifdef DEBUG
					Serial.print("eePromRecPage.maxSpd_Axis_X: ");
					Serial.println(eePromRecPage.maxSpd_X);
#endif // DEBUG
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("X");
					SerialPrint(nextionQuoteEnd);
#ifdef DEBUG
					Serial.print("configRec.maxSpd_Axis_X: ");
					Serial.print(configRec.maxSpd_X);
#endif // DEBUG
					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.maxSpd_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.accel_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.speedPercent_X);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case ID_AXIS_3: // M3 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M3");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.accel_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);
					break;
				}

				case ID_AXIS_4: // M4 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M4");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.accel_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configRec.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}

			break;
		}
		case PAGE_GRK:
		{
			SerialPrint("pageEEPROM.t300.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.speedPercent_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t301.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.maxSpd_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t302.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.accel_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t306.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.patternCount_Pattern);
			SerialPrint(nextionQuoteEnd);
			SerialPrint("pageEEPROM.t307.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.countPatternPer360_Pattern);
			SerialPrint(nextionQuoteEnd);
			SerialPrint("pageEEPROM.t308.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.segmentLength_Pattern);
			SerialPrint(nextionQuoteEnd);
			SerialPrint("pageEEPROM.t313.txt=");
			SerialWrite(0x22);
			if (configMain.synchro_M3_Spindle == 0)
			{
				SerialPrint("No");
			}
			else
			{
				SerialPrint("Yes");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t314.txt=");
			SerialWrite(0x22);
			SerialPrint(configMain.synchro_M3_Percentage);
			SerialPrint(nextionQuoteEnd);

			switch (configGreekKey.radialOrAxial_Pattern)
			{
				case RADIAL:
				{
					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint("Radial");
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case AXIAL:
				{
					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint("Axial");
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}

			switch (configGreekKey.patternId)
			{
				case 2: // 4a
				{
					SerialPrint("pageEEPROM.t310.txt=");
					SerialWrite(0x22);
					SerialPrint("4a");
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 3: // 4b
				{
					SerialPrint("pageEEPROM.t310.txt=");
					SerialWrite(0x22);
					SerialPrint("4b");
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 4: // 2a
				{
					SerialPrint("pageEEPROM.t310.txt=");
					SerialWrite(0x22);
					SerialPrint("2a");
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 5: // 2b
				{
					SerialPrint("pageEEPROM.t310.txt=");
					SerialWrite(0x22);
					SerialPrint("2b");
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 6: // 3a
				{
					SerialPrint("pageEEPROM.t310.txt=");
					SerialWrite(0x22);
					SerialPrint("3a");
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 7: // 3b
				{
					SerialPrint("pageEEPROM.t310.txt=");
					SerialWrite(0x22);
					SerialPrint("3b");
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}

			switch (configGreekKey.axisId)
			{
				case ID_AXIS_Z:
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("Z");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.maxSpd_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.accel_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.speedPercent_Z);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_X: // X Axis
				{
					configPageGreekKey eePromGrkPage;
					EEPROM.get(eePromAddress_Grk, eePromGrkPage);
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("X");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.maxSpd_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.accel_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.speedPercent_X);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case ID_AXIS_3: // M3 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M3");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.accel_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);
					break;
				}

				case ID_AXIS_4: // M4 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M4");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.accel_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}
			break;

		}
		case PAGE_PROGRAM:
		{
			SerialPrint("pageEEPROM.t301.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.maxSpd_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t302.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.accel_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t300.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.speedPercent_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t306.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.patternCount_File);
			SerialPrint(nextionQuoteEnd);
			SerialPrint("pageEEPROM.t307.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.countPatternPer360_File);
			SerialPrint(nextionQuoteEnd);
			SerialPrint("pageEEPROM.t308.txt=");
			SerialWrite(0x22);
			SerialPrint(configGreekKey.segmentLength_File);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t311.txt=");
			SerialWrite(0x22);

			SerialPrint(fileNameProgram);
			SerialPrintln(nextionQuoteEnd);

			switch (configGreekKey.radialOrAxial_Pattern)
			{
				case RADIAL:
				{
					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint("Radial");
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case AXIAL:
				{
					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint("Axial");
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}

			SerialPrint("pageEEPROM.t309.txt=");
			SerialWrite(0x22);
			switch (configGreekKey.radialOrAxial_File)
			{
				case RADIAL:
				{
					SerialPrint("Radial");
					break;
				}
				case AXIAL:
				{
					SerialPrint("Axial");
					break;
				}
			}

			SerialPrint(nextionQuoteEnd);

			switch (configGreekKey.segmentOrActual)
			{
				case 2:
				{
					SerialPrint("pageEEPROM.t310.txt=");
					SerialWrite(0x22);
					SerialPrint("Segments");
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case 3:
				{
					SerialPrint("pageEEPROM.t310.txt=");
					SerialWrite(0x22);
					SerialPrint("Actual");
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}

			switch (configGreekKey.axisId)
			{
				case ID_AXIS_Z:
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("Z");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.maxSpd_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.accel_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.speedPercent_Z);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_X: // X Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("X");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.maxSpd_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.accel_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.speedPercent_X);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case ID_AXIS_3: // M3 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M3");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.accel_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_4: // M4 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M4");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.accel_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configGreekKey.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}
			break;
		}
		case PAGE_ROSE:
		{
			SerialPrint("pageEEPROM.t4.txt=");
			SerialWrite(0x22);
			SerialPrint("configRose.n");
			//rialPrint(configRose.n);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t300.txt=");
			SerialWrite(0x22);
			SerialPrint(configRose.speedPercent_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t301.txt=");
			SerialWrite(0x22);
			SerialPrint(configRose.maxSpd_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t302.txt=");
			SerialWrite(0x22);
			SerialPrint(configRose.accel_Spindle);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t306.txt=");
			SerialWrite(0x22);
			SerialPrint(configRose.n);
			SerialPrint(nextionQuoteEnd);

			Serial.print("nnnnnnnnnnnnnnnnnnnnn: ");
			Serial.println(configRose.n);


			SerialPrint("pageEEPROM.t307.txt=");
			SerialWrite(0x22);
			SerialPrint(configRose.d);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t308.txt=");
			SerialWrite(0x22);
			SerialPrint(configRose.spindleRevolutions);
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t313.txt=");
			SerialWrite(0x22);
			if (configMain.synchro_M3_Spindle == 0)
			{
				SerialPrint("No");
			}
			else
			{
				SerialPrint("Yes");
			}
			SerialPrint(nextionQuoteEnd);

			SerialPrint("pageEEPROM.t314.txt=");
			SerialWrite(0x22);
			SerialPrint(configMain.synchro_M3_Percentage);
			SerialPrint(nextionQuoteEnd);
			switch (configRose.axisId)
			{
				case ID_AXIS_Z:
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("Z");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.speedPercent_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.maxSpd_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.accel_Z);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.amplitude_Z);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_X: // X Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("X");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.maxSpd_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.accel_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.speedPercent_X);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.amplitude_X);
					SerialPrint(nextionQuoteEnd);

					break;
				}
				case ID_AXIS_3: // M3 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M3");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.maxSpd_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.accel_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.speedPercent_M3);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.amplitude_M3);
					SerialPrint(nextionQuoteEnd);
					break;
				}
				case ID_AXIS_4: // M4 Axis
				{
					SerialPrint("pageEEPROM.t303.txt=");
					SerialWrite(0x22);
					SerialPrint("M4");
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t305.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.maxSpd_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t316.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.accel_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t304.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.speedPercent_M4);
					SerialPrint(nextionQuoteEnd);

					SerialPrint("pageEEPROM.t309.txt=");
					SerialWrite(0x22);
					SerialPrint(configRose.amplitude_M4);
					SerialPrint(nextionQuoteEnd);
					break;
				}
			}

			break;
		}
	}
}

/// <summary>
/// LoadSettings
/// </summary>
/// <comment>
/// Load ini file settings
/// </comment>
/// <returns></returns>
void LoadSettings() 
{

	// Verify ini file exists.
	//iniFile = ini_FileName;
	IniFile ini(fileNameIni);

	if (!ini.open())
	{
#ifdef DEBUG
		Serial.println("No Card.................");
#endif // Debug
		// Update Nextion
		SerialPrint("vis t1,1");
		SerialPrint(nextionEnd);
		SerialPrint("bt0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("va0.val=0");
		SerialPrint(nextionEnd);
		return;
	}
	else
	{
#ifdef DEBUG
		
		Serial.println("Ini file found......");
		Serial.print("ini_FileName: ");
		Serial.println(fileNameIni);
#endif // Debug
		ini.close();
	}

	LoadSettings_PagePreferences();
	LoadSettings_PageReturns();
	LoadSettings_PageLimits();
	LoadSettings_PageMain();
	LoadSettings_PageMulti();
	LoadSettings_PageIndex();
	LoadSettings_PageMove();
	LoadSettings_Shared();
	LoadSettings_PageSync();
	LoadSettings_PageRec();
	LoadSettings_PageGrk();
	LoadSettings_PageProgram();
	LoadSettings_PageRose();

	// Update Nextion
	SerialPrint("va0.val=0");
	SerialPrint(nextionEnd);
	SerialPrint("bt0.val=0");
	SerialPrint(nextionEnd);
	SerialPrint("vis g0,1");
	SerialPrint(nextionEnd);
}


/// <summary>
/// SendPackedData
/// </summary>
/// <comment>
/// Send 4 uint8_t values for conversion to uint32 in Nextion
/// </comment>
/// <returns></returns>
void SendPackedData(uint32_t eePromAddress)
{

	SerialPrint("pageIni.vEEPROM.val=");
	SerialPrint(eePromAddress);
	SerialPrint(nextionEnd);

	SerialPrint("pageIni.v00.val=");
	SerialPrint(value0);
	SerialPrint(nextionEnd);

	SerialPrint("pageIni.v08.val=");
	SerialPrint(value8);
	SerialPrint(nextionEnd);

	SerialPrint("pageIni.v16.val=");
	SerialPrint(value16);
	SerialPrint(nextionEnd);

	SerialPrint("pageIni.v24.val=");
	SerialPrint(value24);
	SerialPrint(nextionEnd);

	SerialPrint("click m0,0");
	SerialPrint(nextionEnd);

#ifdef DEBUG
	Serial.print("SendPackedData: ");
	Serial.println(eePromAddress);
	Serial.println(value0);
	Serial.println(value8);
	Serial.println(value16);
	Serial.println(value24);
#endif // DEBUG
}


bool SprintF_Decimal(float num) 
{
	float modNum = 1.0;
	float checkNum = 0.0;
	return fmod(num, modNum) != checkNum;
}

void WriteSettingsToSD()
{
	int32_t noDecimal = 0;

	SD.remove("Settings.ini");
	Serial.println("Enter WriteSettingsToSD");
	File fileSD = SD.open("Settings.ini", FILE_WRITE);
	fileSD.println("; Rose Engine Ini file");
	fileSD.println("; V3.1.5");

	char currentValue[60];

	// Preferences
	fileSD.println("[Preferences]");
	Serial.println("[Preferences]");
	fileSD.println(";");
	Serial.println("[;]");
	fileSD.println("; More");
	Serial.println("; More");
	fileSD.print("VendorId=");
	Serial.print("VendorId=");
	sprintf(currentValue, "%lu", configSetup.vendorId);
	fileSD.println(currentValue);
	Serial.println(currentValue);
	fileSD.println("; Auxillary_Pin must be greater than 24.");
	fileSD.print("Auxillary_Pin=");//47");
	sprintf(currentValue, "%lu", configSetup.auxillaryPin);
	fileSD.println(currentValue);
	fileSD.println("; 0=Disabled, 1=Enabled");
	fileSD.print("KeepSteppersEnabled=");//0");
	sprintf(currentValue, "%lu", configSetup.keepSteppersEnabled);
	fileSD.println(currentValue);

	fileSD.print("KeepSpindleEnabled=");//0");
	sprintf(currentValue, "%lu", configSetup.keepSpindleEnabled);
	fileSD.println(currentValue);
	fileSD.print("KeepZEnabled=");//0");
	sprintf(currentValue, "%lu", configSetup.keepZEnabled);
	fileSD.println(currentValue);
	fileSD.print("KeepXEnabled=");//0");
	sprintf(currentValue, "%lu", configSetup.keepXEnabled);
	fileSD.println(currentValue);
	fileSD.print("KeepM3Enabled=");//0");
	sprintf(currentValue, "%lu", configSetup.keepM3Enabled);
	fileSD.println(currentValue);
	fileSD.print("KeepM4Enabled=");//0");
	sprintf(currentValue, "%lu", configSetup.keepM4Enabled);
	fileSD.println(currentValue);

	fileSD.println("; Spindle");
	fileSD.print("Microsteps_Spindle=");//32");
	sprintf(currentValue, "%lu", configSetup.microsteps_Spindle);
	fileSD.println(currentValue);
	fileSD.print("StepsPer360_Spindle=");//200");
	sprintf(currentValue, "%lu", configSetup.steps360_Spindle);
	fileSD.println(currentValue);
	fileSD.print("GearRatio_Spindle=");//9");
	
	if (SprintF_Decimal(configSetup.gearRatio_Spindle))
	{
		sprintf(currentValue, "%.5f", configSetup.gearRatio_Spindle);
	}
	else
	{
		noDecimal=(int32_t)configSetup.gearRatio_Spindle;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	Serial.print("GearRatio_Spindle=");
	Serial.println(currentValue);

	//sprintf(currentValue, "%.5f", configSetup.gearRatio_Spindle);
	//fileSD.println(currentValue);
	//Serial.println(currentValue);
	fileSD.println("; Polarity: Low=1, High=0");
	fileSD.print("Polarity_Spindle=");//1");
	sprintf(currentValue, "%d", configSetup.polarity_Spindle);
	fileSD.println(currentValue);
	fileSD.println("; Z Axis");
	fileSD.print("Microsteps_Z=");//32");
	sprintf(currentValue, "%lu", configSetup.microsteps_Z);
	fileSD.println(currentValue);
	fileSD.print("StepsPer360_Z=");//200");
	sprintf(currentValue, "%lu", configSetup.steps360_Z);
	fileSD.println(currentValue);
	fileSD.print("DistancePer360_Z=");//0.187");
	//SprintF_Decimal(configSetup.distancePerRev_Z);
	//sprintf(currentValue, "%.5f", configSetup.distancePerRev_Z);
	if (SprintF_Decimal(configSetup.distancePerRev_Z))
	{
		sprintf(currentValue, "%.5f", configSetup.distancePerRev_Z);
	}
	else
	{
		noDecimal = (int32_t)configSetup.distancePerRev_Z;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Polarity_Z=");//1");
	sprintf(currentValue, "%d", configSetup.polarity_Z);
	fileSD.println(currentValue);
	//fileSD.println("; Hand: 0=Left, 1=Right");
	//fileSD.print("Leadscrew_Hand_Z=");//0");
	//sprintf(currentValue, "%d", configSetup.leadscrewHand_Z);
	//fileSD.println(currentValue);
	fileSD.println("; X Axis");
	fileSD.print("XorAltXSelected=");//0");
	sprintf(currentValue, "%lu", configSetup.xAltX);
	fileSD.println(currentValue);
	fileSD.print("Microsteps_X=");//32");
	sprintf(currentValue, "%lu", configSetup.microsteps_X);
	fileSD.println(currentValue);
	fileSD.print("StepsPer360_X=");//200");
	sprintf(currentValue, "%lu", configSetup.steps360_X);
	fileSD.println(currentValue);
	fileSD.print("DistancePer360_X=");//0.187");
	//SprintF_Decimal( configSetup.distancePerRev_X);
	//sprintf(currentValue, "%.5f", configSetup.distancePerRev_X);
	if (SprintF_Decimal(configSetup.distancePerRev_X))
	{
		sprintf(currentValue, "%.5f", configSetup.distancePerRev_X);
	}
	else
	{
		noDecimal = (int32_t)configSetup.distancePerRev_X;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Polarity_X=");//1
	sprintf(currentValue, "%d", configSetup.polarity_X);
	fileSD.println(currentValue);
	//fileSD.print("Leadscrew_Hand_X=");//0
	//sprintf(currentValue, "%d", configSetup.leadscrewHand_X);
	//fileSD.println(currentValue);
	fileSD.println("; Alternate X Axis");//
	fileSD.print("Microsteps_AltX=");//32
	sprintf(currentValue, "%lu", configSetup.microsteps_XAlt);
	fileSD.println(currentValue);
	fileSD.print("StepsPer360_AltX=");//200
	sprintf(currentValue, "%lu", configSetup.steps360_XAlt);
	fileSD.println(currentValue);
	fileSD.print("DistancePer360_AltX=");//0.283
	//SprintF_Decimal(configSetup.distancePerRev_XAlt);
	//sprintf(currentValue, "%.5f", configSetup.distancePerRev_XAlt);
	 if (SprintF_Decimal(configSetup.distancePerRev_XAlt))
	{
		sprintf(currentValue, "%.5f", configSetup.distancePerRev_XAlt);
	}
	else
	{
		noDecimal = (int32_t)configSetup.distancePerRev_XAlt;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Polarity_AltX=");//1
	sprintf(currentValue, "%d", configSetup.polarity_XAlt);
	fileSD.println(currentValue);


	//fileSD.print("Leadscrew_Hand_AltX=");//1
	//sprintf(currentValue, "%d", configSetup.leadscrewHand_AltX);
	//fileSD.println(currentValue);

	fileSD.println("; M3 Axis");//
	fileSD.print("Microsteps_M3=");//32
	sprintf(currentValue, "%lu", configSetup.microsteps_M3);
	fileSD.println(currentValue);
	fileSD.print("StepsPer360_M3=");//200
	sprintf(currentValue, "%lu", configSetup.steps360_M3);
	fileSD.println(currentValue);
	fileSD.print("GearRatio_M3=");//30
	//SprintF_Decimal(configSetup.gearRatio_M3);
	//sprintf(currentValue, "%.5f", configSetup.gearRatio_M3);
	 if (SprintF_Decimal(configSetup.gearRatio_M3))
	{
		sprintf(currentValue, "%.5f", configSetup.gearRatio_M3);
	}
	else
	{
		noDecimal = (int32_t)configSetup.gearRatio_M3;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Polarity_M3=");//1
	sprintf(currentValue, "%d", configSetup.polarity_M3);
	fileSD.println(currentValue);
	fileSD.print("DistancePer360_M3=");//1.02354
	//SprintF_Decimal(configSetup.distancePerRev_M3);
	//sprintf(currentValue, "%.5f", configSetup.distancePerRev_M3);
	if (SprintF_Decimal(configSetup.distancePerRev_M3))
	{
		sprintf(currentValue, "%.5f", configSetup.distancePerRev_M3);
	}
	else
	{
		noDecimal = (int32_t)configSetup.distancePerRev_M3;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("RadialOrLineal_M3=");//0
	sprintf(currentValue, "%lu", configSetup.radialOrLinear_M3);
	fileSD.println(currentValue);
	fileSD.print("M3Radius=");//5.124
	//SprintF_Decimal(configSetup.radiusM3);
	//sprintf(currentValue, "%.5f", configSetup.radiusM3);
	if (SprintF_Decimal(configSetup.radiusM3))
	{
		sprintf(currentValue, "%.5f", configSetup.radiusM3);
	}
	else
	{
		noDecimal = (int32_t)configSetup.radiusM3;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.println("; M4 Axis");//
	fileSD.print("Microsteps_M4=");//32
	sprintf(currentValue, "%lu", configSetup.microsteps_M4);
	fileSD.println(currentValue);
	fileSD.print("StepsPer360_M4=");//200
	sprintf(currentValue, "%lu", configSetup.steps360_M4);
	fileSD.println(currentValue);
	fileSD.print("GearRatio_M4=");//30
	//SprintF_Decimal(configSetup.gearRatio_M4);
	//sprintf(currentValue, "%.5f", configSetup.gearRatio_M4);
	if (SprintF_Decimal(configSetup.gearRatio_M4))
	{
		sprintf(currentValue, "%.5f", configSetup.gearRatio_M4);
	}
	else
	{
		noDecimal = (int32_t)configSetup.gearRatio_M4;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Polarity_M4=");//1
	sprintf(currentValue, "%d", configSetup.polarity_M4);
	fileSD.println(currentValue);
	fileSD.print("DistancePer360_M4=");//0.0254
	//SprintF_Decimal(configSetup.distancePerRev_M4);
	if (SprintF_Decimal(configSetup.distancePerRev_M4))
	{
		sprintf(currentValue, "%.5f", configSetup.distancePerRev_M4);
	}
	else
	{
		noDecimal = (int32_t)configSetup.distancePerRev_M4;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("RadialOrLineal_M4=");//1
	sprintf(currentValue, "%lu", configSetup.radialOrLinear_M4);
	fileSD.println(currentValue);
	fileSD.print("M4Radius=");//11.258
	SprintF_Decimal(configSetup.radiusM4);
	//sprintf(currentValue, "%.5f", configSetup.radiusM4);
	if (SprintF_Decimal(configSetup.radiusM4))
	{
		sprintf(currentValue, "%.5f", configSetup.radiusM4);
	}
	else
	{
		noDecimal = (int32_t)configSetup.radiusM4;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println(";");
////}
////
////void WriteSettings_Limits()
////{
////	char currentValue[60];

	fileSD.println("[Limits]");
	fileSD.println(";");


	fileSD.println("; Limit Switchesand Stop pins must be greater than 24.");
	fileSD.print("Min_Z="); // 24
	sprintf(currentValue, "%lu", configSetup.limit_Min_Z);
	fileSD.println(currentValue);
	fileSD.print("Max_Z="); // 26
	sprintf(currentValue, "%lu", configSetup.limit_Max_Z);
	fileSD.println(currentValue);
	fileSD.print("Min_X="); // 24
	sprintf(currentValue, "%lu", configSetup.limit_Min_X);
	fileSD.println(currentValue);
	fileSD.print("Max_X="); // 26
	sprintf(currentValue, "%lu", configSetup.limit_Max_X);
	fileSD.println(currentValue);
	fileSD.print("Min_M3="); // 24
	sprintf(currentValue, "%lu", configSetup.limit_Min_M3);
	fileSD.println(currentValue);
	fileSD.print("Max_M3="); // 26
	sprintf(currentValue, "%lu", configSetup.limit_Max_M3);
	fileSD.println(currentValue);
	fileSD.print("Min_M4="); // 24
	sprintf(currentValue, "%lu", configSetup.limit_Min_M4);
	fileSD.println(currentValue);
	fileSD.print("Max_M4="); //26
	sprintf(currentValue, "%lu", configSetup.limit_Max_M4);
	fileSD.println(currentValue);
	fileSD.println("; Stop spindle when limit hit = 0. Leave spindle running = 1");
	fileSD.print("StopSpindle="); //  1
	sprintf(currentValue, "%lu", configSetup.limit_StopSpindle);
	fileSD.println(currentValue);
	fileSD.print("eStop="); //28
	sprintf(currentValue, "%lu", configSetup.eStop);
	fileSD.println(currentValue);
	fileSD.println("; Normally Closed = 0, Normally Open = 1");
	fileSD.print("NC-NO="); //1
	sprintf(currentValue, "%lu", configSetup.limit_NCorNO);
	fileSD.println(currentValue);

	fileSD.println(";");

////
////}
////
////void WriteSettings_Returns()
////{
////	char currentValue[60];

	fileSD.println("[Returns]");
	fileSD.println(";");

	fileSD.println("; All speeds and accellerations are in steps per second");
	fileSD.print("MaxSpeed_Spindle="); //30000
	sprintf(currentValue, "%lu", configSetup.maxSpd_Return_Spindle);
	fileSD.println(currentValue);
	fileSD.print("Accel_Spindle="); //15000
	sprintf(currentValue, "%lu", configSetup.accel_Return_Spindle);
	fileSD.println(currentValue);
	fileSD.print("MaxSpeed_Axis_Z="); //30000
	sprintf(currentValue, "%lu", configSetup.maxSpd_Return_Z);
	fileSD.println(currentValue);
	fileSD.print("Accel_Axis_Z="); //15000
	sprintf(currentValue, "%lu", configSetup.accel_Return_Z);
	fileSD.println(currentValue);
	fileSD.print("MaxSpeed_Axis_X="); //30000
	sprintf(currentValue, "%lu", configSetup.maxSpd_Return_X);
	fileSD.println(currentValue);
	fileSD.print("Accel_Axis_X="); //15000
	sprintf(currentValue, "%lu", configSetup.accel_Return_X);
	fileSD.println(currentValue);
	fileSD.print("MaxSpeed_Axis_M3="); //30000
	sprintf(currentValue, "%lu", configSetup.maxSpd_Return_M3);
	fileSD.println(currentValue);
	fileSD.print("Accel_Axis_M3="); //15000
	sprintf(currentValue, "%lu", configSetup.accel_Return_M3);
	fileSD.println(currentValue);
	fileSD.print("MaxSpeed_Axis_M4="); //30000
	sprintf(currentValue, "%lu", configSetup.maxSpd_Return_M4);
	fileSD.println(currentValue);
	fileSD.print("Accel_Axis_M4="); //15000
	sprintf(currentValue, "%lu", configSetup.accel_Return_M4);
	fileSD.println(currentValue);

	fileSD.println(";");
////}
////
////void WriteSettings_Main()
////{
////	char currentValue[60];

	fileSD.println("[Main]");
	fileSD.println(";");

	fileSD.println("; Axis Ids : Spindle = 0, Z = 1, X = 2, M3 = 3, M4 = 4");
	fileSD.print("AxisId=");
	sprintf(currentValue, "%ld", configMain.axisId);
	fileSD.println(currentValue);
	fileSD.println("; Spindle");
	fileSD.print("MaxSpeed_Spindle=");
	sprintf(currentValue, "%ld", configMain.maxSpd_Spindle);
	fileSD.println(currentValue);
	fileSD.print("Accel_Spindle=");
	sprintf(currentValue, "%ld", configMain.accel_Spindle);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Spindle=");
	sprintf(currentValue, "%ld", configMain.speedPercent_Spindle);
	fileSD.println(currentValue);
	fileSD.println("; Z Axis");
	fileSD.print("MaxSpeed_Z=");
	sprintf(currentValue, "%ld", configMain.maxSpd_Z);
	fileSD.println(currentValue);
	fileSD.print("Accel_Z=");
	sprintf(currentValue, "%ld", configMain.accel_Z);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Z=");
	sprintf(currentValue, "%ld", configMain.speedPercent_Z);
	fileSD.println(currentValue);
	fileSD.println("; X Axis");
	fileSD.print("MaxSpeed_X=");
	sprintf(currentValue, "%ld", configMain.maxSpd_X);
	fileSD.println(currentValue);
	fileSD.print("Accel_X=");
	sprintf(currentValue, "%ld", configMain.accel_X);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_X=");
	sprintf(currentValue, "%ld", configMain.speedPercent_X);
	fileSD.println(currentValue);
	fileSD.println("; M3 Axis");
	fileSD.print("MaxSpeed_M3=");
	sprintf(currentValue, "%ld", configMain.maxSpd_M3);
	fileSD.println(currentValue);
	fileSD.print("Accel_M3=");
	sprintf(currentValue, "%ld", configMain.accel_M3);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M3=");
	sprintf(currentValue, "%ld", configMain.speedPercent_M3);
	fileSD.println(currentValue);
	fileSD.println("; M4 Axis");
	fileSD.print("MaxSpeed_M4=");
	sprintf(currentValue, "%ld", configMain.maxSpd_M4);
	fileSD.println(currentValue);
	fileSD.print("Accel_M4=");
	sprintf(currentValue, "%ld", configMain.accel_M4);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M4=");
	sprintf(currentValue, "%ld", configMain.speedPercent_M4);
	fileSD.println(currentValue);
	fileSD.println(";");

////void WriteSettings_Multi()

	fileSD.println("[MultiSync]");
	fileSD.println(";");
	fileSD.println(";Settings are shared between One and MultiSync pages.");
	fileSD.print("AxisId="); //1
	sprintf(currentValue, "%ld", configMulti.axisId);
	fileSD.println(currentValue);
	//fileSD.println(";Checked axes ANDed together and stored in one variable.");
	//fileSD.print("Checked_AxesIDs="); //0
	//sprintf(currentValue, "%ld", configMulti.multiAxesIDs);
	//fileSD.println(currentValue);
	fileSD.println("; Spindle");
	fileSD.print("MaxSpeed_Spindle="); //25060
	sprintf(currentValue, "%lu", configMulti.maxSpd_Spindle);
	fileSD.println(currentValue);
	fileSD.print("Accel_Spindle="); //20061
	sprintf(currentValue, "%lu", configMulti.accel_Spindle);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Spindle="); //61
	sprintf(currentValue, "%lu", configMulti.speedPercent_Spindle);
	fileSD.println(currentValue);
	fileSD.print("TargetDistance_Spindle="); //39.45

	if (SprintF_Decimal(configMulti.targetDistance_Spindle))
	{
		sprintf(currentValue, "%.5f", configMulti.targetDistance_Spindle);
	}
	else
	{
		noDecimal = (int32_t)configMulti.targetDistance_Spindle;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	Serial.print("TargetDistance_Spindle="); //39.45
	Serial.println(currentValue);

	Serial.print("----------------------------------configMulti.waves_Spindle");
	Serial.println(configMulti.waves_Spindle);

	fileSD.print("Waves_Spindle="); //5068
	sprintf(currentValue, "%lu", configMulti.waves_Spindle);
	fileSD.println(currentValue);
	// Checked
	fileSD.print("Checked_Spindle=");
	sprintf(currentValue, "%lu", configMulti.checked_Spindle);
	fileSD.println(currentValue);
	// Direction
	fileSD.println("; CW = 2, CCW = 3");
	if (configMulti.direction_Spindle == 1)
	{
		fileSD.println("Direction_Spindle=2");
	}
	else
	{
		fileSD.println("Direction_Spindle=3");
	}



	fileSD.println("; Z Axis");
	fileSD.print("MaxSpeed_Z="); //5062
	sprintf(currentValue, "%lu", configMulti.maxSpd_Z);
	fileSD.println(currentValue);
	fileSD.print("Accel_Z="); //5063
	sprintf(currentValue, "%lu", configMulti.accel_Z);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Z="); //64
	sprintf(currentValue, "%lu", configMulti.speedPercent_Z);
	fileSD.println(currentValue);
	fileSD.print("TargetDistance_Z="); //2.123
	//sprintf(currentValue, "%.5f", configMulti.targetDistance_Z);
	if (SprintF_Decimal(configMulti.targetDistance_Z))
	{
		sprintf(currentValue, "%.5f", configMulti.targetDistance_Z);
	}
	else
	{
		noDecimal = (int32_t)configMulti.targetDistance_Z;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.print("Waves_Z="); //5068
	sprintf(currentValue, "%lu", configMulti.waves_Z);
	fileSD.println(currentValue);
	// Checked
	fileSD.print("Checked_Z=");
	sprintf(currentValue, "%lu", configMulti.checked_Z);
	fileSD.println(currentValue);
	// Direction
	fileSD.println("; Right=2, Left=3");

	if (configMulti.direction_Z == 1)
	{
		fileSD.println("Direction_Z=2");
	}
	else
	{
		fileSD.println("Direction_Z=3");
	}



	fileSD.println("; X Axis");
	fileSD.print("MaxSpeed_X="); //5065
	sprintf(currentValue, "%lu", configMulti.maxSpd_X);
	fileSD.println(currentValue);
	fileSD.print("Accel_X="); //5066
	sprintf(currentValue, "%lu", configMulti.accel_X);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_X="); //67
	sprintf(currentValue, "%lu", configMulti.speedPercent_X);
	fileSD.println(currentValue);
	fileSD.print("TargetDistance_X="); //3.514
	//sprintf(currentValue, "%.5f", configMulti.targetDistance_X);
	if (SprintF_Decimal(configMulti.targetDistance_X))
	{
		sprintf(currentValue, "%.5f", configMulti.targetDistance_X);
	}
	else
	{
		noDecimal = (int32_t)configMulti.targetDistance_X;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.print("Waves_X="); //5068
	sprintf(currentValue, "%lu", configMulti.waves_X);
	fileSD.println(currentValue);
	// Checked
	fileSD.print("Checked_X=");
	sprintf(currentValue, "%lu", configMulti.checked_X);
	fileSD.println(currentValue);
	// Direction
	fileSD.println("; Right=2, Left=3");

	if (configMulti.direction_X == 1)
	{
		fileSD.println("Direction_X=2");
	}
	else
	{
		fileSD.println("Direction_X=3");
	}



	fileSD.println("; M3 Axis");
	fileSD.print("MaxSpeed_M3="); //5068
	sprintf(currentValue, "%lu", configMulti.maxSpd_M3);
	fileSD.println(currentValue);
	fileSD.print("Accel_M3="); //5069
	sprintf(currentValue, "%lu", configMulti.accel_M3);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M3="); //70
	sprintf(currentValue, "%lu", configMulti.speedPercent_M3);
	fileSD.println(currentValue);
	fileSD.print("TargetDistance_M3="); //1.369
	//sprintf(currentValue, "%.5f", configMulti.targetDistance_M3);
	if (SprintF_Decimal(configMulti.targetDistance_M3))
	{
		sprintf(currentValue, "%.5f", configMulti.targetDistance_M3);
	}
	else
	{
		noDecimal = (int32_t)configMulti.targetDistance_M3;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.print("Waves_M3="); //5068
	sprintf(currentValue, "%lu", configMulti.waves_M3);
	fileSD.println(currentValue);
	// Checked
	Serial.print("configMulti.multiAxesIDs:");
	Serial.println(configMulti.multiAxesIDs);
	Serial.print("Checked_M3=");
	fileSD.print("Checked_M3=");
	sprintf(currentValue, "%lu", configMulti.checked_M3);
	Serial.println(currentValue);
	fileSD.println(currentValue);
	// Direction
	fileSD.println("; Right and CW = 2, Left and CCW = 3");

	if (configMulti.direction_M3 == 1)
	{
		fileSD.println("Direction_M3=2");
	}
	else
	{
		fileSD.println("Direction_M3=3");
	}



	fileSD.println("; M4 Axis");
	fileSD.print("MaxSpeed_M4="); //5068
	sprintf(currentValue, "%lu", configMulti.maxSpd_M4);
	fileSD.println(currentValue);
	fileSD.print("Accel_M4="); //5069
	sprintf(currentValue, "%lu", configMulti.accel_M4);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M4="); //70
	sprintf(currentValue, "%lu", configMulti.speedPercent_M4);
	fileSD.println(currentValue);
	fileSD.print("TargetDistance_M4="); //0.478
	//sprintf(currentValue, "%.5f", configMulti.targetDistance_M4);
	if (SprintF_Decimal(configMulti.targetDistance_M4))
	{
		sprintf(currentValue, "%.5f", configMulti.targetDistance_M4);
	}
	else
	{
		noDecimal = (int32_t)configMulti.targetDistance_M4;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.print("Waves_M4="); //5068
	sprintf(currentValue, "%lu", configMulti.waves_M4);
	fileSD.println(currentValue);
	// Checked
	fileSD.print("Checked_M4=");
	sprintf(currentValue, "%lu", configMulti.checked_M4);
	fileSD.println(currentValue);
	// Direction
	fileSD.println("; Right and CW = 2, Left and CCW = 3");

	if (configMulti.direction_M4 == 1)
	{
		fileSD.println("Direction_M4=2");
	}
	else
	{
		fileSD.println("Direction_M4=3");
	}



	fileSD.println(";");

////void WriteSettings_Index()

	fileSD.println("[Index]");
	fileSD.println(";");

	fileSD.println("; Axis Ids : Spindle = 0,  M3 = 3, M4 = 4");
	fileSD.print("AxisId="); //1
	sprintf(currentValue, "%lu", configIndex_Prime.axisId);
	fileSD.println(currentValue);
	fileSD.print("IndexId="); //1
	sprintf(currentValue, "%ld", configIndex_Prime.indexId);
	fileSD.println(currentValue);
	fileSD.println("; Synchronize M3and Spindle");
	fileSD.print("Synchro_M3_and_Spindle="); //0
	sprintf(currentValue, "%lu", configIndex_Prime.synchro_M3_Spindle);
	fileSD.println(currentValue);
	fileSD.print("Synchro_Percentage="); //100
	sprintf(currentValue, "%f", configIndex_Prime.synchro_M3_Percentage);
	//if (SprintF_Decimal(configIndex_Prime.synchro_M3_Percentage))
	//{
	//	sprintf(currentValue, "%.f", configIndex_Prime.synchro_M3_Percentage);
	//}
	//else
	//{
	//	noDecimal = (int32_t)configIndex_Prime.synchro_M3_Percentage;
	//	sprintf(currentValue, "%lu", noDecimal);
	//}
	fileSD.println(currentValue);
	fileSD.println("; Spindle");
	fileSD.print("MaxSpeed_Spindle="); //5070
	sprintf(currentValue, "%lu", configIndex_Prime.maxSpd_Spindle);
	fileSD.println(currentValue);
	fileSD.print("Accel_Spindle="); //5071
	sprintf(currentValue, "%lu", configIndex_Prime.accel_Spindle);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Spindle="); //72
	sprintf(currentValue, "%lu", configIndex_Prime.speedPercent_Spindle);
	fileSD.println(currentValue);
	fileSD.println("; M3");
	fileSD.print("MaxSpeed_M3="); //5072
	sprintf(currentValue, "%lu", configIndex_Prime.maxSpd_M3);
	fileSD.println(currentValue);
	fileSD.print("Accel_M3="); //5073
	sprintf(currentValue, "%lu", configIndex_Prime.accel_M3);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M3="); //73
	sprintf(currentValue, "%lu", configIndex_Prime.speedPercent_M3);
	fileSD.println(currentValue);
	fileSD.println("; M4");
	fileSD.print("MaxSpeed_M4="); //5072
	sprintf(currentValue, "%lu", configIndex_Prime.maxSpd_M4);
	fileSD.println(currentValue);
	fileSD.print("Accel_M4="); //5073
	sprintf(currentValue, "%lu", configIndex_Prime.accel_M4);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M4="); //85
	sprintf(currentValue, "%lu", configIndex_Prime.speedPercent_M4);
	fileSD.println(currentValue);
	fileSD.println("; ---------------- -");
	fileSD.println("; Index 1");
	fileSD.println("; Division:0  Degrees : 1");
	fileSD.print("DivisionsOrDegrees_1="); //1
	sprintf(currentValue, "%lu", configIndex_1.degreeOrDivision);
	fileSD.println(currentValue);
	fileSD.println("; Fixed:0  File : 1");
	fileSD.print("FixedOrFile_1="); //0
	sprintf(currentValue, "%lu", configIndex_1.fileOrFixed);
	fileSD.println(currentValue);

	Serial.print("FixedOrFile_1="); //0
	Serial.println(configIndex_1.fileOrFixed);
	Serial.println(currentValue);

	fileSD.print("Size_1="); //60.35
	//sprintf(currentValue, "%.5f", configIndex_1.sizeInUnits);
	if (SprintF_Decimal(configIndex_1.sizeInUnits))
	{
		sprintf(currentValue, "%.5f", configIndex_1.sizeInUnits);
	}
	else
	{
		noDecimal = (int32_t)configIndex_1.sizeInUnits;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; Index 2");
	fileSD.print("DivisionsOrDegrees_2="); //1
	sprintf(currentValue, "%lu", configIndex_2.degreeOrDivision);
	fileSD.println(currentValue);
	fileSD.print("FixedOrFile_2="); //0
	sprintf(currentValue, "%lu", configIndex_2.fileOrFixed);
	fileSD.println(currentValue);
	fileSD.print("Size_2="); //22.5
	//sprintf(currentValue, "%.5f", configIndex_2.sizeInUnits);
	if (SprintF_Decimal(configIndex_2.sizeInUnits))
	{
		sprintf(currentValue, "%.5f", configIndex_2.sizeInUnits);
	}
	else
	{
		noDecimal = (int32_t)configIndex_2.sizeInUnits;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; Index 3");
	fileSD.print("DivisionsOrDegrees_3="); //1
	sprintf(currentValue, "%lu", configIndex_3.degreeOrDivision);
	fileSD.println(currentValue);
	fileSD.print("FixedOrFile_3="); //0
	sprintf(currentValue, "%lu", configIndex_3.fileOrFixed);
	fileSD.println(currentValue);
	fileSD.print("Size_3="); //11.24
	//sprintf(currentValue, "%.5f", configIndex_3.sizeInUnits);
	if (SprintF_Decimal(configIndex_3.sizeInUnits))
	{
		sprintf(currentValue, "%.5f", configIndex_3.sizeInUnits);
	}
	else
	{
		noDecimal = (int32_t)configIndex_3.sizeInUnits;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; Index 4");
	fileSD.print("DivisionsOrDegrees_4="); //0
	sprintf(currentValue, "%lu", configIndex_4.degreeOrDivision);
	fileSD.println(currentValue);
	fileSD.print("FixedOrFile_4="); //0
	sprintf(currentValue, "%lu", configIndex_4.fileOrFixed);
	fileSD.println(currentValue);
	fileSD.print("Size_4="); //180
	//sprintf(currentValue, "%.5f", configIndex_4.sizeInUnits);
	if (SprintF_Decimal(configIndex_4.sizeInUnits))
	{
		sprintf(currentValue, "%.5f", configIndex_4.sizeInUnits);
	}
	else
	{
		noDecimal = (int32_t)configIndex_4.sizeInUnits;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; Index 5");
	fileSD.print("DivisionsOrDegrees_5="); //0
	sprintf(currentValue, "%lu", configIndex_5.degreeOrDivision);
	fileSD.println(currentValue);
	fileSD.print("FixedOrFile_5="); //0
	sprintf(currentValue, "%lu", configIndex_5.fileOrFixed);
	fileSD.println(currentValue);
	fileSD.print("Size_5="); //45
	//sprintf(currentValue, "%.5f", configIndex_5.sizeInUnits);
	if (SprintF_Decimal(configIndex_5.sizeInUnits))
	{
		sprintf(currentValue, "%.5f", configIndex_5.sizeInUnits);
	}
	else
	{
		noDecimal = (int32_t)configIndex_5.sizeInUnits;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println(";");

////void WriteSettings_Move()

	fileSD.println("[Move]");
	fileSD.println(";");

	fileSD.print("AxisId="); //1
	sprintf(currentValue, "%lu", configMove.axisId);
	fileSD.println(currentValue);

	fileSD.println("; Z Axis");
	fileSD.print("MaxSpeed_Z="); //5080
	sprintf(currentValue, "%lu", configMove.maxSpd_Z);
	fileSD.println(currentValue);
	fileSD.print("Accel_Z="); //5081
	sprintf(currentValue, "%lu", configMove.accel_Z);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Z="); //82
	sprintf(currentValue, "%lu", configMove.speedPercent_Z);
	fileSD.println(currentValue);
	fileSD.print("Distance_Z1="); //4.125
	//sprintf(currentValue, "%.5f", configMove.distance_MoveZ1);
	if (SprintF_Decimal(configMove.distance_MoveZ1))
	{
		sprintf(currentValue, "%.5f", configMove.distance_MoveZ1);
	}
	else
	{
		noDecimal = (int32_t)configMove.distance_MoveZ1;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	Serial.print("Distance_Z1="); //4.125
	Serial.println(configMove.distance_MoveZ1, 6);
	Serial.println(currentValue);

	fileSD.print("Distance_Z2="); //3.1
	//sprintf(currentValue, "%.5f", configMove.distance_MoveZ2);
	if (SprintF_Decimal(configMove.distance_MoveZ2))
	{
		sprintf(currentValue, "%.5f", configMove.distance_MoveZ2);
	}
	else
	{
		noDecimal = (int32_t)configMove.distance_MoveZ2;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; X Axis");
	fileSD.print("MaxSpeed_X="); //5083
	sprintf(currentValue, "%lu", configMove.maxSpd_X);
	fileSD.println(currentValue);
	fileSD.print("Accel_X="); //5084
	sprintf(currentValue, "%lu", configMove.accel_X);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_X="); //85
	sprintf(currentValue, "%lu", configMove.speedPercent_X);
	fileSD.println(currentValue);
	fileSD.print("Distance_X1="); //5.75
	//sprintf(currentValue, "%.5f", configMove.distance_MoveX1);
	if (SprintF_Decimal(configMove.distance_MoveX1))
	{
		sprintf(currentValue, "%.5f", configMove.distance_MoveX1);
	}
	else
	{
		noDecimal = (int32_t)configMove.distance_MoveX1;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Distance_X2="); //5.76
	//sprintf(currentValue, "%.5f", configMove.distance_MoveX2);
	if (SprintF_Decimal(configMove.distance_MoveX2))
	{
		sprintf(currentValue, "%.5f", configMove.distance_MoveX2);
	}
	else
	{
		noDecimal = (int32_t)configMove.distance_MoveX2;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; M3 Axis");
	fileSD.print("MaxSpeed_M3="); //5086
	sprintf(currentValue, "%lu", configMove.maxSpd_M3);
	fileSD.println(currentValue);
	fileSD.print("Accel_M3="); //5087
	sprintf(currentValue, "%lu", configMove.accel_M3);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M3="); //88
	sprintf(currentValue, "%lu", configMove.speedPercent_M3);
	fileSD.println(currentValue);
	fileSD.print("Distance_M3-1="); //5.78
	//sprintf(currentValue, "%.5f", configMove.distance_MoveM3_1);
	if (SprintF_Decimal(configMove.distance_MoveM3_1))
	{
		sprintf(currentValue, "%.5f", configMove.distance_MoveM3_1);
	}
	else
	{
		noDecimal = (int32_t)configMove.distance_MoveM3_1;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Distance_M3-2="); //5.79
	//sprintf(currentValue, "%.5f", configMove.distance_MoveM3_2);
	if (SprintF_Decimal(configMove.distance_MoveM3_2))
	{
		sprintf(currentValue, "%.5f", configMove.distance_MoveM3_2);
	}
	else
	{
		noDecimal = (int32_t)configMove.distance_MoveM3_2;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; M4 Axis");
	fileSD.print("MaxSpeed_M4="); //5088
	sprintf(currentValue, "%lu", configMove.maxSpd_M4);
	fileSD.println(currentValue);
	fileSD.print("Accel_M4="); //5089
	sprintf(currentValue, "%lu", configMove.accel_M4);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M4="); //89
	sprintf(currentValue, "%lu", configMove.speedPercent_M4);
	fileSD.println(currentValue);
	fileSD.print("Distance_M4-1="); //4.78
	//sprintf(currentValue, "%.5f", configMove.distance_MoveM4_1);
	if (SprintF_Decimal(configMove.distance_MoveM4_1))
	{
		sprintf(currentValue, "%.5f", configMove.distance_MoveM4_1);
	}
	else
	{
		noDecimal = (int32_t)configMove.distance_MoveM4_1;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Distance_M4-2="); //4.79
	//sprintf(currentValue, "%.5f", configMove.distance_MoveM4_2);
	if (SprintF_Decimal(configMove.distance_MoveM4_2))
	{
		sprintf(currentValue, "%.5f", configMove.distance_MoveM4_2);
	}
	else
	{
		noDecimal = (int32_t)configMove.distance_MoveM4_2;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.println(";");

	// Shared settings
	fileSD.println("[Shared]");
	fileSD.println(";");

	fileSD.println("; Settings shared between");
	fileSD.println("; Main, Sync, Recip, Rose, Greek Key, and Program pages");
	fileSD.println("; Synchronize M3 and Spindle");
	fileSD.print("Synchro_M3_and_Spindle=");
	sprintf(currentValue, "%lu", configMain.synchro_M3_Spindle);
	fileSD.println(currentValue);
	fileSD.print("Synchro_Percentage=");
	//sprintf(currentValue, "%.5f", configMain.synchro_M3_Percentage);
	if (SprintF_Decimal(configMain.synchro_M3_Percentage))
	{
		sprintf(currentValue, "%.5f", configMain.synchro_M3_Percentage);
	}
	else
	{
		noDecimal = (int32_t)configMain.synchro_M3_Percentage;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);


	fileSD.println("; Settings shared between");
	fileSD.println("; Sync, Recip, Greek Key, and Program pages");

	fileSD.print("AxisId="); //1
	sprintf(currentValue, "%lu", configSync.axisId);
	fileSD.println(currentValue);

	fileSD.println("; Radial=0, Axial=1");
	fileSD.print("Radial_Axial="); //0
	sprintf(currentValue, "%lu", configRec.radial_Axial);
	fileSD.println(currentValue);

	fileSD.println("; Spindle");
	fileSD.print("MaxSpeed_Spindle="); //5040
	sprintf(currentValue, "%lu", configSync.maxSpd_Spindle);
	fileSD.println(currentValue);
	fileSD.print("Accel_Spindle="); //5041
	sprintf(currentValue, "%lu", configSync.accel_Spindle);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Spindle="); //42
	sprintf(currentValue, "%lu", configSync.speedPercent_Spindle);
	fileSD.println(currentValue);
	fileSD.println("; Z Axis");
	fileSD.print("MaxSpeed_Z="); //5043
	sprintf(currentValue, "%lu", configSync.maxSpd_Z);
	fileSD.println(currentValue);
	fileSD.print("Accel_Z="); //5044
	sprintf(currentValue, "%lu", configSync.accel_Z);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Z="); //45
	sprintf(currentValue, "%lu", configSync.speedPercent_Z);
	fileSD.println(currentValue);
	fileSD.println("; X Axis");
	fileSD.print("MaxSpeed_X="); //5046
	sprintf(currentValue, "%lu", configSync.maxSpd_X);
	fileSD.println(currentValue);
	fileSD.print("Accel_X="); //5047
	sprintf(currentValue, "%lu", configSync.accel_X);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_X="); //48
	sprintf(currentValue, "%lu", configSync.speedPercent_X);
	fileSD.println(currentValue);
	fileSD.println("; M3 Axis");
	fileSD.print("MaxSpeed_M3="); //5048
	sprintf(currentValue, "%lu", configSync.maxSpd_M3);
	fileSD.println(currentValue);
	fileSD.print("Accel_M3="); //5049
	sprintf(currentValue, "%lu", configSync.accel_M3);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M3="); //49
	sprintf(currentValue, "%lu", configSync.speedPercent_M3);
	fileSD.println(currentValue);
	fileSD.println("; M4 Axis");
	fileSD.print("MaxSpeed_M4="); //5048
	sprintf(currentValue, "%lu", configSync.maxSpd_M4);
	fileSD.println(currentValue);
	fileSD.print("Accel_M4="); //5049
	sprintf(currentValue, "%lu", configSync.accel_M4);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M4="); //49
	sprintf(currentValue, "%lu", configSync.speedPercent_M4);
	fileSD.println(currentValue);

	fileSD.println(";");

	////void WriteSettings_Sync()

	fileSD.println("[Sync]");
	fileSD.println(";");

	fileSD.println("; Helix Type : Left = 0, Right = 1");
	fileSD.print("HelixType="); //0
	sprintf(currentValue, "%lu", configSync.helixType);
	fileSD.println(currentValue);


	fileSD.print("Distance="); //1.258
	//sprintf(currentValue, "%.5f", configSync.distance);
	if (SprintF_Decimal(configSync.distance))
	{
		sprintf(currentValue, "%.5f", configSync.distance);
	}
	else
	{
		noDecimal = (int32_t)configSync.distance;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.println("; Revolutions = 0, Degrees = 1");

	fileSD.print("Revolutions_or_Degrees="); //0
	sprintf(currentValue, "%lu", configSync.spindle_RevolutionsOrDegrees);
	fileSD.println(currentValue);

	fileSD.print("Revolutions="); //0.3	
	if (SprintF_Decimal(configSync.revolutions_Spindle))
	{
		sprintf(currentValue, "%.5f", configSync.revolutions_Spindle);
	}
	else
	{
		noDecimal = (int32_t)configSync.revolutions_Spindle;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	//fileSD.println("; Variable Pitch : No = 0, Yes = 1");

	//fileSD.print("UseVariablePitch="); //0
	//sprintf(currentValue, "%lu", configSync.variablePitch);
	//fileSD.println(currentValue);


	fileSD.print("StartPitch="); //0.3	
	if (SprintF_Decimal(configSync.startPitch))
	{
		sprintf(currentValue, "%.5f", configSync.startPitch);
	}
	else
	{
		noDecimal = (int32_t)configSync.startPitch;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.print("EndPitch="); //0.3	
	if (SprintF_Decimal(configSync.endPitch))
	{
		sprintf(currentValue, "%.5f", configSync.endPitch);
	}
	else
	{
		noDecimal = (int32_t)configSync.endPitch;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.println(";");

////void WriteSettings_Recip()

	fileSD.println("[Recip]");
	fileSD.println(";");

	fileSD.println("; Style 1=Equal Angle, 2=Square, 3=Sawtooth");
	fileSD.print("Style" "="); //1
	sprintf(currentValue, "%lu", configRec.style);
	fileSD.println(currentValue);

	fileSD.println("; Radial");
	fileSD.print("Radial_Waves="); //5
	sprintf(currentValue, "%lu", configRec.waves_Radial);
	fileSD.println(currentValue);

	fileSD.print("Sine_Segments="); //5
	sprintf(currentValue, "%lu", configRec.sine_SegmentsPerWave);
	fileSD.println(currentValue);

	fileSD.print("Sine_Phase_Start="); //5
	sprintf(currentValue, "%lu", configRec.sine_PhaseStartDegrees);
	fileSD.println(currentValue);

	fileSD.print("Radial_Spindle_Degrees="); //18.124
	//sprintf(currentValue, "%.5f", configRec.degrees_Radial_Spindle);
	if (SprintF_Decimal(configRec.degrees_Radial_Spindle))
	{
		sprintf(currentValue, "%.5f", configRec.degrees_Radial_Spindle);
	}
	else
	{
		noDecimal = (int32_t)configRec.degrees_Radial_Spindle;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	Serial.print("Radial_Spindle_Degrees="); //18.124
	Serial.println(configRec.degrees_Radial_Spindle, 6);
	Serial.println(currentValue);

	fileSD.print("Radial_Axis_Amplitude="); //4.258
	//sprintf(currentValue, "%.5f", configRec.amplitude_Radial_Axis);
	if (SprintF_Decimal(configRec.amplitude_Radial_Axis))
	{
		sprintf(currentValue, "%.5f", configRec.amplitude_Radial_Axis);
	}
	else
	{
		noDecimal = (int32_t)configRec.amplitude_Radial_Axis;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; Axial");
	fileSD.print("Axial_Waves="); //4
	sprintf(currentValue, "%lu", configRec.waves_Axial);
	fileSD.println(currentValue);
	fileSD.print("Axial_Spindle_Amplitude="); //22.258
	//sprintf(currentValue, "%.5f", configRec.amplitude_Axial_Spindle);
	if (SprintF_Decimal(configRec.amplitude_Axial_Spindle))
	{
		sprintf(currentValue, "%.5f", configRec.amplitude_Axial_Spindle);
	}
	else
	{
		noDecimal = (int32_t)configRec.amplitude_Axial_Spindle;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Axial_Axis_Distance="); //7.896
	//sprintf(currentValue, "%.5f", configRec.distance_Axial_Axis);
	if (SprintF_Decimal(configRec.distance_Axial_Axis))
	{
		sprintf(currentValue, "%.5f", configRec.distance_Axial_Axis);
	}
	else
	{
		noDecimal = (int32_t)configRec.distance_Axial_Axis;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.print("RetroSpindleDistance="); //0
	//sprintf(currentValue, "%.5f", configRec.retro_SpindleChange);
	if (SprintF_Decimal(configRec.retro_SpindleChange))
	{
		sprintf(currentValue, "%.5f", configRec.retro_SpindleChange);
	}
	else
	{
		noDecimal = (int32_t)configRec.retro_SpindleChange;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.print("RetroAxisDistance="); //0
	//sprintf(currentValue, "%.5f", configRec.retro_AxisChange);
	if (SprintF_Decimal(configRec.retro_AxisChange))
	{
		sprintf(currentValue, "%.5f", configRec.retro_AxisChange);
	}
	else
	{
		noDecimal = (int32_t)configRec.retro_AxisChange;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.println("; No Last Segment : None = 1, Segment = 0");
	fileSD.print("NoLastLeg="); //0
	sprintf(currentValue, "%lu", configRec.noLast);
	fileSD.println(currentValue);

	fileSD.println(";");

////void WriteSettings_GreekKey()

	fileSD.println("[GreekKey]");
	fileSD.println(";");

	fileSD.println("; PatternType: 4a : 2, 4b : 3, 3a : 6, 3b : 7, 2a : 4, 2b : 5");
	fileSD.print("PatternType="); //4
	sprintf(currentValue, "%lu", configGreekKey.patternId);
	fileSD.println(currentValue);
	fileSD.print("PatternsPer360="); //8
	//sprintf(currentValue, "%.5f", configGreekKey.countPatternPer360_Pattern);
	if (SprintF_Decimal(configGreekKey.countPatternPer360_Pattern))
	{
		sprintf(currentValue, "%.5f", configGreekKey.countPatternPer360_Pattern);
	}
	else
	{
		noDecimal = (int32_t)configGreekKey.countPatternPer360_Pattern;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("PatternCount="); //24
	sprintf(currentValue, "%lu", configGreekKey.patternCount_Pattern);
	fileSD.println(currentValue);
	fileSD.print("SegmentLength="); //1.2
	//sprintf(currentValue, "%.5f", configGreekKey.segmentLength_Pattern);
	if (SprintF_Decimal(configGreekKey.segmentLength_Pattern))
	{
		sprintf(currentValue, "%.5f", configGreekKey.segmentLength_Pattern);
	}
	else
	{
		noDecimal = (int32_t)configGreekKey.segmentLength_Pattern;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.println(";");

////void WriteSettings_Program()

	fileSD.println("[Program]");
	fileSD.println(";");

	fileSD.print("PatternsPer360="); //8.5
	//sprintf(currentValue, "%.5f", configGreekKey.countPatternPer360_File);
	if (SprintF_Decimal(configGreekKey.countPatternPer360_File))
	{
		sprintf(currentValue, "%.5f", configGreekKey.countPatternPer360_File);
	}
	else
	{
		noDecimal = (int32_t)configGreekKey.countPatternPer360_File;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("PatternCount="); //12
	sprintf(currentValue, "%lu", configGreekKey.patternCount_File);
	fileSD.println(currentValue);
	fileSD.print("SegmentLength="); //0.032
	sprintf(currentValue, "%.5f", configGreekKey.segmentLength_File);
	fileSD.println(currentValue);
	fileSD.println("; Segments: 2  Actual : 3");
	fileSD.print("SegmentsOrActual="); // 2
	//sprintf(currentValue, "%lu", configGreekKey.segmentOrActual);
	if (SprintF_Decimal(configGreekKey.segmentOrActual))
	{
		sprintf(currentValue, "%.5f", (double)configGreekKey.segmentOrActual);
	}
	else
	{
		noDecimal = (int32_t)configGreekKey.segmentOrActual;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.println(";");

////void WriteSettings_Rose()

	fileSD.println("[Rose]");
	fileSD.println(";");

	fileSD.print("AxisId="); //1
	sprintf(currentValue, "%lu", configRose.axisId);
	fileSD.println(currentValue);
	fileSD.print("Rose_n="); //9
	//sprintf(currentValue, "%.5f", configRose.n);
	if (SprintF_Decimal(configRose.n))
	{
		sprintf(currentValue, "%.5f", configRose.n);
	}
	else
	{
		noDecimal = (int32_t)configRose.n;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.print("Rose_d="); //5
	//sprintf(currentValue, "%.5f", configRose.d);
	if (SprintF_Decimal(configRose.d))
	{
		sprintf(currentValue, "%.5f", configRose.d);
	}
	else
	{
		noDecimal = (int32_t)configRose.d;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; Spindle");
	fileSD.print("SpindleRevolutions="); //3.125
	//sprintf(currentValue, "%.5f", configRose.spindleRevolutions);
	if (SprintF_Decimal(configRose.spindleRevolutions))
	{
		sprintf(currentValue, "%.5f", configRose.spindleRevolutions);
	}
	else
	{
		noDecimal = (int32_t)configRose.spindleRevolutions;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	fileSD.print("MaxSpeed_Spindle="); //5040
	sprintf(currentValue, "%lu", configRose.maxSpd_Spindle);
	fileSD.println(currentValue);
	fileSD.print("Accel_Spindle="); //5041
	sprintf(currentValue, "%lu", configRose.accel_Spindle);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Spindle="); //42
	sprintf(currentValue, "%lu", configRose.speedPercent_Spindle);
	fileSD.println(currentValue);

	fileSD.println("; Z Axis");
	fileSD.print("MaxSpeed_Z="); //5043
	sprintf(currentValue, "%lu", configRose.maxSpd_Z);
	fileSD.println(currentValue);
	fileSD.print("Accel_Z="); //5044
	sprintf(currentValue, "%lu", configRose.accel_Z);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_Z="); //45
	sprintf(currentValue, "%lu", configRose.speedPercent_Z);
	fileSD.println(currentValue);
	fileSD.print("Amplitude_Z="); //2.687
	//sprintf(currentValue, "%.5f", configRose.amplitude_Radial_Z);
	if (SprintF_Decimal(configRose.amplitude_Z))
	{
		sprintf(currentValue, "%.5f", configRose.amplitude_Z);
	}
	else
	{
		noDecimal = (int32_t)configRose.amplitude_Z;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; X Axis");
	fileSD.print("MaxSpeed_X="); //5046
	sprintf(currentValue, "%lu", configRose.maxSpd_X);
	fileSD.println(currentValue);
	fileSD.print("Accel_X="); //5047
	sprintf(currentValue, "%lu", configRose.accel_X);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_X="); //48
	sprintf(currentValue, "%lu", configRose.speedPercent_X);
	fileSD.println(currentValue);
	fileSD.print("Amplitude_X="); //2.5
	//sprintf(currentValue, "%.5f", configRose.amplitude_Radial_X);
	if (SprintF_Decimal(configRose.amplitude_X))
	{
		sprintf(currentValue, "%.5f", configRose.amplitude_X);
	}
	else
	{
		noDecimal = (int32_t)configRose.amplitude_X;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; M3 Axis");
	fileSD.print("MaxSpeed_M3="); //5048
	sprintf(currentValue, "%lu", configRose.maxSpd_M3);
	fileSD.println(currentValue);
	fileSD.print("Accel_M3="); //5049
	sprintf(currentValue, "%lu", configRose.accel_M3);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M3="); //49
	sprintf(currentValue, "%lu", configRose.speedPercent_M3);
	fileSD.println(currentValue);
	fileSD.print("Amplitude_M3="); //3.5
	//sprintf(currentValue, "%.5f", configRose.amplitude_Radial_M3);
	if (SprintF_Decimal(configRose.amplitude_M3))
	{
		sprintf(currentValue, "%.5f", configRose.amplitude_M3);
	}
	else
	{
		noDecimal = (int32_t)configRose.amplitude_M3;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);
	fileSD.println("; M4 Axis");
	fileSD.print("MaxSpeed_M4="); //5048
	sprintf(currentValue, "%lu", configRose.maxSpd_M4);
	fileSD.println(currentValue);
	fileSD.print("Accel_M4="); //5049
	sprintf(currentValue, "%lu", configRose.accel_M4);
	fileSD.println(currentValue);
	fileSD.print("SpeedPercentage_M4="); //49
	sprintf(currentValue, "%lu", configRose.speedPercent_M4);
	fileSD.println(currentValue);
	fileSD.print("Amplitude_M4="); //3.568
	//sprintf(currentValue, "%.5f", configRose.amplitude_Radial_M4);
	if (SprintF_Decimal(configRose.amplitude_M4))
	{
		sprintf(currentValue, "%.5f", configRose.amplitude_M4);
	}
	else
	{
		noDecimal = (int32_t)configRose.amplitude_M4;
		sprintf(currentValue, "%lu", noDecimal);
	}
	fileSD.println(currentValue);

	//fileSD.println(";");
////}


fileSD.println(";End ini");
fileSD.close();
Serial.println("Settings.ini Complete.");

SerialPrint("vis t3,1");
SerialPrint(nextionEnd);

SerialPrint("bt1.val=0");
SerialPrint(nextionEnd);
}
///////////////////////////////////////////////////////////////////////////////////////////////////////


/// <summary>
/// LoadSettings_PageIndex
/// </summary>
/// <comment>
/// Load ini file settings for Index page
/// </comment>
/// <returns></returns>
void LoadSettings_PageIndex() 
{
	// Index Main
	const char* iniKey = "Index";

	// EEPROM 104
	value0 = (uint8_t)configIndex_Prime.speedPercent_Spindle;
	value8 = (uint8_t)configIndex_Prime.axisId;
	value16 = (uint8_t)configIndex_Prime.indexId;
	value24 = (uint8_t)configSetup.auxillaryPin;

	int eePromAddress_Nextion = 104;
	const char* iniValue = "SpeedPercentage_Spindle";
	float returnVal = ReturnIniValue(iniKey, iniValue);
	configIndex_Prime.speedPercent_Spindle = (int)returnVal;
	value0 = (uint8_t)configIndex_Prime.speedPercent_Spindle;

	iniValue = "AxisId";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configIndex_Prime.indexId = (int)returnVal;
	value8 = (uint8_t)configIndex_Prime.axisId;

	iniValue = "IndexId";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configIndex_Prime.indexId = (int)returnVal;
	value16 = (uint8_t)configIndex_Prime.indexId;

	iniKey = "Preferences";
	iniValue = "Auxillary_Pin";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.auxillaryPin = (int)returnVal;
	value24 = (uint8_t)configSetup.auxillaryPin;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	iniKey = "Index";
	iniValue = "MaxSpeed_Spindle";
	eePromAddress_Nextion = 904;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_Prime.maxSpd_Spindle = (int)returnVal;

	iniValue = "Accel_Spindle";
	eePromAddress_Nextion = 944;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_Prime.accel_Spindle = (int)returnVal;

	iniValue = "Synchro_M3_and_Spindle";
	eePromAddress_Nextion = 156;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_Prime.synchro_M3_Spindle = (int)returnVal;

	iniValue = "Synchro_Percentage";
	eePromAddress_Nextion = 180;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configIndex_Prime.synchro_M3_Percentage = returnVal;

	// Processed in LoadSettings_PageLimits
	//// Axis Speed %
	//// EEPROM 368
	//value0 = configSetup.limit_Min_M4;
	//value8 = configSetup.limit_Max_M4;
	//value16 = configIndex_Prime.speedPercent_Axis_M3; 
	//value24 = configIndex_Prime.speedPercent_Axis_M4; 

	//iniValue = "SpeedPercentage_M3";
	//eePromAddress_Nextion = 368;
	//returnVal = SetIniValueCombined(iniKey, iniValue, eePromAddress_Nextion, 16, value0, value8, value16, value24);
	//configIndex_Prime.speedPercent_Axis_M3 = (int)returnVal;
	//value16 = configIndex_Prime.speedPercent_Axis_M3;

	//iniValue = "SpeedPercentage_M4";
	//eePromAddress_Nextion = 368;
	//returnVal = SetIniValueCombined(iniKey, iniValue, eePromAddress_Nextion, 24, value0, value8, value16, value24);
	//configIndex_Prime.speedPercent_Axis_M4 = (int)returnVal;

	iniValue = "Accel_M3";
	eePromAddress_Nextion = 956;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_Prime.accel_M3 = (int)returnVal;

	iniValue = "MaxSpeed_M3";
	eePromAddress_Nextion = 804;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_Prime.maxSpd_M3 = (int)returnVal;

	iniValue = "Accel_M4";
	eePromAddress_Nextion = 984;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_Prime.accel_M4 = (int)returnVal;

	iniValue = "MaxSpeed_M4";
	eePromAddress_Nextion = 792;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_Prime.maxSpd_M4 = (int)returnVal;

	// Index 1
	iniValue = "DivisionsOrDegrees_1";
	eePromAddress_Nextion = 192;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_1.degreeOrDivision = (int)returnVal;

	iniValue = "FixedOrFile_1";
	eePromAddress_Nextion = 572;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_1.fileOrFixed = (int)returnVal;

	iniValue = "Size_1";
	eePromAddress_Nextion = 352;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	IndexSize(returnVal, ID_INDEX_1);
#ifdef DEBUG
	Serial.print("returnVal:  ");
	Serial.println(returnVal);
	Serial.print("configIndex_1.sizeInSteps: ");
	Serial.println(configIndex_1.sizeInSteps);

	Serial.print("configIndex_1.sizeInUnits: ");
	Serial.println(configIndex_1.sizeInUnits);
#endif // DEBUG
	// Index 2
	iniValue = "DivisionsOrDegrees_2";
	eePromAddress_Nextion = 160;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_2.degreeOrDivision = (int)returnVal;

	iniValue = "FixedOrFile_2";
	eePromAddress_Nextion = 708;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_2.fileOrFixed = (int)returnVal;

	iniValue = "Size_2";
	eePromAddress_Nextion = 360;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	IndexSize(returnVal, ID_INDEX_2);
#ifdef DEBUG
	Serial.print("returnVal:  ");
	Serial.println(returnVal);
	Serial.print("configIndex_2.sizeInSteps: ");
	Serial.println(configIndex_2.sizeInSteps);
	
	Serial.print("configIndex_2.sizeInUnits: ");
	Serial.println(configIndex_2.sizeInUnits);
#endif // DEBUG
	// Index 3
	iniValue = "DivisionsOrDegrees_3";
	eePromAddress_Nextion = 152;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_3.degreeOrDivision = (int)returnVal;

	iniValue = "FixedOrFile_3";
	eePromAddress_Nextion = 592;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_3.fileOrFixed = (int)returnVal;

	iniValue = "Size_3";
	eePromAddress_Nextion = 580;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	IndexSize(returnVal, ID_INDEX_3);

	// Index 4
	iniValue = "DivisionsOrDegrees_4";
	eePromAddress_Nextion = 428;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_4.degreeOrDivision = (int)returnVal;

	iniValue = "FixedOrFile_4";
	eePromAddress_Nextion = 588;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_4.fileOrFixed = (int)returnVal;

	iniValue = "Size_4";
	eePromAddress_Nextion = 672;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	IndexSize(returnVal, ID_INDEX_4);

	// Index 5
	iniValue = "DivisionsOrDegrees_5";
	eePromAddress_Nextion = 440;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_5.degreeOrDivision = (int)returnVal;

	iniValue = "FixedOrFile_5";
	eePromAddress_Nextion = 536;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configIndex_5.fileOrFixed = (int)returnVal;

	iniValue = "Size_5";
	eePromAddress_Nextion = 680;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	IndexSize(returnVal, ID_INDEX_5);

	EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
	EEPROM.put(eePromAddress_Ind_1, configIndex_1);
	EEPROM.put(eePromAddress_Ind_2, configIndex_2);
	EEPROM.put(eePromAddress_Ind_3, configIndex_3);
	EEPROM.put(eePromAddress_Ind_4, configIndex_4);
	EEPROM.put(eePromAddress_Ind_5, configIndex_5);
	EEPROM.put(eePromAddress_Setup, configSetup);
}

/// <summary>
/// LoadSettings_PageRose
/// </summary>
/// <comment>
/// Load ini file settings for Geo page
/// </comment>
/// <returns></returns>
void LoadSettings_PageRose() 
{
	const char* iniKey = "Rose";	
// EEPROM 100
	value0 = (uint8_t)configRose.speedPercent_Spindle;
	value8 = (uint8_t)configRose.axisId;
	value16 = 0;
	value24 = 0;

	int eePromAddress_Nextion = 100;
	const char* iniValue = "SpeedPercentage_Spindle";
	float returnVal = ReturnIniValue(iniKey, iniValue);
	configRose.speedPercent_Spindle = (int)returnVal;
	value0 = (uint8_t)configRose.speedPercent_Spindle;

	iniValue = "AxisId";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configRose.axisId = (int)returnVal;
	value8 = (uint8_t)configRose.axisId;
	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	iniValue = "Rose_n";
	eePromAddress_Nextion = 644;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRose.n = returnVal;

	iniValue = "Rose_d";
	eePromAddress_Nextion = 468;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRose.d = returnVal;

	////iniValue = "RadialOrAxial";
	////eePromAddress_Nextion = 240;
	////returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	////configRose.radial_Axial = (int)returnVal;

	iniValue = "SpindleRevolutions";
	eePromAddress_Nextion = 600;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRose.spindleRevolutions = returnVal;

	iniValue = "MaxSpeed_Spindle";
	eePromAddress_Nextion = 828;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.maxSpd_Spindle = (int)returnVal;

	iniValue = "Accel_Spindle";
	eePromAddress_Nextion = 832;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.accel_Spindle = (int)returnVal;



	// Axis Speed %
    // EEPROM 52
	value0 = (uint8_t)configRose.speedPercent_Z;
	value8 = (uint8_t)configRose.speedPercent_X;
	value16 = (uint8_t)configRose.speedPercent_M3;
	value24 = (uint8_t)configRose.speedPercent_M4;

	eePromAddress_Nextion = 52;
	iniValue = "SpeedPercentage_Z";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configRose.speedPercent_Z = (int)returnVal;
	value0 = (uint8_t)configRose.speedPercent_Z;

	iniValue = "SpeedPercentage_X";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configRose.speedPercent_X = (int)returnVal;
	value8 = (uint8_t)configRose.speedPercent_X;

	iniValue = "SpeedPercentage_M3";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configRose.speedPercent_M3 = (int)returnVal;
	value16 = (uint8_t)configRose.speedPercent_M3;

	iniValue = "SpeedPercentage_M4";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configRose.speedPercent_M4 = (int)returnVal;
	value24 = (uint8_t)configRose.speedPercent_M4;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	// Z axis
	iniValue = "MaxSpeed_Z";
	eePromAddress_Nextion = 880;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.maxSpd_Z = (int)returnVal;

	iniValue = "Accel_Z";
	eePromAddress_Nextion = 948;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.accel_Z = (int)returnVal;

	iniValue = "Amplitude_Z";
	eePromAddress_Nextion = 276;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRose.amplitude_Z = returnVal;
	MilliDelay(30);

	//iniValue = "AxialAmplitude_Z";
	//eePromAddress_Nextion = 292;
	//returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	//configRose.amplitude_Axial_Z = returnVal;

	// X axis
	iniValue = "MaxSpeed_X";
	eePromAddress_Nextion = 876;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.maxSpd_X = (int)returnVal;

	iniValue = "Accel_X";
	eePromAddress_Nextion = 868;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.accel_X = (int)returnVal;

	iniValue = "Amplitude_X";
	eePromAddress_Nextion = 284;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRose.amplitude_X = returnVal;

	//iniValue = "AxialAmplitude_X";
	//eePromAddress_Nextion = 224;
	//returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	//configRose.amplitude_Axial_X = returnVal;

	// M3 axis
	iniValue = "MaxSpeed_M3";
	eePromAddress_Nextion = 824;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.maxSpd_M3 = (int)returnVal;

	iniValue = "Accel_M3";
	eePromAddress_Nextion = 820;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.accel_M3 = (int)returnVal;

	iniValue = "Amplitude_M3";
	eePromAddress_Nextion = 520;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRose.amplitude_M3 = returnVal;

	//iniValue = "AxialAmplitude_M3";
	//eePromAddress_Nextion = 528;
	//returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	//configRose.amplitude_Axial_M3 = returnVal;

	// M4 axis
	iniValue = "MaxSpeed_M4";
	eePromAddress_Nextion = 900;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.maxSpd_M4 = (int)returnVal;

	iniValue = "Accel_M4";
	eePromAddress_Nextion = 844;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRose.accel_M4 = (int)returnVal;

	iniValue = "Amplitude_M4";
	eePromAddress_Nextion = 68;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRose.amplitude_M4 = returnVal;

	//iniValue = "AxialAmplitude_M4";
	//eePromAddress_Nextion = 60;
	//returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	//configRose.amplitude_Axial_M4 = returnVal;

	EEPROM.put(eePromAddress_Rose, configRose);
}

/// <summary>
/// LoadSettings_PageMove
/// </summary>
/// <comment>
/// Load ini file settings for Move page
/// </comment>
/// <returns></returns>
void LoadSettings_PageMove()
{
	const char* iniKey = "Move";

	// Speed %
	// EEPROM 348
	value0 = (uint8_t)configMove.speedPercent_Z;
	value8 = (uint8_t)configMove.speedPercent_X;
	value16 = (uint8_t)configMove.speedPercent_M3;
	value24 = (uint8_t)configMove.speedPercent_M4;

	const char* iniValue = "SpeedPercentage_Z"; // 0
	int eePromAddress_Nextion = 348;
	float returnVal = (uint8_t)ReturnIniValue(iniKey, iniValue);
	configMove.speedPercent_Z = returnVal;
	value0 = configMove.speedPercent_Z;

	iniValue = "SpeedPercentage_X"; // 8
	eePromAddress_Nextion = 348;
	returnVal = (uint8_t)ReturnIniValue(iniKey, iniValue);
	configMove.speedPercent_X = returnVal;
	value8 = configMove.speedPercent_X;

	iniValue = "SpeedPercentage_M3";  // 16
	eePromAddress_Nextion = 348;
	returnVal = (uint8_t)ReturnIniValue(iniKey, iniValue);
	configMove.speedPercent_M3 = returnVal;
	value16 = configMove.speedPercent_M3;

	iniValue = "SpeedPercentage_M4"; // 24
	eePromAddress_Nextion = 348;
	returnVal = (uint8_t)ReturnIniValue(iniKey, iniValue);
	configMove.speedPercent_M4 = returnVal;
	value24 = configMove.speedPercent_M4;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	// Z axis
	iniValue = "MaxSpeed_Z";
	eePromAddress_Nextion = 968;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMove.maxSpd_Z = (uint32_t)returnVal;

	iniValue = "Accel_Z";
	eePromAddress_Nextion = 988;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMove.accel_Z = (uint32_t)returnVal;

	iniValue = "Distance_Z1";
	eePromAddress_Nextion = 168;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMove.distance_MoveZ1 = returnVal;

	iniValue = "Distance_Z2";
	eePromAddress_Nextion = 396;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMove.distance_MoveZ2 = returnVal;

	// X axis
	iniValue = "MaxSpeed_X";
	eePromAddress_Nextion = 1000;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMove.maxSpd_X = (int)returnVal;

	iniValue = "Accel_X";
	eePromAddress_Nextion = 1012;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMove.accel_X = (int)returnVal;

	iniValue = "Distance_X1";
	eePromAddress_Nextion = 340;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMove.distance_MoveX1 = returnVal;

	iniValue = "Distance_X2";
	eePromAddress_Nextion = 316;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMove.distance_MoveX2 = returnVal;

	// M3 axis
	iniValue = "MaxSpeed_M3";
	eePromAddress_Nextion = 888;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMove.maxSpd_M3 = (int)returnVal;

	iniValue = "Accel_M3";
	eePromAddress_Nextion = 892;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMove.accel_M3 = (int)returnVal;

	iniValue = "Distance_M3-1";
	eePromAddress_Nextion = 332;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMove.distance_MoveM3_1 = returnVal;
	EEPROM.put(eePromAddress_Mov, configMove);

	iniValue = "Distance_M3-2";
	eePromAddress_Nextion = 500;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMove.distance_MoveM3_2 = returnVal;

	// M4 axis
	iniValue = "MaxSpeed_M4";
	eePromAddress_Nextion = 840;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMove.maxSpd_M4 = (int)returnVal;

	iniValue = "Accel_M4";
	eePromAddress_Nextion = 884;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMove.accel_M4 = (int)returnVal;

	iniValue = "Distance_M4-1";
	eePromAddress_Nextion = 12;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMove.distance_MoveM4_1 = returnVal;
	EEPROM.put(eePromAddress_Mov, configMove);

	iniValue = "Distance_M4-2";
	eePromAddress_Nextion = 36;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMove.distance_MoveM4_2 = returnVal;

	EEPROM.put(eePromAddress_Mov, configMove);
}

/// <summary>
/// LoadSettings_PageGrk
/// </summary>
/// <comment>
/// Load ini file settings for Grk page
/// </comment>
/// <returns></returns>
void LoadSettings_PageGrk()
{
	// Greek Key Main
	const char* iniKey = "GreekKey";

	const char* iniValue = "PatternsPer360";
	uint32_t eePromAddress_Nextion = 372;
	float returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configGreekKey.countPatternPer360_Pattern = returnVal;

	iniValue = "PatternCount";
	eePromAddress_Nextion = 496;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configGreekKey.patternCount_Pattern = (int)returnVal;

	iniValue = "SegmentLength";
	eePromAddress_Nextion = 620;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configGreekKey.segmentLength_Pattern = returnVal;

	EEPROM.put(eePromAddress_Grk, configGreekKey);
}

void LoadSettings_PageProgram()
{
	// Greek Key Main
	const char* iniKey = "Program";

	int eePromAddress_Nextion = 436;
	const char* iniValue = "SegmentsOrActual"; // 0
	float returnVal = (uint8_t)ReturnIniValue(iniKey, iniValue);
	configGreekKey.segmentOrActual = returnVal;
	value0 = configGreekKey.segmentOrActual;

	iniKey = "GreekKey";
	iniValue = "PatternType"; // 8
	returnVal = ReturnIniValue(iniKey, iniValue);
	configGreekKey.patternId = (uint8_t)returnVal;
	value8 = configGreekKey.patternId;

	iniKey = "Recip";
	iniValue = "Style"; // 16
	eePromAddress_Nextion = 436;
	returnVal = (uint8_t)ReturnIniValue(iniKey, iniValue);
	configRec.style = returnVal;
	value16 = configRec.style;

	iniKey = "Move";
	iniValue = "AxisId"; // 24
	eePromAddress_Nextion = 436;
	returnVal = (uint8_t)ReturnIniValue(iniKey, iniValue);
	configMove.axisId = returnVal;
	value24 = configMove.axisId;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	iniKey = "Program";
	iniValue = "SegmentLength";
	eePromAddress_Nextion = 300;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configGreekKey.segmentLength_File = returnVal;

	iniValue = "PatternsPer360";
	eePromAddress_Nextion = 636;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configGreekKey.countPatternPer360_File = returnVal;

	iniValue = "PatternCount";
	eePromAddress_Nextion = 32;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configGreekKey.patternCount_File = (int)returnVal;

	EEPROM.put(eePromAddress_Mov, configMove);
	EEPROM.put(eePromAddress_Rec, configRec);
	EEPROM.put(eePromAddress_Grk, configGreekKey);
}


/// <summary>
/// LoadSettings_PageRec
/// </summary>
/// <comment>
/// Load ini file settings for Rec page
/// </comment>
/// <returns></returns>
void LoadSettings_PageRec()
{
	const char* iniKey = "Recip";

	const char* iniValue = "Radial_Waves";
	int eePromAddress_Nextion = 556;
	float returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRec.waves_Radial = (int)returnVal;

	iniValue = "Radial_Spindle_Degrees"; // Radial Degrees
	eePromAddress_Nextion = 308;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRec.degrees_Radial_Spindle = returnVal;

	iniValue = "Sine_Segments"; // Sine Segments per wave
	eePromAddress_Nextion = 432;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRec.sine_SegmentsPerWave = (int)returnVal;

	iniValue = "Sine_Phase_Start"; // Sine Segments per wave
	eePromAddress_Nextion = 508;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRec.sine_PhaseStartDegrees = (int)returnVal;

	iniValue = "Radial_Axis_Amplitude";
	eePromAddress_Nextion = 232;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRec.amplitude_Radial_Axis = returnVal;

	iniValue = "Axial_Waves";
	eePromAddress_Nextion = 740;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configRec.waves_Axial = (int)returnVal;

	iniValue = "Axial_Spindle_Amplitude";
	eePromAddress_Nextion = 744;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRec.amplitude_Axial_Spindle = returnVal;

	iniValue = "Axial_Axis_Distance";
	eePromAddress_Nextion = 324;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRec.distance_Axial_Axis = returnVal;

	iniValue = "RetroAxisDistance";
	eePromAddress_Nextion = 608;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRec.retro_AxisChange = returnVal;

	iniValue = "RetroSpindleDistance";
	eePromAddress_Nextion = 704;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configRec.retro_SpindleChange = returnVal;

	// See LoadSettings_PagePreferences
	//iniValue = "MinusLastSegment";
	//eePromAddress_Nextion = 176;
	//returnVal = ReturnIniValue(iniKey, iniValue);
	//configRec.minusLast = (int32_t)returnVal;
	//value24 = (int8_t)configRec.minusLast;

	EEPROM.put(eePromAddress_Rec, configRec);
}

/// <summary>
/// LoadSettings_PageMulti
/// </summary>
/// <comment>
/// Load ini file settings for Multi page
/// </comment>
/// <returns></returns>
void LoadSettings_PageMulti()
{
	const char* iniKey = "MultiSync";

	// EEPROM 88
	int eePromAddress_Nextion = 88;

	const char* iniValue = "SpeedPercentage_Spindle"; // pageMulti
	float returnVal = ReturnIniValue(iniKey, iniValue);
	configMulti.speedPercent_Spindle = (int)returnVal;
	value0 = (uint8_t)configMulti.speedPercent_Spindle;

	iniValue = "AxisId";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configMulti.axisId = (int)returnVal;
	value8 = (uint8_t)configMulti.axisId;
	value16 = 0;

	// Page Sync
	iniKey = "Sync";
	iniValue = "Revolutions_or_Degrees";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSync.spindle_RevolutionsOrDegrees = (int)returnVal;
	value24 = (uint8_t)configSync.spindle_RevolutionsOrDegrees;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	iniKey = "MultiSync";

	// EEPROM 76
	iniValue = "SpeedPercentage_Z";
	eePromAddress_Nextion = 76;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configMulti.speedPercent_Z = (int)returnVal;
	value0 = (uint8_t)configMulti.speedPercent_Z;

	iniValue = "SpeedPercentage_X";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configMulti.speedPercent_X = (int)returnVal;
	value8 = (uint8_t)configMulti.speedPercent_X;

	iniValue = "SpeedPercentage_M3";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configMulti.speedPercent_M3 = (int)returnVal;
	value16 = (uint8_t)configMulti.speedPercent_M3;

	iniValue = "SpeedPercentage_M4";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configMulti.speedPercent_M4 = (int)returnVal;
	value24 = (uint8_t)configMulti.speedPercent_M4;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	// MaxSpeed
	iniValue = "MaxSpeed_Spindle";
	eePromAddress_Nextion = 928;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.maxSpd_Spindle = (int)returnVal;

	iniValue = "MaxSpeed_Z";
	eePromAddress_Nextion = 852;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.maxSpd_Z = (int)returnVal;

	iniValue = "MaxSpeed_X";
	eePromAddress_Nextion = 848;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.maxSpd_X = (int)returnVal;

	iniValue = "MaxSpeed_M3";
	eePromAddress_Nextion = 864;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.maxSpd_M3 = (int)returnVal;

	iniValue = "MaxSpeed_M4";
	eePromAddress_Nextion = 836;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.maxSpd_M4 = (int)returnVal;

	// Accel
	iniValue = "Accel_Spindle";
	eePromAddress_Nextion = 940;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.accel_Spindle = (int)returnVal;

	iniValue = "Accel_Z";
	eePromAddress_Nextion = 768;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.accel_Z = (int)returnVal;

	iniValue = "Accel_X";
	eePromAddress_Nextion = 908;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.accel_X = (int)returnVal;

	iniValue = "Accel_M3";
	eePromAddress_Nextion = 932;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.accel_M3 = (int)returnVal;

	iniValue = "Accel_M4";
	eePromAddress_Nextion = 924;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.accel_M4 = (int)returnVal;

	// TargetDistance
	iniValue = "TargetDistance_Spindle";
	eePromAddress_Nextion = 388;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMulti.targetDistance_Spindle = returnVal;

	iniValue = "TargetDistance_Z";
	eePromAddress_Nextion = 652;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMulti.targetDistance_Z = returnVal;

	iniValue = "TargetDistance_X";
	eePromAddress_Nextion = 140;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMulti.targetDistance_X = returnVal;

	iniValue = "TargetDistance_M3";
	eePromAddress_Nextion = 244;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMulti.targetDistance_M3 = returnVal;

	iniValue = "TargetDistance_M4";
	eePromAddress_Nextion = 256;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMulti.targetDistance_M4 = returnVal;

	// Direction
	iniValue = "Direction_Spindle";
	eePromAddress_Nextion = 712;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	if (returnVal == 3)
	{
		configMulti.direction_Spindle = (- 1);
	}
	else
	{
		configMulti.direction_Spindle = (1);
	}

	iniValue = "Direction_Z";
	eePromAddress_Nextion = 716;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	if (returnVal == 3)
	{
		configMulti.direction_Z = (-1);
	}
	else
	{
		configMulti.direction_Z = (1);
	}

	iniValue = "Direction_X";
	eePromAddress_Nextion = 720;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	if (returnVal == 3)
	{
		configMulti.direction_X = (-1);
	}
	else
	{
		configMulti.direction_X = (1);
	}

	iniValue = "Direction_M3";
	eePromAddress_Nextion = 724;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	if (returnVal == 3)
	{
		configMulti.direction_M3 = (-1);
	}
	else
	{
		configMulti.direction_M3 = (1);
	}

	iniValue = "Direction_M4";
	eePromAddress_Nextion = 728;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	if (returnVal == 3)
	{
		configMulti.direction_M4 = (-1);
	}
	else
	{
		configMulti.direction_M4 = (1);
	}

	// Waves

	Serial.print("----------------------------------configMulti.waves_Spindle");
	Serial.println(configMulti.waves_Spindle);
	iniValue = "Waves_Spindle";
	eePromAddress_Nextion = 148;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.waves_Spindle = returnVal;

	iniValue = "Waves_Z";
	eePromAddress_Nextion = 44;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.waves_Z = returnVal;

	iniValue = "Waves_X";
	eePromAddress_Nextion = 56;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.waves_X = returnVal;

	iniValue = "Waves_M3";
	eePromAddress_Nextion = 84;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.waves_M3 = returnVal;

	iniValue = "Waves_M4";
	eePromAddress_Nextion = 108;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.waves_M4 = returnVal;

	// Checked
	iniValue = "Checked_Spindle";
	eePromAddress_Nextion = 420;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.checked_Spindle = returnVal;

	iniValue = "Checked_Z";
	eePromAddress_Nextion = 208;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.checked_Z = returnVal;

	iniValue = "Checked_X";
	eePromAddress_Nextion = 164;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.checked_X = returnVal;

	iniValue = "Checked_M3";
	eePromAddress_Nextion = 212;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.checked_M3 = returnVal;

	iniValue = "Checked_M4";
	eePromAddress_Nextion = 376;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMulti.checked_M4 = returnVal;

	EEPROM.put(eePromAddress_Multi, configMulti);
}

/// <summary>
/// LoadSettings_PageMain
/// </summary>
/// <comment>
/// Load ini file settings for Main page
/// </comment>
/// <returns></returns>
void LoadSettings_PageMain()
{
	//const char* nextionEnd = "\xFF\xFF\xFF";
	value0 = (uint8_t)configMain.speedPercent_Spindle;
	value8 = (uint8_t)configMain.axisId;
	value16 = (uint8_t)configSetup.vendorId;
	value24 =(uint8_t) motorCount;

	const char* iniKey = "Main";
	int eePromAddress_Nextion = 0;

	const char* iniValue = "SpeedPercentage_Spindle"; // (0)
	float returnVal = ReturnIniValue(iniKey, iniValue);//, eePromAddress_Nextion, false);
	configMain.speedPercent_Spindle = (int)returnVal;
	value0 = (uint8_t)returnVal;

	iniValue = "AxisId"; // (8)
	returnVal = ReturnIniValue(iniKey, iniValue);// , eePromAddress_Nextion, false);
	configMain.axisId = (int)returnVal;
	value8 = (uint8_t)returnVal;

	iniKey = "Preferences";
	// Show Vendor Splashscreen
	iniValue = "VendorId";// (16)
	returnVal = ReturnIniValue(iniKey, iniValue);//, eePromAddress_Nextion, false);
	configSetup.vendorId = (int)returnVal;
	value16 = (uint8_t)returnVal;

	////MilliDelay(15);
	////iniValue = "MotorCount";// (24)
	////returnVal = ReturnIniValue(iniKey, iniValue);//, eePromAddress_Nextion, false);
	////configSetup.motorCount = (int)returnVal;
	////value24 = (uint8_t)returnVal;


	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);
	MilliDelay(15);

	////SerialPrint("pageSplash.vMotorCount.val=");
	////SerialPrint(configSetup.motorCount);
	////SerialPrint(nextionEnd);

	iniKey = "Main";
	eePromAddress_Nextion = 872;
	iniValue = "MaxSpeed_Spindle";
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.maxSpd_Spindle = (int)returnVal;

	iniValue = "Accel_Spindle";
	eePromAddress_Nextion = 912;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.accel_Spindle = (int)returnVal;

	value0 = configMain.speedPercent_Z;
	value8 = configMain.speedPercent_X;
	value16 = configMain.speedPercent_M3;
	value24 = configMain.speedPercent_M4;
	eePromAddress_Nextion = 8;

	iniValue = "SpeedPercentage_Z"; // 0
	returnVal = ReturnIniValue(iniKey, iniValue);
	configMain.speedPercent_Z = (int)returnVal;
	value0 = (uint8_t)configMain.speedPercent_Z;

	iniValue = "SpeedPercentage_X"; // 8
	returnVal = ReturnIniValue(iniKey, iniValue);
	configMain.speedPercent_X = (int)returnVal;
	value8 = (uint8_t)configMain.speedPercent_X;

	iniValue = "SpeedPercentage_M3"; // 16
	returnVal = ReturnIniValue(iniKey, iniValue);
	configMain.speedPercent_M3 = (int)returnVal;
	value16 = (uint8_t)configMain.speedPercent_M3;

	iniValue = "SpeedPercentage_M4"; // 24
	returnVal = ReturnIniValue(iniKey, iniValue);
	configMain.speedPercent_M4 = (int)returnVal;
	value24 = (uint8_t)configMain.speedPercent_M4;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	//// Pack data and send to Nextion
	//packedValue = (uint8_t)configMain.speedPercent_Axis_M4 << 24 | (uint8_t)configMain.speedPercent_Axis_M3 << 16 | (uint8_t)configMain.speedPercent_Axis_X << 8 | (uint8_t)configMain.speedPercent_Axis_Z;

	iniValue = "MaxSpeed_Z";
	eePromAddress_Nextion = 952;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.maxSpd_Z = (int)returnVal;

	iniValue = "Accel_Z";
	eePromAddress_Nextion = 972;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.accel_Z = (int)returnVal;

	iniValue = "MaxSpeed_X";
	eePromAddress_Nextion = 992;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.maxSpd_X = (int)returnVal;

	iniValue = "Accel_X";
	eePromAddress_Nextion = 1004;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.accel_X = (int)returnVal;

	iniValue = "MaxSpeed_M3";
	eePromAddress_Nextion = 1016;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.maxSpd_M3 = (int)returnVal;

	iniValue = "Accel_M3";
	eePromAddress_Nextion = 1020;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.accel_M3 = (int)returnVal;

	iniValue = "MaxSpeed_M4";
	eePromAddress_Nextion = 916;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.maxSpd_M4 = (int)returnVal;

	iniValue = "Accel_M4";
	eePromAddress_Nextion = 920;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.accel_M4 = (int)returnVal;

	EEPROM.put(eePromAddress_Main, configMain);
	EEPROM.put(eePromAddress_Setup, configSetup);
}

/// <summary>
/// LoadSettings_PageSync
/// </summary>
/// <comment>
/// Load ini file settings for Sync page
/// </comment>
/// <returns></returns>
void LoadSettings_Shared()
{
	const char* iniKey = "Shared";// 0
	value0 = (uint8_t)configSync.speedPercent_Spindle;
	value8 = (uint8_t)configSync.axisId;
	value16 = (uint8_t)configRec.radial_Axial;
	value24 = (uint8_t)configSync.helixType;

	int eePromAddress_Nextion = 20;

	const char* iniValue = "SpeedPercentage_Spindle"; // 0
	float returnVal = ReturnIniValue(iniKey, iniValue);
	configSync.speedPercent_Spindle = (int)returnVal;
	configGreekKey.speedPercent_Spindle = (int)returnVal;
	configRec.speedPercent_Spindle = (int)returnVal;
	value0 = (uint8_t)configSync.speedPercent_Spindle;

	iniValue = "AxisId";  // 8
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSync.axisId = (int32_t)returnVal;
	configGreekKey.axisId = (int32_t)returnVal;
	configRec.axisId = (int32_t)returnVal;
	value8 = (uint8_t)configSync.axisId;

	iniValue = "Radial_Axial"; // 16
	returnVal = ReturnIniValue(iniKey, iniValue);
	configRec.radial_Axial = (uint32_t)returnVal;
	configGreekKey.radialOrAxial_Pattern = (uint32_t)returnVal;
	configGreekKey.radialOrAxial_File = (uint32_t)returnVal;
	value16 = (uint8_t)configRec.radial_Axial;

	iniKey = "Sync";  // 24
	iniValue = "HelixType"; //Helix Type
	eePromAddress_Nextion = 20;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSync.helixType = (int)returnVal;
	value24 = (uint8_t)configSync.helixType;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	iniKey = "Shared";// 0
	iniValue = "MaxSpeed_Spindle";
	eePromAddress_Nextion = 896;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.maxSpd_Spindle = (int)returnVal;
	configGreekKey.maxSpd_Spindle = (int)returnVal;
	configRec.maxSpd_Spindle = (int)returnVal;

	iniValue = "Accel_Spindle";
	eePromAddress_Nextion = 936;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.accel_Spindle = (int)returnVal;
	configGreekKey.accel_Spindle = (int)returnVal;
	configRec.accel_Spindle = (int)returnVal;

	// Axis Speed %
    // EEPROM 48
	value0 = (uint8_t)configSync.speedPercent_Z;
	value8 = (uint8_t)configSync.speedPercent_X;
	value16 = (uint8_t)configSync.speedPercent_M3;
	value24 = (uint8_t)configSync.speedPercent_M4;
	eePromAddress_Nextion = 48;

	iniValue = "SpeedPercentage_Z";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSync.speedPercent_Z = (int)returnVal;
	configGreekKey.speedPercent_Z = (int)returnVal;
	configRec.speedPercent_Z = (int)returnVal;
	value0 = (uint8_t)configSync.speedPercent_Z;

	iniValue = "SpeedPercentage_X";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSync.speedPercent_X = (int)returnVal;
	configGreekKey.speedPercent_X = (int)returnVal;
	configRec.speedPercent_X = (int)returnVal;
	value8 = (uint8_t)configSync.speedPercent_X;

	iniValue = "SpeedPercentage_M3";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSync.speedPercent_M3 = (int)returnVal;
	configGreekKey.speedPercent_M3 = (int)returnVal;
	configRec.speedPercent_M3 = (int)returnVal;
	value16 = (uint8_t)configSync.speedPercent_M3;

	iniValue = "SpeedPercentage_M4";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSync.speedPercent_M4 = (int)returnVal;
	configGreekKey.speedPercent_M4 = (int)returnVal;
	configRec.speedPercent_M4 = (int)returnVal;
	value24 = (uint8_t)returnVal;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	iniValue = "MaxSpeed_Z";
	eePromAddress_Nextion = 996;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.maxSpd_Z = (int)returnVal;
	configGreekKey.maxSpd_Z = (int)returnVal;
	configRec.maxSpd_Z = (int)returnVal;

	iniValue = "Accel_Z";
	eePromAddress_Nextion = 1008;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.accel_Z = (int)returnVal;
	configGreekKey.accel_Z = (int)returnVal;
	configRec.accel_Z = (int)returnVal;

	iniValue = "MaxSpeed_X";
	eePromAddress_Nextion = 960;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.maxSpd_X = (int)returnVal;
	configGreekKey.maxSpd_X = (int)returnVal;
	configRec.maxSpd_X = (int)returnVal;

	iniValue = "Accel_X";
	eePromAddress_Nextion = 980;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.accel_X = (int)returnVal;
	configGreekKey.accel_X = (int)returnVal;
	configRec.accel_X = (int)returnVal;

	iniValue = "MaxSpeed_M3";
	eePromAddress_Nextion = 796;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.maxSpd_M3 = (int)returnVal;
	configGreekKey.maxSpd_M3 = (int)returnVal;
	configRec.maxSpd_M3 = (int)returnVal;

	iniValue = "Accel_M3";
	eePromAddress_Nextion = 800;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.accel_M3 = (int)returnVal;
	configGreekKey.accel_M3 = (int)returnVal;
	configRec.accel_M3 = (int)returnVal;

	iniValue = "MaxSpeed_M4";
	eePromAddress_Nextion = 964;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.maxSpd_M4 = (int)returnVal;
	configGreekKey.maxSpd_M4 = (int)returnVal;
	configRec.maxSpd_M4 = (int)returnVal;

	iniValue = "Accel_M4";
	eePromAddress_Nextion = 976;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSync.accel_M4 = (int)returnVal;
	configGreekKey.accel_M4 = (int)returnVal;
	configRec.accel_M4 = (int)returnVal;

	iniValue = "Synchro_M3_and_Spindle";
	eePromAddress_Nextion = 4;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configMain.synchro_M3_Spindle = (int)returnVal;

	iniValue = "Synchro_Percentage";
	eePromAddress_Nextion = 24;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configMain.synchro_M3_Percentage = returnVal;

	EEPROM.put(eePromAddress_Main, configMain);
	EEPROM.put(eePromAddress_Sync, configSync);
	EEPROM.put(eePromAddress_Rec, configRec);
	EEPROM.put(eePromAddress_Grk, configGreekKey);
}

/// <summary>
/// LoadSettings_PageSync
/// </summary>
/// <comment>
/// Load ini file settings for Sync page
/// </comment>
/// <returns></returns>
void LoadSettings_PageSync()
{
	const char* iniKey = "Sync";

	const char* iniValue = "StartPitch";
	int eePromAddress_Nextion = 696;
	float returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSync.startPitch = returnVal;

	iniValue = "EndPitch";
	eePromAddress_Nextion = 476;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSync.endPitch = returnVal;

	iniValue = "Revolutions";
	eePromAddress_Nextion = 612;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSync.revolutions_Spindle = returnVal;

	iniValue = "Distance"; 
	eePromAddress_Nextion = 628;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSync.distance = returnVal;

	// See page Multisync
	//iniValue = "Revolutions_or_Degrees=";
	// 
	// See page Shared
	//iniValue = "HelixType"; //Helix Type




	EEPROM.put(eePromAddress_Sync, configSync);
}

/// <summary>
/// LoadSettings_PagePreferences
/// </summary>
/// <comment>
/// Load ini file settings for Preferences pages
/// </comment>
/// <returns></returns>
void LoadSettings_PagePreferences()
{
	const char* iniKey = "Preferences";

	// EEPROM 460
	const char* iniValue = "Polarity_M4";
	int eePromAddress_Nextion = 460;
	float returnVal = ReturnIniValue(iniKey, iniValue);
	returnVal >= 1 ? (configSetup.polarity_M4 = true) : (configSetup.polarity_M4 = false);
	value24 = (uint8_t)returnVal;

	iniValue = "Polarity_Spindle";
	eePromAddress_Nextion = 460;
	returnVal = ReturnIniValue(iniKey, iniValue);
	returnVal >= 1 ? (configSetup.polarity_Spindle = true) : (configSetup.polarity_Spindle = false);
	value16 = (uint8_t)returnVal;

	iniValue = "RadialOrLineal_M4";
	eePromAddress_Nextion = 460;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.radialOrLinear_M4 = returnVal;
	value8 = (uint8_t)configSetup.radialOrLinear_M4;


	iniValue = "Polarity_Z";
	eePromAddress_Nextion = 460;
	returnVal = ReturnIniValue(iniKey, iniValue);
	returnVal >= 1 ? (configSetup.polarity_Z = true) : (configSetup.polarity_Z = false);
	value0 = (uint8_t)returnVal;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	// EEPROM 176
	iniValue = "Polarity_AltX";
	eePromAddress_Nextion = 176;
	returnVal = ReturnIniValue(iniKey, iniValue);
	returnVal >= 1 ? (configSetup.polarity_XAlt = true) : (configSetup.polarity_XAlt = false);
	value0 = (uint8_t)configSetup.polarity_XAlt;

	iniKey = "Rose";
	iniValue = "AxisId";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configRose.axisId = (int)returnVal;
	value8 = (uint8_t)configRose.axisId;

	iniKey = "Preferences";
	iniValue = "Polarity_X";
	eePromAddress_Nextion = 176;
	returnVal = ReturnIniValue(iniKey, iniValue);
	returnVal >= 1 ? (configSetup.polarity_X = true) : (configSetup.polarity_X = false);
	value16 = (uint8_t)configSetup.polarity_X;

	iniKey = "Recip";
	iniValue = "NoLastLeg";
	eePromAddress_Nextion = 176;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configRec.noLast = (int32_t)returnVal;
	value24 = (int8_t)configRec.noLast;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	// EEPROM 416
	eePromAddress_Nextion = 416;
	iniKey = "Preferences";
	iniValue = "Polarity_M3";
	returnVal = ReturnIniValue(iniKey, iniValue);
	returnVal >= 1 ? (configSetup.polarity_M3 = true) : (configSetup.polarity_M3 = false);
	value0 = (uint8_t)returnVal;

	iniKey = "Limits";
	iniValue = "NC-NO";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.limit_NCorNO = (int)returnVal;
	value8 = (uint8_t)configSetup.limit_NCorNO;

	iniKey = "Preferences";
	iniValue = "RadialOrLineal_M3";
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.radialOrLinear_M3 = (int)returnVal;
	value16 = (uint8_t)configSetup.radialOrLinear_M3;

	// Keep steppers enabled
	iniValue = "KeepSteppersEnabled";
	eePromAddress_Nextion = 416;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.keepSteppersEnabled = (int)returnVal;
	value24 = (uint8_t)configSetup.keepSteppersEnabled;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	// Leadscrew Hand
		// EEPROM 252
	//eePromAddress_Nextion = 252;
	//iniKey = "Preferences";
	//iniValue = "Leadscrew_Hand_Z";
	//returnVal = ReturnIniValue(iniKey, iniValue);
	//value0 = (uint8_t)returnVal;

	//iniValue = "Leadscrew_Hand_X";
	//returnVal = ReturnIniValue(iniKey, iniValue);
	//value8 = (uint8_t)returnVal;

	//iniValue = "Leadscrew_Hand_AltX";
	//returnVal = ReturnIniValue(iniKey, iniValue);
	//value16 = (uint8_t)returnVal;

	//iniValue = "Leadscrew_Hand_M3";
	//returnVal = ReturnIniValue(iniKey, iniValue);
	//value24 = (uint8_t)returnVal;

	//// Send to Nextion
	//SendPackedData(eePromAddress_Nextion);

	//// Leadscrew_Hand_M4
	//iniValue = "Leadscrew_Hand_M4";
	//eePromAddress_Nextion = 264;
	//returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);

	// pageSpindle
	iniValue = "Microsteps_Spindle";
	eePromAddress_Nextion = 200;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.microsteps_Spindle = (int)returnVal;
	
	iniValue = "StepsPer360_Spindle";
	eePromAddress_Nextion = 244;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.steps360_Spindle = (int)returnVal;

	iniValue = "GearRatio_Spindle";
	eePromAddress_Nextion = 268;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.gearRatio_Spindle = returnVal;

	// Page Z Axis
	iniValue = "Microsteps_Z";
	eePromAddress_Nextion = 196;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.microsteps_Z = (int)returnVal;

	iniValue = "StepsPer360_Z";
	eePromAddress_Nextion = 464;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.steps360_Z = (int)returnVal;

	iniValue = "DistancePer360_Z";
	eePromAddress_Nextion = 512;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.distancePerRev_Z = returnVal;

	// Page X Axis
	// Set default to X axis
	// pageX.vaXaltX
	eePromAddress_Nextion = 188;
	SerialPrint("wepo 0,188");
	SerialPrint(nextionEnd);
	configSetup.xAltX = 0;

	iniValue = "Microsteps_X";
	eePromAddress_Nextion = 564;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.microsteps_X = (int)returnVal;

	iniValue = "StepsPer360_X";
	eePromAddress_Nextion = 484;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.steps360_X = (int)returnVal;

	iniValue = "DistancePer360_X";
	eePromAddress_Nextion = 488;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.distancePerRev_X = returnVal;

	// Page Alternate X Axis
	iniValue = "Microsteps_AltX";
	eePromAddress_Nextion = 568;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.microsteps_XAlt = (int)returnVal;

	iniValue = "StepsPer360_AltX";
	eePromAddress_Nextion = 204;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.steps360_XAlt = (int)returnVal;

	iniValue = "DistancePer360_AltX";
	eePromAddress_Nextion = 216;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.distancePerRev_XAlt = returnVal;

	// M3 Axis
	iniValue = "Microsteps_M3";
	eePromAddress_Nextion = 92;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.microsteps_M3 = (int)returnVal;

	iniValue = "StepsPer360_M3";
	eePromAddress_Nextion = 544;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.steps360_M3 = (int)returnVal;

	iniValue = "GearRatio_M3";
	eePromAddress_Nextion = 548;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.gearRatio_M3 = returnVal;

	iniValue = "DistancePer360_M3";
	eePromAddress_Nextion = 408;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.distancePerRev_M3 = returnVal;

	iniValue = "M3Radius";
	eePromAddress_Nextion = 688;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.radiusM3 = returnVal;

	// M4 Axis
	iniValue = "Microsteps_M4";
	eePromAddress_Nextion = 96;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.microsteps_M4 = (int)returnVal;

	iniValue = "StepsPer360_M4";
	eePromAddress_Nextion = 404;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.steps360_M4 = (int)returnVal;

	iniValue = "GearRatio_M4";
	eePromAddress_Nextion = 380;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.gearRatio_M4 = returnVal;
#ifdef DEBUG
	Serial.print("configSetup.gearRatio_AxisM4:  ");
	Serial.println(configSetup.gearRatio_M4);
	Serial.println("lkjsda;ljasdl;fkjsa;ldkfja;sljfals;kjfla;skjfl;sakjfasdf;lksjdf");
#endif // DEBUG
	iniValue = "DistancePer360_M4";
	eePromAddress_Nextion = 732;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.distancePerRev_M4 = returnVal;

	iniValue = "M4Radius";
	eePromAddress_Nextion = 664;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, true);
	configSetup.radiusM4 = returnVal;
	EEPROM.put(eePromAddress_Setup, configSetup);
}

/// <summary>
/// LoadSettings_PageLimits
/// </summary>
/// <comment>
/// Load ini file settings for Limits page
/// </comment>
/// <returns></returns>
void LoadSettings_PageLimits()
{
	const char* iniKey = "Limits";

	// EEPROM 576
	//value0 = configSetup.limit_Min_M3;
	//value8 = configSetup.limit_Max_M3;
	//value16 = configSetup.limit_StopSpindle;
	//value24 = configSetup.eStop;

	const char* iniValue = "Min_M3";
	int eePromAddress_Nextion = 576;
	float returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.limit_Min_M3 = (int)returnVal;
	value0 = (uint8_t)configSetup.limit_Min_M3;

	iniValue = "Max_M3";
	eePromAddress_Nextion = 576;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.limit_Max_M3 = (int)returnVal;
	value8 = (uint8_t)configSetup.limit_Max_M3;

	iniValue = "eStop";
	eePromAddress_Nextion = 576;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.eStop = (int)returnVal;
	value16 = (uint8_t)configSetup.eStop;

	iniValue = "StopSpindle";
	eePromAddress_Nextion = 576;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.limit_StopSpindle = (int)returnVal;
	value24 = (uint8_t)configSetup.limit_StopSpindle;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	// EEPROM 424
	//value0 = configSetup.limit_Min_Z;
	//value8 = configSetup.limit_Max_Z;
	//value16 = configSetup.limit_Min_X;
	//value24 = configSetup.limit_Max_X;

	iniValue = "Min_Z";
	eePromAddress_Nextion = 424;
	returnVal = ReturnIniValue(iniKey, iniValue);
	MilliDelay(100);
	configSetup.limit_Min_Z = (int)returnVal;
	MilliDelay(100);
	value0 = (uint8_t)returnVal;

	iniValue = "Max_Z";
	eePromAddress_Nextion = 424;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.limit_Max_Z = (int)returnVal;
	value8 = (uint8_t)configSetup.limit_Max_Z;

	iniValue = "Min_X";
	eePromAddress_Nextion = 424;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.limit_Min_X = (int)returnVal;
	value16 = (uint8_t)configSetup.limit_Min_X;

	iniValue = "Max_X";
	eePromAddress_Nextion = 424;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.limit_Max_X = (int)returnVal;
	value24 = (uint8_t)configSetup.limit_Max_X;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	// EEPROM 368
	//value0 = configSetup.limit_Min_M4;
	//value8 = (uint8_t)configSetup.limit_Max_M4;
	//value16 = configIndex_Prime.speedPercent_Axis_M3;
	//value24 = configIndex_Prime.speedPercent_Axis_M4;
	MilliDelay(100);
	iniValue = "Min_M4";
	eePromAddress_Nextion = 368;
	returnVal = ReturnIniValue(iniKey, iniValue);
#ifdef DEBUG
	Serial.print("---------ReturnVal-------------------------------Min_M4:");
	Serial.println(returnVal);
#endif // DEBUG	
	MilliDelay(100);
	configSetup.limit_Min_M4 = (int)returnVal;
	MilliDelay(100);
	value0 = (uint8_t)configSetup.limit_Min_M4;
	MilliDelay(100);
#ifdef DEBUG
	Serial.print("----------------------------------------value0:");
	Serial.println(value0);
#endif // DEBUG
	iniValue = "Max_M4";
	eePromAddress_Nextion = 368;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configSetup.limit_Max_M4 = (int)returnVal;
	value8 = (uint8_t)configSetup.limit_Max_M4;

	iniKey = "Index";
	iniValue = "SpeedPercentage_M3";
	eePromAddress_Nextion = 368;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configIndex_Prime.speedPercent_M3 = (int)returnVal;
	value16 = (uint8_t)configIndex_Prime.speedPercent_M3;

	iniValue = "SpeedPercentage_M4";
	eePromAddress_Nextion = 368;
	returnVal = ReturnIniValue(iniKey, iniValue);
	configIndex_Prime.speedPercent_M4 = (int)returnVal;
	value24 = (uint8_t)configIndex_Prime.speedPercent_M4;

	// Send to Nextion
	SendPackedData(eePromAddress_Nextion);

	// Combined setting in LoadSettings_PagePreferences
	//// EEPROM 416
	//value0 = configSetup.limit_NCorNO; 
	//value8 = configSetup.microsteps_Axis_M3;// Set in LoadSettings_PagePreferences
	//value16 = configSetup.radialOrLinear_Axis_M3;// Set in LoadSettings_PagePreferences
	//value24 = configSetup.polarity_Axis_M3;// Set in LoadSettings_PagePreferences

	//iniValue = "NC-NO";
	//eePromAddress_Nextion = 416;
	//returnVal = SetIniValueCombined(iniKey, iniValue, eePromAddress_Nextion, 0, value0, value8, value16, value24);
	//configSetup.limit_NCorNO = (int)returnVal;

	EEPROM.put(eePromAddress_Setup, configSetup);
	EEPROM.put(eePromAddress_Ind_Prime, configIndex_Prime);
}

/// <summary>
/// LoadSettings_PageReturns
/// </summary>
/// <comment>
/// Load ini file settings for Returns page
/// </comment>
/// <returns></returns>
void LoadSettings_PageReturns()
{
	// Return settings
	const char* iniKey = "Returns";
	const char* iniValue = "MaxSpeed_Spindle";
	int eePromAddress_Nextion = 808;
	float returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.maxSpd_Return_Spindle = (int)returnVal;

	iniValue = "Accel_Spindle";
	eePromAddress_Nextion = 812;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.accel_Return_Spindle = (int)returnVal;

	iniValue = "MaxSpeed_Axis_Z";
	eePromAddress_Nextion = 816;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.maxSpd_Return_Z = (int)returnVal;

	iniValue = "Accel_Axis_Z";
	eePromAddress_Nextion = 772;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.accel_Return_Z = (int)returnVal;

	iniValue = "MaxSpeed_Axis_X";
	eePromAddress_Nextion = 784;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.maxSpd_Return_X = (int)returnVal;

	iniValue = "Accel_Axis_X";
	eePromAddress_Nextion = 788;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.accel_Return_X = (int)returnVal;

	iniValue = "MaxSpeed_Axis_M3";
	eePromAddress_Nextion = 776;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.maxSpd_Return_M3 = (int)returnVal;

	iniValue = "Accel_Axis_M3";
	eePromAddress_Nextion = 780;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.accel_Return_M3 = (int)returnVal;

	iniValue = "MaxSpeed_Axis_M4";
	eePromAddress_Nextion = 856;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.maxSpd_Return_M4 = (int)returnVal;

	iniValue = "Accel_Axis_M4";
	eePromAddress_Nextion = 860;
	returnVal = GetIniValue(iniKey, iniValue, eePromAddress_Nextion, false);
	configSetup.accel_Return_M4 = (int)returnVal;

	EEPROM.put(eePromAddress_Setup, configSetup);
}



/// <summary>
/// GetIniValue
/// </summary>
/// <comment>
/// Get value from ini file
/// </comment>
/// <param name="iniKey">Key name</param>
/// <param name="iniValue">Value name</param>
/// <param name="eePromNextion">Nextion EEProm address</param>
/// <param name="asString">True:Get value as string. False: Value as number</param>
/// <returns>float</returns>
float GetIniValue(const char* iniKey, const char* iniValue, int eePromNextion, bool asString)
{
	const size_t bufferLen = 80;
	char buffer[bufferLen];

	//iniFile = ini_FileName;
#ifdef DEBUG
	Serial.print("ini_FileName: ");
	Serial.println(fileNameIni);
#endif // DEBUG
	IniFile ini(fileNameIni);

	if (!ini.open()) 
	{
#ifdef DEBUG
		Serial.print("Ini file ");
		Serial.print(fileNameIni);
		Serial.println(" does not exist");
#endif // DEBUG
		SerialPrint("vis t1,1");
		SerialPrint(nextionEnd);
		SerialPrint("bt0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("va0.val=0");
		SerialPrint(nextionEnd);

		return 0;
	}

	// Check the file is valid. This can be used to warn if any lines are longer than the buffer.
	if (!ini.validate(buffer, bufferLen)) 
	{
#ifdef DEBUG
		Serial.print("ini file ");
		Serial.print(ini.getFilename());
		Serial.print(" not valid: ");
#endif // DEBUG

		return 0;
	}

	// Process values
	if (ini.getValue(iniKey, iniValue, buffer, bufferLen))
	{
#ifdef DEBUG
	//	Serial.println(buffer);
#endif // DEBUG
		SerialPrint("wepo ");

		if (asString)
		{
			SerialWrite(0x22);
			SerialPrint(buffer);
			SerialWrite(0x22);
		}
		else
		{
			SerialPrint(buffer);
		}
		SerialPrint(",");
		SerialPrint(eePromNextion);

		SerialPrint(nextionEnd);

#ifdef VERBOSE
		Serial.println(iniKey);
		Serial.println(iniValue);
		Serial.print("wepo ");
		if (asString)
		{
			Serial.write(0x22);
			Serial.print(buffer);
			Serial.write(0x22);
		}
		else
		{
			Serial.print(buffer);
		}
		Serial.print(",");
		Serial.println(eePromNextion);
		Serial.print("buffer-Text: ");
		Serial.println(buffer);

#endif // DEBUG

		SerialPrint("pageIni.t11.txt=");
		SerialWrite(0x22);
		SerialPrint(iniKey);
		SerialPrint(nextionQuoteEnd);

		SerialPrint("pageIni.t12.txt=");
		SerialWrite(0x22);
		SerialPrint(iniValue);
		SerialPrint(nextionQuoteEnd);

		SerialPrint("pageIni.t13.txt=");
		SerialWrite(0x22);
		SerialPrint(buffer);
		SerialPrint(nextionQuoteEnd);
	}
	else
	{
#ifdef DEBUG
		Serial.println("----------------");
		Serial.print("Bad:");
		Serial.print(iniKey);
		Serial.print(" - ");
		Serial.println(iniValue);
#endif // Debug
	}
	iniKey = "Main";
	MilliDelay(100);
	return atof(buffer);
}

/// <summary>
/// ReturnIniValue
/// </summary>
/// <comment>
/// Get value from ini file. Don't send to Nextion
/// </comment>
/// <param name="iniKey">Key name</param>
/// <param name="iniValue">Value name</param>
/// <param name="eePromNextion">Nextion EEProm address</param>
/// <param name="asString">True:Get value as string. False: Value as number</param>
/// <returns>float</returns>
float ReturnIniValue(const char* iniKey, const char* iniValue)//, int eePromNextion, bool asString)
{
	const size_t bufferLen = 80;
	char buffer[bufferLen];
	// Verify ini file exists.
#ifdef DEBUG
	Serial.print("ini_FileName: ");
	Serial.println(fileNameIni);
#endif // DEBUG
	IniFile ini(fileNameIni);

	if (!ini.open())
	{
#ifdef DEBUG
		Serial.print("Ini file ");
		Serial.print(fileNameIni);
		Serial.println(" does not exist");
#endif // DEBUG
		SerialPrint("vis t1,1");
		SerialPrint(nextionEnd);
		SerialPrint("bt0.val=0");
		SerialPrint(nextionEnd);
		SerialPrint("va0.val=0");
		SerialPrint(nextionEnd);

		return 0;
	}
#ifdef DEBUG
	//Serial.println("Ini file opened");
#endif // DEBUG

	// Check the file is valid. This can be used to warn if any lines are longer than the buffer.
	if (!ini.validate(buffer, bufferLen))
	{
#ifdef DEBUG
		Serial.print("ini file ");
		Serial.print(ini.getFilename());
		Serial.print(" not valid: ");
#endif // DEBUG

		return 0;
	}

	// Process values
	if (ini.getValue(iniKey, iniValue, buffer, bufferLen))
	{

#ifdef DEBUG
		Serial.println(iniKey);
		Serial.println(iniValue);
		Serial.println(buffer);
#endif // DEBUG

		SerialPrint("pageIni.t11.txt=");
		SerialWrite(0x22);
		SerialPrint(iniKey);
		SerialPrint(nextionQuoteEnd);

		SerialPrint("pageIni.t12.txt=");
		SerialWrite(0x22);
		SerialPrint(iniValue);
		SerialPrint(nextionQuoteEnd);

		SerialPrint("pageIni.t13.txt=");
		SerialWrite(0x22);
		SerialPrint(buffer);
		SerialPrint(nextionQuoteEnd);
	}
	else
	{
#ifdef DEBUG
		Serial.println("----------------");
		Serial.print("Bad:");
		Serial.print(iniKey);
		Serial.print(" - ");
		Serial.println(iniValue);
#endif // Debug
	}

	MilliDelay(100);
	return atof(buffer);
}


void SetEStopColors(uint32_t page)
{
	String pageName = "";
	String printString = "";
	String bt0_bco = "bt0.bco=55715";
	String bt0_val = "bt0.val=0";
	String bt2_bco = "bt2.bco=55715";
	String bt2_val = "bt2.val=0";
	String bt3_bco = "bt3.bco=55715";
	String bt3_val = "bt3.val=0";
	String nextionEnd = "\xFF\xFF\xFF";
	eStopTriggered = true;

	if (page == PAGE_MAIN)
	{
		// Change Btn color on Nextion
		SerialPrint("pageMain.bt4.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMain.bt4.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMain.bt5.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMain.bt5.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMain.bt6.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMain.bt6.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMain.bt7.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMain.bt7.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMain.bt0.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMain.bt0.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMain.bt1.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMain.bt1.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMain.bt2.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMain.bt2.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMain.bt3.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMain.bt3.val=0");
		SerialPrint(nextionEnd);

		MilliDelay(10);
		SerialPrint("pageMain.va2.val=10");
		SerialPrint(nextionEnd);
	}
	else if (page == PAGE_MULTI)
	{
		// Change Btn color on Nextion
		SerialPrint("pageMulti.bt1001.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMulti.bt1001.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMulti.bt1002.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMulti.bt1002.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMulti.bt1003.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMulti.bt1003.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMulti.bt1004.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMulti.bt1004.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMulti.bt1000.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMulti.bt1000.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMulti.bt0.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMulti.bt0.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMulti.bt1.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMulti.bt1.val=0");
		SerialPrint(nextionEnd);

		SerialPrint("pageMulti.bt2.bco=55715");
		SerialPrint(nextionEnd);
		MilliDelay(10);
		SerialPrint("pageMulti.bt2.val=0");
		SerialPrint(nextionEnd);


		MilliDelay(10);
		SerialPrint("pageMulti.va0.val=10");
		SerialPrint(nextionEnd);
	}
	else
	{
		switch (page)
		{

			case PAGE_INDEX:
			{
				pageName = "pageIndex";
				break;
			}
			case PAGE_MOVE:
			{
				pageName = "pageMove";
				break;
			}
			case PAGE_SYNC:
			{
				pageName = "pageSync";
				break;
			}
			case PAGE_REC:
			{
				pageName = "pageRec";
				break;
			}
			case PAGE_GRK:
			{
				pageName = "pageGrk";
				break;
			}
			case PAGE_PROGRAM:
			{
				pageName = "pageProgram";
				break;
			}
			case PAGE_ROSE:
			{
				pageName = "pageRose";
				break;
			}
			case PAGE_ONE:
			{
				pageName = "pageOne";
				break;
			}
		}

		printString = bt0_bco;
#ifdef VERBOSE
		Serial.println(printString);
#endif // VERBOSE

		SerialPrint(printString);
		SerialPrint(nextionEnd);
		MilliDelay(15);
		printString = pageName + bt0_val;

		Serial.println(bt0_val);
		SerialPrint(bt0_val);
		SerialPrint(nextionEnd);
		MilliDelay(15);

		printString = bt2_bco;
		Serial.println(bt2_bco);
		SerialPrint(bt2_bco);
		SerialPrint(nextionEnd);
		MilliDelay(10);
		printString = bt2_val;
		Serial.println(bt2_val);
		SerialPrint(bt2_val);
		SerialPrint(nextionEnd);
		MilliDelay(15);
		printString = bt3_bco;
		Serial.println(printString);
		SerialPrint(bt3_bco);
		SerialPrint(nextionEnd);
		MilliDelay(15);
		printString = bt3_val;
		Serial.println(printString);
		SerialPrint(bt3_val);
		SerialPrint(nextionEnd);
	}

	MilliDelay(10);
	SerialPrint("pageSplash.vaEStop.val=1");
	SerialPrint(nextionEnd);
}

void SetLimitColors(uint32_t page, int direction)
{
	String pageName = "";
	String printString = "";

	String bt2_bco = "bt2.bco=55715";
	String bt2_val = "bt2.val=0";
	String bt3_bco = "bt3.bco=55715";
	String bt3_val = "bt3.val=0";
	String nextionEnd = "\xFF\xFF\xFF";
	limitTriggered = true;
	if (page == PAGE_MAIN)
	{
		// Change Btn color on Nextion
		switch (direction)
		{
			case DIR_CCW:
			{
				SerialPrint("pageMain.bt5.bco=55715");
				SerialPrint(nextionEnd);
				MilliDelay(10);
				SerialPrint("pageMain.bt5.val=0");
				SerialPrint(nextionEnd);
				break;
			}
			case DIR_CW:
			{
				SerialPrint("pageMain.bt6.bco=55715");
				SerialPrint(nextionEnd);
				MilliDelay(10);
				SerialPrint("pageMain.bt6.val=0");
				SerialPrint(nextionEnd);
				break;
			}
		}
	}
	else if (page == PAGE_MULTI)
	{
		// Handled in SetEStopColors
	}
	else
	{
		switch (direction)
		{ 
			case DIR_CCW:
			{
				printString = bt2_bco;
				Serial.println(printString);
				SerialPrint(printString);
				SerialPrint(nextionEnd);
				MilliDelay(10);
				printString = bt2_val;
				SerialPrint(printString);
				SerialPrint(nextionEnd);
				break;
			}
			case DIR_CW:
			{
				printString = bt3_bco;
				SerialPrint(printString);
				SerialPrint(nextionEnd);
				MilliDelay(10);
				printString = bt3_val;
				SerialPrint(printString);
				SerialPrint(nextionEnd);
				break;
			}

		}

	}
}
