#include <stdint.h>
#include "WDT_FEED.h"

#define BIT(n) (1U << (n))                    // Máscara de un bit
#define REG32(addr) (*(volatile uint32_t *)(addr)) // Acceso directo a registro de 32 bits

#define DR_REG_GPIO_BASE        0x60004000UL  // Base periférico GPIO
#define DR_REG_IO_MUX_BASE      0x60009000UL  // Base IO_MUX (selección de función/pulls)
#define DR_REG_SYSTEM_BASE      0x600C0000UL  // Base registro de sistema (clocks/resets)
#define DR_REG_APB_SARADC_BASE  0x60040000UL  // Base ADC SAR digital
#define DR_REG_LEDC_BASE        0x60019000UL  // Base bloque LEDC (PWM hardware)

/* ================= GPIO ================ */
#define GPIO_OUT_W1TS_REG    (DR_REG_GPIO_BASE + 0x0008)  // Set pin high (write-1-to-set)
#define GPIO_OUT_W1TC_REG    (DR_REG_GPIO_BASE + 0x000C)  // Set pin low  (write-1-to-clear)
#define GPIO_ENABLE_W1TS_REG (DR_REG_GPIO_BASE + 0x0024)  // Habilitar OE
#define GPIO_ENABLE_W1TC_REG (DR_REG_GPIO_BASE + 0x0028)  // Deshabilitar OE

/* =============== IO_MUX ================ */
#define IO_MUX_GPIO0_REG    (DR_REG_IO_MUX_BASE + 0x0004) // IO_MUX para GPIO0 (ADC)
#define IO_MUX_GPIO3_REG    (DR_REG_IO_MUX_BASE + 0x0010) // IO_MUX para GPIO3 (servo)
#define IO_MUX_FUN_IE       BIT(9)   // Input enable digital
#define IO_MUX_FUN_PU       BIT(8)   // Pull-up digital
#define IO_MUX_FUN_PD       BIT(7)   // Pull-down digital
#define IO_MUX_MCU_SEL_MASK (0x7U << 12) // Selector de función
#define IO_MUX_MCU_SEL_GPIO 1U       // Función GPIO

/* ============ SYSTEM (clocks/resets) ============ */
#define SYSTEM_PERIP_CLK_EN0_REG (DR_REG_SYSTEM_BASE + 0x0010) // Registro de clocks
#define SYSTEM_PERIP_RST_EN0_REG (DR_REG_SYSTEM_BASE + 0x0018) // Registro de resets
#define SYSTEM_APB_SARADC_CLK_EN BIT(28) // Bit de clock para ADC SAR
#define SYSTEM_APB_SARADC_RST    BIT(28) // Bit de reset para ADC SAR
#define SYSTEM_LEDC_CLK_EN       BIT(11) // Bit de clock para LEDC
#define SYSTEM_LEDC_RST          BIT(11) // Bit de reset para LEDC

/* ================== ADC (APB_SARADC) ================== */
#define APB_SARADC_CTRL_REG            (DR_REG_APB_SARADC_BASE + 0x0000) // Control general ADC
#define APB_SARADC_START_FORCE         BIT(0)  // Forzar arranque digital
#define APB_SARADC_START               BIT(1)  // Señal start SW
#define APB_SARADC_SAR_CLK_GATED       BIT(6)  // Clock gated para SAR
#define APB_SARADC_SAR_CLK_DIV_S       7       // Shift divisor clock
#define APB_SARADC_SAR_CLK_DIV_M       (0xFFU << APB_SARADC_SAR_CLK_DIV_S)
#define APB_SARADC_XPD_SAR_FORCE_S     27      // Shift modo power
#define APB_SARADC_XPD_SAR_FORCE_M     (0x3U << APB_SARADC_XPD_SAR_FORCE_S)

