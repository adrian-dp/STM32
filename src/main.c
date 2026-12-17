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

volatile uint16_t adc_values[2];

//-- LED13 FUNCTIONS --//

void LED13_init () {
  //-- LED13 CONFIGURATION --//

  // Enable I/O Port C's clock
  *RCC_APB2ENR |= (1U << 4);
  
  // Configure as output mode and general purpose push-pull
  *GPIOC_CRH &= ~(0xFU << 20);
  *GPIOC_CRH |= (0x2U << 20);
}

void LED13_off () {
  //-- LED CONTROL --//

  // Turn LED off
  *GPIOC_ODR |= 1U << 13;
}

void LED13_on () {
  //-- LED CONTROL --//

  // Turn LED on
  *GPIOC_ODR &= ~(1U << 13);
}

//-- ADC1 FUNCTIONS --//

void ADC1_init () {
  //-- INPUT CONFIGURATION --//

  // Enable port A clock
  *RCC_APB2ENR |= (1U << 2);

  // Set MODE to input and CNF to analog for A0 & A1
  *GPIOA_CRL &= ~(0xFU << 0);
  *GPIOA_CRL &= ~(0xFU << 4);
  
  //-- ADC CONFIGURATION --//

  // Enable the ADC clock
  *RCC_APB2ENR |= (1U << 9);

  // Wake up the ADC peripheral
  *ADC1_CR2 |= (1U << 0);

  // Enable Scan mode
  *ADC1_CR1 |= (1U << 8);

  // Enable the DMA mode
  *ADC1_CR2 |= (1U << 8);

  // Set amount of conversions to 2
  *ADC1_SQR1 &= ~(0xFU << 20);
  *ADC1_SQR1 |= (1U << 20);

  // Select Channel 0 as Rank 1
  *ADC1_SQR3 &= ~(0x1FU << 0);

  // Select Channel 1 as Rank 2
  *ADC1_SQR3 &= ~(0x1FU << 5);
  *ADC1_SQR3 |= (1U << 5);

  // Set sample time of Channel 0 to 55.5 cycles
  *ADC1_SMPR2 &= ~(0x7U << 0);
  *ADC1_SMPR2 |= (0x5U << 0);

  // Set sample time of Channel 1 to 55.5 cycles
  *ADC1_SMPR2 &= ~(0x7U << 3);
  *ADC1_SMPR2 |= (0x5U << 3);

  //-- CALIBRATION --//

  // Create a delay for calibration
  volatile uint32_t delay = 8U;
  while (delay > 0U) {
    delay--;
  }

  // Reset calibration bits
  *ADC1_CR2 |= (1U << 3);

  // Wait for reset calibration to finish
  while (*ADC1_CR2 & (1U << 3)) { // Wait until bit 3 and 1 = 0
    // Holding on
  }
  
  // Start calibration
  *ADC1_CR2 |= (1U << 2);

  // Wait for calibration to finish
  while (*ADC1_CR2 & (1U << 2)) { // Wait until bit 2 and 1 = 0
    // Holding on
  }

  //-- TRIGGER CONFIGURATION --//

  // Enable external trigger
  *ADC1_CR2 |= (1U << 20);

  // Select software trigger
  *ADC1_CR2 |= (0x7U << 17);
}

void ADC1_start_conv () {
  //-- ADC1 CONTROL --//

  // Start conversion
  *ADC1_CR2 |= (1U << 22);
}

//-- TIM2 FUNCTIONS --//

void TIM2_init () {
  //-- TIM2 CONFIGURATION --//

  //-- TIMING --//
  // System clock: 8 MHz HSI (no PLL configured)
  // Counter clock = 8,000,000 / (PSC + 1) = 8,000,000 / 40,000 = 200 Hz
  // Update rate   = 200 / (ARR + 1)       = 200 / 2            = 100 Hz
  // TIM2 overflows every 10 ms, starting one ADC1 conversion each time

  // Enable TIM2 peripheral clock
  *RCC_APB1ENR |= (1U << 0);

  // Set PSC to 39,999
  *TIM2_PSC = (0x9C3FU);

  // Set ARR to 1
  *TIM2_ARR = (1U << 0);

  // Generate an update to initiate the prescaler
  *TIM2_EGR = (1U << 0);

  // Clear the Update Interrupt Request
  *TIM2_SR = ~(1U << 0);
}

void TIM2_interrupt_init () {
  //-- TIM2 CONFIGURATION --//

  // Enable the Update Interrupt Request
  *TIM2_DIER |= (1U << 0);
  
  // Enable TIM2 global interrupt
  *NVIC_ISER0 = (1U << 28);
}

void TIM2_start_counter () {
  //-- TIM2 CONTROL --//

  // Start TIM2
  *TIM2_CR1 |= (1U << 0);
}

void TIM2_IRQHandler () {
  //-- TIM2 INTERRUPT HANDLER --//

  // Clear the Update Interrupt Flag
  *TIM2_SR = ~(1U << 0);

  // Start ADC1 conversion
  ADC1_start_conv();
}

void DMA_init () {
  //-- DMA CONFIGURATION --//

  // Enable DMA peripheral clock
  *RCC_AHBENR |= (1U << 0);

  // Set-up address FROM ADC1
  *DMA_CPAR1 = (uint32_t)ADC1_DR;

  // Set-up addres TO memory
  *DMA_CMAR1 = (uint32_t)&adc_values[0];

  // Set-up number of data transfers
  *DMA_CNDTR1 = 2;

  // Set-up priority levels
  *DMA_CCR1 &= ~(0x3U << 12);
  *DMA_CCR1 |= (0x2U << 12);

  // Set-up direction from peripheral,
  // Enable circular mode,
  // Disable peripheral increment mode,
  // Enable memory increment mode,
  // Set-up peripheral and memory size as 16-bits
  *DMA_CCR1 &= ~(0xFFU << 4);
  *DMA_CCR1 |= (0x5AU << 4);

  // Enable DMA channel 1
  *DMA_CCR1 |= (1U << 0);
}

//-- FSM STATES --/

void OFF () {
  // Pseudocode

  // Will get called
  // Do nothing/Turn off PWM
}

void AUTO () {
  // Pseudocode

  // Will get called
  // Read temp sensor ADC value
  // Output PWM accordingly

}

void MANUAL () {
  //Pseudocode

  // Will get called
  // Read potentiometer ADC value
  // Output PWM accordingly

}

//-- MAIN FUNCTION --//

int main(void) {

  //-- LED TEST --//

  LED13_init();
  LED13_off();
  LED13_on();

  //-- CONVERSION TEST --//

  // Initializations
  ADC1_init();
  TIM2_init ();
  TIM2_interrupt_init ();
  DMA_init ();

  // Start TIM2
  TIM2_start_counter ();

  while (1) {
    // wait until an interrupt occurs
  }
}