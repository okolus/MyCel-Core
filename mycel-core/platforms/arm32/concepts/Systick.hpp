#pragma once

#include "SignalSlot.hpp"
#include <concepts>

namespace mycel::concepts
{
	//Concept of "Systick" of Arm Cortex
	template<typename P>
	concept Systick = requires {
		requires std::is_enum<typename P::Clocksource>::value;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
	};

} //namespace mycel::concepts
