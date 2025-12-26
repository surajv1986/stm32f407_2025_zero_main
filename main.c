#include <stdint.h>

/* Linker-provided symbols (addresses), NOT functions */
extern uint32_t _estack;
extern uint32_t _sidata;  /* start of init values for .data in FLASH */
extern uint32_t _sdata;   /* start of .data in SRAM */
extern uint32_t _edata;   /* end of .data in SRAM */
extern uint32_t _sbss;    /* start of .bss in SRAM */
extern uint32_t _ebss;    /* end of .bss in SRAM */

/* A safe default handler */
__attribute__((noreturn)) void Default_Handler(void) {
    for (;;) { }
}

int main(void);

#define WEAK_DEFAULT_HANDLER(name) \
  void name(void) __attribute__((weak, alias("Default_Handler")))

WEAK_DEFAULT_HANDLER(WWDG_IRQHandler);
WEAK_DEFAULT_HANDLER(PVD_IRQHandler);
WEAK_DEFAULT_HANDLER(TAMP_STAMP_IRQHandler);
WEAK_DEFAULT_HANDLER(EXTI0_IRQHandler);


/* Core exception handlers (weakly alias to Default_Handler) */
void Reset_Handler(void);
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

/* Vector table addresses */
__attribute__((section(".vectors"), used))
const uintptr_t vector_table[] = {
    (uintptr_t)&_estack,          /* Initial stack pointer (MSP) */
    (uintptr_t)Reset_Handler,     /* Reset handler */
    (uintptr_t)NMI_Handler,
    (uintptr_t)HardFault_Handler,
    (uintptr_t)MemManage_Handler,
    (uintptr_t)BusFault_Handler,
    (uintptr_t)UsageFault_Handler,
    0, 0, 0, 0,                   /* Reserved */
    (uintptr_t)SVC_Handler,
    (uintptr_t)DebugMon_Handler,
    0,                            /* Reserved */
    (uintptr_t)PendSV_Handler,
    (uintptr_t)SysTick_Handler,

    /* External IRQs start here.
       For minimal bring-up, you can point them all to Default_Handler.
       If you later enable an IRQ, define its handler with the correct name.
    */
    (uintptr_t)WWDG_IRQHandler,
    (uintptr_t)PVD_IRQHandler,
    (uintptr_t)TAMP_STAMP_IRQHandler,
};

/* Reset handler: copy .data, zero .bss, then call main */
void Reset_Handler(void) {
    /* Copy .data from FLASH to SRAM */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* Zero .bss */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    (void)main();

    for (;;) { }
}