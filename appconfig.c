// *******************************************************************
// **                                                               **
// ** File: appconfig.c                                             **
// ** Date: 10/20/2025                                              **
// ** Time: 11:13 AM                                                **
// **                                                               **
// ** This file was generated as part of a project by:              **
// ** AppBlaster V5.03                                              **
// **                                                               **
// *******************************************************************

#include "twn4.sys.h"
#include "apptools.h"
#include "appconfig.h"
#include "smarttap.h"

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
}

void OnNewCardFound(const char *CardString)
{
    HostWriteString(CardString);
    HostWriteString("\r");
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
