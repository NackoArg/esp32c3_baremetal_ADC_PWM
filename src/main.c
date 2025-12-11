#ifndef INC_COMMON_DEFINES_H
#define INC_COMMON_DEFINES_H

#include <stdint.h>
#include <stdbool.h>
#include "WDT_FEED.h"

#endif

/* ===================== MACROS BÁSICAS ===================== */
#define BIT(n)              (1U << (n))                    // Máscara de un bit
#define REG32(addr)         (*(volatile uint32_t *)(addr)) // Acceso 32-bit

/* ===================== BASES DE PERIFÉRICOS ===================== */
#define DR_REG_UART_BASE        0x60000000UL  // UART0 (para logs / consola)
#define DR_REG_GPIO_BASE        0x60004000UL  // GPIO
#define DR_REG_IO_MUX_BASE      0x60009000UL  // IO_MUX
#define DR_REG_SYSTEM_BASE      0x600C0000UL  // SYSTEM (clocks / resets)
#define DR_REG_LEDC_BASE        0x60019000UL  // LEDC (PWM)
/* TIMG0_BASE y TIMG1_BASE vienen de WDT_FEED.h */

/* ===================== GPIO ===================== */
#define GPIO_OUT_W1TS_REG    (DR_REG_GPIO_BASE + 0x0008)
#define GPIO_OUT_W1TC_REG    (DR_REG_GPIO_BASE + 0x000C)
#define GPIO_ENABLE_W1TS_REG (DR_REG_GPIO_BASE + 0x0024)
#define GPIO_ENABLE_W1TC_REG (DR_REG_GPIO_BASE + 0x0028)
#define GPIO_IN_REG          (DR_REG_GPIO_BASE + 0x003C)  // Entrada GPIO

/* ===================== IO_MUX ===================== */
#define IO_MUX_GPIO0_REG    (DR_REG_IO_MUX_BASE + 0x0004) // GPIO0 -> PIR
#define IO_MUX_GPIO3_REG    (DR_REG_IO_MUX_BASE + 0x0010) // GPIO3 -> SERVO

#define IO_MUX_FUN_IE       BIT(9)         // Input enable digital
#define IO_MUX_FUN_PU       BIT(8)         // Pull-up
#define IO_MUX_FUN_PD       BIT(7)         // Pull-down
#define IO_MUX_MCU_SEL_MASK (0x7U << 12)   // Selector de función
#define IO_MUX_MCU_SEL_GPIO 1U             // Función GPIO

/* ===================== SYSTEM (clocks / resets) ===================== */
#define SYSTEM_PERIP_CLK_EN0_REG (DR_REG_SYSTEM_BASE + 0x0010)
#define SYSTEM_PERIP_RST_EN0_REG (DR_REG_SYSTEM_BASE + 0x0018)

#define SYSTEM_LEDC_CLK_EN       BIT(11)
#define SYSTEM_LEDC_RST          BIT(11)

/* ===================== LEDC (PWM) ===================== */
#define LEDC_LSTIMER0_CONF_REG   (DR_REG_LEDC_BASE + 0x00A0)
#define LEDC_LSTIMER0_PARA_UP    BIT(25)
#define LEDC_LSTIMER0_RST        BIT(23)
#define LEDC_LSTIMER0_PAUSE      BIT(22)
#define LEDC_CLK_DIV_LSTIMER0_M  ((0x0003FFFFU) << 4)
#define LEDC_CLK_DIV_LSTIMER0_S  4
#define LEDC_LSTIMER0_DUTY_RES_M ((0xFU) << 0)
#define LEDC_LSTIMER0_DUTY_RES_S 0

#define LEDC_CONF_REG            (DR_REG_LEDC_BASE + 0x00D0)
#define LEDC_CLK_EN              BIT(31)
#define LEDC_APB_CLK_SEL_M       ((0x3U) << 0)
#define LEDC_APB_CLK_SEL_S       0
#define LEDC_APB_CLK_SEL_APB     1U       // Fuente: APB_CLK = 80 MHz

