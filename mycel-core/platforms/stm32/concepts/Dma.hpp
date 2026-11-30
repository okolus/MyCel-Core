#pragma once

#include "DmaMux.hpp"
#include <concepts>
#include <cstdint>

namespace mycel::concepts
{
	//Concept of "Dma" - STM32 Periphery
	template<typename P>
	concept Dma = requires {
		requires std::unsigned_integral<decltype(P::index)>;
		requires std::unsigned_integral<decltype(P::nrOfChannels)>;
		requires DmaMux<typename P::dmaMux>;
		requires NvicVector<typename P::template nvicVector<1>>;	
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::template dmaMuxChannelNr<1>() } -> std::same_as<uint8_t>;
		{ P::template interrupt<1>() } -> std::same_as<SimpleSignal&>;
		{ P::enableClk() } -> std::same_as<void>;
		{ P::disableClk() } -> std::same_as<void>;
		{ P::isClkEnabled() } -> std::same_as<bool>;
		{ P::enableSleepClk() } -> std::same_as<void>;
		{ P::disableSleepClk() } -> std::same_as<void>;
		{ P::isSleepClkEnabled() } -> std::same_as<bool>;
		{ P::reset() } -> std::same_as<void>;
	};

} //namespace mycel::concepts
