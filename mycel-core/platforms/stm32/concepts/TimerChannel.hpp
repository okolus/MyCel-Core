#pragma once

#include "Timer.hpp"
#include <concepts>

namespace mycel::concepts
{
	//Concept of "TimerChannel" - STM32 Periphery
	template<typename P>
	concept TimerChannel = requires {
		requires std::unsigned_integral<decltype(P::index)>;
		requires Timer<typename P::Timer>;
		{ P::template setupPin<>() } -> std::same_as<void>;
		{ P::template isComplementaryPin<>() } -> std::same_as<bool>;
	};
	
	//Concept of "TimerChannelWithDma" - STM32 Periphery
	template<typename P>
	concept TimerChannelWithDma = requires {
		requires TimerChannel<P>;
		requires std::is_enum<decltype(P::getDmaMux_Ch())>::value;
	};

} //namespace mycel::concepts
