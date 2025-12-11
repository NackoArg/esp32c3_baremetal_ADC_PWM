/* ===================== LIBRERIAS ===================== */
#include <stdint.h>
#include <stdbool.h>
#include "WDT_FEED.h"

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

#define UART_TXFIFO_CNT_S       16
#define UART_TXFIFO_CNT_V       0x7FU
#define UART_TXFIFO_CNT_M       (UART_TXFIFO_CNT_V << UART_TXFIFO_CNT_S)

#define UART_RXFIFO_CNT_S       0
#define UART_RXFIFO_CNT_V       0x7FU
#define UART_RXFIFO_CNT_M       (UART_RXFIFO_CNT_V << UART_RXFIFO_CNT_S)

/* ===================== TIMG0:T0 ===================== */
#define TIMG_T0CONFIG_REG   (TIMG0_BASE + 0x0000UL)
#define TIMG_T0LO_REG       (TIMG0_BASE + 0x0004UL)
#define TIMG_T0HI_REG       (TIMG0_BASE + 0x0008UL)
#define TIMG_T0UPDATE_REG   (TIMG0_BASE + 0x000CUL)

#define TIMG_T0_EN          BIT(31)
#define TIMG_T0_INCREASE    BIT(30)
#define TIMG_T0_AUTORELOAD  BIT(29)
#define TIMG_T0_DIVIDER_M   0x0000FFFFUL

/* Tick teórico de 1 us (en tu práctica ≈ 1 ms) */
#define TIMG_T0_TICK_HZ     1000000U

/* ===================== PINS Y MÁSCARAS ===================== */
#define SERVO_GPIO      3U
#define PIR_GPIO        0U

#define SERVO_MASK      BIT(SERVO_GPIO)
#define PIR_MASK        BIT(PIR_GPIO)

/* ===================== CONSTANTES VARIAS ===================== */
/* Intervalo de actualización de la rampa del servo */
#define SERVO_RAMP_INTERVAL_US   100U   // ~100 ms aprox

/* Delay para re-mostrar el mensaje de consulta (~2 s) */
#define MENU_REPROMPT_DELAY_US   2000U  // ~2 s

/* Delay de servo “abierto” (~2 s) */
#define SERVO_OPEN_HOLD_US       2000U  // ~2 s permaneciendo en apertura máxima

/* =========== LEDC: parámetros para SERVO =========== */
#define LEDC_PWM_FREQ_HZ       50ULL
#define LEDC_TIMER_RES_BITS    11U
#define LEDC_TIMER_SOURCE_HZ   80000000ULL
#define LEDC_CLK_DIV_FRAC_BITS 8U

#define LEDC_TIMER_DIVIDER_NUM (LEDC_TIMER_SOURCE_HZ << LEDC_CLK_DIV_FRAC_BITS)
#define LEDC_TIMER_DIVIDER_DEN (LEDC_PWM_FREQ_HZ * (1ULL << LEDC_TIMER_RES_BITS))
#define LEDC_TIMER_DIVIDER     ((uint32_t)(LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN))

#define LEDC_DUTY_MAX          ((1U << LEDC_TIMER_RES_BITS) - 1U)
#define LEDC_DUTY_SHIFT        4U

#define SERVO_MIN_DUTY   (((LEDC_DUTY_MAX + 1U) * 5U)  / 100U)  // puerta abierta
#define SERVO_MAX_DUTY   (((LEDC_DUTY_MAX + 1U) * 10U) / 100U)  // puerta cerrada

#if ((LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN) == 0) || \
    ((LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN) > 0x3FFFFU)
#error "LEDC_TIMER_DIVIDER fuera de rango para el campo de 18 bits"
#endif

/* ===================== RAMPA / ESTADO SERVO ===================== */
static uint32_t servo_duty_gbl = SERVO_MAX_DUTY;  // duty actual (arranca cerrado)
#define SERVO_STEP_DUTY  14U                      // tamaño del salto de la rampa

static uint32_t servo_last_update_ticks = 0U;

