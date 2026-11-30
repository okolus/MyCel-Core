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
