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
#include "peripherals/NvicVector.hpp"
#include "peripherals/DmaMux.hpp"
#include "interrupt_handling/Interrupt.hpp"
#include "concepts/Pin.hpp"
#include "Pins.hpp"
#include "mmio/spi_v3_i2s.hpp"


namespace mycel::peripherals
{	
	template<uint8_t Index> requires (Index >= 1 && Index <= 3)
	struct Spi
	{
		Spi() = delete;
		
		using mmio_t = mmio::spi_v3_i2s::Spi;
		using nvicVector = NvicVector<Index == 1 ? 25 : 26>;
		static constexpr uint8_t index = Index;
		
		using Cpha = mmio_t::Cpha;
		using Br = mmio_t::Br;
		using Crcl = mmio_t::Crcl;
		using Frf = mmio_t::Frf;		
		using Ds = mmio_t::Ds;
		using Frxth = mmio_t::Frxth;
		using Parity = mmio_t::Parity;
		using Chside = mmio_t::Chside;
		using Flvl = mmio_t::Flvl;
		using Chlen = mmio_t::Chlen;
		using Datlen = mmio_t::Datlen;
		using I2sstd = mmio_t::I2sstd;		
		using Pcmsync = mmio_t::Pcmsync;
		using I2scfg = mmio_t::I2scfg;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			if constexpr (Index == 1)
			{
				return *reinterpret_cast<mmio_t*>(0x40013000);
			}
			else
			{
				return *reinterpret_cast<mmio_t*>(0x40003800 + (0x400 * (Index - 2)));
			}
		}
		
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().spi<Index>().isSet();
		}
		
		template<concepts::Pin = Pin<'A', 7>> static inline void setupMosiPin() noexcept
		{
			static_assert(false, "This Pin cannot function as SPI1 MOSI");
		}
		template<concepts::Pin = Pin<'A', 6>> static inline void setupMisoPin() noexcept
		{
			static_assert(false, "This Pin cannot function as SPI1 MISO");
		}
		template<concepts::Pin = Pin<'A', 5>> static inline void setupSckPin() noexcept
		{
			static_assert(false, "This Pin cannot function as SPI1 SCK");
		}
		template<concepts::Pin = Pin<'A', 4>> static inline void setupNssPin() noexcept
		{
			static_assert(false, "This Pin cannot function as SPI1 NSS");
		}

		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().spien<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().spien<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().spien<Index>().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().spismen<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().spismen<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().spismen<Index>().isSet();
		}

		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().spirst<Index>().set();
			Rcc::registers().spirst<Index>().clear();
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_Rx() noexcept
		{
			if constexpr(Index == 1)
			{
				return DmaMux::Mux::Spi1_rx;
			}
			else if constexpr(Index == 2)
			{
				return DmaMux::Mux::Spi2_rx;
			}
			else if constexpr(Index == 3)
			{
				return DmaMux::Mux::Spi3_rx;
			}
		}

		static constexpr inline DmaMux::Mux getDmaMux_Tx() noexcept
		{
			if constexpr(Index == 1)
			{
				return DmaMux::Mux::Spi1_tx;
			}
			else if constexpr(Index == 2)
			{
				return DmaMux::Mux::Spi2_tx;
			}
			else if constexpr(Index == 3)
			{
				return DmaMux::Mux::Spi3_tx;
			}
		}
	};	
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMosiPin<Pin<'A', 2>>() noexcept
	{
		Pin<'A', 2>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMosiPin<Pin<'A', 7>>() noexcept
	{
		Pin<'A', 7>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMosiPin<Pin<'A', 12>>() noexcept
	{
		Pin<'A', 12>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMosiPin<Pin<'B', 5>>() noexcept
	{
		Pin<'B', 5>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMosiPin<Pin<'D', 6>>() noexcept
	{
		Pin<'D', 6>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMosiPin<Pin<'E', 15>>() noexcept
	{
		Pin<'E', 15>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMisoPin<Pin<'A', 6>>() noexcept
	{
		Pin<'A', 6>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMisoPin<Pin<'A', 11>>() noexcept
	{
		Pin<'A', 11>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMisoPin<Pin<'B', 4>>() noexcept
	{
		Pin<'B', 4>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMisoPin<Pin<'D', 5>>() noexcept
	{
		Pin<'D', 5>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupMisoPin<Pin<'E', 14>>() noexcept
	{
		Pin<'E', 14>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupSckPin<Pin<'A', 1>>() noexcept
	{
		Pin<'A', 1>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupSckPin<Pin<'A', 5>>() noexcept
	{
		Pin<'A', 5>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupSckPin<Pin<'B', 3>>() noexcept
	{
		Pin<'B', 3>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupSckPin<Pin<'D', 8>>() noexcept
	{
		Pin<'D', 8>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupSckPin<Pin<'E', 13>>() noexcept
	{
		Pin<'E', 13>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupNssPin<Pin<'A', 4>>() noexcept
	{
		Pin<'A', 4>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupNssPin<Pin<'A', 15>>() noexcept
	{
		Pin<'A', 15>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupNssPin<Pin<'B', 0>>() noexcept
	{
		Pin<'B', 0>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupNssPin<Pin<'D', 9>>() noexcept
	{
		Pin<'D', 9>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<1>::setupNssPin<Pin<'E', 12>>() noexcept
	{
		Pin<'E', 12>::setAlternateFunction<0>();
	}

	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMosiPin<Pin<'A', 4>>() noexcept
	{
		Pin<'A', 4>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMosiPin<Pin<'A', 10>>() noexcept
	{
		Pin<'A', 10>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMosiPin<Pin<'B', 7>>() noexcept
	{
		Pin<'B', 7>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMosiPin<Pin<'B', 11>>() noexcept
	{
		Pin<'B', 11>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMosiPin<Pin<'B', 15>>() noexcept
	{
		Pin<'B', 15>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMosiPin<Pin<'C', 3>>() noexcept
	{
		Pin<'C', 3>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMosiPin<Pin<'D', 4>>() noexcept
	{
		Pin<'D', 4>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMisoPin<Pin<'A', 3>>() noexcept
	{
		Pin<'A', 3>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMisoPin<Pin<'A', 9>>() noexcept
	{
		Pin<'A', 9>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMisoPin<Pin<'B', 2>>() noexcept
	{
		Pin<'B', 2>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMisoPin<Pin<'B', 6>>() noexcept
	{
		Pin<'B', 6>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMisoPin<Pin<'B', 14>>() noexcept
	{
		Pin<'B', 14>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMisoPin<Pin<'C', 2>>() noexcept
	{
		Pin<'C', 2>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupMisoPin<Pin<'D', 3>>() noexcept
	{
		Pin<'D', 3>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupSckPin<Pin<'A', 0>>() noexcept
	{
		Pin<'A', 0>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupSckPin<Pin<'B', 8>>() noexcept
	{
		Pin<'B', 8>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupSckPin<Pin<'B', 10>>() noexcept
	{
		Pin<'B', 10>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupSckPin<Pin<'B', 13>>() noexcept
	{
		Pin<'B', 13>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupSckPin<Pin<'D', 1>>() noexcept
	{
		Pin<'D', 1>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupNssPin<Pin<'A', 8>>() noexcept
	{
		Pin<'A', 8>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupNssPin<Pin<'B', 9>>() noexcept
	{
		Pin<'B', 9>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupNssPin<Pin<'B', 12>>() noexcept
	{
		Pin<'B', 12>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<2>::setupNssPin<Pin<'D', 0>>() noexcept
	{
		Pin<'D', 0>::setAlternateFunction<1>();
	}
	
	template<> template<> __attribute__((always_inline)) inline void Spi<3>::setupMosiPin<Pin<'B', 5>>() noexcept
	{
		Pin<'B', 5>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<3>::setupMosiPin<Pin<'C', 12>>() noexcept
	{
		Pin<'C', 12>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<3>::setupMisoPin<Pin<'B', 4>>() noexcept
	{
		Pin<'B', 4>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<3>::setupMisoPin<Pin<'C', 11>>() noexcept
	{
		Pin<'C', 11>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<3>::setupSckPin<Pin<'B', 3>>() noexcept
	{
		Pin<'B', 3>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<3>::setupSckPin<Pin<'C', 10>>() noexcept
	{
		Pin<'C', 10>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<3>::setupNssPin<Pin<'A', 4>>() noexcept
	{
		Pin<'A', 4>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void Spi<3>::setupNssPin<Pin<'A', 15>>() noexcept
	{
		Pin<'A', 15>::setAlternateFunction<9>();
	}

} //namespace mycel::peripherals
