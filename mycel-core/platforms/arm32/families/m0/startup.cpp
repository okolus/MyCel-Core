#include <stdint.h>

extern int main(void);
extern uint32_t _sdata;		 			//Start of data-section
extern uint32_t _edata;		 			//End of data-section
extern uint32_t _sidata;	 			//Load-address of data-section
extern uint32_t _sbss; 					//Start of bss-section
extern uint32_t _ebss;  				//End of bss-section
extern uint32_t __preinit_array_end;
extern uint32_t __preinit_array_start;
extern uint32_t __init_array_end;
extern uint32_t __init_array_start;

extern "C" [[noreturn]] void __attribute__((weak)) reset_handler() noexcept
{
	// copy .data section to SRAM
	uint32_t* pRamStart = (uint32_t*)&_sdata;
	uint32_t* pFlashData = (uint32_t*)&_sidata; // flash
	while (pRamStart < (uint32_t*)&_edata)
	{
		*pRamStart++ = *pFlashData++;
	}

	// init. the .bss section to zero in SRAM
	uint32_t* pBssData = (uint32_t*)&_sbss; // flash
	while (pBssData < (uint32_t*)&_ebss)
	{
		*pBssData++ = 0;
	}

	//Call static constructors
	uint32_t* start = (uint32_t*)&__preinit_array_start;
	while (start < (uint32_t*)&__preinit_array_end)
	{
		reinterpret_cast<void (*)()>(*start)();
		start++;
	}
	start = (uint32_t*)&__init_array_start;
	while (start < (uint32_t*)&__init_array_end)
	{
		reinterpret_cast<void (*)()>(*start)();
		start++;
	}

	// now invoke main
	main();
	while (1)
	{
		__asm("nop");
	}
}