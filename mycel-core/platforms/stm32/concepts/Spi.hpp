#pragma once

#include "SignalSlot.hpp"
#include "concepts/NvicVector.hpp"
#include <concepts>

namespace mycel::concepts
{
	//Concept of "SPI" - STM32 Periphery
	template<typename P>
	concept Spi = requires {
		requires NvicVector<typename P::nvicVector>;
		requires std::unsigned_integral<decltype(P::index)>;
		requires std::is_enum<typename P::Cpha>::value;
		requires std::is_enum<typename P::Br>::value;
		requires std::is_enum<typename P::Crcl>::value;
		requires std::is_enum<typename P::Frf>::value;
		requires std::is_enum<typename P::Ds>::value;
		requires std::is_enum<typename P::Frxth>::value;
		requires std::is_enum<typename P::Parity>::value;
		requires std::is_enum<typename P::Chside>::value;
		requires std::is_enum<typename P::Flvl>::value;
		requires std::is_enum<typename P::Chlen>::value;
		requires std::is_enum<typename P::Datlen>::value;
		requires std::is_enum<typename P::I2sstd>::value;
		requires std::is_enum<typename P::Pcmsync>::value;
		requires std::is_enum<typename P::I2scfg>::value;
		{ P::template setupMosiPin<>() } -> std::same_as<void>;
		{ P::template setupMisoPin<>() } -> std::same_as<void>;
		{ P::template setupSckPin<>() } -> std::same_as<void>;
		{ P::template setupNssPin<>() } -> std::same_as<void>;
		{ P::registers() } -> std::same_as<typename P::mmio_t&>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
		{ P::enableClk() } -> std::same_as<void>;
		{ P::disableClk() } -> std::same_as<void>;
		{ P::isClkEnabled() } -> std::same_as<bool>;
		{ P::enableSleepClk() } -> std::same_as<void>;
		{ P::disableSleepClk() } -> std::same_as<void>;
		{ P::isSleepClkEnabled() } -> std::same_as<bool>;
		{ P::reset() } -> std::same_as<void>;
		requires std::is_enum<decltype(P::getDmaMux_Rx())>::value;
		requires std::is_enum<decltype(P::getDmaMux_Tx())>::value;
	};

} //namespace mycel::concepts
