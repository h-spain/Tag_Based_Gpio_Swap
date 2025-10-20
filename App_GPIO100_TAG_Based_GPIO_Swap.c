// ******************************************************************
//
//    File: App_STD207_Standard.c
//    Date: 2025-04-16
// Version: 2.07
//
// Purpose:
//
// This is the standard app for TWN4 readers, which is installed
// as default app on TWN4 readers. This script can be run on any
// type of TWN4 reader without modification.
//
// Feel free to modify this program for your specific purposes!
//
// V1:
// ------
// - Initial release
//
// V2:
// ---
// - Support configuration via AppBlaster
//
// V1.03:
// ------
// - Changed version numbering scheme
//
// V1.04:
// ------
// - Configure tags being searched for only if LFTAGTYPES or
//   HFTAGTYPES requests a specific type. Otherwise, default setup
//   by firmware is used.
// - Marked as template for AppBlaster
// - Support ICLASS option
// - Change style how options are evaluated more convenient
//
// V1.05:
// ------
// - NFCP2P Demo Support
//
// V1.06:
// ------
// - Adaption to reworked NFC SNEP service
//
// V1.07:
// ------
// - Adaption to new naming scheme of functions for host communication
// - iCLASS: Read UID by default instead of PAC
//
// V1.08:
// ------
// - Optional support for remote wakeup
//
// V2.00:
// ------
// - Adaption to new architecture of AppBlaster V2
//
// V2.01:
// ------
// - Support configuration cards
//
// V2.02:
// ------
// - Support BLE GATT
//
// V2.03:
// ------
// - Support BLE GATT
//
// V2.04:
// ------
// - Support OnCardDone()
//
// V2.05:
// ------
// - Refined setup of active transponders
//
// V2.06:
// ------
// - Support HID Mobile Access
//
// V2.07:
// ------
// - Disable LF tags for HID Mobile Access support @ Apple devices
//
// ******************************************************************

#include "twn4.sys.h"
#include "apptools.h"

// ******************************************************************
// ****** Configuration Area ****************************************
// ******************************************************************

#define LFTAGTYPES              (NOTAG)
#define HFTAGTYPES              (TAGMASK(HFTAG_MIFARE) | TAGMASK(HFTAG_ISO15693) | TAGMASK(HFTAG_HIDICLASS))
#define CARDTIMEOUT             2000UL      // Timeout in milliseconds
#define MAXCARDIDLEN            32          // Length in bytes
#define MAXCARDSTRINGLEN        256         // Length W/O null-termination
#define CONFIGENABLED           SUPPORT_UPGRADECARD_ON
#define SEARCH_BLE(a,b,c,d)     false
#define BLE_MASK                0

bool ReadCardData(int TagType,const byte *ID,int IDBitCnt,char *CardString,int MaxCardStringLen);
void OnStartup(void);
void OnNewCardFound(const char *CardString, int TagType);
void OnCardTimeout(const char *CardString);
void OnCardFound(const char *CardString);
void OnCardDone(void);


// *******************************************************************
// ****** Global Variables *******************************************
// *******************************************************************

// ------ Options --------------------------------

const byte AppManifest[] =
{
    USB_KEYBOARDREPEATRATE, 1, 10,
    USB_KEYBOARDLAYOUT, 1, USB_KEYBOARDLAYOUT_ENGLISH,
    USB_KEYBOARDSENDALTCODES, 1, USB_KEYBOARDSENDALTCODES_OFF,
    USB_SERIALNUMBER, 1, USB_SERIALNUMBER_OFF,
    USB_SUPPORTREMOTEWAKEUP, 1, USB_SUPPORTREMOTEWAKEUP_OFF,
    EXECUTE_APP, 1, EXECUTE_APP_AUTO,
    ENABLE_WATCHDOG, 1, WATCHDOG_ON,
    TLV_END
};

// ------ Transponder-Specific Variables ---------

// *******************************************************************
// ****** MIFARE Classic (UID, any length) ***************************
// *******************************************************************

