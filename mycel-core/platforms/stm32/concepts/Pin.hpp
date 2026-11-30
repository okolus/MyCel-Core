#pragma once

#include <concepts>
#include "Port.hpp"

namespace mycel::concepts
{
	//Concept of "Port" - STM32 Periphery
	template<typename P>
	concept Pin = requires {
		requires Port<typename P::Port>;
		requires std::is_enum<typename P::Mode>::value;
		requires std::is_enum<typename P::Speed>::value;
		requires std::is_enum<typename P::Outputtype>::value;
		requires std::is_enum<typename P::Pull>::value;
		requires std::unsigned_integral<decltype(P::pinNumber)>;
		{ P::read() } -> std::same_as<bool>;
		{ P::set() } -> std::same_as<void>;
		{ P::clear() } -> std::same_as<void>;
		{ P::toggle() } -> std::same_as<void>;
		{ P::getMode() } -> std::same_as<typename P::Mode>;
		{ P::setMode(typename P::Mode()) } -> std::same_as<void>;
		{ P::getOutputType() } -> std::same_as<typename P::Outputtype>;
		{ P::setOutputType(typename P::Outputtype()) } -> std::same_as<void>;
		{ P::getSpeed() } -> std::same_as<typename P::Speed>;
		{ P::setSpeed(typename P::Speed()) } -> std::same_as<void>;
		{ P::getPull() } -> std::same_as<typename P::Pull>;
		{ P::setPull(typename P::Pull()) } -> std::same_as<void>;
		{ P::template setAlternateFunction<0>() } -> std::same_as<void>;
	};

} //namespace mycel::concepts
