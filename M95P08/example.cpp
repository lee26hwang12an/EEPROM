#if defined M95P08_EEPROM_EXAMPLE


#include "app.h"
#include "EEPROM/M95P08/m95p08EEPROM.h"



/*
=====================================================================
    EEPROM SPI
=====================================================================
*/

extern SPI_HandleTypeDef hspi6;

M95P08EEPROM eeprom = M95P08EEPROM(&hspi6);

void eepromCSLo(void) { HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET); }
void eepromCSHi(void) { HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET); }


/*
=====================================================================
    SERIAL DEBUG
=====================================================================
*/
extern UART_HandleTypeDef huart1;
extern "C" {
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif
PUTCHAR_PROTOTYPE
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}
}


/*
=====================================================================
    SETUP
=====================================================================
*/
void setup()
{
    eeprom.appendHardwareControlSS(eepromCSLo, eepromCSHi);
    eeprom.init();

    printf("Power-up Error: %d\n", eeprom.isPowerupError());
    printf("Write progress: %d\n", eeprom.isWriteInProgress());
    printf("Write enabled: %d\n", eeprom.isWriteEnabled());

    uint8_t configSafety[2] = {0xFF, 0xFF};
    eeprom.readConfigSafetyRegs(configSafety);
    printf("Config Register: %x\n", configSafety[0]);
    printf("Safety Register: %x\n", configSafety[1]);


    uint8_t sector = 0;
    uint8_t page = 0;
    uint16_t byteAddr = 0;
    uint32_t numByte = 12;
    uint8_t receive[numByte] = {};
    uint8_t send[numByte] = {
            0x11, 0x22, 0x33, 0x44,
            0x55, 0x66, 0x77, 0x88,
            0x99, 0xAA, 0xBB, 0xCC
    };


    eeprom.readDataSingle(
            eeprom.navigateAddress(sector, page, byteAddr),
            receive, numByte);
    printf("Data at sector %x, page %x, byte %x:\n", sector, page, byteAddr);
    for (uint32_t byteData = 0; byteData < numByte; byteData++)
        printf("%x ", receive[byteData]);
    printf("\n");


    while (eeprom.isWriteEnabled() == 0) eeprom.writeEnable();

    eeprom.pageWrite(sector, page, send, numByte);
    while (eeprom.isWriteInProgress() == 1);


    eeprom.readDataSingle(
            eeprom.navigateAddress(sector, page, byteAddr),
            receive, numByte);
    printf("Data at sector %x, page %x, byte %x:\n", sector, page, byteAddr);
    for (uint32_t byteData = 0; byteData < numByte; byteData++)
        printf("%x ", receive[byteData]);
    printf("\n");


    while (eeprom.isWriteEnabled() == 0) eeprom.writeEnable();

    uint8_t modify = 0xFA;
    eeprom.byteWrite(0x03, &modify, 1);
    while (eeprom.isWriteInProgress() == 1);


    eeprom.readDataSingle(
            eeprom.navigateAddress(sector, page, byteAddr),
            receive, numByte);
    printf("Data at sector %x, page %x, byte %x:\n", sector, page, byteAddr);
    for (uint32_t byteData = 0; byteData < numByte; byteData++)
        printf("%x ", receive[byteData]);
    printf("\n");


    HAL_Delay(1000);
}


/*
=====================================================================
    MAIN LOOP
=====================================================================
*/
void loop()
{

}


#endif /* M95P08_EEPROM_EXAMPLE */
