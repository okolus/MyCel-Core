#pragma once

#include "mmio/gpio_v2.hpp"
#include "Rcc.hpp"


namespace mycel::peripherals
{
	template<char Index> requires (Index >= 'A' && Index <= 'F') struct Port
	{
		Port() = delete;
		
		using mmio_t = mmio::gpio_v2::Gpio;
		static constexpr char index = Index;
		
		using Mode = mmio_t::Mode;
		using Speed = mmio_t::Speed;
		using Outputtype = mmio_t::Outputtype;
		using Pull = mmio_t::Pull;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x50000000 + ((Index - 'A') * 0x400));
		}
		
		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().gpioen<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().gpioen<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().gpioen<Index>().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().gpiosmen<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().gpiosmen<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().gpiosmen<Index>().isSet();
		}

		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().gpiorst<Index>().set();
			Rcc::registers().gpiorst<Index>().clear();
		}
	};	

} //namespace mycel::peripherals
