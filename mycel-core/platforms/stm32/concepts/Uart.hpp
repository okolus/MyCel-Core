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
