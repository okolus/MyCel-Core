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
