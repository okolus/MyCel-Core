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

#include "Rcc.hpp"
#include "Syscfg.hpp"
#include "peripherals/NvicVector.hpp"
#include "interrupt_handling/Interrupt.hpp"
#include "concepts/Pin.hpp"
#include "Pins.hpp"
#include "mmio/i2c_v2.hpp"


namespace mycel::peripherals
{	
	template<uint8_t Index> requires (Index >= 1 && Index <= 3)
	struct I2c
	{
		I2c() = delete;
		
		using mmio_t = mmio::i2c_v2::I2c;
		static constexpr uint8_t index = Index;
		
		using nvicVector = NvicVector<Index == 1 ? 23 : 24>;
		
		using Addmode = mmio_t::Addmode;
		using Dir = mmio_t::Dir;
		using ClkSel = mmio::rcc_g0b1_g0c1::Rcc::I2csel;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			if constexpr (Index <= 2)
			{
				return *reinterpret_cast<mmio_t*>(0x40005400 + (0x400 * (Index - 1)));
			}
			else
			{
				return *reinterpret_cast<mmio_t*>(0x40008800);
			}
		}
		
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().i2c<Index>().isSet();
		}
		
		template<concepts::Pin = Pin<'A', 0>> static inline void setupSclPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this I2c's SCL");
		}
		template<concepts::Pin = Pin<'A', 0>> static inline void setupSdaPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this I2c's SDA");
		}
		template<concepts::Pin = Pin<'A', 0>> static inline void setupSmbaPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this I2c's SMBA");
		}
		
		static __attribute__((always_inline)) inline void enableFastModePlus() noexcept
		{
			Syscfg::registers().i2c_fmp<Index>();
		}

		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().i2cen<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().i2cen<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().i2cen<Index>().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().i2csmen<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().i2csmen<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().i2csmen<Index>().isSet();
		}
		
		static __attribute__((always_inline)) inline void setClkSrc(ClkSel clkSrc) noexcept
		{
			Rcc::registers().i2csel<Index>().write(clkSrc);
		}
		static __attribute__((always_inline)) inline ClkSel getClkSrc() noexcept
		{
			return Rcc::registers().i2csel<Index>().read();
		}

		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().i2crst<Index>().set();
			Rcc::registers().i2crst<Index>().clear();
		}
	};
	
	//I2c1
	template<> template<> __attribute__((always_inline)) inline void I2c<1>::setupSclPin<Pin<'A', 9>>() noexcept
	{
		Pin<'A', 9>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<1>::setupSclPin<Pin<'B', 6>>() noexcept
	{
		Pin<'B', 6>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<1>::setupSclPin<Pin<'B', 8>>() noexcept
	{
		Pin<'B', 8>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<1>::setupSdaPin<Pin<'A', 10>>() noexcept
	{
		Pin<'A', 10>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<1>::setupSdaPin<Pin<'B', 7>>() noexcept
	{
		Pin<'B', 7>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<1>::setupSdaPin<Pin<'B', 9>>() noexcept
	{
		Pin<'B', 9>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<1>::setupSmbaPin<Pin<'A', 1>>() noexcept
	{
		Pin<'A', 1>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<1>::setupSmbaPin<Pin<'B', 5>>() noexcept
	{
		Pin<'B', 5>::setAlternateFunction<6>();
	}
	
	//I2c2
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSclPin<Pin<'A', 11>>() noexcept
	{
		Pin<'A', 11>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSclPin<Pin<'A', 7>>() noexcept
	{
		Pin<'A', 7>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSclPin<Pin<'A', 9>>() noexcept
	{
		Pin<'A', 9>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSclPin<Pin<'B', 10>>() noexcept
	{
		Pin<'B', 10>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSclPin<Pin<'B', 13>>() noexcept
	{
		Pin<'B', 13>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSclPin<Pin<'B', 3>>() noexcept
	{
		Pin<'B', 3>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSdaPin<Pin<'A', 12>>() noexcept
	{
		Pin<'A', 12>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSdaPin<Pin<'A', 6>>() noexcept
	{
		Pin<'A', 6>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSdaPin<Pin<'A', 10>>() noexcept
	{
		Pin<'A', 10>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSdaPin<Pin<'B', 11>>() noexcept
	{
		Pin<'B', 11>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSdaPin<Pin<'B', 14>>() noexcept
	{
		Pin<'B', 14>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSdaPin<Pin<'B', 4>>() noexcept
	{
		Pin<'B', 4>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSmbaPin<Pin<'A', 8>>() noexcept
	{
		Pin<'A', 8>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSmbaPin<Pin<'A', 15>>() noexcept
	{
		Pin<'A', 15>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<2>::setupSmbaPin<Pin<'B', 12>>() noexcept
	{
		Pin<'B', 12>::setAlternateFunction<8>();
	}
	
	//I2c3
	template<> template<> __attribute__((always_inline)) inline void I2c<3>::setupSclPin<Pin<'A', 7>>() noexcept
	{
		Pin<'A', 7>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<3>::setupSclPin<Pin<'B', 3>>() noexcept
	{
		Pin<'B', 3>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<3>::setupSclPin<Pin<'C', 0>>() noexcept
	{
		Pin<'C', 0>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<3>::setupSdaPin<Pin<'A', 6>>() noexcept
	{
		Pin<'A', 6>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<3>::setupSdaPin<Pin<'B', 4>>() noexcept
	{
		Pin<'B', 4>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void I2c<3>::setupSdaPin<Pin<'C', 1>>() noexcept
	{
		Pin<'C', 1>::setAlternateFunction<6>();
	}

} //namespace mycel::peripherals
