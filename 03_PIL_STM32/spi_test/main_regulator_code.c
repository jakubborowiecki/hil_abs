/*
 * HiL, krok 2: regulator ABS (kod z Embedded Codera: solo_reg_hil) steruje obiektem na FPGA przez SPI.
 * Wstawki do main.c projektu fpga_uno1 (zastepuja kod z testu 1: main_user_code.c).
 *
 * Przed kompilacja:
 *   - w solo_reg_hil.h usunieta linia #include "MW_target_hardware_resources.h"  (zrobione)
 *   - w CubeMX (.ioc) wlacz przerwanie LPUART1: NVIC Settings -> LPUART1 global interrupt (log idzie przez HAL_UART_Transmit_IT)
 *   - SPI1: tryb 0, prescaler 64; PB12 = CS (GPIO), poczatkowo High
 *
 * Przebieg jednej iteracji (co 1 ms, na zboczu SysTick):
 *   1) wyslij TB policzone w poprzednim kroku (ramka MOSI) i odbierz ramke z FPGA (MISO),
 *   2) jesli ramka poprawna (naglowek 0x5A + CRC8): rozpakuj do wejsc regulatora, inaczej zostaw poprzednie wejscia,
 *   3) wywolaj solo_reg_hil_step(), zapamietaj TB do nastepnej transakcji (opoznienie jednej probki).
 *
 * START REGULATORA: maszyna stanow w regulatorze liczy fazy 0,4 s od chwili inicjalizacji. Dlatego regulator
 * jest (re)inicjalizowany automatycznie, gdy predkosc z FPGA wraca do ok. 40 m/s (reset obiektu na Nexysie).
 * Procedura testu: SW2 = 1, CPU RESET na Nexysie -> hamowanie z ABS startuje samo.
 *
 * KOLEJNOSC WEJSC regulatora w solo_reg_hil_U: car_acceleration, car_velocity, w_f, mu_f, w_r, mu_r
 * FORMATY ramki MISO: v_acc sfix16_En11, v ufix16_En10, w_f ufix16_En8, mu_f sfix16_En14, w_r ufix16_En8, mu_r sfix16_En14
 */

/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "solo_reg_hil.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PV */
static uint8_t  tx[16], rx[16];
static uint8_t  seq = 0;
static uint32_t ok = 0, bad = 0;
static float    tb_f_cmd = 0.0f, tb_r_cmd = 0.0f;   // moment do wyslania w nastepnej transakcji [N*m]
static uint8_t  running = 0;                        // 1 = regulator pracuje
static float    v_prev = 0.0f;                      // poprzednia poprawnie odebrana predkosc (wykrywanie restartu obiektu)
static uint32_t last_tick = 0, t_log = 0;
static char     logbuf[112];
/* USER CODE END PV */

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

static uint16_t be16(const uint8_t *p) { return (uint16_t)(((uint16_t)p[0] << 8) | p[1]); }

// TB [N*m] -> ufix16_En3 (x8), obciete do 0 ... 8191,875
static uint16_t tb_to_raw(float tb)
{
    if (!(tb > 0.0f)) return 0;                     // tez NaN -> 0
    if (tb > 8191.875f) tb = 8191.875f;
    return (uint16_t)(tb * 8.0f + 0.5f);
}
/* USER CODE END 0 */

/* USER CODE BEGIN 2 */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);   // CS na start wysoki
  solo_reg_hil_initialize();
  last_tick = HAL_GetTick();
/* USER CODE END 2 */