#define LEDC_LSCH0_CONF0_REG     (DR_REG_LEDC_BASE + 0x0000)
#define LEDC_PARA_UP_LSCH0       BIT(4)
#define LEDC_IDLE_LV_LSCH0       BIT(3)
#define LEDC_SIG_OUT_EN_LSCH0    BIT(2)
#define LEDC_TIMER_SEL_LSCH0_M   ((0x3U) << 0)
#define LEDC_TIMER_SEL_LSCH0_S   0

#define LEDC_LSCH0_HPOINT_REG    (DR_REG_LEDC_BASE + 0x0004)
#define LEDC_LSCH0_DUTY_REG      (DR_REG_LEDC_BASE + 0x0008)

#define LEDC_LSCH0_CONF1_REG     (DR_REG_LEDC_BASE + 0x000C)
#define LEDC_DUTY_START_LSCH0    BIT(31)

/* ========= MATRIZ SEÑAL GPIO/LEDC ========= */
#define GPIO_FUNC3_OUT_SEL_CFG_REG (DR_REG_GPIO_BASE + 0x0560)
#define GPIO_FUNC3_OEN_INV_SEL      BIT(10)
#define GPIO_FUNC3_OEN_SEL          BIT(9)
#define GPIO_FUNC3_OUT_INV_SEL      BIT(8)
#define GPIO_FUNC3_OUT_SEL_M        ((0xFFU) << 0)
#define GPIO_FUNC3_OUT_SEL_S        0

#define LEDC_LS_SIG_OUT0_IDX    45U  // Señal PWM LS canal 0

/* ===================== UART0 ===================== */
#define UART_FIFO_REG           (DR_REG_UART_BASE + 0x0000) // FIFO TX/RX
#define UART_STATUS_REG         (DR_REG_UART_BASE + 0x001C) // Estado UART

/* Campo TXFIFO_CNT (bytes en FIFO de TX) */
#define UART_TXFIFO_CNT_S       16
#define UART_TXFIFO_CNT_V       0x7FU
#define UART_TXFIFO_CNT_M       (UART_TXFIFO_CNT_V << UART_TXFIFO_CNT_S)

/* Campo RXFIFO_CNT (bytes válidos en FIFO de RX) */
#define UART_RXFIFO_CNT_S       0
#define UART_RXFIFO_CNT_V       0x7FU
#define UART_RXFIFO_CNT_M       (UART_RXFIFO_CNT_V << UART_RXFIFO_CNT_S)

/* ===================== TIMG0:T0 (timer libre para medir intervalos) ===================== */
#define TIMG_T0CONFIG_REG   (TIMG0_BASE + 0x0000UL)
#define TIMG_T0LO_REG       (TIMG0_BASE + 0x0004UL)
#define TIMG_T0HI_REG       (TIMG0_BASE + 0x0008UL)
#define TIMG_T0UPDATE_REG   (TIMG0_BASE + 0x000CUL)

#define TIMG_T0_EN          BIT(31)
#define TIMG_T0_INCREASE    BIT(30)
#define TIMG_T0_AUTORELOAD  BIT(29)
#define TIMG_T0_DIVIDER_M   0x0000FFFFUL     // Campo divisor (usamos bits bajos)

/* Tick de 1 us (con divisor=80 y clock base = 80 MHz) */
#define TIMG_T0_TICK_HZ     1000000U         // 1 MHz -> ticks = microsegundos

/* ===================== PINS Y MÁSCARAS ===================== */
#define SERVO_GPIO      3U   // GPIO3 -> señal PWM servo
#define PIR_GPIO        0U   // GPIO0 -> salida digital del PIR

#define SERVO_MASK      BIT(SERVO_GPIO)
#define PIR_MASK        BIT(PIR_GPIO)

/* ===================== CONSTANTES VARIAS ===================== */
/* Intervalo de actualización de la rampa del servo (en microsegundos) */
#define SERVO_RAMP_INTERVAL_US   100U

/* Intervalo para mostrar la pregunta del menú (2 s) */
#define MENU_PROMPT_INTERVAL_US  2000000U

/* =========== LEDC: parámetros para SERVO =========== */
/* PWM ≈ 50 Hz, resolución 11 bits (0..2047) */
#define LEDC_PWM_FREQ_HZ       50ULL
#define LEDC_TIMER_RES_BITS    11U
#define LEDC_TIMER_SOURCE_HZ   80000000ULL
#define LEDC_CLK_DIV_FRAC_BITS 8U

