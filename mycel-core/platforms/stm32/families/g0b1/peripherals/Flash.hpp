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

#include "mmio/flash_g0x1.hpp"
#include "peripherals/NvicVector.hpp"
#include "interrupt_handling/Interrupt.hpp"
#include "Rcc.hpp"

namespace mycel::peripherals
{
	struct Flash
	{
		Flash() = delete;
		
		using mmio_t = mmio::flash_g0x1::Flash;
		using nvicVector = NvicVector<3>;
		
		using Borf_lev = mmio_t::Borf_lev;
		using Borr_lev = mmio_t::Borr_lev;
		using Latency = mmio_t::Latency;
		using Nrst_mode = mmio_t::Nrst_mode;
		using Rdp = mmio_t::Rdp;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40022000);
		}
		
		/*
		 * The template value is not used. It only exists to prevent compiling this function if it is not used.
		 * This is needed to get a adequate error message when the signal is disabled in "mycelConfig.hpp"".
		 */
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{	
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().flashen().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().flashen().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().flashen().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().flashsmen().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().flashsmen().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().flashsmen().isSet();
		}
		
		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().flashrst().set();
			Rcc::registers().flashrst().clear();
		}
	};

} //namespace mycel::peripherals
