/* Episode 05 - GPIO without the HAL (register level, CMSIS names)
 * CubeMX: do NOT configure PG13 / PG14 / PA0 - we do everything by hand.
 * LD3 = PG13, LD4 = PG14, B1 = PA0 (active-high)                           */

/* USER CODE BEGIN 0 */
static void bm_gpio_init(void)
{
    /* 1) Clock gate: a peripheral without a clock is dead */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOGEN;
    (void)RCC->AHB1ENR;                      /* read back = short safe delay */

    /* 2) PG13, PG14 -> MODER = 01 (general purpose output) */
    GPIOG->MODER &= ~(GPIO_MODER_MODER13   | GPIO_MODER_MODER14);
    GPIOG->MODER |=  (GPIO_MODER_MODER13_0 | GPIO_MODER_MODER14_0);

    /* 3) push-pull, low speed, no pull-up / pull-down */
    GPIOG->OTYPER  &= ~(GPIO_OTYPER_OT13      | GPIO_OTYPER_OT14);
    GPIOG->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED13 | GPIO_OSPEEDR_OSPEED14);
    GPIOG->PUPDR   &= ~(GPIO_PUPDR_PUPD13     | GPIO_PUPDR_PUPD14);

    /* 4) PA0 -> MODER = 00 (input), no pull (external pull-down on board) */
    GPIOA->MODER &= ~GPIO_MODER_MODER0;
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD0;
}

static inline void     led3_on(void)     { GPIOG->BSRR = GPIO_BSRR_BS13; }
static inline void     led3_off(void)    { GPIOG->BSRR = GPIO_BSRR_BR13; }
static inline void     led4_toggle(void) { GPIOG->ODR ^= GPIO_ODR_OD14;  }
static inline uint32_t button_read(void) { return (GPIOA->IDR & GPIO_IDR_ID0) ? 1U : 0U; }

/* crude software delay: only for this demo, never for real timing */
static void bm_delay(volatile uint32_t n)
{
    while (n--) { __NOP(); }
}
/* USER CODE END 0 */

/* USER CODE BEGIN 2 */
bm_gpio_init();
/* USER CODE END 2 */

/* USER CODE BEGIN WHILE */
while (1)
{
    if (button_read()) { led3_on();  }
    else               { led3_off(); }

    led4_toggle();
    bm_delay(400000U);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
