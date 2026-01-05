typedef unsigned int uint32_t;

// Registers for STM32F4 (Black Pill)
#define RCC_AHB1ENR  (*((volatile uint32_t *)0x40023830))
#define GPIOC_MODER  (*((volatile uint32_t *)0x40020800))
#define GPIOC_ODR    (*((volatile uint32_t *)0x40020814))

int main(void) {
    // 1. Enable Clock for GPIOC (Bit 2)
    RCC_AHB1ENR |= (1 << 2);

    // 2. Set PC13 to Output Mode (01 in bits 27:26)
    GPIOC_MODER &= ~(3 << 26); // Clear
    GPIOC_MODER |=  (1 << 26); // Set

    while(1) {
        // Toggle LED (PC13)
        GPIOC_ODR ^= (1 << 13);
        
        // Terrible delay
        for (volatile int i = 0; i < 1000000; i++);
    }
    return 0;
}