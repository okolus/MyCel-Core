#pragma once

#include "mmio/rcc_g0b1_g0c1.hpp"
#include "mmio/syscfg_g0b1_g0c1.hpp"
#include "peripherals/NvicVector.hpp"
#include "interrupt_handling/Interrupt.hpp"

namespace mycel::peripherals
{	
	struct Rcc
	{
		Rcc() = delete;
		
		using mmio_t = mmio::rcc_g0b1_g0c1::Rcc;
		using nvicVector = NvicVector<4>;
		
		using Adcsel = mmio_t::Adcsel;
		using Cecsel = mmio_t::Cecsel;
		using Fdcansel = mmio_t::Fdcansel;
		using Hpre = mmio_t::Hpre;
		using Hsidiv = mmio_t::Hsidiv;
		using I2csel = mmio_t::I2csel;
		using I2ssel = mmio_t::I2ssel;
		using Lptimsel = mmio_t::Lptimsel;
		using Lpuartsel = mmio_t::Lpuartsel;
		using Lscosel = mmio_t::Lscosel;
		using Lsedrv = mmio_t::Lsedrv;
		using Mcopre = mmio_t::Mcopre;
		using Mcosel = mmio_t::Mcosel;
		using Pllsrc = mmio_t::Pllsrc;
		using Ppre = mmio_t::Ppre;
		using Rngdiv = mmio_t::Rngdiv;
		using Rngsel = mmio_t::Rngsel;
		using Rtcsel = mmio_t::Rtcsel;
		using Sw = mmio_t::Sw;
		using Timsel = mmio_t::Timsel;
		using Usartsel = mmio_t::Usartsel;
		using Usbsel = mmio_t::Usbsel;		
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40021000);
		}
		
		static constexpr __attribute__((always_inline)) inline SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			//Syscfg registers need to be instantiated locally because of circular dependency between Syscfg <-> Rcc Peripherals:
			mmio::syscfg_g0b1_g0c1::Syscfg& syscfg = *reinterpret_cast<mmio::syscfg_g0b1_g0c1::Syscfg*>(0x40010000);
			return syscfg.rcc().isSet();
		}
	};

} //namespace mycel::peripherals