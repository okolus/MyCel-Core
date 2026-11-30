#pragma once

#include "SignalSlot.hpp"
#include "concepts/NvicVector.hpp"
#include <concepts>

namespace mycel::concepts
{
	//Concept of "Rng" - STM32 Periphery
	template<typename P>
	concept Rng = requires {
		requires NvicVector<typename P::nvicVector>;
		requires std::is_enum<typename P::ClkSel>::value;
		requires std::is_enum<typename P::ClkDiv>::value;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
		{ P::enableClk() } -> std::same_as<void>;
		{ P::disableClk() } -> std::same_as<void>;
		{ P::isClkEnabled() } -> std::same_as<bool>;
		{ P::enableSleepClk() } -> std::same_as<void>;
		{ P::disableSleepClk() } -> std::same_as<void>;
		{ P::isSleepClkEnabled() } -> std::same_as<bool>;
		{ P::setClkSrc(typename P::ClkSel()) } -> std::same_as<void>;
		{ P::getClkSrc() } -> std::same_as<typename P::ClkSel>;
		{ P::setClkDiv(typename P::ClkDiv()) } -> std::same_as<void>;
		{ P::getClkDiv() } -> std::same_as<typename P::ClkDiv>;
		{ P::reset() } -> std::same_as<void>;
	};

} //namespace mycel::concepts
