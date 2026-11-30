#pragma once

#include "mmio/systick_m0.hpp"
#include "peripherals/ArmVector.hpp"


namespace mycel::peripherals
{
	struct Systick
	{
		Systick() = delete;	
		
		using mmio_t = mmio::systick_m0::Systick;
		
		using Clocksource = mmio_t::Clocksource;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0xE000E010);
		}
		
		static __attribute__((always_inline)) inline SimpleSignal& interrupt() noexcept
		{
			return ArmVector<ArmIrq::SysTick>::interrupt();
		}
	};

} //namespace mycel::peripherals