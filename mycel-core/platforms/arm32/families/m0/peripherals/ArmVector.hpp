#pragma once

#include "interrupt_handling/Interrupt.hpp"
#include "ArmIrq.hpp"

namespace mycel::peripherals
{	
	template<ArmIrq Vector>
	struct ArmVector
	{
		ArmVector() = delete;
		
		static constexpr ArmIrq vector = Vector;
		
		using Irq = ArmIrq;
		
		static __attribute__((always_inline)) inline SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<ArmVector<Vector>>();
		}
	};

} //namespace mycel::peripherals