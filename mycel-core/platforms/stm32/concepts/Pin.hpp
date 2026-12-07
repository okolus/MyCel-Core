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
