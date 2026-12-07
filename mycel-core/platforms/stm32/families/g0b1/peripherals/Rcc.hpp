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

#pragma once

#include "interrupt_list.hpp"
#include "mmio/rcc_g0b1_g0c1.hpp"
#include "mmio/syscfg_g0b1_g0c1.hpp"
#include "peripherals/NvicVector.hpp"
#include "interrupt_handling/Interrupt.hpp"

namespace mycel::peripherals
{	
	struct Rcc
	{
		Rcc() = delete;
		
		using mmio_t = mmio::rcc_g0b1_g0c1::Rcc;
		using nvicVector = NvicVector<4>;
		
		using Adcsel = mmio_t::Adcsel;
		using Cecsel = mmio_t::Cecsel;
		using Fdcansel = mmio_t::Fdcansel;
		using Hpre = mmio_t::Hpre;
		using Hsidiv = mmio_t::Hsidiv;
		using I2csel = mmio_t::I2csel;
		using I2ssel = mmio_t::I2ssel;
		using Lptimsel = mmio_t::Lptimsel;
		using Lpuartsel = mmio_t::Lpuartsel;
		using Lscosel = mmio_t::Lscosel;
		using Lsedrv = mmio_t::Lsedrv;
		using Mcopre = mmio_t::Mcopre;
		using Mcosel = mmio_t::Mcosel;
		using Pllsrc = mmio_t::Pllsrc;
		using Ppre = mmio_t::Ppre;
		using Rngdiv = mmio_t::Rngdiv;
		using Rngsel = mmio_t::Rngsel;
		using Rtcsel = mmio_t::Rtcsel;
		using Sw = mmio_t::Sw;
		using Timsel = mmio_t::Timsel;
		using Usartsel = mmio_t::Usartsel;
		using Usbsel = mmio_t::Usbsel;		
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40021000);
		}
		
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			//Syscfg registers need to be instantiated locally because of circular dependency between Syscfg <-> Rcc Peripherals:
			mmio::syscfg_g0b1_g0c1::Syscfg& syscfg = *reinterpret_cast<mmio::syscfg_g0b1_g0c1::Syscfg*>(0x40010000);
			return syscfg.rcc().isSet();
		}
	};

} //namespace mycel::peripherals