bool ReadType1(int TagType,const byte *ID,int IDBitCnt,char *CardString,int MaxCardStringLen)
{
    // ------ STEP 1: Test and read data from transponder ------------
    if (TagType != HFTAG_MIFARE)
        return false;
    byte CardData[256];
    int CardDataBitCnt;
    CardDataBitCnt = MIN(IDBitCnt,sizeof(CardData)*8);
    CopyBits(CardData,0,ID,0,CardDataBitCnt);

    // ------ STEP 2: Do bit manipulation ----------------------------

    // (No bit manipulation specified)

    // ------ STEP 3: Format output data -----------------------------
    int RemainingDigits, MinFieldDigits, MaxFieldDigits, FieldBitCnt;
    char *WritePos = CardString;
    *WritePos = 0;
    // ------ Field 1 (Hexadecimal) ----------------------------------
    RemainingDigits = MaxCardStringLen - strlen(CardString);
    // Output all digits of the field
    MaxFieldDigits = RemainingDigits;
    MinFieldDigits = 0;
    FieldBitCnt = CardDataBitCnt;
    // By default, the number of digits of a hexadecimal number is a multiple of two
    MinFieldDigits = MAX((FieldBitCnt + 7) / 8 * 2, MinFieldDigits);
    // Convert data to ASCII using radix 16
    WritePos += ConvertBinaryToString(CardData, 0, FieldBitCnt, WritePos, 16, MinFieldDigits, MaxFieldDigits);
    // ---------------------------------------------------------------

    return true;
}

// *******************************************************************
// ****** ISO15693 (UID) (UID, 64 bits) ******************************
// *******************************************************************

bool ReadType2(int TagType,const byte *ID,int IDBitCnt,char *CardString,int MaxCardStringLen)
{
    // ------ STEP 1: Test and read data from transponder ------------
    if (TagType != HFTAG_ISO15693)
        return false;
    byte CardData[256];
    int CardDataBitCnt;
    if (IDBitCnt != 64)
        return false;
    CardDataBitCnt = MIN(IDBitCnt,sizeof(CardData)*8);
    CopyBits(CardData,0,ID,0,CardDataBitCnt);

    // ------ STEP 2: Do bit manipulation ----------------------------

    // (No bit manipulation specified)

    // ------ STEP 3: Format output data -----------------------------
    int RemainingDigits, MinFieldDigits, MaxFieldDigits, FieldBitCnt;
    char *WritePos = CardString;
    *WritePos = 0;
    // ------ Field 1 (Hexadecimal) ----------------------------------
    RemainingDigits = MaxCardStringLen - strlen(CardString);
    // Output all digits of the field
    MaxFieldDigits = RemainingDigits;
    MinFieldDigits = 0;
    FieldBitCnt = CardDataBitCnt;
    // By default, the number of digits of a hexadecimal number is a multiple of two
    MinFieldDigits = MAX((FieldBitCnt + 7) / 8 * 2, MinFieldDigits);
    // Convert data to ASCII using radix 16
    WritePos += ConvertBinaryToString(CardData, 0, FieldBitCnt, WritePos, 16, MinFieldDigits, MaxFieldDigits);
    // ---------------------------------------------------------------

    return true;
}

// *******************************************************************
// ****** HID iCLASS/SEOS/Mobile Access (NFC) (UID, any length) ******
// *******************************************************************

