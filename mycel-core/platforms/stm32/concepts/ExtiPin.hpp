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
#include "Exti.hpp"
#include "Pin.hpp"
#include "SignalSlot.hpp"

namespace mycel::concepts
{
	//Concept of "ExtiPin" - STM32 Periphery
	template<typename P>
	concept ExtiPin = requires {
		requires Exti<typename P::Exti>;
		requires Pin<typename P::Pin>;
		requires std::is_enum<typename P::TriggerEdge>::value;
		{ P::configurePort() } -> std::same_as<void>;
		{ P::enableRisingEdgeDetection() } -> std::same_as<void>;
		{ P::disableRisingEdgeDetection() } -> std::same_as<void>;
		{ P::isRisingEdgeDetectionEnabled() } -> std::same_as<bool>;
		{ P::enableFallingEdgeDetection() } -> std::same_as<void>;
		{ P::disableFallingEdgeDetection() } -> std::same_as<void>;
		{ P::isFallingEdgeDetectionEnabled() } -> std::same_as<bool>;
		{ P::triggerRisingEdge() } -> std::same_as<void>;
		{ P::isRisingEdgePending() } -> std::same_as<bool>;
		{ P::isFallingEdgePending() } -> std::same_as<bool>;
		{ P::clearRisingEdgePending() } -> std::same_as<void>;
		{ P::clearFallingEdgePending() } -> std::same_as<void>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
	};

} //namespace mycel::concepts