#define APB_SARADC_ONETIME_SAMPLE_REG  (DR_REG_APB_SARADC_BASE + 0x0020) // Control oneshot
#define APB_SARADC1_ONETIME_SAMPLE     BIT(31) // Selecciona ADC1
#define APB_SARADC_ONETIME_START       BIT(29) // Lanzar conversión
#define APB_SARADC_ONETIME_CHANNEL_S   25      // Shift canal
#define APB_SARADC_ONETIME_CHANNEL_M   (0xFU << APB_SARADC_ONETIME_CHANNEL_S)
#define APB_SARADC_ONETIME_ATTEN_S     23      // Shift atenuación
#define APB_SARADC_ONETIME_ATTEN_M     (0x3U << APB_SARADC_ONETIME_ATTEN_S)

#define APB_SARADC_1_DATA_STATUS_REG   (DR_REG_APB_SARADC_BASE + 0x002C) // Resultado ADC1

#define APB_SARADC_INT_ENA_REG         (DR_REG_APB_SARADC_BASE + 0x0040) // Enable de flags
#define APB_SARADC_ADC1_DONE_INT_ENA   BIT(31) // Habilita flag ADC1 done
#define APB_SARADC_INT_ST_REG          (DR_REG_APB_SARADC_BASE + 0x0048) // Estado de flags
#define APB_SARADC_ADC1_DONE_INT_ST    BIT(31) // Flag ADC1 conversión terminada
#define APB_SARADC_INT_CLR_REG         (DR_REG_APB_SARADC_BASE + 0x004C) // Clear de flags
#define APB_SARADC_ADC1_DONE_INT_CLR   BIT(31) // Limpia flag done

/* ================== LEDC (PWM) ================== */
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
#define LEDC_APB_CLK_SEL_APB     1U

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

/* ========= MATRIZ DE SEÑAL GPIO/LEDC ========= */
#define GPIO_FUNC3_OUT_SEL_CFG_REG (DR_REG_GPIO_BASE + 0x0560)
#define GPIO_FUNC3_OEN_INV_SEL      BIT(10)
#define GPIO_FUNC3_OEN_SEL          BIT(9)
#define GPIO_FUNC3_OUT_INV_SEL      BIT(8)
#define GPIO_FUNC3_OUT_SEL_M        ((0xFFU) << 0)
#define GPIO_FUNC3_OUT_SEL_S        0

#define LEDC_LS_SIG_OUT0_IDX    45U  // Señal PWM canal 0 (low-speed)

/* ================== PINS Y MÁSCARAS ================== */
#define SERVO_GPIO      3U   // GPIO3: señal de control del servo
#define POT_GPIO        0U   // GPIO0: entrada analógica (potenciómetro)

#define SERVO_MASK      BIT(SERVO_GPIO)
#define POT_MASK        BIT(POT_GPIO)

/* ================== ADC: constantes útiles ================== */
#define ADC_ATTEN_11DB  3U       // Atenuación 11 dB (~3.3 V full scale)
#define ADC_MAX_VALUE   4095U    // 12 bits -> 0..4095

#define LOOP_DELAY      5000U    // Delay simple en el loop

/* =========== LEDC: parámetros para SERVO =========== */
/* Queremos: PWM ≈ 50 Hz, resolución 11 bits (0..2047) */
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
 * Eso es ~5% a ~10% de duty.
 * Usamos porcentajes sobre el periodo completo (LEDC_DUTY_MAX+1).
 */
#define SERVO_MIN_DUTY   (((LEDC_DUTY_MAX + 1U) * 2U)  / 100U)  // ≈ 5% del periodo
#define SERVO_MAX_DUTY   (((LEDC_DUTY_MAX + 1U) * 15U) / 100U)  // ≈ 10% del periodo

#if ((LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN) == 0) || \
    ((LEDC_TIMER_DIVIDER_NUM / LEDC_TIMER_DIVIDER_DEN) > 0x3FFFFU)
#error "LEDC_TIMER_DIVIDER fuera de rango para el campo de 18 bits"
#endif

static void ledc_set_duty(uint32_t duty);

