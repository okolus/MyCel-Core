/*
 BSD 3-Clause License

 Copyright (c) 2026, Philipp Rimmele (developer@philipp-rimmele.de) & Valentin Felder (fritz-valentin@web.de)

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions are met:

 1. Redistributions of source code must retain the above copyright notice, this
    list of conditions and the following disclaimer.

 2. Redistributions in binary form must reproduce the above copyright notice,
    this list of conditions and the following disclaimer in the documentation
    and/or other materials provided with the distribution.

 3. Neither the name of the copyright holder nor the names of its
    contributors may be used to endorse or promote products derived from
    this software without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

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
