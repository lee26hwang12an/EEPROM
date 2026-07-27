#include "m95p08EEPROM.h"


/*
=====================================================================
   PRIVATE FUNCTIONS
=====================================================================
*/


/*
=====================================================================
   CONSTRUCTORS
=====================================================================
*/

M95P08EEPROM::M95P08EEPROM(SPI_HandleTypeDef *spiHandler)
    :_spiHandler(spiHandler)
{}


/*
=====================================================================
   METHODS
=====================================================================
*/

void M95P08EEPROM::appendHardwareControlSS(void (*hwCtrSSLo)(void), void (*hwCtrSSHi)(void))
{ M95P08EEPROM::_hwCtrSSLo = hwCtrSSLo; M95P08EEPROM::_hwCtrSSHi = hwCtrSSHi; }


void M95P08EEPROM::init()
{
    M95P08EEPROM::clearSafety();
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::writeEnable()
{
    uint8_t instruction = M95P08Instruction::WriteEnableM95P08;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::slaveRelease();
}

void M95P08EEPROM::writeDisable()
{
    uint8_t instruction = M95P08Instruction::WriteDisableM95P08;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::slaveRelease();
}


uint8_t M95P08EEPROM::readStatusRegister()
{
    uint8_t instruction = M95P08Instruction::ReadStatusRegisterM95P08;
    uint8_t statusReg = 0xFF;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::read(&statusReg, 1);
    M95P08EEPROM::slaveRelease();
    return statusReg;
}

uint8_t M95P08EEPROM::isWriteInProgress()
{
    uint8_t statusReg = M95P08EEPROM::readStatusRegister();
    return (statusReg & 0b1);
}

uint8_t M95P08EEPROM::isWriteEnabled()
{
    uint8_t statusReg = M95P08EEPROM::readStatusRegister();
    return ( (statusReg >> 1) & 0b1 );
}

void M95P08EEPROM::writeStatusRegister(uint8_t statusData)
{
    uint8_t toSend[2] = {M95P08Instruction::WriteStatusRegisterM95P08, statusData};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 2);
    M95P08EEPROM::slaveRelease();
}

void M95P08EEPROM::writeStatusConfigReg(uint8_t statusData, uint8_t configData)
{
    uint8_t toSend[3] = {M95P08Instruction::WriteStatusRegisterM95P08, statusData, configData};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 3);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::readConfigSafetyRegs(uint8_t *storage)
{
    uint8_t instruction = M95P08Instruction::ReadConfigSafetyM95P08;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::read(storage, 2);
    M95P08EEPROM::slaveRelease();
}

uint8_t M95P08EEPROM::isPowerupError()
{
    uint8_t configSafetyRegs[2] = {0xFF, 0xFF};
    M95P08EEPROM::readConfigSafetyRegs(configSafetyRegs);
    return ( (configSafetyRegs[1] >> 6) & 0b1 );
}

uint8_t M95P08EEPROM::isEraseError()
{
    uint8_t configSafetyRegs[2] = {0xFF, 0xFF};
    M95P08EEPROM::readConfigSafetyRegs(configSafetyRegs);
    return ( (configSafetyRegs[1] >> 5) & 0b1 );
}

uint8_t M95P08EEPROM::isProgramError()
{
    uint8_t configSafetyRegs[2] = {0xFF, 0xFF};
    M95P08EEPROM::readConfigSafetyRegs(configSafetyRegs);
    return ( (configSafetyRegs[1] >> 4) & 0b1 );
}

void M95P08EEPROM::clearSafety()
{
    uint8_t instruction = M95P08Instruction::ClearSafetyFlagsM95P08;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::slaveRelease();
}


uint8_t M95P08EEPROM::readVolatileRegister()
{
    uint8_t instruction = M95P08Instruction::ReadVolatileRegM95P08;
    uint8_t volatileRegister = 0xFF;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::read(&volatileRegister, 1);
    M95P08EEPROM::slaveRelease();
    return volatileRegister;
}