/* petla glowna: while (1) { ... } */
    /* USER CODE BEGIN 3 */
    uint32_t now = HAL_GetTick();
    if (now == last_tick) continue;                 // jeden krok na tick SysTick (1 ms)
    last_tick = now;

    // 1) ramka MOSI: moment policzony w poprzednim kroku
    uint16_t rf = tb_to_raw(tb_f_cmd), rr = tb_to_raw(tb_r_cmd);
    memset(tx, 0, sizeof tx);
    tx[0] = 0xA5;
    tx[1] = seq++;
    tx[2] = (uint8_t)(rf >> 8); tx[3] = (uint8_t)(rf & 0xFF);
    tx[4] = (uint8_t)(rr >> 8); tx[5] = (uint8_t)(rr & 0xFF);
    tx[6] = crc8(tx, 6);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);          // CS niski
    for (volatile int i = 0; i < 200; i++) { }                      // ok. 1-2 us: FPGA ma zlapac CS
    HAL_SPI_TransmitReceive(&hspi1, tx, rx, 16, 10);
    for (volatile int i = 0; i < 200; i++) { }
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);            // CS wysoki

    // 2) odbior: poprawna ramka -> nowe wejscia regulatora
    if (rx[0] == 0x5A && rx[14] == crc8(rx, 14)) {
        ok++;
        solo_reg_hil_U.car_acceleration = (float)(int16_t)be16(&rx[2])  * (1.0f / 2048.0f);
        solo_reg_hil_U.car_velocity     = (float)be16(&rx[4])           * (1.0f / 1024.0f);
        solo_reg_hil_U.w_f              = (float)be16(&rx[6])           * (1.0f / 256.0f);
        solo_reg_hil_U.mu_f             = (float)(int16_t)be16(&rx[8])  * (1.0f / 16384.0f);
        solo_reg_hil_U.w_r              = (float)be16(&rx[10])          * (1.0f / 256.0f);
        solo_reg_hil_U.mu_r             = (float)(int16_t)be16(&rx[12]) * (1.0f / 16384.0f);

        // restart regulatora, gdy obiekt wystartowal od nowa (predkosc skoczyla z malej do ok. 40 m/s)
        if (solo_reg_hil_U.car_velocity > 39.0f && v_prev < 30.0f) {
            solo_reg_hil_initialize();
            running = 1;
        }
        v_prev = solo_reg_hil_U.car_velocity;
    } else {
        bad++;                                      // wejscia zostaja z poprzedniego kroku
    }

    // 3) krok regulatora (tylko po starcie) i zapamietanie momentu do nastepnej transakcji
    if (running) {
        solo_reg_hil_step();
        tb_f_cmd = solo_reg_hil_Y.tb_f;
        tb_r_cmd = solo_reg_hil_Y.tb_r;
    } else {
        tb_f_cmd = 0.0f;
        tb_r_cmd = 0.0f;
    }

    // log co 500 ms, nieblokujacy (przerwanie LPUART1), liczby calkowite zamiast float
    if (now - t_log >= 500 && hlpuart1.gState == HAL_UART_STATE_READY) {
        t_log = now;
        unsigned v100 = (unsigned)(solo_reg_hil_U.car_velocity * 100.0f);
        int n = snprintf(logbuf, sizeof logbuf,
                         "ok=%lu bad=%lu run=%u v=%u.%02u wf=%u wr=%u tbf=%u tbr=%u\r\n",
                         (unsigned long)ok, (unsigned long)bad, (unsigned)running,
                         v100 / 100, v100 % 100,
                         (unsigned)solo_reg_hil_U.w_f, (unsigned)solo_reg_hil_U.w_r,
                         (unsigned)tb_f_cmd, (unsigned)tb_r_cmd);
        HAL_UART_Transmit_IT(&hlpuart1, (uint8_t *)logbuf, (uint16_t)n);
    }
    /* USER CODE END 3 */

/*
 * OCZEKIWANY WYNIK (suchy asfalt, ABS):
 *   po CPU RESET na Nexysie: run=1, v maleje od 40.00 do 0 w ok. 3,7 s, wf i wr > 0 w trakcie hamowania (kola sie nie blokuja),
 *   tbf stabilizuje sie na ok. 4480 N*m (przod) i tbr na ok. 1330 N*m (tyl) w srodkowej fazie hamowania.
 *
 * DIAGNOSTYKA
 *   log urywa sie po pierwszej linii     -> nie wlaczone przerwanie LPUART1 w CubeMX (Transmit_IT nie konczy sie)
 *   run=0 caly czas                      -> predkosc nie przekracza 39 m/s po resecie (sprawdz, czy SW2 = 1 i czy plant rusza)
 *   wf = wr = 0 od razu, v maleje wolno  -> kola zablokowane: regulator nie dziala albo TB na obiekcie stale 8000 (sprawdz SW2)
 *   bad rosnie                           -> jak w tescie 1 (zasilanie/przewody/reset FPGA; bad rosnie tez przy trzymaniu CPU RESET)
 */
