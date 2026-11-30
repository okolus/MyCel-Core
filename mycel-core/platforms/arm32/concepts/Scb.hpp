#pragma once

#include <concepts>

namespace mycel::concepts
{
	//Concept of "Scb" - Arm Cortex System Control Block
	template<typename P>
	concept Scb = requires {
		requires std::is_enum<typename P::Priority>::value;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
	};

} //namespace mycel::concepts
