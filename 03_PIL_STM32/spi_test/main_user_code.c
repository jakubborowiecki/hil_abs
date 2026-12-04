/*
 * TEST 1: master SPI na Nucleo-G491RE rozmawia z slave SPI na Nexys 4 DDR (stala ramka).
 *
 * Wklej fragmenty do odpowiednich sekcji USER CODE w main.c projektu z CubeMX/CubeIDE.
 * NIE uzywaj st.ioc od MathWorks - zrob osobny projekt.
 *
 * USTAWIENIA CUBEMX
 *   Plyta: NUCLEO-G491RE
 *   SPI1:  Full-Duplex Master, Data Size 8 bits, First Bit MSB, Prescaler 64 (ok. 2,7 MHz przy 170 MHz),
 *          CPOL Low, CPHA 1 Edge (tryb 0), NSS: Disable (programowy)
 *          piny: PB3 = SCK, PA6 = MISO, PA7 = MOSI
 *   CS:    PB12 jako GPIO Output, poczatkowy poziom High
 *   LPUART1: 115200 bodow, 8N1 (kabel ST-Link, wirtualny COM; wedlug wczesniejszych testow COM7)
 *
 * POLACZENIE Z NEXYSEM (3,3 V, krotkie przewody; piny Nucleo sprawdz w UM2505)
 *   PB12 (CS)   -> Pmod JA1   (CS to zwykly GPIO; jesli uzyjesz innego pinu, zmien GPIOB/GPIO_PIN_12 w kodzie)
 *   PA7  (MOSI) -> Pmod JA2
 *   PA6  (MISO) <- Pmod JA3
 *   PB3  (SCK)  -> Pmod JA4
 *   GND <-> GND
 *
 * PRZED TESTEM: wgraj bitstream z spi_slave.v, ustaw SW2 = 1 (moment z SPI), wcisnij CPU RESET na Nexysie,
 * dopiero potem uruchom ten program.
 *
 * OCZEKIWANY WYNIK w terminalu (115200):
 *   ok rosnie ok. 1000 na sekunde, bad = 0, hdr = 5A, step zmienia sie co ok. 8 miedzy odczytami,
 *   v maleje od 40.00 m/s, omega spada do 0. Na Nexysie strona 'r' rosnie, strona 'E' = 0.
 *
 * FORMAT RAMEK (16 bajtow, bajt starszy pierwszy)
 *   MOSI (STM32 -> FPGA): 0xA5, nr sekwencji, TB_f (ufix16_En3), TB_r (ufix16_En3), CRC8 bajtow 0..5, reszta 0
 *   MISO (FPGA -> STM32): 0x5A, licznik krokow obiektu, v_acc (sfix16_En11), v (ufix16_En10),
 *                         w_f (ufix16_En8), mu_f (sfix16_En14), w_r (ufix16_En8), mu_r (sfix16_En14),
 *                         CRC8 bajtow 0..13, 0x00
 */

/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* USER CODE BEGIN 0 */
// CRC-8, wielomian 0x07, wartosc poczatkowa 0 (jak w FPGA i w kodeku MATLAB)
static uint8_t crc8(const uint8_t *d, int n)
{
    uint8_t c = 0;
    while (n--) {
        c ^= *d++;
        for (int k = 0; k < 8; k++)
            c = (c & 0x80) ? (uint8_t)((c << 1) ^ 0x07) : (uint8_t)(c << 1);
    }
    return c;
}

// printf przez LPUART1 (ST-Link VCP)
int __io_putchar(int ch)
{
    HAL_UART_Transmit(&hlpuart1, (uint8_t *)&ch, 1, 10);
    return ch;
}
/* USER CODE END 0 */

/* USER CODE BEGIN 2 */
uint8_t  tx[16], rx[16];
uint8_t  seq = 0;
uint32_t ok = 0, bad = 0, t_print = 0;
/* USER CODE END 2 */

/* petla glowna: while (1) { ... } */
    /* USER CODE BEGIN 3 */
    memset(tx, 0, sizeof tx);
    tx[0] = 0xA5;
    tx[1] = seq++;
    tx[2] = 0x8C; tx[3] = 0x00;                 // TB_f = 4480 N*m  (4480 * 8 = 0x8C00)
    tx[4] = 0x29; tx[5] = 0x90;                 // TB_r = 1330 N*m  (1330 * 8 = 0x2990)
    tx[6] = crc8(tx, 6);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);          // CS niski
    for (volatile int i = 0; i < 200; i++) { }                      // ok. 1-2 us: FPGA ma zlapac CS
    HAL_SPI_TransmitReceive(&hspi1, tx, rx, 16, 10);
    for (volatile int i = 0; i < 200; i++) { }
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);            // CS wysoki

    if (rx[0] == 0x5A && rx[14] == crc8(rx, 14)) ok++; else bad++;

    if (HAL_GetTick() - t_print >= 500) {
        t_print = HAL_GetTick();
        unsigned v100 = (unsigned)(((rx[4] << 8) | rx[5]) * 100UL / 1024UL);   // v w 0,01 m/s (ufix16_En10)
        unsigned w10  = (unsigned)(((rx[6] << 8) | rx[7]) * 10UL / 256UL);     // omega_f w 0,1 rad/s (ufix16_En8)
        printf("ok=%lu bad=%lu hdr=%02X step=%u v=%u.%02u omega=%u.%u\r\n",
               (unsigned long)ok, (unsigned long)bad, rx[0], rx[1],
               v100 / 100, v100 % 100, w10 / 10, w10 % 10);
    }
    HAL_Delay(1);                                                   // ok. 1 kHz
    /* USER CODE END 3 */

/*
 * DIAGNOSTYKA
 *   hdr = 00 lub FF       -> zle okablowanie MISO albo brak wspolnej masy
 *   hdr = 5A, bad rosnie  -> za szybki zegar SPI (zwieksz Prescaler do 128) albo zla kolejnosc bajtow
 *   ok rosnie, ale na Nexysie 'r' stoi, 'E' rosnie -> slave odrzuca ramke MOSI (sprawdz CS = JA1, MOSI = JA2)
 *   ani ok, ani bad       -> program zawisl w HAL_SPI_TransmitReceive (sprawdz konfiguracje SPI1)
 */
