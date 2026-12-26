/* Episode 05 - the same LED, using nothing but raw addresses
 * Every address below comes from the Reference Manual RM0090 (memory map)  */

/* USER CODE BEGIN 0 */
#define REG32(addr)        (*(volatile uint32_t *)(addr))

#define RAW_RCC_BASE       0x40023800UL
#define RAW_GPIOG_BASE     0x40021800UL

#define RAW_RCC_AHB1ENR    REG32(RAW_RCC_BASE   + 0x30UL)  /* clock enable   */
#define RAW_GPIOG_MODER    REG32(RAW_GPIOG_BASE + 0x00UL)  /* pin mode       */
#define RAW_GPIOG_ODR      REG32(RAW_GPIOG_BASE + 0x14UL)  /* output data    */
#define RAW_GPIOG_BSRR     REG32(RAW_GPIOG_BASE + 0x18UL)  /* bit set/reset  */

static void raw_led_init(void)
{
    RAW_RCC_AHB1ENR |= (1UL << 6);            /* bit 6 = GPIOGEN             */
    (void)RAW_RCC_AHB1ENR;

    RAW_GPIOG_MODER &= ~(3UL << (13 * 2));    /* clear the 2 mode bits of 13 */
    RAW_GPIOG_MODER |=  (1UL << (13 * 2));    /* 01 = output                 */
}

static void raw_delay(volatile uint32_t n) { while (n--) { } }
/* USER CODE END 0 */

/* USER CODE BEGIN 2 */
raw_led_init();
/* USER CODE END 2 */

/* USER CODE BEGIN WHILE */
while (1)
{
    RAW_GPIOG_BSRR = (1UL << 13);             /* set   PG13 -> LED on        */
    raw_delay(400000U);
    RAW_GPIOG_BSRR = (1UL << (13 + 16));      /* reset PG13 -> LED off       */
    raw_delay(400000U);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