bool ReadType3(int TagType,const byte *ID,int IDBitCnt,char *CardString,int MaxCardStringLen)
{
    // ------ STEP 1: Test and read data from transponder ------------
    if (TagType != HFTAG_HIDICLASS)
        return false;
    byte CardData[256];
    int CardDataBitCnt;
    CardDataBitCnt = MIN(IDBitCnt,sizeof(CardData)*8);
    CopyBits(CardData,0,ID,0,CardDataBitCnt);

    // ------ STEP 2: Do bit manipulation ----------------------------

    // (No bit manipulation specified)

    // ------ STEP 3: Format output data -----------------------------
    int RemainingDigits, MinFieldDigits, MaxFieldDigits, FieldBitCnt;
    char *WritePos = CardString;
    *WritePos = 0;
    // ------ Field 1 (Hexadecimal) ----------------------------------
    RemainingDigits = MaxCardStringLen - strlen(CardString);
    // Output all digits of the field
    MaxFieldDigits = RemainingDigits;
    MinFieldDigits = 0;
    FieldBitCnt = CardDataBitCnt;
    // By default, the number of digits of a hexadecimal number is a multiple of two
    MinFieldDigits = MAX((FieldBitCnt + 7) / 8 * 2, MinFieldDigits);
    // Convert data to ASCII using radix 16
    WritePos += ConvertBinaryToString(CardData, 0, FieldBitCnt, WritePos, 16, MinFieldDigits, MaxFieldDigits);
    // ---------------------------------------------------------------

    return true;
}

// *******************************************************************
// ****** Transponder Evaluation Function ****************************
// *******************************************************************

bool ReadCardData(int TagType,const byte *ID,int IDBitCnt,char *CardString,int MaxCardStringLen)
{
    if (ReadType1(TagType,ID,IDBitCnt,CardString,MaxCardStringLen))
        return true;
    if (ReadType2(TagType,ID,IDBitCnt,CardString,MaxCardStringLen))
        return true;
    if (ReadType3(TagType,ID,IDBitCnt,CardString,MaxCardStringLen))
        return true;
    return false;
}

// *******************************************************************
// ****** Event Handler **********************************************
// *******************************************************************

void OnStartup(void)
{
    CompLEDInit(REDLED | YELLOWLED | GREENLED);
    CompLEDOff(REDLED);
    CompLEDOff(YELLOWLED);
    CompLEDOn(GREENLED);
    SetVolume(30);
    BeepLow();
    BeepHigh();
    SetTagTypes(LFTAGTYPES, HFTAGTYPES);
    const byte Type3Params[] =
    {
        CUSTOM_OPT_1, 1, CUSTOM_OPT_1_ON,
        TLV_END
    };
    SetParameters(Type3Params, sizeof(Type3Params));

    GPIOConfigureOutputs(GPIO3 | GPIO4 | GPIO5 | GPIO6, GPIO_PUPD_NOPULL, GPIO_OTYPE_PUSHPULL);

}

