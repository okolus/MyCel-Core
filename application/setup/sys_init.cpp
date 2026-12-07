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

#include "SignalSlot.hpp"
#include "interrupt_handling/Interrupt.hpp"
#include "peripherals.hpp"

using namespace mycel;
using namespace peripherals;



/**
 * @brief  Enables Flash instruction prefetch.
 *
 * @details
 *  Sets the Prefetch-Enable bit (PRFTEN) of the FLASH-ACR-register so that
 *  instruction fetches do not stall the core while the Flash controller
 *  services a read.
 * ------------------------------------------------------------------------
 * This shows how flag of a register is set.
 * The Memory-Mapped-Intances can be accessed with the "register()" method.
 * Flags and fields are named like in the datasheet of the microcontroller.
 * ------------------------------------------------------------------------
 */
void FlashPrefetch_Init() noexcept
{
	auto& flash = Flash::registers();
	flash.prften().set();		//enable flash instruction prefetch
}


/**
 * @brief  Configures the system clocks of the G0B1 to a 64 MHz SYSCLK.
 *
 * @details
 *  - Sets the PWR-voltage range to Range 1 (high voltage / max frequency)
 *    and waits for the internal regulator to be ready.
 *  - Enables the HSI16-clock and disables the divide.
 *  - Configures the PLL (source HSI16, N=8, R=1, P=1) and re-enables it,
 *    waiting until it is stable.
 *  - Sets the FLASH-latency to WS2 (required for 64 MHz) and waits until
 *    it is in effect.
 *  - Selects PLLRCLK as the SYSCLK source (HCLK=SYSCLK, PCLK=SYSCLK/16).
 *
 * @note   This function blocks on hardware-status registers; the PWR-voltage
 *         regulator and the PLL must reach their target state before it returns.
 * ------------------------------------------------------------------------
 * This function shows general register handling.
 * ------------------------------------------------------------------------
 */
void SystemClock_Config() noexcept
{
	auto& flash = Flash::registers();
	auto& rcc = Rcc::registers();
	auto& pwr = Pwr::registers();

	/*
	* ------------------------------------------------------------------------
	* This shows how field can be written typesave with an enum.
	* ------------------------------------------------------------------------
	*/
	//POWER Voltage range
	pwr.vos().write(Pwr::Vos::Range1);		 //Set to Range 1 for high voltage/max frequency
	
	/*
	* ------------------------------------------------------------------------
	* This shows how the value of a flag can be checked
	* ------------------------------------------------------------------------
	*/
	while (pwr.vosf().isSet()) //Wait until internal Voltage regulator is ready
	{
	}

	/*
	* ------------------------------------------------------------------------
	* This shows how the value of a field can be checked typesave with a enum
	* ------------------------------------------------------------------------
	*/
	//HSI
	if (rcc.sws().read() == Rcc::Sw::HSI) //System Clock == HSI
	{
		rcc.hsitrim().write(64); //Trim clock speed to default
	}
	rcc.hsidiv().write(Rcc::Hsidiv::Div1); //Devide HSI by 1 (no divide)

	//PLL
	rcc.pllon().clear();		  //Disable PLL so it can be modified
	while (rcc.pllrdy().isSet()) //Wait until PLL is fully shut down
	{
	}
	
	/*
	* ------------------------------------------------------------------------
	* This shows how multiple fields/flags of one register can be set at once.
	* This is equal to the CMSIS-Core syntax:
	* REGISTER |= (FLAG_VALUE | FIELD_VALUE);
	* ------------------------------------------------------------------------
	*/
	rcc.pllcfgr().mergeWrite()
		.add(rcc.pllsrc(), Rcc::Pllsrc::HSI16) //HSI16 as src
		.add(rcc.plln(), uint8_t(8))	 //Multiply by 8
		.add(rcc.pllr(), uint8_t(1))	 //Divide by 2
		.finish();
	rcc.pllon().set();			   //Re-Enable PLL
	rcc.pllren().set();	   //enable PLLRCLK clock output
	while (!rcc.pllrdy().isSet()) //wait until PLL is stable
	{
	}

	//FLASH Latency
	if (Flash::Latency::WS2 != flash.latency().read()) //If Flash latency is configured less than 2 (required for 64MHZ)
	{
		flash.latency().write(Flash::Latency::WS2);		  //Set Flash latency to 2
		while (flash.latency().read() != Flash::Latency::WS2) //Wait until it is in effect
		{
		}
	}

	//PCLK
	rcc.hpre().write(Rcc::Hpre::Div1); //Divide SYSCLK by 1 (no divide) to get HCLK
	rcc.ppre().write(Rcc::Ppre::Div16); //Devide HCLK by 16 to get PCLK

	rcc.sw().write(Rcc::Sw::PLLRCLK);			 //Set PLLRCLK as SYSCLK
	while (rcc.sws().read() != Rcc::Sw::PLLRCLK) //wait until System clock is fully switched
	{
	}
	rcc.ppre().write(Rcc::Ppre::Div1); ////Devide HCLK by 1 (no divide) to get PCLK
}

/**
 * @brief  No-op registration stub that strips the newlib atexit runtime.
 *
 * @details
 *  The firmware never exits: main() idles in `wfi` forever, so no
 *  static-storage object is ever actually destroyed. GCC nonetheless
 *  emits a `__aeabi_atexit` registration for every static with a
 *  non-trivial destructor (the per-vector `Interrupt::getInstance<T>()`
 *  `SimpleSignal` instances, `systickSlot`, the local `buttonSlot`, ...).
 *
 *  Those registration calls are compiled into the .obj files and the
 *  linker cannot remove them. What the linker CAN do, however, is choose
 *  which archive member satisfies `__aeabi_atexit`. Normally it extracts
 *  newlib's atexit_arm.o (libstdc++_nano.a) which pulls in
 *  libc_a-cxa_atexit.o (libg_nano.a) -> __cxa_atexit + the whole atexit
 *  runtime (__atexit, _on_exit_args, completed.1, object.0, ...).
 *
 *  Defining a strongly-linked no-op `__aeabi_atexit` here makes the linker
 *  use this stub instead, so none of the newlib atexit archive members
 *  are extracted: `__cxa_atexit`, `__atexit` and the atexit runtime are no
 *  longer part of the ELF or the Map.
 *
 * @note   This must be compiled into the same translation unit set as the
 *         statics that register their destructors, and must NOT be defined
 *         as `inline` (it needs a strong, externally-visible definition).
 */
extern "C" void __aeabi_atexit(void* objptr, void (*dtor)(void*), void* dso_handle)
{
	(void)objptr;
	(void)dtor;
	(void)dso_handle;
}