#define LEDC_TIMER_DIVIDER_NUM (LEDC_TIMER_SOURCE_HZ << LEDC_CLK_DIV_FRAC_BITS)
#define LEDC_TIMER_DIVIDER_DEN (LEDC_PWM_FREQ_HZ * (1ULL << LEDC_TIMER_RES_BITS))
#define LEDC_TIMER_DIVIDER     ((uint32_t)(LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN))

#define LEDC_DUTY_MAX          ((1U << LEDC_TIMER_RES_BITS) - 1U)
#define LEDC_DUTY_SHIFT        4U

/* Rango típico servo: ~1 ms (0°) a ~2 ms (180°) en periodo 20 ms (~5% a ~10%) */
#define SERVO_MIN_DUTY   (((LEDC_DUTY_MAX + 1U) * 5U)  / 100U)  // ≈ 5% -> ~0°
#define SERVO_MAX_DUTY   (((LEDC_DUTY_MAX + 1U) * 10U) / 100U)  // ≈ 10% -> ~180°

#if ((LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN) == 0) || \
    ((LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN) > 0x3FFFFU)
#error "LEDC_TIMER_DIVIDER fuera de rango para el campo de 18 bits"
#endif

/* ===================== RAMPA: VARIABLES GLOBALES ===================== */
static uint32_t servo_duty_gbl = SERVO_MAX_DUTY;  // duty actual del servo
#define SERVO_STEP_DUTY  16U                      // tamaño del salto de la rampa

/* ===================== CONTROL RAMPA SERVO (TIEMPO) ===================== */
static uint32_t servo_last_update_ticks = 0U;

/* ===================== MENÚ (TIEMPO) ===================== */
static uint32_t menu_last_prompt_ticks = 0U;

/* ===================== PROTOTIPOS ===================== */
static void gpio_init(void);
static void ledc_init(void);
static void ledc_set_duty(uint32_t duty);
static void servo_update_with_ramp(uint32_t pir_state);

/* TIMG helpers */
static void timg0_timer_init(void);
static uint32_t timg0_get_time_ticks(void);

/* UART helpers */
static void uart_init(void);
static void uart_write_char(char c);
static void uart_write_uint32(uint32_t value);
static bool uart_read_char_nonblocking(char *out_char);

/* ===================== GPIO INIT ===================== */
static void gpio_init(void)
{
    uint32_t reg;

    /* SERVO en GPIO3: salida controlada por LEDC (sin pulls, función GPIO) */
    reg = REG32(IO_MUX_GPIO3_REG);
    reg &= ~(IO_MUX_FUN_IE | IO_MUX_FUN_PU | IO_MUX_FUN_PD | IO_MUX_MCU_SEL_MASK);
    reg |= (IO_MUX_MCU_SEL_GPIO << 12);      // Función GPIO (salida por matriz)
    REG32(IO_MUX_GPIO3_REG) = reg;

    REG32(GPIO_ENABLE_W1TS_REG) = SERVO_MASK; // GPIO3 como salida

    /* PIR en GPIO0: entrada digital (con IE) */
    reg = REG32(IO_MUX_GPIO0_REG);
    reg &= ~(IO_MUX_FUN_PU | IO_MUX_FUN_PD | IO_MUX_MCU_SEL_MASK);
    reg |= IO_MUX_FUN_IE;                    // Habilitar entrada digital
    reg |= (IO_MUX_MCU_SEL_GPIO << 12);      // Función GPIO
    REG32(IO_MUX_GPIO0_REG) = reg;

    REG32(GPIO_ENABLE_W1TC_REG) = PIR_MASK;  // Asegurar que GPIO0 NO es salida
}

