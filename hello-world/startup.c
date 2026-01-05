typedef unsigned int uint32_t;

// 1. Import symbols from Linker Script
extern uint32_t _estack;
extern uint32_t _etext;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

// 2. Function Prototypes
void Reset_Handler(void);
void Default_Handler(void);
int main(void); // Your main app

// 3. The Vector Table (Must be at 0x0800 0000)
// This array tells the CPU where to go when events happen.
__attribute__ ((section(".isr_vector")))
void (* const g_pfnVectors[])(void) = {
    (void (*)(void))((uint32_t)&_estack), // 0: Stack Pointer (End of RAM)
    Reset_Handler,                        // 1: Reset (Power On)
    Default_Handler,                      // 2: NMI
    Default_Handler,                      // 3: HardFault
    // ... add Interrupts
};

// 4. The "Kernel" Logic (Reset Handler)
void Reset_Handler(void)
{
    // A. Copy .data section from Flash to RAM
    uint32_t *pSrc = &_etext; // End of Flash code = Start of Data
    uint32_t *pDest = &_sdata;
    
    while (pDest < &_edata) {
        *pDest++ = *pSrc++;
    }

    // B. Zero out .bss section (Variables = 0)
    pDest = &_sbss;
    while (pDest < &_ebss) {
        *pDest++ = 0;
    }

    // C. Launch the App
    main();
    
    // D. Safety Loop (If main returns)
    while(1);
}

void Default_Handler(void) {
    while(1); // Trap errors here
}