void M95P08EEPROM::writeVolatileRegister(uint8_t data)
{
    uint8_t toSend[2] = {M95P08Instruction::WriteVolatileRegM95P08, data};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 2);
    M95P08EEPROM::slaveRelease();
}


uint32_t dbgEEPROMWrite = 0;
uint32_t dbgEEPROMRead = 0;
void M95P08EEPROM::readDataSingle(uint32_t address, uint8_t *storage, uint32_t bytesCount)
{
    address = address & 0xFFFFF;
    uint8_t toSend[4] = {
            M95P08Instruction::ReadDataSingleM95P08,
            (uint8_t)(address >> 16) & 0xFF,
            (uint8_t)(address >> 8) & 0xFF,
            (uint8_t)(address >> 0) & 0xFF};

    M95P08EEPROM::slaveSelect();
    dbgEEPROMWrite = M95P08EEPROM::write(toSend, 4);
    dbgEEPROMRead = M95P08EEPROM::read(storage, bytesCount);
    M95P08EEPROM::slaveRelease();
}

void M95P08EEPROM::readDataSingleFast(uint32_t address, uint8_t *storage, uint32_t bytesCount)
{
    address = address & 0xFFFFF;
    uint8_t toSend[5] = {
            M95P08Instruction::FastReadDataSingleM95P08,
            (uint8_t)(address >> 16) & 0xFF,
            (uint8_t)(address >> 8) & 0xFF,
            (uint8_t)(address >> 0) & 0xFF,
            0x00};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 5);
    M95P08EEPROM::read(storage, bytesCount);
    M95P08EEPROM::slaveRelease();
}


uint32_t M95P08EEPROM::navigateAddress(uint8_t blockNumber, uint8_t sectorNumber, uint8_t pageNumber, uint16_t byteNumber)
{
    if (blockNumber > 15) blockNumber = 15;
    if (sectorNumber > 15) sectorNumber = 15;
    if (pageNumber > 7) pageNumber = 7;
    if (byteNumber > 0x1FF) byteNumber = 0x1FF;

    uint32_t pageIndex = (((uint32_t)(pageNumber * 2) << 8) & 0xF00) + (uint32_t)byteNumber;
    uint32_t sectorIndex = ((uint32_t)sectorNumber << 12) & 0xF000;
    uint32_t blockIndex = ((uint32_t)blockNumber << 16) & 0xF0000;
    uint32_t exactAddress = blockIndex | sectorIndex | pageIndex;

    return exactAddress;
}

uint32_t M95P08EEPROM::navigateAddress(uint8_t sectorNumber, uint8_t pageNumber, uint16_t byteNumber)
{
    if (pageNumber > 7) pageNumber = 7;
    if (byteNumber > 0x1FF) byteNumber = 0x1FF;

    uint32_t pageIndex = (((uint32_t)(pageNumber * 2) << 8) & 0xF00) + (uint32_t)byteNumber;
    uint32_t sectorIndex = ((uint32_t)sectorNumber << 12) & 0xFF000;
    uint32_t exactAddress = sectorIndex | pageIndex;

    return exactAddress;
}


