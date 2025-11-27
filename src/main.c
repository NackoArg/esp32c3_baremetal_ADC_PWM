#include <stdint.h>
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

/* ===================== GPIO ===================== */
#define GPIO_OUT_W1TS_REG    (DR_REG_GPIO_BASE + 0x0008)  // (no lo usamos pero lo dejamos)
#define GPIO_OUT_W1TC_REG    (DR_REG_GPIO_BASE + 0x000C)
#define GPIO_ENABLE_W1TS_REG (DR_REG_GPIO_BASE + 0x0024)
#define GPIO_ENABLE_W1TC_REG (DR_REG_GPIO_BASE + 0x0028)
#define GPIO_IN_REG          (DR_REG_GPIO_BASE + 0x003C)  // Registro de entrada GPIO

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
/* Usamos la configuración por defecto del ROM (115200 baudios, TX en GPIO21).
 * Solo necesitamos FIFO y STATUS para escribir caracteres de forma segura.
 */
#define UART_FIFO_REG           (DR_REG_UART_BASE + 0x0000) // FIFO TX/RX
#define UART_STATUS_REG         (DR_REG_UART_BASE + 0x001C) // Estado UART

/* Campo TXFIFO_CNT (cuántos bytes hay en el FIFO de TX) */
#define UART_TXFIFO_CNT_S       16
#define UART_TXFIFO_CNT_V       0x7FU
#define UART_TXFIFO_CNT_M       (UART_TXFIFO_CNT_V << UART_TXFIFO_CNT_S)

/* ===================== PINS Y MÁSCARAS ===================== */
#define SERVO_GPIO      3U   // GPIO3 -> señal PWM servo
#define PIR_GPIO        0U   // GPIO0 -> salida digital del PIR

#define SERVO_MASK      BIT(SERVO_GPIO)
#define PIR_MASK        BIT(PIR_GPIO)

/* ===================== CONSTANTES VARIAS ===================== */
#define LOOP_DELAY      5000U    // delay simple en el loop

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

/* Rango típico servo: ~1 ms (0°) a ~2 ms (180°) en periodo 20 ms
 * ~5% a ~10% del periodo
 */
#define SERVO_MIN_DUTY   (((LEDC_DUTY_MAX + 1U) * 5U)  / 100U)  // ≈ 5% -> ~0°
#define SERVO_MAX_DUTY   (((LEDC_DUTY_MAX + 1U) * 10U) / 100U)  // ≈ 10% -> ~180°

#if ((LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN) == 0) || \
    ((LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN) > 0x3FFFFU)
#error "LEDC_TIMER_DIVIDER fuera de rango para el campo de 18 bits"
#endif

/* ===================== RAMPA: VARIABLES GLOBALES (NUEVO) ===================== */
static uint32_t servo_duty_gbl = SERVO_MAX_DUTY;  // duty actual del servo
#define SERVO_STEP_DUTY  1U                       // pendiente"h": tamaño del salto de la rampa

/* ===================== PROTOTIPOS ===================== */
static void gpio_init(void);
static void ledc_init(void);
static void ledc_set_duty(uint32_t duty);
static void short_delay(void);

/* NUEVO: rampa del servo según pir_state */
static void servo_update_with_ramp(uint32_t pir_state);

/* UART helpers */
static void uart_init(void);
static void uart_write_char(char c);
static void uart_write_str(const char *s);
static void uart_write_uint32(uint32_t value);

/* ===================== GPIO INIT ===================== */
static void gpio_init(void) {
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

    REG32(GPIO_ENABLE_W1TC_REG) = PIR_MASK;  // Asegurar que GPIO0 NO es salida (entrada alta Z)
}

