#pragma once

#include "concepts/Uart.hpp"

namespace mycel::concepts
{
	//Concept of "LPUART" - STM32 Periphery
	template<typename P>
	concept LpUart = requires {
		requires Uart<P>;
	};

} //namespace mycel::concepts