/* ======= MÁQUINA DE ESTADOS DEL SERVO (PUERTA) ======= */
typedef enum {
    SERVO_STATE_CERRADO = 0U,        // En posición inicial (duty = SERVO_MAX_DUTY)
    SERVO_STATE_ABRIENDO,            // Moviéndose hacia SERVO_MIN_DUTY
    SERVO_STATE_ESPERA_ABIERTO,      // Quieto en apertura máxima, esperando 2 s
    SERVO_STATE_CERRANDO             // Moviéndose de vuelta hacia SERVO_MAX_DUTY
} servo_state_t;

static servo_state_t servo_state_gbl = SERVO_STATE_CERRADO;
static uint32_t      servo_open_hold_start_ticks = 0U;

/* ===================== MENÚ: ESTADO ===================== */
static bool     menu_waiting_reprompt     = false;
static uint32_t menu_reprompt_start_ticks = 0U;

/* ===================== PROTOTIPOS ===================== */
static void gpio_init(void);
static void ledc_init(void);
static void ledc_set_duty(uint32_t duty);

/* Servo: máquina de estados (ahora recibe now_ticks) */
static void servo_update_state(uint32_t now_ticks);

static void timg0_timer_init(void);
static uint32_t timg0_get_time_ticks(void);

static void uart_init(void);
static void uart_write_char(char c);
static void uart_write_uint32(uint32_t value);
static bool uart_read_char_nonblocking(char *out_char);

/* Helper para imprimir el texto fijo del menú */
static void uart_print_menu_prompt(void);

/* ===================== GPIO INIT ===================== */
static void gpio_init(void)
{
    uint32_t reg;

    /* SERVO: GPIO3 salida PWM (LEDC) */
    reg = REG32(IO_MUX_GPIO3_REG);
    reg &= ~(IO_MUX_FUN_IE | IO_MUX_FUN_PU | IO_MUX_FUN_PD | IO_MUX_MCU_SEL_MASK);
    reg |= (IO_MUX_MCU_SEL_GPIO << 12);
    REG32(IO_MUX_GPIO3_REG) = reg;

    REG32(GPIO_ENABLE_W1TS_REG) = SERVO_MASK;

    /* PIR: GPIO0 entrada digital */
    reg = REG32(IO_MUX_GPIO0_REG);
    reg &= ~(IO_MUX_FUN_PU | IO_MUX_FUN_PD | IO_MUX_MCU_SEL_MASK);
    reg |= IO_MUX_FUN_IE;
    reg |= (IO_MUX_MCU_SEL_GPIO << 12);
    REG32(IO_MUX_GPIO0_REG) = reg;

    REG32(GPIO_ENABLE_W1TC_REG) = PIR_MASK;
}

