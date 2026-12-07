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

#include "mmio/dmamux_v1.hpp"
#include "Syscfg.hpp"
#include "peripherals/NvicVector.hpp"
#include "interrupt_handling/Interrupt.hpp"


namespace mycel::peripherals
{
	struct DmaMux
	{
		DmaMux() = delete;
		
		enum class Mux : uint8_t
		{
			Generator0 = 1,
			Generator1 = 2,
			Generator2 = 3,
			Generator3 = 4,
			Adc1 = 5,
			Aes_in = 6,
			Aes_out = 7,
			Dac1_ch1 = 8,
			Dac1_ch2 = 9,
			I2c1_rx = 10,
			I2c1_tx = 11,
			I2c2_rx = 12,
			I2c2_tx = 13,
			Lpuart1_rx = 14,
			Lpuart1_tx = 15,
			Spi1_rx = 16,
			Spi1_tx = 17,
			Spi2_rx = 18,
			Spi2_tx = 19,
			Tim1_ch1 = 20,
			Tim1_ch2 = 21,
			Tim1_ch3 = 22,
			Tim1_ch4 = 23,
			Tim1_trig_com = 24,
			Tim1_up = 25,
			Tim2_ch1 = 26,
			Tim2_ch2 = 27,
			Tim2_ch3 = 28,
			Tim2_ch4 = 29,
			Tim2_trig = 30,
			Tim2_up = 31,
			Tim3_ch1 = 32,
			Tim3_ch2 = 33,
			Tim3_ch3 = 34,
			Tim3_ch4 = 35,
			Tim3_trig = 36,
			Tim3_up = 37,
			Tim6_up = 38,
			Tim7_up = 39,
			Tim15_ch1 = 40,
			Tim15_ch2 = 41,
			Tim15_trig_com = 42,
			Tim15_up = 43,
			Tim16_ch1 = 44,
			Tim16_com = 45,
			Tim16_up = 46,
			Tim17_ch1 = 47,
			Tim17_com = 48,
			Tim17_up = 49,
			Usart1_rx = 50,
			Usart1_tx = 51,
			Usart2_rx = 52,
			Usart2_tx = 53,
			Usart3_rx = 54,
			Usart3_tx = 55,
			Usart4_rx = 56,
			Usart4_tx = 57,
			Ucpd1_rx = 58,
			Ucpd1_tx = 59,
			Ucpd2_rx = 60,
			Ucpd2_tx = 61,
			I2c3_rx = 62,
			I2c3_tx = 63,
			Lpuart2_rx = 64,
			Lpuart2_tx = 65,
			Spi3_rx = 66,
			Spi3_tx = 67,
			Tim4_ch1 = 68,
			Tim4_ch2 = 69,
			Tim4_ch3 = 70,
			Tim4_ch4 = 71,
			Tim4_trig = 72,
			Tim4_up = 73,
			Usart5_rx = 74,
			Usart5_tx = 75,
			Usart6_rx = 76,
			Usart6_tx = 77
		};

		enum Trigger : uint8_t {
			Exti0 = 0,
			Exti1 = 1,
			Exti2 = 2,
			Exti3 = 3,
			Exti4 = 4,
			Exti5 = 5,
			Exti6 = 6,
			Exti7 = 7,
			Exti8 = 8,
			Exti9 = 9,
			Exti10 = 10,
			Exti11 = 11,
			Exti12 = 12,
			Exti13 = 13,
			Exti14 = 14,
			Exti15 = 15,
			DmaMux_Evt0 = 16,
			DmaMux_Evt1 = 17,
			DmaMux_Evt2 = 18,
			DmaMux_Evt3 = 19,
			Lptim1_Out = 20,
			Lptim2_Out = 21,
			Tim14_Oc = 22,
		};
		
		using Sync = Trigger;
		
		static constexpr uint8_t nrOfChannels = 12;
		static constexpr uint8_t nrOfGenerators = 4;
		using mmio_t = mmio::dmamux_v1::Dmamux<nrOfChannels, nrOfGenerators, Trigger, Sync, Mux>;
		using nvicVector = NvicVector<11>;
		using Pol = mmio_t::Pol;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40020800);
		}
		
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().dmamux().isSet();
		}
	};

} //namespace mycel::peripherals
