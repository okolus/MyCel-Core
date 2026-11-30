#pragma once

#include "concepts/Uart.hpp"

namespace mycel::concepts
{
	//Concept of "USART" - STM32 Periphery
	template<typename P>
	concept Usart = requires {
		requires Uart<P>;
		requires std::is_enum<typename P::Oversampling>::value;
		requires std::is_enum<typename P::Lbdl>::value;
		requires std::is_enum<typename P::Cpha>::value;
		requires std::is_enum<typename P::Cpol>::value;
		requires std::is_enum<typename P::Abrmod>::value;
	};
	
	

} //namespace mycel::concepts
