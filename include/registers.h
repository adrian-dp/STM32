#include <stdint.h>

//-- BASE Addresses --//
#define GPIOC_BASE 0x40011000UL // GPIOC Base Address (general purpose input-output)
#define GPIOA_BASE 0x40010800UL // GPIOA Base Address (general purpose input-output)
#define ADC1_BASE 0x40012400UL // ADC Base Address (analog to digital)
#define RCC_BASE 0x40021000UL // RCC Base Address (reset and clock control)
#define NVIC_BASE 0xE000E100UL // NVIC Base Address (interrupts)
#define TIM2_BASE 0x40000000UL // TIM2 Base Address (timer 2)
#define DMA_BASE 0x40020000UL // DMA Base Address (direct memory access)

//-- RCC Addresses --//
#define RCC_APB2ENR (volatile uint32_t *)(RCC_BASE + 0x18UL)
#define RCC_APB1ENR (volatile uint32_t *)(RCC_BASE + 0x1CUL)
#define RCC_AHBENR (volatile uint32_t *)(RCC_BASE + 0x14UL)

//-- GPIOA Addresses --//
#define GPIOA_CRL (volatile uint32_t *)(GPIOA_BASE + 0x00UL)

//-- GPIOC Addresses --//
#define GPIOC_CRH (volatile uint32_t *)(GPIOC_BASE + 0x04UL)
#define GPIOC_ODR (volatile uint32_t *)(GPIOC_BASE + 0x0CUL)

//-- ADC Addresses --//
#define ADC1_CR1 (volatile uint32_t *)(ADC1_BASE + 0x04UL)
#define ADC1_CR2 (volatile uint32_t *)(ADC1_BASE + 0x08UL)
#define ADC1_SMPR2 (volatile uint32_t *)(ADC1_BASE + 0x10UL)
#define ADC1_SQR1 (volatile uint32_t *)(ADC1_BASE + 0x2CUL)
#define ADC1_SQR3 (volatile uint32_t *)(ADC1_BASE + 0x34UL)
#define ADC1_DR (volatile uint32_t *)(ADC1_BASE + 0x4CUL)

//-- NVIC Addresses --//
#define NVIC_ISER0 (volatile uint32_t *)(NVIC_BASE + 0x00UL)

//-- TIM2 Addresses --//
#define TIM2_CR1 (volatile uint32_t *)(TIM2_BASE + 0x00UL)
#define TIM2_DIER (volatile uint32_t *)(TIM2_BASE + 0x0CUL)
#define TIM2_SR (volatile uint32_t *)(TIM2_BASE + 0x10UL)
#define TIM2_EGR (volatile uint32_t *)(TIM2_BASE + 0x14UL)
#define TIM2_PSC (volatile uint32_t *)(TIM2_BASE + 0x28UL)
#define TIM2_ARR (volatile uint32_t *)(TIM2_BASE + 0x2CUL)

//-- DMA Addersses --//
#define DMA_CCR1 (volatile uint32_t *)(DMA_BASE + 0x08UL)
#define DMA_CNDTR1 (volatile uint32_t *)(DMA_BASE + 0x0CUL)
#define DMA_CPAR1 (volatile uint32_t *)(DMA_BASE + 0x10UL)
#define DMA_CMAR1 (volatile uint32_t *)(DMA_BASE + 0x14UL)