#pragma once

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

extern I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hi2c2;
extern TIM_HandleTypeDef htim3;
extern SPI_HandleTypeDef hspi1;

// CUBE GENERATED
/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_I2C1_Init(void);
void MX_TIM3_Init(void);
void MX_SPI1_Init(void);

//END - CUBE GENERATED

void InitSTM32CubeMXGenerated(void);

#ifdef __cplusplus
}
#endif