void OnNewCardFound(const char *CardString, int TagType)
{
    HostWriteString(CardString);
    HostWriteString("\r");

    // if(TagType == HFTAG_MIFARE)
    // TagType

    // issue was hostwritestring only takes one parameter
    // char debugMsg[64];
    // char debugMFCMsg[256];
    // char debugIClassMsg[256];
    // char debugISOMsg[256];

    
    if (TagType == HFTAG_MIFARE) {
        HostWriteString("MIFARE Classic detected\r");
        HostWriteString("Setting GPIO 3 High\r");
        GPIOSetBits(GPIO3);     // Set GPIO4 high
        int state = GPIOTestBit(GPIO3);
        char msg[32];
        sprintf(msg, "GPIO3 state = %d\r", state);
        HostWriteString(msg);
        // Delay(500);             // Wait 500ms
        GPIOClearBits(GPIO3);   // Set GPIO4 low
        HostWriteString("Returning GPIO 3 to Low\r");
        
        state = GPIOTestBit(GPIO3);
        sprintf(msg, "GPIO3 state = %d\r", state);
        HostWriteString(msg);
        


    }

    
    if (TagType == HFTAG_HIDICLASS) {
        HostWriteString("HID Class detected\r");
        HostWriteString("Setting GPIO 4 High\r");
        GPIOSetBits(GPIO4);     // Set GPIO4 high
        int state = GPIOTestBit(GPIO4);
        char msg[32];
        sprintf(msg, "GPIO4 state = %d\r", state);
        HostWriteString(msg);
        // Delay(500);             // Wait 500ms
        GPIOClearBits(GPIO4);   // Set GPIO4 low
        HostWriteString("Returning GPIO 4 to Low\r");

        state = GPIOTestBit(GPIO4);
        sprintf(msg, "GPIO4 state = %d\r", state);
        HostWriteString(msg);
    }


    if (TagType == HFTAG_ISO15693) {
        HostWriteString("ISO detected\r");
        HostWriteString("Setting GPIO 5 High\r");
        GPIOSetBits(GPIO5);     // Set GPIO4 high
        
        int state = GPIOTestBit(GPIO5);
        char msg[32];
        sprintf(msg, "GPIO5 state = %d\r", state);
        HostWriteString(msg);
        // Delay(500);             // Wait 500ms
        GPIOClearBits(GPIO5);   // Set GPIO4 low
        HostWriteString("Returning GPIO 5 to Low\r");

        state = GPIOTestBit(GPIO5);
        sprintf(msg, "GPIO5 state = %d\r", state);
        HostWriteString(msg);
    }


    // sprintf(debugMsg, "DEBUG: Read Tag Type = %d\r", TagType);
    // HostWriteString(debugMsg);


    // sprintf(debugMFCMsg, "MFC Tag Value = %d\r", HFTAG_MIFARE);
    // HostWriteString(debugMFCMsg);

    // sprintf(debugIClassMsg, "IClass Tag Value = %d\r", HFTAG_HIDICLASS);
    // HostWriteString(debugIClassMsg);

    // sprintf(debugISOMsg, "ISO Tag Value = %d\r", HFTAG_ISO15693);
    // HostWriteString(debugISOMsg);


    CompLEDOn(REDLED);
    CompLEDBlink(REDLED,500,500);
    CompLEDOff(YELLOWLED);
    CompLEDOff(GREENLED);
    SetVolume(100);
    BeepHigh();
}

void OnCardTimeout(const char *CardString)
{
    CompLEDOff(REDLED);
    CompLEDOff(YELLOWLED);
    CompLEDOn(GREENLED);
}

void OnCardFound(const char *CardString)
{
}

void OnCardDone(void)
{
}

// ******************************************************************
// ****** Main Program Loop *****************************************
// ******************************************************************

int main(void)
{
	OnStartup();

	const byte Params[] = { SUPPORT_CONFIGCARD, 1, CONFIGENABLED, TLV_END };
	SetParameters(Params,sizeof(Params));

#if defined(LFTAGTYPES) && defined(HFTAGTYPES)
	SetTagTypes(LFTAGTYPES,HFTAGTYPES);
#endif

#if defined(SUPPORT_HIDMOBILE)
	const byte ParamsHIDMobile[] = { CUSTOM_OPT_1, 1, CUSTOM_OPT_1_ON, ICLASS_READMODE, 1, ICLASS_READMODE_PAC, TLV_END };
	SetParameters(ParamsHIDMobile,sizeof(ParamsHIDMobile));
#endif

	char OldCardString[MAXCARDSTRINGLEN+1];
    OldCardString[0] = 0;

    while (true)
    {
		int TagType;
		int IDBitCnt;
		byte ID[32];

		// Search a transponder
	    if (SearchTag(&TagType,&IDBitCnt,ID,sizeof(ID)))
	    {
			// A transponder was found. Read data from transponder and convert
			// it into an ASCII string according to configuration
			char NewCardString[MAXCARDSTRINGLEN+1];
			if (ReadCardData(TagType,ID,IDBitCnt,NewCardString,sizeof(NewCardString)-1))
			{
				// Is this a newly found transponder?
				if (strcmp(NewCardString,OldCardString) != 0)
				{
					// Yes. Save new card string
					strcpy(OldCardString,NewCardString);
					OnNewCardFound(NewCardString, TagType);
				}
				// (Re-)start timeout
			   	StartTimer(CARDTIMEOUT);
			}
			OnCardDone();
	    }

        if (TestTimer())
        {
		    OnCardTimeout(OldCardString);
		    OldCardString[0] = 0;
        }
    }
}
