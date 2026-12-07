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

#include "Extis.hpp"
#include "Syscfg.hpp"
#include "concepts/Pin.hpp"
#include "interrupt_handling/Interrupt.hpp"


namespace mycel::peripherals
{

	//Helpers
	namespace helper
	{
		template<typename Pin>
		requires concepts::Port<typename Pin::Port> constexpr Exti<Pin::pinNumber>::mmio_t::Port portToExtiCrValue() noexcept
		{
			return static_cast<Exti<Pin::pinNumber>::mmio_t::Port>(Pin::Port::index - 'A');
		}

	} //namespace helper

	// EXTI Pins
	template<concepts::Pin Pin> 
	struct ExtiPin : Exti<Pin::pinNumber>, Pin
	{
		ExtiPin() = delete;
		
		enum class TriggerEdge
		{
			Rising,
			Falling,
			Any
		};
		
		static __attribute__((always_inline)) inline void configurePort() noexcept {
			Exti<Pin::pinNumber>::registers().template exti<Pin::pinNumber>().write(helper::portToExtiCrValue<Pin>());
		}
		
		static __attribute__((always_inline)) inline void enableRisingEdgeDetection() noexcept
		{
			Exti<Pin::pinNumber>::registers().template rt<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline void disableRisingEdgeDetection() noexcept
		{
			Exti<Pin::pinNumber>::registers().template rt<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline bool isRisingEdgeDetectionEnabled() noexcept
		{
			return Exti<Pin::pinNumber>::registers().template rt<Pin::pinNumber>().isSet();
		}
		
		static __attribute__((always_inline)) inline void enableFallingEdgeDetection() noexcept
		{
			Exti<Pin::pinNumber>::registers().template ft<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline void disableFallingEdgeDetection() noexcept
		{
			Exti<Pin::pinNumber>::registers().template ft<Pin::pinNumber>().clear();
		}
		
		static __attribute__((always_inline)) inline bool isFallingEdgeDetectionEnabled() noexcept
		{
			return Exti<Pin::pinNumber>::registers().template ft<Pin::pinNumber>().isSet();
		}
		
		static __attribute__((always_inline)) inline void triggerRisingEdge() noexcept
		{
			Exti<Pin::pinNumber>::registers().template swi<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline bool isRisingEdgePending() noexcept
		{
			return Exti<Pin::pinNumber>::registers().template rpif<Pin::pinNumber>().isSet();
		}
		
		static __attribute__((always_inline)) inline bool isFallingEdgePending() noexcept
		{
			return Exti<Pin::pinNumber>::registers().template fpif<Pin::pinNumber>().isSet();
		}
		
		static __attribute__((always_inline)) inline void clearRisingEdgePending() noexcept
		{
			Exti<Pin::pinNumber>::registers().template rpif<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline void clearFallingEdgePending() noexcept
		{
			Exti<Pin::pinNumber>::registers().template fpif<Pin::pinNumber>().set();
		}
		
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<typename Exti<Pin::pinNumber>::nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().exti<Pin::pinNumber>().isSet();
		}
	};

} //namespace mycel::peripherals