/* ===================== LEDC INIT (PWM SERVO) ===================== */
static void ledc_init(void)
{
    /* Activar clock/reset de LEDC */
    REG32(SYSTEM_PERIP_CLK_EN0_REG) |= SYSTEM_LEDC_CLK_EN;
    REG32(SYSTEM_PERIP_RST_EN0_REG) |= SYSTEM_LEDC_RST;
    REG32(SYSTEM_PERIP_RST_EN0_REG) &= ~SYSTEM_LEDC_RST;

    /* Seleccionar reloj APB (80 MHz) y habilitar módulo LEDC */
    uint32_t ledc_conf = REG32(LEDC_CONF_REG);
    ledc_conf |= LEDC_CLK_EN;
    ledc_conf &= ~LEDC_APB_CLK_SEL_M;
    ledc_conf |= (LEDC_APB_CLK_SEL_APB << LEDC_APB_CLK_SEL_S);
    REG32(LEDC_CONF_REG) = ledc_conf;

    /* Configurar timer low-speed 0: resolución y divisor fraccional */
    uint32_t timer_conf = REG32(LEDC_LSTIMER0_CONF_REG);
    timer_conf &= ~(LEDC_CLK_DIV_LSTIMER0_M |
                    LEDC_LSTIMER0_DUTY_RES_M |
                    LEDC_LSTIMER0_PAUSE);
    timer_conf |= ((LEDC_TIMER_DIVIDER << LEDC_CLK_DIV_LSTIMER0_S) & LEDC_CLK_DIV_LSTIMER0_M);
    timer_conf |= ((LEDC_TIMER_RES_BITS << LEDC_LSTIMER0_DUTY_RES_S) & LEDC_LSTIMER0_DUTY_RES_M);
    REG32(LEDC_LSTIMER0_CONF_REG) = timer_conf;

    /* Reset rápido del timer y aplicar parámetros */
    REG32(LEDC_LSTIMER0_CONF_REG) |=  LEDC_LSTIMER0_RST;
    REG32(LEDC_LSTIMER0_CONF_REG) &= ~LEDC_LSTIMER0_RST;
    REG32(LEDC_LSTIMER0_CONF_REG) |=  LEDC_LSTIMER0_PARA_UP;

    /* Canal 0: duty 0, usa timer 0, salida habilitada */
    REG32(LEDC_LSCH0_HPOINT_REG) = 0;
    REG32(LEDC_LSCH0_DUTY_REG)   = 0;

    uint32_t ch0_conf0 = REG32(LEDC_LSCH0_CONF0_REG);
    ch0_conf0 &= ~(LEDC_TIMER_SEL_LSCH0_M | LEDC_IDLE_LV_LSCH0 | LEDC_SIG_OUT_EN_LSCH0);
    ch0_conf0 |= LEDC_SIG_OUT_EN_LSCH0;   // Timer 0 (valor 0) y salida activa
    REG32(LEDC_LSCH0_CONF0_REG) = ch0_conf0;
    REG32(LEDC_LSCH0_CONF0_REG) |= LEDC_PARA_UP_LSCH0;

    uint32_t ch0_conf1 = REG32(LEDC_LSCH0_CONF1_REG);
    ch0_conf1 |= LEDC_DUTY_START_LSCH0;   // Usar DUTY_REG
    REG32(LEDC_LSCH0_CONF1_REG) = ch0_conf1;

    /* Posición inicial del servo (180°) */
    servo_duty_gbl = SERVO_MAX_DUTY;
    ledc_set_duty(servo_duty_gbl);

    /* Conectar LEDC LS canal 0 a GPIO3 vía matriz de señales */
    uint32_t func3 = REG32(GPIO_FUNC3_OUT_SEL_CFG_REG);
    func3 &= ~(GPIO_FUNC3_OEN_INV_SEL |
               GPIO_FUNC3_OEN_SEL     |
               GPIO_FUNC3_OUT_INV_SEL |
               GPIO_FUNC3_OUT_SEL_M);
    func3 |= (LEDC_LS_SIG_OUT0_IDX << GPIO_FUNC3_OUT_SEL_S) & GPIO_FUNC3_OUT_SEL_M;
    REG32(GPIO_FUNC3_OUT_SEL_CFG_REG) = func3;
}

/* ===================== SET DUTY SERVO ===================== */
static void ledc_set_duty(uint32_t duty)
{
    if (duty > LEDC_DUTY_MAX) {
        duty = LEDC_DUTY_MAX;
    }

    REG32(LEDC_LSCH0_DUTY_REG) = duty << LEDC_DUTY_SHIFT;
    REG32(LEDC_LSCH0_CONF1_REG) |= LEDC_DUTY_START_LSCH0;
    REG32(LEDC_LSCH0_CONF0_REG) |= LEDC_PARA_UP_LSCH0;
}

