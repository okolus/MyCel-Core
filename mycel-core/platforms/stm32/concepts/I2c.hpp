#pragma once

#include "SignalSlot.hpp"
#include "concepts/NvicVector.hpp"
#include <concepts>

namespace mycel::concepts
{
	//Concept of "I2C" - STM32 Periphery
	template<typename P>
	concept I2c = requires {
		requires NvicVector<typename P::nvicVector>;
		requires std::unsigned_integral<decltype(P::index)>;
		requires std::is_enum<typename P::Addmode>::value;
		requires std::is_enum<typename P::Dir>::value;
		requires std::is_enum<typename P::ClkSel>::value;
		{ P::template setupSclPin<>() } -> std::same_as<void>;
		{ P::template setupSdaPin<>() } -> std::same_as<void>;
		{ P::template setupSmbaPin<>() } -> std::same_as<void>;
		{ P::enableFastModePlus() } -> std::same_as<void>;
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
		{ P::reset() } -> std::same_as<void>;
	};

} //namespace mycel::concepts
