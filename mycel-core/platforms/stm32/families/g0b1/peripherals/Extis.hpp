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

#include "mmio/exti_g0b1_g0c1.hpp"
#include "peripherals/NvicVector.hpp"


namespace mycel::peripherals
{
	//extiHelper
	namespace extiHelper
	{
		template<uint8_t ExtiNr> constexpr bool extiHasNvicEquivalent() noexcept
		{
			return ExtiNr <= 19 || ExtiNr == 21 || ExtiNr == 23 || ExtiNr == 25 || ExtiNr == 26 || ExtiNr == 27
				   || ExtiNr == 28 || ExtiNr == 32 || ExtiNr == 33 || ExtiNr == 34 || ExtiNr == 36;
		}

		template<uint8_t ExtiNr>
		constexpr uint8_t extiToNvicIndex() noexcept
		{
			if constexpr (ExtiNr < 2)
			{
				return 5;
			}
			else if constexpr (ExtiNr < 4)
			{
				return 6;
			}
			else if constexpr (ExtiNr >= 4 && ExtiNr <= 15)
			{
				return 7;
			}
			else if constexpr (ExtiNr == 16 || ExtiNr == 34)
			{
				return 1;
			}
			else if constexpr (ExtiNr == 17 || ExtiNr == 18)
			{
				return 12;
			}
			else if constexpr (ExtiNr == 19 || ExtiNr == 21)
			{
				return 2;
			}
			else if constexpr (ExtiNr == 23)
			{
				return 23;
			}
			else if constexpr (ExtiNr == 25)
			{
				return 27;
			}
			else if constexpr (ExtiNr == 26)
			{
				return 28;
			}
			else if constexpr (ExtiNr == 27)
			{
				return 30;
			}
			else if constexpr (ExtiNr == 28)
			{
				return 29;
			}
			else if constexpr (ExtiNr == 32 || ExtiNr == 33 || ExtiNr == 36)
			{
				return 8;
			}
			return 0; //No Nvic equivalent for this ExtiNr
		}
		
	} //namespace extiHelper
	
	template<uint8_t ExtiNr> requires (ExtiNr <= 36) struct Exti
	{
		Exti() = delete;
		
		using mmio_t = mmio::exti_g0b1_g0c1::Exti;
		static constexpr uint8_t index = ExtiNr;
		static constexpr bool hasNvicVector = extiHelper::extiHasNvicEquivalent<ExtiNr>();
		
		using Port = mmio_t::Port;
		using nvicVector = std::conditional<hasNvicVector, NvicVector<extiHelper::extiToNvicIndex<ExtiNr>()>, void>::type;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40021800);
		}
		
		static constexpr bool isConfigurable() noexcept { return (ExtiNr <= 18 || ExtiNr == 20 || ExtiNr == 34); }

		static __attribute__((always_inline)) inline void enableInterrupt() noexcept
		{
			registers().template im<ExtiNr>().set();
		}

		static __attribute__((always_inline)) inline void disableInterrupt() noexcept
		{
			registers().template im<ExtiNr>().clear();
		}

		static __attribute__((always_inline)) inline bool isInterruptEnabled() noexcept
		{
			return registers().template im<ExtiNr>().isSet();
		}

		static __attribute__((always_inline)) inline void enableEvent() noexcept
		{
			registers().template em<ExtiNr>().set();
		}

		static __attribute__((always_inline)) inline void disableEvent() noexcept
		{
			registers().template em<ExtiNr>().clear();
		}

		static __attribute__((always_inline)) inline bool isEventEnabled() noexcept
		{
			return registers().template em<ExtiNr>().isSet();
		}
	};

} //namespace mycel::peripherals
