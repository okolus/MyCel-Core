#pragma once

#include <concepts>

namespace mycel::concepts
{
	//Concept of "Syscfg" - STM32 Periphery
	template<typename P>
	concept Syscfg = requires {
		requires std::is_enum<typename P::Mem_mode>::value;
		requires std::is_enum<typename P::Ir_pol>::value;
		requires std::is_enum<typename P::Ir_mod>::value;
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
