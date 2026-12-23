#include "main.h"

void SystemClock_Config(void);
void ADC1_Init(void);
void Error_Handler(void);

/* ADC tanimlamalari */
ADC_HandleTypeDef hadc1;

volatile uint32_t adcDegeri = 0;
volatile uint32_t gecikmeMs = 0;

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    // GPIO saatlerini aktif et
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    // PA9, PA7 ve dahili LED PA5
    GPIO_InitStruct.Pin = GPIO_PIN_9 |
                          GPIO_PIN_7 |
                          GPIO_PIN_5;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // PB6
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // PC7
    GPIO_InitStruct.Pin = GPIO_PIN_7;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // LED portlari
    GPIO_TypeDef *port[] = {
        GPIOA, GPIOC, GPIOB, GPIOA
    };

    // LED pinleri
    uint16_t pin[] = {
        GPIO_PIN_9,
        GPIO_PIN_7,
        GPIO_PIN_6,
        GPIO_PIN_7
    };

    // Kara simsek siralamasi
    uint8_t sira[] = {0, 1, 2, 3, 2, 1};

    // Dahili yesil LED'i yak
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);

    // ADC konfigurasyonu
    ADC1_Init();

    // ADC donusumunu baslat


    while (1)
    {
        for (int i = 0; i < 6; i++)
        {
            // ADC donusumunu baslat
            if (HAL_ADC_Start(&hadc1) != HAL_OK)
            {
                Error_Handler();
            }

            // Donusumun tamamlanmasini bekle
            if (HAL_ADC_PollForConversion(&hadc1, 100) != HAL_OK)
            {
                Error_Handler();
            }

            // Potansiyometre degerini oku
            adcDegeri = HAL_ADC_GetValue(&hadc1);

            // ADC'yi durdur
            HAL_ADC_Stop(&hadc1);

            // 50-1000 ms araligina donustur
            gecikmeMs = 50 + (adcDegeri * 950) / 4095;

            // LED'i yak
            HAL_GPIO_WritePin(port[sira[i]],
                              pin[sira[i]],
                              GPIO_PIN_SET);

            HAL_Delay(gecikmeMs);

            // LED'i sondur
            HAL_GPIO_WritePin(port[sira[i]],
                              pin[sira[i]],
                              GPIO_PIN_RESET);
        }
    }
}

/* ADC1 konfigurasyonu */

void ADC1_Init(void)
{
    // ADC ve GPIOA saatlerini aktif et
    __HAL_RCC_ADC1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // PA0 pinini analog giris olarak ayarla
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    ADC_ChannelConfTypeDef sConfig = {0};

    // ADC1 secimi
    hadc1.Instance = ADC1;

    // ADC saat frekansi 84 MHz / 4 = 21 MHz
    hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;

    // 12 bit cozunurluk
    hadc1.Init.Resolution = ADC_RESOLUTION_12B;

    // Tek kanalli okuma
    hadc1.Init.ScanConvMode = DISABLE;

    // Surekli donusum
    hadc1.Init.ContinuousConvMode = DISABLE;

    hadc1.Init.DiscontinuousConvMode = DISABLE;

    hadc1.Init.ExternalTrigConvEdge =
        ADC_EXTERNALTRIGCONVEDGE_NONE;

    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;

    // Saga hizali veri
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;

    // Tek donusum kanali
    hadc1.Init.NbrOfConversion = 1;

    // DMA kullanilmiyor
    hadc1.Init.DMAContinuousRequests = DISABLE;

    hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;

    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
        Error_Handler();
    }

    // PA0 - ADC1_IN0
    sConfig.Channel = ADC_CHANNEL_0;

    sConfig.Rank = 1;

    // Ornekleme suresi
    sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;

    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        Error_Handler();
    }
}

/* Hata fonksiyonu */

void Error_Handler(void)
{
    while (1)
    {
    }
}

/* Sistem saat konfigurasyonu - 84 MHz */

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();

    __HAL_PWR_VOLTAGESCALING_CONFIG(
        PWR_REGULATOR_VOLTAGE_SCALE2
    );

    RCC_OscInitStruct.OscillatorType =
        RCC_OSCILLATORTYPE_HSI;

    RCC_OscInitStruct.HSIState = RCC_HSI_ON;

    RCC_OscInitStruct.HSICalibrationValue =
        RCC_HSICALIBRATION_DEFAULT;

    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = 16;
    RCC_OscInitStruct.PLL.PLLN = 336;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
    RCC_OscInitStruct.PLL.PLLQ = 7;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK |
        RCC_CLOCKTYPE_SYSCLK |
        RCC_CLOCKTYPE_PCLK1 |
        RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource =
        RCC_SYSCLKSOURCE_PLLCLK;

    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct,
                            FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}
