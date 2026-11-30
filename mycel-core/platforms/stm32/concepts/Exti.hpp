#pragma once

#include "concepts/NvicVector.hpp"
#include <concepts>
#include <type_traits>

namespace mycel::concepts
{
	//Concept of "Exti" - STM32 Periphery
	template<typename P>
	concept Exti = requires {
		requires std::same_as<const bool, decltype(P::hasNvicVector)>;
		requires NvicVector<typename P::nvicVector> || std::same_as<void, typename P::nvicVector>;
		requires std::is_enum<typename P::Port>::value;
		requires std::unsigned_integral<decltype(P::index)>;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::isConfigurable() } -> std::same_as<bool>;
		{ P::enableInterrupt() } -> std::same_as<void>;
		{ P::disableInterrupt() } -> std::same_as<void>;
		{ P::isInterruptEnabled() } -> std::same_as<bool>;
		{ P::enableEvent() } -> std::same_as<void>;
		{ P::disableEvent() } -> std::same_as<void>;
		{ P::isEventEnabled() } -> std::same_as<bool>;
	};

} //namespace mycel::concepts
