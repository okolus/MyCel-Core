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
