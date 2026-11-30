#pragma once

#include <concepts>

namespace mycel::concepts
{
	//Concept of "Pwr" - STM32 Periphery
	template<typename P>
	concept Pwr = requires {
		requires std::is_enum<typename P::Vos>::value;
		requires std::is_enum<typename P::Pvm_vddio2>::value;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::enableClk() } -> std::same_as<void>;
		{ P::disableClk() } -> std::same_as<void>;
		{ P::isClkEnabled() } -> std::same_as<bool>;
		{ P::enableSleepClk() } -> std::same_as<void>;
		{ P::disableSleepClk() } -> std::same_as<void>;
		{ P::isSleepClkEnabled() } -> std::same_as<bool>;
		{ P::reset() } -> std::same_as<void>;
	};

} //namespace mycel::concepts
