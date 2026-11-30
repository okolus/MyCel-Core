#pragma once

#include "mmio/syscfg_g0b1_g0c1.hpp"
#include "Rcc.hpp"

namespace mycel::peripherals
{
	struct Syscfg
	{
		Syscfg() = delete;

		using mmio_t = mmio::syscfg_g0b1_g0c1::Syscfg;
		
		using Mem_mode = mmio_t::Mem_mode;
		using Ir_pol = mmio_t::Ir_pol;
		using Ir_mod = mmio_t::Ir_mod;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40010000);
		}
		
		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().syscfgen().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().syscfgen().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().syscfgen().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().syscfgsmen().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().syscfgsmen().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().syscfgsmen().isSet();
		}
		
		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().syscfgrst().set();
			Rcc::registers().syscfgrst().clear();
		}
	};
	
} //namespace mycel::peripherals
