#pragma once

#include "SignalSlot.hpp"
#include <concepts>

namespace mycel::concepts
{
	//Concept of "ArmVector" Arm Cortex Periphery as single Vector
	template<typename P>
	concept ArmVector = requires {
		
		requires std::is_enum<typename P::Irq>::value;
		requires std::same_as<decltype(P::vector), const typename P::Irq>;

		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
	};

} //namespace mycel::concepts