/* ===================== RAMPA DEL SERVO ===================== */
static void servo_update_with_ramp(uint32_t pir_state)
{
    uint32_t target;

    if (pir_state) {
        /* PIR = 1 -> queremos ir a "0°" (pulso corto) */
        target = SERVO_MIN_DUTY;
    } else {
        /* PIR = 0 -> queremos ir a "180°" (pulso largo) */
        target = SERVO_MAX_DUTY;
    }

    if (servo_duty_gbl < target) {
        servo_duty_gbl += SERVO_STEP_DUTY;
        if (servo_duty_gbl > target) {
            servo_duty_gbl = target;
        }
    } else if (servo_duty_gbl > target) {
        servo_duty_gbl -= SERVO_STEP_DUTY;
        if (servo_duty_gbl < target) {
            servo_duty_gbl = target;
        }
    } else {
        /* Ya estamos en el objetivo */
    }

    ledc_set_duty(servo_duty_gbl);
}

/* ===================== TIMG0:T0 INIT + LECTURA ===================== */
static void timg0_timer_init(void)
{
    /* Configuramos T0 como contador ascendente libre, tick de 1 us aprox
     * Asumimos clock base = 80 MHz -> divisor = 80 => 1 MHz.
     */
    uint32_t reg = REG32(TIMG_T0CONFIG_REG);

    reg &= ~TIMG_T0_DIVIDER_M;                  // Limpia divisor
    reg |= (80U & TIMG_T0_DIVIDER_M);           // Divisor = 80

    reg |= TIMG_T0_INCREASE;                    // Contador ascendente
    reg |= TIMG_T0_AUTORELOAD;                  // Auto-reload

    REG32(TIMG_T0CONFIG_REG) = reg;

    /* Arrancamos desde 0 */
    REG32(TIMG_T0LO_REG) = 0U;
    REG32(TIMG_T0HI_REG) = 0U;

    /* Habilitar el timer */
    REG32(TIMG_T0CONFIG_REG) |= TIMG_T0_EN;
}

/* Ticks de 1 us, 0..4294967295 us (~4294 s) */
static uint32_t timg0_get_time_ticks(void)
{
    /* Latch de los registros LO/HI (aunque luego usemos solo LO) */
    REG32(TIMG_T0UPDATE_REG) = 1U;

    uint32_t lo = REG32(TIMG_T0LO_REG);
    return lo;
}

/* ===================== UART: INIT + TX/RX ===================== */
static void uart_init(void)
{
    /* Confiamos en la configuración del ROM:
     *  - UART0 a 115200 baudios
     *  - TX/RX ya conectados al USB-serial del DevKit
     */
}

static void uart_write_char(char c)
{
    /* Esperar hasta que el FIFO de TX tenga espacio */
    while (1) {
        uint32_t status   = REG32(UART_STATUS_REG);
        uint32_t fifo_cnt = (status >> UART_TXFIFO_CNT_S) & UART_TXFIFO_CNT_V;
        if (fifo_cnt < UART_TXFIFO_CNT_V) {
            break;
        }
    }

    REG32(UART_FIFO_REG) = (uint32_t)c;
}

static void uart_write_uint32(uint32_t value)
{
    char buf[10];
    int  idx = 0;

    if (value == 0U) {
        uart_write_char('0');
        return;
    }

    while ((value > 0U) && (idx < (int)sizeof(buf))) {
        uint32_t digit = value % 10U;
        buf[idx++] = (char)('0' + digit);
        value /= 10U;
    }

    while (idx > 0) {
        uart_write_char(buf[--idx]);
    }
}

/* Leer un carácter de RX sin bloquear. Devuelve true si había algo. */
static bool uart_read_char_nonblocking(char *out_char)
{
    uint32_t status   = REG32(UART_STATUS_REG);
    uint32_t rx_count = (status >> UART_RXFIFO_CNT_S) & UART_RXFIFO_CNT_V;

    if (rx_count == 0U) {
        return false;   // No hay datos en RX
    }

    uint32_t fifo_val = REG32(UART_FIFO_REG);
    *out_char = (char)(fifo_val & 0xFFU);
    return true;
}