/* ===================== LEDC INIT ===================== */
static void ledc_init(void)
{
    REG32(SYSTEM_PERIP_CLK_EN0_REG) |= SYSTEM_LEDC_CLK_EN;
    REG32(SYSTEM_PERIP_RST_EN0_REG) |= SYSTEM_LEDC_RST;
    REG32(SYSTEM_PERIP_RST_EN0_REG) &= ~SYSTEM_LEDC_RST;

    uint32_t ledc_conf = REG32(LEDC_CONF_REG);
    ledc_conf |= LEDC_CLK_EN;
    ledc_conf &= ~LEDC_APB_CLK_SEL_M;
    ledc_conf |= (LEDC_APB_CLK_SEL_APB << LEDC_APB_CLK_SEL_S);
    REG32(LEDC_CONF_REG) = ledc_conf;

    uint32_t timer_conf = REG32(LEDC_LSTIMER0_CONF_REG);
    timer_conf &= ~(LEDC_CLK_DIV_LSTIMER0_M |
                    LEDC_LSTIMER0_DUTY_RES_M |
                    LEDC_LSTIMER0_PAUSE);
    timer_conf |= ((LEDC_TIMER_DIVIDER << LEDC_CLK_DIV_LSTIMER0_S) & LEDC_CLK_DIV_LSTIMER0_M);
    timer_conf |= ((LEDC_TIMER_RES_BITS << LEDC_LSTIMER0_DUTY_RES_S) & LEDC_LSTIMER0_DUTY_RES_M);
    REG32(LEDC_LSTIMER0_CONF_REG) = timer_conf;

    REG32(LEDC_LSTIMER0_CONF_REG) |=  LEDC_LSTIMER0_RST;
    REG32(LEDC_LSTIMER0_CONF_REG) &= ~LEDC_LSTIMER0_RST;
    REG32(LEDC_LSTIMER0_CONF_REG) |=  LEDC_LSTIMER0_PARA_UP;

    REG32(LEDC_LSCH0_HPOINT_REG) = 0;
    REG32(LEDC_LSCH0_DUTY_REG)   = 0;

    uint32_t ch0_conf0 = REG32(LEDC_LSCH0_CONF0_REG);
    ch0_conf0 &= ~(LEDC_TIMER_SEL_LSCH0_M | LEDC_IDLE_LV_LSCH0 | LEDC_SIG_OUT_EN_LSCH0);
    ch0_conf0 |= LEDC_SIG_OUT_EN_LSCH0;
    REG32(LEDC_LSCH0_CONF0_REG) = ch0_conf0;
    REG32(LEDC_LSCH0_CONF0_REG) |= LEDC_PARA_UP_LSCH0;

    uint32_t ch0_conf1 = REG32(LEDC_LSCH0_CONF1_REG);
    ch0_conf1 |= LEDC_DUTY_START_LSCH0;
    REG32(LEDC_LSCH0_CONF1_REG) = ch0_conf1;

    /* Arrancamos con el servo cerrado (duty máximo) */
    servo_duty_gbl   = SERVO_MAX_DUTY;
    servo_state_gbl  = SERVO_STATE_CERRADO;
    ledc_set_duty(servo_duty_gbl);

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

/* ===================== MÁQUINA DE ESTADOS DEL SERVO ===================== */
/*
 * SERVO_STATE_CERRADO        : duty = SERVO_MAX_DUTY (reposo).
 * SERVO_STATE_ABRIENDO       : disminuye duty hasta SERVO_MIN_DUTY.
 * SERVO_STATE_ESPERA_ABIERTO : mantiene duty en SERVO_MIN_DUTY durante 2 s.
 * SERVO_STATE_CERRANDO       : aumenta duty hasta SERVO_MAX_DUTY.
 */
static void servo_update_state(uint32_t now_ticks)
{
    switch (servo_state_gbl) {
    case SERVO_STATE_CERRADO:
        /* Aseguramos duty en la posición cerrada */
        servo_duty_gbl = SERVO_MAX_DUTY;
        ledc_set_duty(servo_duty_gbl);
        break;

    case SERVO_STATE_ABRIENDO:
        if (servo_duty_gbl > SERVO_MIN_DUTY) {
            /* Nos movemos hacia la apertura máxima (duty más chico) */
            if (servo_duty_gbl - SERVO_STEP_DUTY < SERVO_MIN_DUTY) {
                servo_duty_gbl = SERVO_MIN_DUTY;
            } else {
                servo_duty_gbl -= SERVO_STEP_DUTY;
            }
            ledc_set_duty(servo_duty_gbl);
        }

        /* ¿Ya llegamos a la apertura máxima? */
        if (servo_duty_gbl <= SERVO_MIN_DUTY) {
            /* Pasamos a estado de espera en la posición abierta */
            servo_state_gbl             = SERVO_STATE_ESPERA_ABIERTO;
            servo_open_hold_start_ticks = now_ticks;
        }
        break;

    case SERVO_STATE_ESPERA_ABIERTO: {
        /* Mantenemos el duty en SERVO_MIN_DUTY por seguridad */
        servo_duty_gbl = SERVO_MIN_DUTY;
        ledc_set_duty(servo_duty_gbl);

        /* Comprobamos si ya pasaron los 2 s */
        uint32_t delta_hold = now_ticks - servo_open_hold_start_ticks;
        if (delta_hold >= SERVO_OPEN_HOLD_US) {
            /* Ahora sí, comenzar a cerrar */
            servo_state_gbl = SERVO_STATE_CERRANDO;
        }
        break;
    }

    case SERVO_STATE_CERRANDO:
        if (servo_duty_gbl < SERVO_MAX_DUTY) {
            /* Nos movemos de vuelta hacia la posición inicial (duty más grande) */
            if (servo_duty_gbl + SERVO_STEP_DUTY > SERVO_MAX_DUTY) {
                servo_duty_gbl = SERVO_MAX_DUTY;
            } else {
                servo_duty_gbl += SERVO_STEP_DUTY;
            }
            ledc_set_duty(servo_duty_gbl);
        }

        /* ¿Ya llegamos a la posición cerrada? */
        if (servo_duty_gbl >= SERVO_MAX_DUTY) {
            servo_state_gbl = SERVO_STATE_CERRADO;
        }
        break;

    default:
        /* Por seguridad, si algo raro pasa, volvemos a cerrado */
        servo_state_gbl = SERVO_STATE_CERRADO;
        servo_duty_gbl  = SERVO_MAX_DUTY;
        ledc_set_duty(servo_duty_gbl);
        break;
    }
}

/* ===================== TIMG0 ===================== */
static void timg0_timer_init(void)
{
    uint32_t reg = REG32(TIMG_T0CONFIG_REG);

    reg &= ~TIMG_T0_DIVIDER_M;
    reg |= (80U & TIMG_T0_DIVIDER_M);   // 80 -> tick "rápido"

    reg |= TIMG_T0_INCREASE;
    reg |= TIMG_T0_AUTORELOAD;

    REG32(TIMG_T0CONFIG_REG) = reg;

    REG32(TIMG_T0LO_REG) = 0U;
    REG32(TIMG_T0HI_REG) = 0U;

    REG32(TIMG_T0CONFIG_REG) |= TIMG_T0_EN;
}

static uint32_t timg0_get_time_ticks(void)
{
    REG32(TIMG_T0UPDATE_REG) = 1U;
    return REG32(TIMG_T0LO_REG);
}

/* ===================== UART ===================== */
static void uart_init(void)
{
    /* Config por defecto del ROM: UART0 115200, TX/RX conectados al USB-serial */
}

static void uart_write_char(char c)
{
    while (1) {
        uint32_t status   = REG32(UART_STATUS_REG);
        uint32_t fifo_cnt = (status >> UART_TXFIFO_CNT_S) & UART_TXFIFO_CNT_V;
        if (fifo_cnt < UART_TXFIFO_CNT_V) break;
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

static bool uart_read_char_nonblocking(char *out_char)
{
    uint32_t status   = REG32(UART_STATUS_REG);
    uint32_t rx_count = (status >> UART_RXFIFO_CNT_S) & UART_RXFIFO_CNT_V;

    if (rx_count == 0U) return false;

    uint32_t fifo_val = REG32(UART_FIFO_REG);
    *out_char = (char)(fifo_val & 0xFFU);
    return true;
}

/* ===================== HELPER: imprimir prompt menú ===================== */
static void uart_print_menu_prompt(void)
{
    uart_write_char('C'); uart_write_char('o'); uart_write_char('n');
    uart_write_char('s'); uart_write_char('u'); uart_write_char('l');
    uart_write_char('t'); uart_write_char('a'); uart_write_char('r');
    uart_write_char(' '); uart_write_char('r'); uart_write_char('e');
    uart_write_char('g'); uart_write_char('i'); uart_write_char('s');
    uart_write_char('t'); uart_write_char('r'); uart_write_char('o');
    uart_write_char(' '); uart_write_char('d'); uart_write_char('e');
    uart_write_char('l'); uart_write_char(' '); uart_write_char('s');
    uart_write_char('i'); uart_write_char('s'); uart_write_char('t');
    uart_write_char('e'); uart_write_char('m'); uart_write_char('a');
    uart_write_char('?'); uart_write_char(' ');
    uart_write_char('('); uart_write_char('y'); uart_write_char('/');
    uart_write_char('N'); uart_write_char(')');
    uart_write_char('\r'); uart_write_char('\n');
}

/* ===================== MAIN ===================== */
int main(void)
{
    disable_timg_wdt(TIMG0_BASE);
    disable_timg_wdt(TIMG1_BASE);
    disable_rtc_wdts();

    gpio_init();
    ledc_init();
    uart_init();
    timg0_timer_init();

    /* Mensaje inicial: sistema listo */
    uart_write_char('S'); uart_write_char('i'); uart_write_char('s');
    uart_write_char('t'); uart_write_char('e'); uart_write_char('m');
    uart_write_char('a'); uart_write_char(' ');
    uart_write_char('l'); uart_write_char('i'); uart_write_char('s');
    uart_write_char('t'); uart_write_char('o'); uart_write_char('.');
    uart_write_char('\r'); uart_write_char('\n');

    /* Primera consulta inmediata */
    uart_print_menu_prompt();

    uint32_t now = timg0_get_time_ticks();
    servo_last_update_ticks = now;

    uint32_t motion_count   = 0U;
    uint32_t prev_pir_state = 0U;

    while (1) {
        uint32_t now_ticks = timg0_get_time_ticks();

        /* --- PIR: detección de flancos y conteo --- */
        uint32_t pir_state = (REG32(GPIO_IN_REG) & PIR_MASK) ? 1U : 0U;
        bool pir_flanco_asc = ((pir_state == 1U) && (prev_pir_state == 0U));

        if (pir_flanco_asc) {
            /* Siempre contamos la detección de movimiento */
            motion_count++;

            /* Solo disparamos movimiento si el servo está en reposo (cerrado) */
            if (servo_state_gbl == SERVO_STATE_CERRADO) {
                servo_state_gbl = SERVO_STATE_ABRIENDO;  // iniciar ciclo abrir -> esperar -> cerrar
            }
        }

        prev_pir_state = pir_state;

        /* --- MENÚ: leer comando del usuario (no bloqueante) --- */
        {
            char cmd;
            if (uart_read_char_nonblocking(&cmd)) {
                if ((cmd == 'y') || (cmd == 'Y')) {
                    /* 1) Mostrar ciclos realizados */
                    uart_write_char('c'); uart_write_char('i');
                    uart_write_char('c'); uart_write_char('l');
                    uart_write_char('o'); uart_write_char('s');
                    uart_write_char(' ');

                    uart_write_char('r'); uart_write_char('e');
                    uart_write_char('a'); uart_write_char('l');
                    uart_write_char('i'); uart_write_char('z');
                    uart_write_char('a'); uart_write_char('d');
                    uart_write_char('o'); uart_write_char('s');
                    uart_write_char(':'); uart_write_char(' ');

                    uart_write_uint32(motion_count);
                    uart_write_char('\r');
                    uart_write_char('\n');

                    /* 2) Arrancar espera de 2 s para reimprimir el prompt */
                    menu_waiting_reprompt     = true;
                    menu_reprompt_start_ticks = now_ticks;
                }
                /* Cualquier otra tecla: la ignoramos */
            }
        }

        /* --- MENÚ: si estamos esperando, comprobar delay de 2 s --- */
        if (menu_waiting_reprompt) {
            uint32_t delta = now_ticks - menu_reprompt_start_ticks;
            if (delta >= MENU_REPROMPT_DELAY_US) {
                uart_print_menu_prompt();
                menu_waiting_reprompt = false;
            }
        }

        /* --- SERVO: rampa temporizada con TIMG0 (máquina de estados) --- */
        {
            uint32_t delta_ramp = now_ticks - servo_last_update_ticks;
            if (delta_ramp >= SERVO_RAMP_INTERVAL_US) {
                servo_update_state(now_ticks);
                servo_last_update_ticks = now_ticks;
            }
        }
    }
}