/* ========== INICIALIZACIÓN DE GPIO ========== */
static void gpio_init(void) {
    uint32_t reg;

    /* SERVO en GPIO3: salida controlada por LEDC (sin pulls, función GPIO) */
    reg = REG32(IO_MUX_GPIO3_REG);
    reg &= ~(IO_MUX_FUN_IE | IO_MUX_FUN_PU | IO_MUX_FUN_PD | IO_MUX_MCU_SEL_MASK);
    reg |= (IO_MUX_MCU_SEL_GPIO << 12);      // Función GPIO
    REG32(IO_MUX_GPIO3_REG) = reg;

    REG32(GPIO_ENABLE_W1TS_REG) = SERVO_MASK; // Habilitar GPIO3 como salida

    /* GPIO0 en modo analógico (sin OE ni pulls) para el potenciómetro */
    reg = REG32(IO_MUX_GPIO0_REG);
    reg &= ~(IO_MUX_FUN_IE | IO_MUX_FUN_PU | IO_MUX_FUN_PD | IO_MUX_MCU_SEL_MASK);
    REG32(IO_MUX_GPIO0_REG) = reg;

    REG32(GPIO_ENABLE_W1TC_REG) = POT_MASK;   // Deshabilitar salida en GPIO0 (entrada/alta Z)
}

/* ========== INICIALIZACIÓN DEL ADC ========== */
static void adc_init(void) {
    /* Clock/reset del SARADC */
    REG32(SYSTEM_PERIP_CLK_EN0_REG) |= SYSTEM_APB_SARADC_CLK_EN;
    REG32(SYSTEM_PERIP_RST_EN0_REG) |= SYSTEM_APB_SARADC_RST;
    REG32(SYSTEM_PERIP_RST_EN0_REG) &= ~SYSTEM_APB_SARADC_RST;

    /* Forzar ADC encendido, activar clock y fijar divisor */
    uint32_t ctrl = REG32(APB_SARADC_CTRL_REG);
    ctrl |= APB_SARADC_SAR_CLK_GATED;                      // Habilitar clock SAR
    ctrl &= ~APB_SARADC_XPD_SAR_FORCE_M;                   // Limpiar campo de power
    ctrl |= (3U << APB_SARADC_XPD_SAR_FORCE_S);            // Forzar ADC siempre encendido
    ctrl &= ~APB_SARADC_SAR_CLK_DIV_M;                     // Limpiar divisor
    ctrl |= (4U << APB_SARADC_SAR_CLK_DIV_S);              // Divisor = 4 (APB_CLK/4)
    ctrl &= ~(APB_SARADC_START_FORCE | APB_SARADC_START);  // Sin start forzado por ahora
    REG32(APB_SARADC_CTRL_REG) = ctrl;

    /* Configurar canal 0 con atenuación 11 dB (full scale ~3.3 V) */
    uint32_t sample = REG32(APB_SARADC_ONETIME_SAMPLE_REG);
    sample |= APB_SARADC1_ONETIME_SAMPLE;                  // Usar ADC1
    sample &= ~APB_SARADC_ONETIME_CHANNEL_M;
    sample |= (0U << APB_SARADC_ONETIME_CHANNEL_S);        // Canal 0 -> GPIO0
    sample &= ~APB_SARADC_ONETIME_ATTEN_M;
    sample |= (ADC_ATTEN_11DB << APB_SARADC_ONETIME_ATTEN_S);
    sample &= ~APB_SARADC_ONETIME_START;                   // START en 0
    REG32(APB_SARADC_ONETIME_SAMPLE_REG) = sample;

    /* Habilitar y limpiar flag de conversión terminada */
    REG32(APB_SARADC_INT_ENA_REG) |= APB_SARADC_ADC1_DONE_INT_ENA;
    REG32(APB_SARADC_INT_CLR_REG) = APB_SARADC_ADC1_DONE_INT_CLR;
}

