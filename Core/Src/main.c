/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : 2 Laboratorinis darbas - Registrų lygmuo (VILNIUSTECH)
  * @author         : Tomas
  * @note           : Naudojami tik registrai (MODER, ODR, IDR, PUPDR, AHB1ENR)
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* --- KONFIGŪRACIJA --- */
// 1: Seka 0, 2, 3 (2 balai)
// 2: Žalias 1s, Raudonas 2s (2 balai)
// 3: Papildoma dalis (Mygtukas + Dažnis) (4 balai)
#define UZDUOTIS 3

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void GPIO_Init(void); // Pagal šabloną 3.1.3

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
uint32_t lastTickGreen = 0;
uint32_t lastTickRed = 0;
uint32_t greenInterval = 1000;
uint8_t lastButtonState = 0;
/* USER CODE END PV */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();
  SystemClock_Config();

  /* USER CODE BEGIN 2 */
  // Iškviečiame rankinę registrų konfigūraciją
  GPIO_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  while (1)
  {
    /* USER CODE BEGIN 3 */
    uint32_t currentTick = HAL_GetTick();

    // ==========================================
    // UŽDUOTIS 1: Seka 0, 2, 3 (2 balai)
    // ==========================================
    #if UZDUOTIS == 1
    // 0 (00b) - Abu OFF
    GPIOG->ODR &= ~( (1U << 13) | (1U << 14) );
    HAL_Delay(1000);
    // 2 (10b) - Raudonas (PG14) ON, Žalias (PG13) OFF
    GPIOG->ODR |= (1U << 14);
    GPIOG->ODR &= ~(1U << 13);
    HAL_Delay(1000);
    // 3 (11b) - Abu ON
    GPIOG->ODR |= (1U << 13) | (1U << 14);
    HAL_Delay(1000);
    #endif

    // ==========================================
    // UŽDUOTIS 2: Žalias 1s, Raudonas 2s (2 balai)
    // ==========================================
    #if UZDUOTIS == 2
    if (currentTick - lastTickGreen >= 1000) {
        GPIOG->ODR ^= (1U << 13); // Toggle Žalias
        lastTickGreen = currentTick;
    }
    if (currentTick - lastTickRed >= 2000) {
        GPIOG->ODR ^= (1U << 14); // Toggle Raudonas
        lastTickRed = currentTick;
    }
    #endif

    // ==========================================
    // UŽDUOTIS 3: Papildoma dalis (4 balai)
    // ==========================================
    #if UZDUOTIS == 3
    // Nuskaitymas iš IDR registro
    uint8_t buttonPressed = (GPIOA->IDR & (1U << 0)) ? 1 : 0;

    // Raudonas LED dega tik kol mygtukas nuspaustas
    if (buttonPressed) {
        GPIOG->ODR |= (1U << 14);
    } else {
        GPIOG->ODR &= ~(1U << 14);
    }

    // Dažnio keitimas (didėja kas 2s)
    if (buttonPressed == 1 && lastButtonState == 0) {
        greenInterval += 2000;
        if (greenInterval > 9000) greenInterval = 1000;
        HAL_Delay(50); // Debounce
    }
    lastButtonState = buttonPressed;

    // Žalio LED mirksėjimas kintamu dažniu
    if (currentTick - lastTickGreen >= greenInterval) {
        GPIOG->ODR ^= (1U << 13);
        lastTickGreen = currentTick;
    }
    #endif

    /* USER CODE END 3 */
  }
}

/* USER CODE BEGIN 4 */
/**
 * @brief GPIO inicializacija registrų lygmenyje
 */
void GPIO_Init(void)
{
    // 1. Įjungiam laikrodį (Clock) Port A ir Port G
    // AHB1ENR registre: bit 0 (GPIOA), bit 6 (GPIOG)
    RCC->AHB1ENR |= (1U << 0) | (1U << 6);

    // 2. LED konfigūracija (PG13 ir PG14) -> Output (01)
    // MODER registre kiekvienas pin turi po 2 bitus
    GPIOG->MODER &= ~( (3U << (13 * 2)) | (3U << (14 * 2)) ); // Išvalom (00)
    GPIOG->MODER |=  ( (1U << (13 * 2)) | (1U << (14 * 2)) ); // Nustatom Output (01)

    // 3. Mygtuko konfigūracija (PA0) -> Input (00)
    GPIOA->MODER &= ~(3U << (0 * 2));

    // 4. Mygtuko stabilumas (PUPDR) -> Pull-down (10)
    // Tai užtikrina, kad neatleistas mygtukas bus lygus loginiam 0
    GPIOA->PUPDR &= ~(3U << (0 * 2));
    GPIOA->PUPDR |=  (2U << (0 * 2));

    // Pradinė būsena - LED išjungti
    GPIOG->ODR &= ~( (1U << 13) | (1U << 14) );
}
/* USER CODE END 4 */

/**
  * @brief System Clock Configuration
  * @note Ši dalis lieka sugeneruota CubeMX
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 3;
  HAL_RCC_OscConfig(&RCC_OscInitStruct);

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5);
}

void Error_Handler(void)
{
  __disable_irq();
  while (1) {}
}
