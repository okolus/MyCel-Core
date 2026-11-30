#pragma once

#include "mmio/pwr_g0x1.hpp"
#include "Rcc.hpp"


namespace mycel::peripherals
{
	struct Pwr
	{
		Pwr() = delete;
		
		using mmio_t = mmio::pwr_g0x1::Pwr;
		
		using Vos = mmio_t::Vos;
		using Pvm_vddio2 = mmio_t::Pvm_vddio2;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40007000);
		}
		
		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().pwren().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().pwren().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().pwren().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().pwrsmen().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().pwrsmen().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().pwrsmen().isSet();
		}
		
		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().pwrrst().set();
			Rcc::registers().pwrrst().clear();
		}
	};

} //namespace mycel::peripherals
