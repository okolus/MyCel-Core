#pragma once

#include "concepts/NvicVector.hpp"
#include <concepts>
#include "SignalSlot.hpp"

namespace mycel::concepts
{
	//Concept of "Flash" - STM32 Periphery
	template<typename P>
	concept Flash = requires {
		requires NvicVector<typename P::nvicVector>;
		requires std::is_enum<typename P::Borf_lev>::value;
		requires std::is_enum<typename P::Borr_lev>::value;
		requires std::is_enum<typename P::Latency>::value;
		requires std::is_enum<typename P::Nrst_mode>::value;
		requires std::is_enum<typename P::Rdp>::value;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::enableClk() } -> std::same_as<void>;
		{ P::disableClk() } -> std::same_as<void>;
		{ P::isClkEnabled() } -> std::same_as<bool>;
		{ P::enableSleepClk() } -> std::same_as<void>;
		{ P::disableSleepClk() } -> std::same_as<void>;
		{ P::isSleepClkEnabled() } -> std::same_as<bool>;
		{ P::reset() } -> std::same_as<void>;
	};

} //namespace mycel::concepts