/* ===================== MAIN ===================== */
int main(void)
{
    /* Deshabilitar watchdogs */
    disable_timg_wdt(TIMG0_BASE);
    disable_timg_wdt(TIMG1_BASE);
    disable_rtc_wdts();

    gpio_init();
    ledc_init();
    uart_init();
    timg0_timer_init();

    /* Inicializamos instantes de referencia para rampa y menú */
    uint32_t now = timg0_get_time_ticks();
    servo_last_update_ticks = now;
    menu_last_prompt_ticks  = now;

    uint32_t motion_count   = 0U;
    uint32_t prev_pir_state = 0U;

    while (1) {
        uint32_t now_ticks = timg0_get_time_ticks();

        /* Leer estado digital del PIR en GPIO0 */
        uint32_t pir_state = (REG32(GPIO_IN_REG) & PIR_MASK) ? 1U : 0U;

        /* Flanco ascendente: 0 -> 1 = nueva "apertura" */
        if ((pir_state == 1U) && (prev_pir_state == 0U)) {
            motion_count++;
        }

        prev_pir_state = pir_state;

        /* --------- MENÚ: leer comando del usuario (no bloqueante) --------- */
        {
            char cmd;
            if (uart_read_char_nonblocking(&cmd)) {
                if ((cmd == 'y') || (cmd == 'Y')) {
                    /* Mostrar el registro actual, usando solo chars */
                    uart_write_char('c');
                    uart_write_char('i');
                    uart_write_char('c');
                    uart_write_char('l');
                    uart_write_char('o');
                    uart_write_char('s');
                    uart_write_char(' ');

                    uart_write_char('r');
                    uart_write_char('e');
                    uart_write_char('a');
                    uart_write_char('l');
                    uart_write_char('i');
                    uart_write_char('z');
                    uart_write_char('a');
                    uart_write_char('d');
                    uart_write_char('o');
                    uart_write_char('s');
                    uart_write_char(':');
                    uart_write_char(' ');

                    uart_write_uint32(motion_count);

                    uart_write_char('\r');
                    uart_write_char('\n');
                } else {
                    /* Cualquier otra cosa: ignoramos */
                }
            }
        }

        /* --------- MENÚ: mostrar la pregunta cada 2 segundos --------- */
        {
            uint32_t delta_menu = now_ticks - menu_last_prompt_ticks;

            if (delta_menu >= MENU_PROMPT_INTERVAL_US) {
                /* "Consultar registro del sistema? (y/N)\r\n" en chars */
                uart_write_char('C');
                uart_write_char('o');
                uart_write_char('n');
                uart_write_char('s');
                uart_write_char('u');
                uart_write_char('l');
                uart_write_char('t');
                uart_write_char('a');
                uart_write_char('r');
                uart_write_char(' ');
                uart_write_char('r');
                uart_write_char('e');
                uart_write_char('g');
                uart_write_char('i');
                uart_write_char('s');
                uart_write_char('t');
                uart_write_char('r');
                uart_write_char('o');
                uart_write_char(' ');
                uart_write_char('d');
                uart_write_char('e');
                uart_write_char('l');
                uart_write_char(' ');
                uart_write_char('s');
                uart_write_char('i');
                uart_write_char('s');
                uart_write_char('t');
                uart_write_char('e');
                uart_write_char('m');
                uart_write_char('a');
                uart_write_char('?');
                uart_write_char(' ');
                uart_write_char('(');
                uart_write_char('y');
                uart_write_char('/');
                uart_write_char('N');
                uart_write_char(')');
                uart_write_char('\r');
                uart_write_char('\n');

                menu_last_prompt_ticks = now_ticks;
            }
        }

        /* --- CONTROL DEL SERVO CON RAMPA, TEMPORIZADO POR TIMG0 --- */
        {
            uint32_t delta_ramp = now_ticks - servo_last_update_ticks;

            if (delta_ramp >= SERVO_RAMP_INTERVAL_US) {
                servo_update_with_ramp(pir_state);
                servo_last_update_ticks = now_ticks;
            }
        }
    }
}
