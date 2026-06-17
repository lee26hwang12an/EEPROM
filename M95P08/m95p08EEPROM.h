#ifndef _M95P08_EEPROM_H_
#define _M95P08_EEPROM_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


// ____ M95P08 SPI EEPROM _________________________________________________________________________
/*
    Datasheet: https://www.st.com/resource/en/datasheet/m95p08-i.pdf

    Addressable Unit:
    Byte -> Page (512 Bytes) -> Sector (8 Pages) -> Block (16 Sectors) -> Entire Chip (16 Blocks).
*/

#include "main.h"

typedef enum : uint8_t
{
    WriteEnableM95P08           = 0x06,
    WriteDisableM95P08          = 0x04,
    ReadStatusRegisterM95P08    = 0x05,
    WriteStatusRegisterM95P08   = 0x01,
    ReadDataSingleM95P08        = 0x03,
    FastReadDataSingleM95P08    = 0x0B,
    FastReadDataDualM95P08      = 0x3B,
    FastReadDataQuadM95P08      = 0x6B,
    PageWriteM95P08             = 0x02,
    PageProgramM95P08           = 0x0A,
    PageEraseM95P08             = 0xDB,
    SectorEraseM95P08           = 0x20,
    BlockEraseM95P08            = 0xD8,
    ChipEraseM95P08             = 0xC7,
    ReadIdenM95P08              = 0x83,
    FastReadIdenM95P08          = 0x8B,
    WriteIdenPageM95P08         = 0x82,
    EnterDeepPowerDownM95P08    = 0xB9,
    ReleaseDeepPowerDownM95P08  = 0xAB,
    JEDECIdenM95P08             = 0x9F,
    ReadConfigSafetyM95P08      = 0x15,
    ReadVolatileRegM95P08       = 0x85,
    WriteVolatileRegM95P08      = 0x81,
    ClearSafetyFlagsM95P08      = 0x50,
    ReadSFDPM95P08              = 0x5A,
    EnableResetM95P08           = 0x66,
    SoftwareResetM95P08         = 0x99
} M95P08Instruction;

class M95P08EEPROM
{
public:
    M95P08EEPROM(SPI_HandleTypeDef *spiHandler);

public:

private:
    SPI_HandleTypeDef *_spiHandler = nullptr;
    void (*_hwCtrSSLo)(void) = nullptr;
    void (*_hwCtrSSHi)(void) = nullptr;

public:
    /* Append custom functions for pulling CS pin low and high, respectively */
    void appendHardwareControlSS(void (*hwCtrSSLo)(void), void (*hwCtrSSHi)(void));
    void init();

    void writeEnable();
    void writeDisable();

    uint8_t readStatusRegister();
    uint8_t isWriteInProgress();
    uint8_t isWriteEnabled();
    void writeStatusRegister(uint8_t statusData);
    void writeStatusConfigReg(uint8_t statusData, uint8_t configData);

    void readConfigSafetyRegs(uint8_t *storage);
    uint8_t isPowerupError();
    uint8_t isEraseError();
    uint8_t isProgramError();
    void clearSafety();

    uint8_t readVolatileRegister();
    void writeVolatileRegister(uint8_t data);

    void readDataSingle(uint32_t address, uint8_t *storage, uint32_t bytesCount = 1);
    void readDataSingleFast(uint32_t address, uint8_t *storage, uint32_t bytesCount = 1);

    uint32_t navigateAddress(uint8_t blockNumber, uint8_t sectorNumber, uint8_t pageNumber, uint16_t byteNumber);
    uint32_t navigateAddress(uint8_t sectorNumber, uint8_t pageNumber, uint16_t byteNumber);

    void chipErase();
    void blockErase(uint8_t blockNumber);
    void sectorErase(uint8_t sectorNumber);
    void pageErase(uint8_t sectorNumber, uint8_t pageNumber);

    void pageProgram(uint8_t sectorNumber, uint8_t pageNumber, uint8_t *data, uint16_t bytesCount);
    void pageWrite(uint8_t sectorNumber, uint8_t pageNumber, uint8_t *data, uint16_t bytesCount);
    void byteWrite(uint32_t address, uint8_t *data, uint16_t bytesCount);

    void enterDeepPowerdown();
    void releaseDeepPowerdown();

    void softwareReset();

    void slaveSelect();
    void slaveRelease();
    uint32_t write(uint8_t *data, uint32_t bytesCount);
    uint32_t read(uint8_t *storage, uint32_t bytesCount);

private:

};

// ____ M95P08 SPI EEPROM _________________________________________________________________________


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _M95P08_EEPROM_H_ */