void M95P08EEPROM::chipErase()
{
    uint8_t instruction = M95P08Instruction::ChipEraseM95P08;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::blockErase(uint8_t blockNumber)
{
    if (blockNumber > 15) blockNumber = 15;
    uint32_t address = M95P08EEPROM::navigateAddress(blockNumber, 0, 0, 0);

    uint8_t toSend[4] = {
            M95P08Instruction::BlockEraseM95P08,
            (uint8_t)(address >> 16) & 0xFF,
            (uint8_t)(address >> 8) & 0xFF,
            (uint8_t)(address >> 0) & 0xFF};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 4);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::sectorErase(uint8_t sectorNumber)
{
    uint32_t address = M95P08EEPROM::navigateAddress(sectorNumber, 0, 0);

    uint8_t toSend[4] = {
            M95P08Instruction::SectorEraseM95P08,
            (uint8_t)(address >> 16) & 0xFF,
            (uint8_t)(address >> 8) & 0xFF,
            (uint8_t)(address >> 0) & 0xFF};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 4);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::pageErase(uint8_t sectorNumber, uint8_t pageNumber)
{
    if (pageNumber > 7) pageNumber = 7;
    uint32_t address = M95P08EEPROM::navigateAddress(sectorNumber, pageNumber, 0);

    uint8_t toSend[4] = {
            M95P08Instruction::PageEraseM95P08,
            (uint8_t)(address >> 16) & 0xFF,
            (uint8_t)(address >> 8) & 0xFF,
            (uint8_t)(address >> 0) & 0xFF};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 4);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::pageProgram(uint8_t sectorNumber, uint8_t pageNumber, uint8_t *data, uint16_t bytesCount)
{
    if (pageNumber > 7) pageNumber = 7;
    if (bytesCount > 512) bytesCount = 512;
    uint32_t address = M95P08EEPROM::navigateAddress(sectorNumber, pageNumber, 0);

    uint8_t toSend[4] = {
            M95P08Instruction::PageProgramM95P08,
            (uint8_t)(address >> 16) & 0xFF,
            (uint8_t)(address >> 8) & 0xFF,
            (uint8_t)(address >> 0) & 0xFF};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 4);
    M95P08EEPROM::write(data, bytesCount);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::pageWrite(uint8_t sectorNumber, uint8_t pageNumber, uint8_t *data, uint16_t bytesCount)
{
    if (pageNumber > 7) pageNumber = 7;
    if (bytesCount > 512) bytesCount = 512;
    uint32_t address = M95P08EEPROM::navigateAddress(sectorNumber, pageNumber, 0);

    uint8_t toSend[4] = {
            M95P08Instruction::PageWriteM95P08,
            (uint8_t)(address >> 16) & 0xFF,
            (uint8_t)(address >> 8) & 0xFF,
            (uint8_t)(address >> 0) & 0xFF};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 4);
    M95P08EEPROM::write(data, bytesCount);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::byteWrite(uint32_t address, uint8_t *data, uint16_t bytesCount)
{
    if (address > 0xFFFFF) address = 0xFFFFF;

    uint8_t toSend[4] = {
            M95P08Instruction::PageWriteM95P08,
            (uint8_t)(address >> 16) & 0xFF,
            (uint8_t)(address >> 8) & 0xFF,
            (uint8_t)(address >> 0) & 0xFF};

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(toSend, 4);
    M95P08EEPROM::write(data, bytesCount);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::enterDeepPowerdown()
{
    uint8_t instruction = M95P08Instruction::EnterDeepPowerDownM95P08;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::releaseDeepPowerdown()
{
    uint8_t instruction = M95P08Instruction::ReleaseDeepPowerDownM95P08;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::slaveRelease();
}


void M95P08EEPROM::softwareReset()
{
    uint8_t instruction = M95P08Instruction::EnableResetM95P08;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::slaveRelease();

    for (uint16_t wait = 0; wait < 3000; wait++);

    instruction = M95P08Instruction::SoftwareResetM95P08;

    M95P08EEPROM::slaveSelect();
    M95P08EEPROM::write(&instruction, 1);
    M95P08EEPROM::slaveRelease();
}


uint32_t M95P08EEPROM::write(uint8_t *data, uint32_t bytesCount)
{ return HAL_SPI_Transmit(_spiHandler, data, bytesCount, 10); }

uint32_t M95P08EEPROM::read(uint8_t *storage, uint32_t bytesCount)
{ return HAL_SPI_Receive(_spiHandler, storage, bytesCount, 10); }


void M95P08EEPROM::slaveSelect()
{
    if (M95P08EEPROM::_hwCtrSSLo == nullptr) return;

    M95P08EEPROM::_hwCtrSSLo();
//    for (uint8_t wait = 0; wait < 100; wait++);
}


void M95P08EEPROM::slaveRelease()
{
    if (M95P08EEPROM::_hwCtrSSHi == nullptr) return;

//    for (uint8_t wait = 0; wait < 100; wait++);
    M95P08EEPROM::_hwCtrSSHi();
}
