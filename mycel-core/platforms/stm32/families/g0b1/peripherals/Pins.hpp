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

#include "Ports.hpp"


namespace mycel::peripherals
{
	// GPIO Pins:
	template<char Index, uint8_t PinNumber>
	requires(PinNumber < 16) struct Pin : Port<Index>
	{
		Pin() = delete;
		
		static constexpr uint8_t pinNumber = PinNumber;
		
		using Mode = Port<Index>::Mode;
		using Speed = Port<Index>::Speed;
		using Outputtype = Port<Index>::Outputtype;
		using Pull = Port<Index>::Pull;

		static __attribute__((always_inline)) inline bool read() noexcept
		{
			return Port<Index>::registers().template id<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void set() noexcept
		{
			Port<Index>::registers().template bs<PinNumber>().set();
		}
		static __attribute__((always_inline)) inline void clear() noexcept
		{
			Port<Index>::registers().template br<PinNumber>().set();
		}
		static __attribute__((always_inline)) inline void toggle() noexcept
		{
			Port<Index>::registers().template od<PinNumber>().toggle();
		}
		static __attribute__((always_inline)) inline Port<Index>::Mode getMode() noexcept
		{
			return Port<Index>::registers().template mode<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void setMode(Port<Index>::Mode mode) noexcept
		{
			Port<Index>::registers().template mode<PinNumber>().write(mode);
		}
		static __attribute__((always_inline)) inline Port<Index>::Outputtype getOutputType() noexcept
		{
			return Port<Index>::registers().template ot<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void setOutputType(Port<Index>::Outputtype type) noexcept
		{
			Port<Index>::registers().template ot<PinNumber>().write(type);
		}
		static __attribute__((always_inline)) inline Port<Index>::Speed getSpeed() noexcept
		{
			return Port<Index>::registers().template ospeed<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void setSpeed(Port<Index>::Speed speed) noexcept
		{
			Port<Index>::registers().template ospeed<PinNumber>().write(speed);
		}
		static __attribute__((always_inline)) inline Port<Index>::Pull getPull() noexcept
		{
			return Port<Index>::registers().template pupd<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void setPull(Port<Index>::Pull pull) noexcept
		{
			Port<Index>::registers().template pupd<PinNumber>().write(pull);
		}
		template<uint8_t AfSelectionValue>
		requires(AfSelectionValue < 16) static __attribute__((always_inline)) inline void setAlternateFunction() noexcept
		{
			Port<Index>::registers().template afsel<PinNumber>().write(AfSelectionValue);
		}
	};
}