#pragma once

#include "Dma.hpp"
#include <concepts>
#include <cstdint>

namespace mycel::concepts
{
	//Concept of "DmaChannel" - STM32 Periphery
	template<typename P>
	concept DmaChannel = requires {
		requires std::unsigned_integral<decltype(P::channel)>;
		requires Dma<typename P::Dma>;
		requires DmaMux<typename P::dmaMux>;
		requires NvicVector<typename P::nvicVector>;
		requires std::is_enum<typename P::Dir>::value;
		requires std::is_enum<typename P::Size>::value;
		requires std::is_enum<typename P::Prio>::value;		
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::dmaMuxChannelNr() } -> std::same_as<uint8_t>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
	};

} //namespace mycel::concepts