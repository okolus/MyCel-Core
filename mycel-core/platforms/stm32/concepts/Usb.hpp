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
#include "concepts/Pin.hpp"
#include <concepts>

namespace mycel::concepts
{
	//Concept of "USB" - STM32 Periphery
	template<typename P>
	concept Usb = requires {
		requires NvicVector<typename P::nvicVector>;
		requires std::unsigned_integral<decltype(P::index)>;
		requires std::unsigned_integral<decltype(P::nrOfEndpoints)>;
		requires std::is_enum<typename P::Status>::value;
		requires std::is_enum<typename P::Utype>::value;
		requires std::is_enum<typename P::Three_err>::value;
		requires std::is_enum<typename P::Dir>::value;
		requires std::is_enum<typename P::Lpmack>::value;
		requires std::is_enum<typename P::Sdet>::value;
		requires std::is_enum<typename P::Blsize>::value;
		requires std::is_enum<typename P::ClkSel>::value;
		requires Pin<typename P::DpPin>;
		requires Pin<typename P::DmPin>;
		{ P::template setupNoePin<>() } -> std::same_as<void>;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::template bufferDescriptor<0>() } -> std::same_as<typename P::buffer_descriptor_t*>;
		{ P::usbRam() } -> std::same_as<typename P::usbram_t*>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
		{ P::enableClk() } -> std::same_as<void>;
		{ P::disableClk() } -> std::same_as<void>;
		{ P::isClkEnabled() } -> std::same_as<bool>;
		{ P::enableSleepClk() } -> std::same_as<void>;
		{ P::disableSleepClk() } -> std::same_as<void>;
		{ P::isSleepClkEnabled() } -> std::same_as<bool>;
		{ P::setClkSrc(typename P::ClkSel()) } -> std::same_as<void>;
		{ P::getClkSrc() } -> std::same_as<typename P::ClkSel>;
		{ P::reset() } -> std::same_as<void>;
	};

} //namespace mycel::concepts
