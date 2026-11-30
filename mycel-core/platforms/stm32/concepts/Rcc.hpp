#pragma once

#include "concepts/NvicVector.hpp"
#include <concepts>
#include "SignalSlot.hpp"

namespace mycel::concepts
{
	//Concept of "Rcc" - STM32 Periphery
	template<typename P>
	concept Rcc = requires {
		requires NvicVector<typename P::nvicVector>;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
	};

} //namespace mycel::concepts
