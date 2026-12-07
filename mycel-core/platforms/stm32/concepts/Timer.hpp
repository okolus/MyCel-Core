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
	//Concept of "Timer" - STM32 Periphery
	template<typename P>
	concept Timer = requires {
		requires std::unsigned_integral<typename P::cnt_t>;
		requires std::unsigned_integral<decltype(P::index)>;
		requires std::unsigned_integral<decltype(P::nrOfOutputChannels)>;
		requires std::unsigned_integral<decltype(P::nrOfInputChannels)>;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::enableClk() } -> std::same_as<void>;
		{ P::disableClk() } -> std::same_as<void>;
		{ P::isClkEnabled() } -> std::same_as<bool>;
		{ P::enableSleepClk() } -> std::same_as<void>;
		{ P::disableSleepClk() } -> std::same_as<void>;
		{ P::isSleepClkEnabled() } -> std::same_as<bool>;
		{ P::reset() } -> std::same_as<void>;
	};
	
	//Concept of "BasicTimer" - STM32 Periphery
	template<typename P>
	concept BasicTimer = requires {
		requires Timer<P>;
		requires NvicVector<typename P::nvicVector>;
		requires std::is_enum<typename P::Urs>::value;
		requires std::is_enum<typename P::Mms>::value;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
		requires std::is_enum<decltype(P::getDmaMux_Up())>::value;
	};
	
	//Concept of "GeneralPurposeTimer" - STM32 Periphery
	template<typename P>
	concept GpTimer = requires {
		requires Timer<P>;
		requires NvicVector<typename P::nvicVector>;
		requires std::is_enum<typename P::Ckd>::value;
		requires std::is_enum<typename P::Urs>::value;
		requires std::is_enum<typename P::Filtervalue>::value;
		requires std::is_enum<typename P::Ccs>::value;
		requires std::is_enum<typename P::Ocm>::value;
		requires std::is_enum<typename P::Pol>::value;	
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
	};
	
	//Concept of "AdvancedControlTimer" - STM32 Periphery
	template<typename P>
	concept AdvTimer = requires {
		requires Timer<P>;
		requires NvicVector<typename P::nvicVectorBrkUpTrgCom>;
		requires NvicVector<typename P::nvicVectorCc>;
		requires std::is_enum<typename P::Dir>::value;
		requires std::is_enum<typename P::Cms>::value;
		requires std::is_enum<typename P::Ckd>::value;
		requires std::is_enum<typename P::Urs>::value;
		requires std::is_enum<typename P::Mms2>::value;
		requires std::is_enum<typename P::Filtervalue>::value;
		requires std::is_enum<typename P::Etps>::value;
		requires std::is_enum<typename P::Etp>::value;
		requires std::is_enum<typename P::Sms>::value;
		requires std::is_enum<typename P::Ts>::value;
		requires std::is_enum<typename P::Msm>::value;
		requires std::is_enum<typename P::Ccs>::value;
		requires std::is_enum<typename P::Ocm>::value;
		requires std::is_enum<typename P::Bkp>::value;
		requires std::is_enum<typename P::Gc5c>::value;
		requires std::is_enum<typename P::Bkinp>::value;
		requires std::is_enum<typename P::Mms>::value;
		requires std::is_enum<typename P::Ti1s>::value;
		requires std::is_enum<typename P::Ccds>::value;
		requires std::is_enum<typename P::Lock>::value;
		requires std::is_enum<typename P::Ossi>::value;
		requires std::is_enum<typename P::Ossr>::value;
		requires std::is_enum<typename P::Pol>::value;
		{ P::brkUpTrgComInterrupt() } -> std::same_as<SimpleSignal&>;
		{ P::ccInterrupt() } -> std::same_as<SimpleSignal&>;
		requires std::is_enum<decltype(P::getDmaMux_TrigCom())>::value;
		requires std::is_enum<decltype(P::getDmaMux_Up())>::value;
	};
	
} //namespace mycel::concepts
