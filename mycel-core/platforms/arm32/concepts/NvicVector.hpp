#pragma once

#include <concepts>
#include <stdint.h>
#include <type_traits>

namespace mycel::concepts
{
	//Concept of "Nvic" Arm Cortex Periphery as single Vector
	template<typename V>
	concept NvicVector = requires {
		
		//Has vector of type uint8_t
		requires std::same_as<decltype(V::vector), const uint8_t>;
		requires std::is_enum<typename V::Priority>::value;

		//Functions
		{ V::registers() } -> std::same_as<typename V::mmio_t&>;
		{ V::enable() } -> std::same_as<void>;
		{ V::disable() } -> std::same_as<void>;
		{ V::isPending() } -> std::same_as<bool>;
		{ V::setPending() } -> std::same_as<void>;
		{ V::clearPending() } -> std::same_as<void>;
		{ V::setPriority(typename V::Priority()) } -> std::same_as<void>;
		{ V::getPriority() } -> std::same_as<typename V::Priority>;
	};

} //namespace mycel::concepts
