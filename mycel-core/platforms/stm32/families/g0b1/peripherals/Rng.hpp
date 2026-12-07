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
#include "mmio/rng_v1.hpp"
#include "Rcc.hpp"
#include "Syscfg.hpp"


namespace mycel::peripherals
{
	struct Rng
	{
		Rng() = delete;
		
		using mmio_t = mmio::rng_v1::Rng;
		using nvicVector = NvicVector<31>;
		
		using ClkSel = mmio::rcc_g0b1_g0c1::Rcc::Rngsel;
		using ClkDiv = mmio::rcc_g0b1_g0c1::Rcc::Rngdiv;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40025000);
		}
		
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().rng().isSet();
		}
		
		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().rngen().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().rngen().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().rngen().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().rngsmen().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().rngsmen().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().rngsmen().isSet();
		}
		
		static __attribute__((always_inline)) inline void setClkSrc(ClkSel clkSrc) noexcept
		{
			Rcc::registers().rngsel().write(clkSrc);
		}
		static __attribute__((always_inline)) inline ClkSel getClkSrc() noexcept
		{
			return Rcc::registers().rngsel().read();
		}
		
		static __attribute__((always_inline)) inline void setClkDiv(ClkDiv clkDiv) noexcept
		{
			Rcc::registers().rngdiv().write(clkDiv);
		}
		static __attribute__((always_inline)) inline ClkDiv getClkDiv() noexcept
		{
			return Rcc::registers().rngdiv().read();
		}
		
		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().rngrst().set();
			Rcc::registers().rngrst().clear();
		}
	};

} //namespace mycel::peripherals