/* ========== INICIALIZACIÓN DEL LEDC PARA SERVO ========== */
static void ledc_init(void) {
    /* Activar clock/reset de LEDC */
    REG32(SYSTEM_PERIP_CLK_EN0_REG) |= SYSTEM_LEDC_CLK_EN;
    REG32(SYSTEM_PERIP_RST_EN0_REG) |= SYSTEM_LEDC_RST;
    REG32(SYSTEM_PERIP_RST_EN0_REG) &= ~SYSTEM_LEDC_RST;

    /* Seleccionar reloj APB (80 MHz) y habilitar módulo */
    uint32_t ledc_conf = REG32(LEDC_CONF_REG);
    ledc_conf |= LEDC_CLK_EN;                              // Habilitar clock interno LEDC
    ledc_conf &= ~LEDC_APB_CLK_SEL_M;
    ledc_conf |= (LEDC_APB_CLK_SEL_APB << LEDC_APB_CLK_SEL_S); // Fuente: APB
    REG32(LEDC_CONF_REG) = ledc_conf;

    /* Configurar temporizador low-speed 0: resolución y divisor fraccionario (8 bits fracc.) */
    uint32_t timer_conf = REG32(LEDC_LSTIMER0_CONF_REG);
    timer_conf &= ~(LEDC_CLK_DIV_LSTIMER0_M | LEDC_LSTIMER0_DUTY_RES_M | LEDC_LSTIMER0_PAUSE);
    timer_conf |= ((LEDC_TIMER_DIVIDER << LEDC_CLK_DIV_LSTIMER0_S) & LEDC_CLK_DIV_LSTIMER0_M);
    timer_conf |= ((LEDC_TIMER_RES_BITS << LEDC_LSTIMER0_DUTY_RES_S) & LEDC_LSTIMER0_DUTY_RES_M);
    REG32(LEDC_LSTIMER0_CONF_REG) = timer_conf;

    /* Reset rápido del timer para que arranque limpio */
    REG32(LEDC_LSTIMER0_CONF_REG) |= LEDC_LSTIMER0_RST;
    REG32(LEDC_LSTIMER0_CONF_REG) &= ~LEDC_LSTIMER0_RST;
    REG32(LEDC_LSTIMER0_CONF_REG) |= LEDC_LSTIMER0_PARA_UP;   // Aplicar parámetros

    /* Inicializar canal 0: duty 0, usa timer 0, habilita salida */
    REG32(LEDC_LSCH0_HPOINT_REG) = 0;                         // Comienzo del pulso
    REG32(LEDC_LSCH0_DUTY_REG) = 0;                           // Duty inicial = 0

    uint32_t ch0_conf0 = REG32(LEDC_LSCH0_CONF0_REG);
    ch0_conf0 &= ~(LEDC_TIMER_SEL_LSCH0_M | LEDC_IDLE_LV_LSCH0 | LEDC_SIG_OUT_EN_LSCH0);
    /* Timer 0 (valor por defecto 0 en TIMER_SEL) y habilitamos salida */
    ch0_conf0 |= LEDC_SIG_OUT_EN_LSCH0;
    REG32(LEDC_LSCH0_CONF0_REG) = ch0_conf0;
    REG32(LEDC_LSCH0_CONF0_REG) |= LEDC_PARA_UP_LSCH0;        // Aplicar configuración del canal

    uint32_t ch0_conf1 = REG32(LEDC_LSCH0_CONF1_REG);
    ch0_conf1 |= LEDC_DUTY_START_LSCH0;                       // Comenzar a usar DUTY_REG
    REG32(LEDC_LSCH0_CONF1_REG) = ch0_conf1;

    /* Conectar señal LEDC canal 0 a GPIO3 mediante matriz de IO */
    uint32_t func3 = REG32(GPIO_FUNC3_OUT_SEL_CFG_REG);
    func3 &= ~(GPIO_FUNC3_OEN_INV_SEL | GPIO_FUNC3_OEN_SEL | GPIO_FUNC3_OUT_INV_SEL | GPIO_FUNC3_OUT_SEL_M);
    func3 |= (LEDC_LS_SIG_OUT0_IDX << GPIO_FUNC3_OUT_SEL_S) & GPIO_FUNC3_OUT_SEL_M;
    REG32(GPIO_FUNC3_OUT_SEL_CFG_REG) = func3;

    /* Posición inicial del servo: ángulo mínimo (SERVO_MIN_DUTY) */
    ledc_set_duty(SERVO_MIN_DUTY);
}

