#pragma once

#include <concepts>

namespace mycel::concepts
{
	//Concept of "Port" - STM32 Periphery
	template<typename P>
	concept Port = requires {
		requires std::is_enum<typename P::Mode>::value;
		requires std::is_enum<typename P::Speed>::value;
		requires std::is_enum<typename P::Outputtype>::value;
		requires std::is_enum<typename P::Pull>::value;
		requires std::is_same_v<decltype(P::index), const char>;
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