/* ===================== LEDC INIT (PWM SERVO) ===================== */
static void ledc_init(void) {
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

    /* Rampa: arranco con duty máximo (servo "cerrado") (NUEVO) */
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
static void ledc_set_duty(uint32_t duty) {
    if (duty > LEDC_DUTY_MAX) {
        duty = LEDC_DUTY_MAX;
    }

    REG32(LEDC_LSCH0_DUTY_REG) = duty << LEDC_DUTY_SHIFT;
    REG32(LEDC_LSCH0_CONF1_REG) |= LEDC_DUTY_START_LSCH0;
    REG32(LEDC_LSCH0_CONF0_REG) |= LEDC_PARA_UP_LSCH0;
}

/* ===================== RAMPA DEL SERVO (NUEVO) ===================== */
/* Mueve servo_duty_gbl hacia SERVO_MIN_DUTY o SERVO_MAX_DUTY en pasos de SERVO_STEP_DUTY */
static void servo_update_with_ramp(uint32_t pir_state) {
    uint32_t target;

    /* 1) Definimos el duty objetivo según el PIR */
    if (pir_state) {
        /* PIR = 1 -> queremos ir hacia la posición "0°" (pulso corto) */
        target = SERVO_MIN_DUTY;
    } else {
        /* PIR = 0 -> queremos ir hacia la posición "180°" (pulso más largo) */
        target = SERVO_MAX_DUTY;
    }

    /* 2) Movemos el duty global de a saltos de SERVO_STEP_DUTY hacia el target */
    if (servo_duty_gbl < target) {
        servo_duty_gbl += SERVO_STEP_DUTY;
        if (servo_duty_gbl > target) {
            servo_duty_gbl = target;  // saturación hacia arriba
        }
    } else if (servo_duty_gbl > target) {
        servo_duty_gbl -= SERVO_STEP_DUTY;
        if (servo_duty_gbl < target) {
            servo_duty_gbl = target;  // saturación hacia abajo
        }
    } else {
        /* servo_duty_gbl == target -> ya estamos en la posición deseada */
    }

    /* 3) Aplicamos el nuevo duty al hardware LEDC */
    ledc_set_duty(servo_duty_gbl);
}

/* ===================== DELAY SENCILLO ===================== */
static void short_delay(void) {
    for (volatile uint32_t i = 0; i < LOOP_DELAY; ++i) {
        __asm__ volatile("nop");
    }
}

/* ===================== UART: INIT + PRINT ===================== */
static void uart_init(void) {
    /* En este ejemplo NO tocamos clocks ni baudrate.
     * Confiamos en la configuración que dejó la ROM:
     *  - UART0 a 115200 baudios
     *  - TX ya conectado al USB-serial del DevKit
     */
}

static void uart_write_char(char c) {
    /* Esperar hasta que el FIFO de TX tenga espacio (no esté lleno) */
    while (1) {
        uint32_t status   = REG32(UART_STATUS_REG);
        uint32_t fifo_cnt = (status >> UART_TXFIFO_CNT_S) & UART_TXFIFO_CNT_V;
        if (fifo_cnt < UART_TXFIFO_CNT_V) {
            break;
        }
    }

    REG32(UART_FIFO_REG) = (uint32_t)c;
}

static void uart_write_str(const char *s) {
    while (*s != '\0') {
        uart_write_char(*s++);
    }
}

static void uart_write_uint32(uint32_t value) {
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

/* ===================== MAIN ===================== */
int main(void) {
    /* Deshabilitar watchdogs (como siempre en tus ejemplos bare-metal) */
    disable_timg_wdt(TIMG0_BASE);
    disable_timg_wdt(TIMG1_BASE);
    disable_rtc_wdts();

    gpio_init();
    ledc_init();
    uart_init();

    uint32_t motion_count   = 0U;
    uint32_t prev_pir_state = 0U;

    while (1) {
        /* Leer estado digital del PIR en GPIO0 */
        uint32_t pir_state = (REG32(GPIO_IN_REG) & PIR_MASK) ? 1U : 0U;

        /* Detección de flanco ascendente: 0 -> 1 cuenta un nuevo movimiento */
        if ((pir_state == 1U) && (prev_pir_state == 0U)) {
            motion_count++;

            /* Imprimir solo el número: 1, 2, 3, ... (cada uno en una línea) */
            uart_write_uint32(motion_count);
            uart_write_str("\r\n");
        }

        prev_pir_state = pir_state;

        /* Control del servo AHORA CON RAMPA: no salta directo, va de a h = SERVO_STEP_DUTY */
        servo_update_with_ramp(pir_state);

        short_delay();
    }
}
