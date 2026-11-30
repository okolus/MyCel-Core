#pragma once

#include "SignalSlot.hpp"
#include "concepts/NvicVector.hpp"
#include <concepts>

namespace mycel::concepts
{
	//Concept of "DmaMux" - STM32 Periphery
	template<typename P>
	concept DmaMux = requires {
		requires NvicVector<typename P::nvicVector>;
		requires std::unsigned_integral<decltype(P::nrOfChannels)>;
		requires std::unsigned_integral<decltype(P::nrOfGenerators)>;
		requires std::is_enum<typename P::Mux>::value;
		requires std::is_enum<typename P::Trigger>::value;
		requires std::is_enum<typename P::Sync>::value;
		requires std::is_enum<typename P::Pol>::value;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
	};

} //namespace mycel::concepts
