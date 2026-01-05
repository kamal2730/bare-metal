ENTRY(Reset_Handler)

MEMORY
{
    /* STM32F411xC has 512KB Flash and 128KB RAM */
    FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 512K
    RAM   (rwx): ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
    /* 1. The code goes into Flash */
    .text :
    {
        *(.isr_vector)  /* The Vector Table goes FIRST */
        *(.text)        /* Then your code */
        *(.rodata)      /* Read-only data */
        _etext = .;     /* Mark the end of code in Flash */
    } > FLASH

    /* 2. Initialized variables (int a = 5;) live in Flash but run in RAM */
    .data :
    {
        _sdata = .;     /* Start of RAM data */
        *(.data)
        _edata = .;     /* End of RAM data */
    } > RAM AT > FLASH  /* LOAD in Flash, RUN in RAM */

    /* 3. Zero-initialized variables (int b;) live in RAM */
    .bss :
    {
        _sbss = .;
        *(.bss)
        _ebss = .;
    } > RAM

    /* Set Stack Pointer to end of RAM */
    _estack = ORIGIN(RAM) + LENGTH(RAM);
}