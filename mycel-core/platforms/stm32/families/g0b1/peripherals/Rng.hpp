#pragma once

#include "mmio/rng_v1.hpp"
#include "Rcc.hpp"
#include "Syscfg.hpp"


namespace mycel::peripherals
{
	struct Rng
	{
		Rng() = delete;
		
		using mmio_t = mmio::rng_v1::Rng;
		using nvicVector = NvicVector<31>;
		
		using ClkSel = mmio::rcc_g0b1_g0c1::Rcc::Rngsel;
		using ClkDiv = mmio::rcc_g0b1_g0c1::Rcc::Rngdiv;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40025000);
		}
		
		static constexpr __attribute__((always_inline)) inline SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().rng().isSet();
		}
		
		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().rngen().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().rngen().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().rngen().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().rngsmen().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().rngsmen().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().rngsmen().isSet();
		}
		
		static __attribute__((always_inline)) inline void setClkSrc(ClkSel clkSrc) noexcept
		{
			Rcc::registers().rngsel().write(clkSrc);
		}
		static __attribute__((always_inline)) inline ClkSel getClkSrc() noexcept
		{
			return Rcc::registers().rngsel().read();
		}
		
		static __attribute__((always_inline)) inline void setClkDiv(ClkDiv clkDiv) noexcept
		{
			Rcc::registers().rngdiv().write(clkDiv);
		}
		static __attribute__((always_inline)) inline ClkDiv getClkDiv() noexcept
		{
			return Rcc::registers().rngdiv().read();
		}
		
		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().rngrst().set();
			Rcc::registers().rngrst().clear();
		}
	};

} //namespace mycel::peripherals
