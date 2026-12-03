/*
 BSD 3-Clause License

 Copyright (c) 2026, Philipp Rimmele (developer@philipp-rimmele.de) & Valentin Felder (fritz-valentin@web.de)

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions are met:

 1. Redistributions of source code must retain the above copyright notice, this
    list of conditions and the following disclaimer.

 2. Redistributions in binary form must reproduce the above copyright notice,
    this list of conditions and the following disclaimer in the documentation
    and/or other materials provided with the distribution.

 3. Neither the name of the copyright holder nor the names of its
    contributors may be used to endorse or promote products derived from
    this software without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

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