/* ========== LECTURA ONESHOT DEL ADC ========== */
static uint16_t adc_sample_once(void) {
    /* Pulso de start (low→high) para disparar conversión oneshot */
    uint32_t sample = REG32(APB_SARADC_ONETIME_SAMPLE_REG);
    sample &= ~APB_SARADC_ONETIME_START;                     // Asegurar START=0
    REG32(APB_SARADC_ONETIME_SAMPLE_REG) = sample;

    /* Pequeño delay para estabilizar antes del flanco */
    for (volatile uint32_t i = 0; i < 32; ++i) {
        __asm__ volatile("nop");
    }

    sample |= APB_SARADC_ONETIME_START;                      // START=1 -> lanzar conversión
    REG32(APB_SARADC_ONETIME_SAMPLE_REG) = sample;

    /* Esperar a que el ADC indique que terminó la conversión */
    while ((REG32(APB_SARADC_INT_ST_REG) & APB_SARADC_ADC1_DONE_INT_ST) == 0U) {
        /* busy wait */
    }

    /* Capturo 12 bits útiles y limpio flag */
    uint32_t raw = REG32(APB_SARADC_1_DATA_STATUS_REG) & 0x1FFFFU;
    REG32(APB_SARADC_INT_CLR_REG) = APB_SARADC_ADC1_DONE_INT_CLR;

    return (uint16_t)(raw & 0x0FFFU);                        // 12 bits -> 0..4095
}

/* ========== DELAY SENCILLO ========== */
static void short_delay(void) {
    /* Busy-wait simple (no timers configurados) */
    for (volatile uint32_t i = 0; i < LOOP_DELAY; ++i) {
        __asm__ volatile("nop");
    }
}

/* ========== ACTUALIZAR DUTY DEL SERVO (LEDC canal 0) ========== */
static void ledc_set_duty(uint32_t duty) {
    if (duty > LEDC_DUTY_MAX) {
        duty = LEDC_DUTY_MAX;                                // Saturar si se pasa
    }

    /* El hardware espera DUTY << 4 (4 bits fraccionales) */
    REG32(LEDC_LSCH0_DUTY_REG) = duty << LEDC_DUTY_SHIFT;

    /* Indicar que hay un nuevo duty para el canal */
    REG32(LEDC_LSCH0_CONF1_REG) |= LEDC_DUTY_START_LSCH0;
    REG32(LEDC_LSCH0_CONF0_REG) |= LEDC_PARA_UP_LSCH0;
}

/* ========== MAIN: ADC -> SERVO ========== */
int main(void) {
    /* Deshabilitar watchdogs para bucle infinito didáctico */
    disable_timg_wdt(TIMG0_BASE);
    disable_timg_wdt(TIMG1_BASE);
    disable_rtc_wdts();

    /* Inicializaciones básicas de GPIO, ADC y PWM (LEDC) */
    gpio_init();
    adc_init();
    ledc_init();

    while (1) {
        /* 1) Leer posición del potenciómetro (0..4095) */
        uint16_t sample = adc_sample_once();

        /* 2) Mapear rango ADC (0..4095) al duty del servo (SERVO_MIN_DUTY..SERVO_MAX_DUTY) */
        uint32_t servo_range = SERVO_MAX_DUTY - SERVO_MIN_DUTY;

        /* Escalamos linealmente: 0 -> SERVO_MIN, 4095 -> SERVO_MAX */
        uint32_t duty = SERVO_MIN_DUTY +
                        ((uint32_t)sample * servo_range) / ADC_MAX_VALUE;

        /* 3) Actualizar PWM del servo en GPIO3 */
        ledc_set_duty(duty);

        /* 4) Pequeño delay antes de la próxima lectura/actualización */
        short_delay();
    }
}
