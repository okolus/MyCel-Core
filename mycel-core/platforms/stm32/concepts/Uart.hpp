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

#include "SignalSlot.hpp"
#include "concepts/NvicVector.hpp"
#include <concepts>

namespace mycel::concepts
{
	//Concept of "USART" - STM32 Periphery
	template<typename P>
	concept Uart = requires {
		requires NvicVector<typename P::nvicVector>;
		requires std::unsigned_integral<decltype(P::index)>;
		requires std::is_enum<typename P::Presc>::value;
		requires std::is_enum<typename P::Parity>::value;
		requires std::is_enum<typename P::Wakeup>::value;
		requires std::is_enum<typename P::Wordlength>::value;
		requires std::is_enum<typename P::Addm>::value;
		requires std::is_enum<typename P::Stop>::value;
		requires std::is_enum<typename P::Depol>::value;
		requires std::is_enum<typename P::Wus>::value;
		requires std::is_enum<typename P::Rwu>::value;
		requires std::is_enum<typename P::ClkSel>::value;
		{ P::template setupTxPin<>() } -> std::same_as<void>;
		{ P::template setupRxPin<>() } -> std::same_as<void>;
		{ P::template setupCtsPin<>() } -> std::same_as<void>;
		{ P::template setupRtsPin<>() } -> std::same_as<void>;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::enableClk() } -> std::same_as<void>;
		{ P::disableClk() } -> std::same_as<void>;
		{ P::isClkEnabled() } -> std::same_as<bool>;
		{ P::enableSleepClk() } -> std::same_as<void>;
		{ P::disableSleepClk() } -> std::same_as<void>;
		{ P::isSleepClkEnabled() } -> std::same_as<bool>;
		{ P::setClkSrc(typename P::ClkSel()) } -> std::same_as<void>;
		{ P::getClkSrc() } -> std::same_as<typename P::ClkSel>;
		{ P::reset() } -> std::same_as<void>;
		requires std::is_enum<decltype(P::getDmaMux_Rx())>::value;
		requires std::is_enum<decltype(P::getDmaMux_Tx())>::value;
	};
	
	

} //namespace mycel::concepts
