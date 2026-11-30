#pragma once

#include <concepts>

namespace mycel::concepts
{
	//Concept of "VrefBuf" - STM32 Periphery
	template<typename P>
	concept VrefBuf = requires {
		requires std::is_enum<typename P::Vrs>::value;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
	};

} //namespace mycel::concepts
