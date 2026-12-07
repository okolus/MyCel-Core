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

#include "SignalSlot.hpp"
#include "peripherals.hpp"
#include "interrupt_handling/Interrupt.hpp"

namespace mycel::config
{
	using namespace peripherals;
	
	namespace Clocks
	{
		extern uint32_t OSC_IN_Speed;

		void init();

		constexpr uint32_t getFrequencyHsi16()
		{
			return 16000000;
		}
		
		constexpr uint32_t getFrequencyHsi48()
		{
			return 48000000;
		}
		
		constexpr uint32_t getFrequencyHse()
		{
			return OSC_IN_Speed;
		}

		uint32_t getFrequencyPllIn();

		inline uint8_t getPllmDiv()
		{
			return Rcc::registers().pllm().read()+1;
		}
		
		inline uint8_t getPllnDiv()
		{
			return Rcc::registers().plln().read();
		}
		
		inline uint8_t getPllrDiv()
		{
			return Rcc::registers().pllr().read()+1;
		}
		
		inline uint32_t getFrequencyPllrClk()
		{
			auto& rcc = Rcc::registers();
			if(!rcc.pllren().read())
			{
				return 0;
			}
			return ((getFrequencyPllIn() / getPllmDiv()) * getPllnDiv()) / getPllrDiv();
		}

		uint32_t getFrequencySysClk();

		uint16_t getHpreDiv();

		inline uint32_t getFrequencyHClk()
		{
			return getFrequencySysClk() / getHpreDiv();
		}

		uint8_t getPpreDiv();

		inline uint32_t getFrequencyPclk()
		{
			return getFrequencyHClk() / getPpreDiv();
		}
	};

} //namespace mycel
