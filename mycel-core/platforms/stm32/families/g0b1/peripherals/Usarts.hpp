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
#include "mmio/rcc_g0b1_g0c1.hpp"
#include "peripherals/NvicVector.hpp"
#include "peripherals/DmaMux.hpp"
#include "interrupt_handling/Interrupt.hpp"
#include "concepts/Pin.hpp"
#include "Pins.hpp"
#include "mmio/usart_v4.hpp"


namespace mycel::peripherals
{	
	template<uint8_t Index> requires (Index >= 1 && Index <= 6)
	struct Usart
	{
		Usart() = delete;
		
		using mmio_t = mmio::usart_v4::Usart;
		using nvicVector = NvicVector<Index == 1 ? 27 : (Index == 2 ? 28 : 29)>;
		
		static constexpr uint8_t index = Index;
		
		using Oversampling = mmio_t::Oversampling;
		using Lbdl = mmio_t::Lbdl;
		using Cpha = mmio_t::Cpha;
		using Cpol = mmio_t::Cpol;
		using Abrmod = mmio_t::Abrmod;
		using Presc = mmio_t::Presc;
		using Parity = mmio_t::Parity;
		using Wakeup = mmio_t::Wakeup;
		using Wordlength = mmio_t::Wordlength;
		using Addm = mmio_t::Addm;
		using Stop = mmio_t::Stop;
		using Depol = mmio_t::Depol;
		using Wus = mmio_t::Wus;
		using Rwu = mmio_t::Rwu;
		using ClkSel = mmio::rcc_g0b1_g0c1::Rcc::Usartsel;
		
		static constexpr __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			if constexpr (Index == 1)
			{
				return *reinterpret_cast<mmio_t*>(0x40013800);
			}
			else if constexpr (Index <= 5)
			{
				return *reinterpret_cast<mmio_t*>(0x40004400 + (0x400 * (Index - 2)));				
			}
			else //Index == 6
			{
				return *reinterpret_cast<mmio_t*>(0x40013C00);
			}
		}
		
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().usart<Index>().isSet();
		}
		
		template<concepts::Pin = Pin<'A', 0>> static inline void setupTxPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this Usart's TX");
		}
		template<concepts::Pin = Pin<'A', 0>> static inline void setupRxPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this Usart's RX");
		}
		template<concepts::Pin = Pin<'A', 0>> static inline void setupCtsPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this Usart's CTS");
		}
		template<concepts::Pin = Pin<'A', 0>> static inline void setupRtsPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this Usart's RTS");
		}

		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().usarten<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().usarten<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().usarten<Index>().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().usartsmen<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().usartsmen<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().usartsmen<Index>().isSet();
		}
		
		static __attribute__((always_inline)) inline void setClkSrc(ClkSel clkSrc) noexcept
		{
			Rcc::registers().usartsel<Index>().write(clkSrc);
		}
		static __attribute__((always_inline)) inline ClkSel getClkSrc() noexcept
		{
			return Rcc::registers().usartsel<Index>().read();
		}

		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().usartrst<Index>().set();
			Rcc::registers().usartrst<Index>().clear();
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_Rx() noexcept
		{
			if constexpr(Index == 1)
			{
				return DmaMux::Mux::Usart1_rx;
			}
			else if constexpr(Index == 2)
			{
				return DmaMux::Mux::Usart2_rx;
			}
			else if constexpr(Index == 3)
			{
				return DmaMux::Mux::Usart3_rx;
			}
			else if constexpr(Index == 4)
			{
				return DmaMux::Mux::Usart4_rx;
			}
			else if constexpr(Index == 5)
			{
				return DmaMux::Mux::Usart5_rx;
			}
			else if constexpr(Index == 6)
			{
				return DmaMux::Mux::Usart6_rx;
			}
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_Tx() noexcept
		{
			if constexpr(Index == 1)
			{
				return DmaMux::Mux::Usart1_tx;
			}
			else if constexpr(Index == 2)
			{
				return DmaMux::Mux::Usart2_tx;
			}
			else if constexpr(Index == 3)
			{
				return DmaMux::Mux::Usart3_tx;
			}
			else if constexpr(Index == 4)
			{
				return DmaMux::Mux::Usart4_tx;
			}
			else if constexpr(Index == 5)
			{
				return DmaMux::Mux::Usart5_tx;
			}
			else if constexpr(Index == 6)
			{
				return DmaMux::Mux::Usart6_tx;
			}
		}
	};
	
	template<uint8_t Index> requires (Index >= 1 && Index <= 2)
	struct LpUart
	{
		LpUart() = delete;
		
		using mmio_t = mmio::usart_v4::Lpuart;
		using nvicVector = NvicVector<Index == 1 ? 29 : 28>;
		static constexpr uint8_t index = Index;
		
		using Presc = mmio_t::Presc;
		using Parity = mmio_t::Parity;
		using Wakeup = mmio_t::Wakeup;
		using Wordlength = mmio_t::Wordlength;
		using Addm = mmio_t::Addm;
		using Stop = mmio_t::Stop;
		using Depol = mmio_t::Depol;
		using Wus = mmio_t::Wus;
		using Rwu = mmio_t::Rwu;
		using ClkSel = mmio::rcc_g0b1_g0c1::Rcc::Lpuartsel;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40008000 + (0x400 * (Index - 1)));
		}
		
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().lpuart<Index>().isSet();
		}
		
		template<concepts::Pin = Pin<'A', 0>> static inline void setupTxPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this Usart's TX");
		}
		template<concepts::Pin = Pin<'A', 0>> static inline void setupRxPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this Usart's RX");
		}
		template<concepts::Pin = Pin<'A', 0>> static inline void setupCtsPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this Usart's CTS");
		}
		template<concepts::Pin = Pin<'A', 0>> static inline void setupRtsPin() noexcept
		{
			static_assert(false, "This Pin cannot function as this Usart's RTS");
		}

		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			peripherals::Rcc::registers().lpuarten<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			peripherals::Rcc::registers().lpuarten<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return peripherals::Rcc::registers().lpuarten<Index>().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			peripherals::Rcc::registers().lpuartsmen<Index>().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			peripherals::Rcc::registers().lpuartsmen<Index>().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return peripherals::Rcc::registers().lpuartsmen<Index>().isSet();
		}
		
		static __attribute__((always_inline)) inline void setClkSrc(ClkSel clkSrc) noexcept
		{
			Rcc::registers().lpuartsel<Index>().write(clkSrc);
		}
		static __attribute__((always_inline)) inline ClkSel getClkSrc() noexcept
		{
			return Rcc::registers().lpuartsel<Index>().read();
		}

		static __attribute__((always_inline)) inline void reset() noexcept
		{
			peripherals::Rcc::registers().lpuartrst<Index>().set();
			peripherals::Rcc::registers().lpuartrst<Index>().clear();
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_Rx() noexcept
		{
			if constexpr(Index == 1)
			{
				return DmaMux::Mux::Lpuart1_rx;
			}
			else if constexpr(Index == 2)
			{
				return DmaMux::Mux::Lpuart2_rx;
			}
		}

		static constexpr inline DmaMux::Mux getDmaMux_Tx() noexcept
		{
			if constexpr(Index == 1)
			{
				return DmaMux::Mux::Lpuart1_tx;
			}
			else if constexpr(Index == 2)
			{
				return DmaMux::Mux::Lpuart2_tx;
			}
		}
	};
	
	//Usart1
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupTxPin<Pin<'A', 9>>() noexcept
	{
		Pin<'A', 9>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupTxPin<Pin<'B', 6>>() noexcept
	{
		Pin<'B', 6>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupTxPin<Pin<'C', 4>>() noexcept
	{
		Pin<'C', 4>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupRxPin<Pin<'A', 10>>() noexcept
	{
		Pin<'A', 10>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupRxPin<Pin<'B', 7>>() noexcept
	{
		Pin<'B', 7>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupRxPin<Pin<'C', 5>>() noexcept
	{
		Pin<'C', 5>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupCtsPin<Pin<'A', 11>>() noexcept
	{
		Pin<'A', 11>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupCtsPin<Pin<'B', 4>>() noexcept
	{
		Pin<'B', 4>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupRtsPin<Pin<'A', 12>>() noexcept
	{
		Pin<'A', 12>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<1>::setupRtsPin<Pin<'B', 3>>() noexcept
	{
		Pin<'B', 3>::setAlternateFunction<4>();
	}
	
	//Usart2
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupTxPin<Pin<'A', 2>>() noexcept
	{
		Pin<'A', 2>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupTxPin<Pin<'A', 14>>() noexcept
	{
		Pin<'A', 14>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupTxPin<Pin<'D', 5>>() noexcept
	{
		Pin<'D', 5>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupRxPin<Pin<'A', 3>>() noexcept
	{
		Pin<'A', 3>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupRxPin<Pin<'A', 15>>() noexcept
	{
		Pin<'A', 15>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupRxPin<Pin<'D', 6>>() noexcept
	{
		Pin<'D', 6>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupCtsPin<Pin<'A', 0>>() noexcept
	{
		Pin<'A', 0>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupCtsPin<Pin<'D', 3>>() noexcept
	{
		Pin<'D', 3>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupRtsPin<Pin<'A', 1>>() noexcept
	{
		Pin<'A', 1>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<2>::setupRtsPin<Pin<'D', 4>>() noexcept
	{
		Pin<'D', 4>::setAlternateFunction<0>();
	}
	
	//Usart3
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupTxPin<Pin<'A', 5>>() noexcept
	{
		Pin<'A', 5>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupTxPin<Pin<'B', 2>>() noexcept
	{
		Pin<'B', 2>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupTxPin<Pin<'B', 8>>() noexcept
	{
		Pin<'B', 8>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupTxPin<Pin<'B', 10>>() noexcept
	{
		Pin<'B', 10>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupTxPin<Pin<'C', 4>>() noexcept
	{
		Pin<'C', 4>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupTxPin<Pin<'C', 10>>() noexcept
	{
		Pin<'C', 10>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupTxPin<Pin<'D', 8>>() noexcept
	{
		Pin<'D', 8>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRxPin<Pin<'B', 0>>() noexcept
	{
		Pin<'B', 0>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRxPin<Pin<'B', 9>>() noexcept
	{
		Pin<'B', 9>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRxPin<Pin<'B', 11>>() noexcept
	{
		Pin<'B', 11>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRxPin<Pin<'C', 5>>() noexcept
	{
		Pin<'C', 5>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRxPin<Pin<'C', 11>>() noexcept
	{
		Pin<'C', 11>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRxPin<Pin<'D', 9>>() noexcept
	{
		Pin<'D', 9>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupCtsPin<Pin<'A', 6>>() noexcept
	{
		Pin<'A', 6>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupCtsPin<Pin<'B', 13>>() noexcept
	{
		Pin<'B', 13>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupCtsPin<Pin<'D', 11>>() noexcept
	{
		Pin<'D', 11>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRtsPin<Pin<'A', 15>>() noexcept
	{
		Pin<'A', 15>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRtsPin<Pin<'B', 1>>() noexcept
	{
		Pin<'B', 1>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRtsPin<Pin<'B', 14>>() noexcept
	{
		Pin<'B', 14>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRtsPin<Pin<'D', 2>>() noexcept
	{
		Pin<'D', 2>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<3>::setupRtsPin<Pin<'D', 12>>() noexcept
	{
		Pin<'D', 12>::setAlternateFunction<0>();
	}
	
	//Usart4
	template<> template<> __attribute__((always_inline)) inline void Usart<4>::setupTxPin<Pin<'A', 0>>() noexcept
	{
		Pin<'A', 0>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<4>::setupTxPin<Pin<'C', 10>>() noexcept
	{
		Pin<'C', 10>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<4>::setupTxPin<Pin<'E', 8>>() noexcept
	{
		Pin<'E', 8>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<4>::setupRxPin<Pin<'A', 1>>() noexcept
	{
		Pin<'A', 1>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<4>::setupRxPin<Pin<'C', 11>>() noexcept
	{
		Pin<'C', 11>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<4>::setupRxPin<Pin<'E', 9>>() noexcept
	{
		Pin<'E', 9>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<4>::setupCtsPin<Pin<'B', 7>>() noexcept
	{
		Pin<'B', 7>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<4>::setupRtsPin<Pin<'A', 15>>() noexcept
	{
		Pin<'A', 15>::setAlternateFunction<4>();
	}
	
	//Usart5
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupTxPin<Pin<'B', 3>>() noexcept
	{
		Pin<'B', 3>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupTxPin<Pin<'B', 0>>() noexcept
	{
		Pin<'B', 0>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupTxPin<Pin<'C', 12>>() noexcept
	{
		Pin<'C', 12>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupTxPin<Pin<'D', 3>>() noexcept
	{
		Pin<'D', 3>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupTxPin<Pin<'E', 10>>() noexcept
	{
		Pin<'E', 10>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupRxPin<Pin<'B', 4>>() noexcept
	{
		Pin<'B', 4>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupRxPin<Pin<'B', 1>>() noexcept
	{
		Pin<'B', 1>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupRxPin<Pin<'D', 2>>() noexcept
	{
		Pin<'D', 2>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupRxPin<Pin<'E', 11>>() noexcept
	{
		Pin<'E', 11>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupCtsPin<Pin<'B', 6>>() noexcept
	{
		Pin<'B', 6>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupCtsPin<Pin<'D', 5>>() noexcept
	{
		Pin<'D', 5>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupCtsPin<Pin<'F', 7>>() noexcept
	{
		Pin<'F', 7>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupRtsPin<Pin<'B', 5>>() noexcept
	{
		Pin<'B', 5>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupRtsPin<Pin<'D', 4>>() noexcept
	{
		Pin<'D', 4>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<5>::setupRtsPin<Pin<'E', 7>>() noexcept
	{
		Pin<'E', 7>::setAlternateFunction<3>();
	}
	
	//Usart6
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupTxPin<Pin<'A', 4>>() noexcept
	{
		Pin<'A', 4>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupTxPin<Pin<'B', 8>>() noexcept
	{
		Pin<'B', 8>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupTxPin<Pin<'C', 0>>() noexcept
	{
		Pin<'C', 0>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupTxPin<Pin<'F', 9>>() noexcept
	{
		Pin<'F', 9>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupRxPin<Pin<'A', 5>>() noexcept
	{
		Pin<'A', 5>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupRxPin<Pin<'B', 9>>() noexcept
	{
		Pin<'B', 9>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupRxPin<Pin<'C', 1>>() noexcept
	{
		Pin<'C', 1>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupRxPin<Pin<'F', 10>>() noexcept
	{
		Pin<'F', 10>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupCtsPin<Pin<'A', 6>>() noexcept
	{
		Pin<'A', 6>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupCtsPin<Pin<'B', 15>>() noexcept
	{
		Pin<'B', 15>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupCtsPin<Pin<'F', 12>>() noexcept
	{
		Pin<'F', 12>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupRtsPin<Pin<'A', 7>>() noexcept
	{
		Pin<'A', 7>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupRtsPin<Pin<'B', 14>>() noexcept
	{
		Pin<'B', 14>::setAlternateFunction<8>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupRtsPin<Pin<'F', 3>>() noexcept
	{
		Pin<'F', 3>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void Usart<6>::setupRtsPin<Pin<'F', 11>>() noexcept
	{
		Pin<'F', 11>::setAlternateFunction<3>();
	}
	
	//LpUart1
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupTxPin<Pin<'A', 2>>() noexcept
	{
		Pin<'A', 2>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupTxPin<Pin<'B', 11>>() noexcept
	{
		Pin<'B', 11>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupTxPin<Pin<'C', 1>>() noexcept
	{
		Pin<'C', 1>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupTxPin<Pin<'F', 4>>() noexcept
	{
		Pin<'F', 4>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupRxPin<Pin<'A', 3>>() noexcept
	{
		Pin<'A', 3>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupRxPin<Pin<'B', 10>>() noexcept
	{
		Pin<'B', 10>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupRxPin<Pin<'C', 0>>() noexcept
	{
		Pin<'C', 0>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupRxPin<Pin<'F', 5>>() noexcept
	{
		Pin<'F', 5>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupCtsPin<Pin<'A', 6>>() noexcept
	{
		Pin<'A', 6>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupCtsPin<Pin<'B', 13>>() noexcept
	{
		Pin<'B', 13>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupCtsPin<Pin<'F', 7>>() noexcept
	{
		Pin<'F', 7>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupRtsPin<Pin<'B', 1>>() noexcept
	{
		Pin<'B', 1>::setAlternateFunction<6>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupRtsPin<Pin<'B', 12>>() noexcept
	{
		Pin<'B', 12>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<1>::setupRtsPin<Pin<'F', 6>>() noexcept
	{
		Pin<'F', 6>::setAlternateFunction<1>();
	}
	
	//LpUart2
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupTxPin<Pin<'A', 14>>() noexcept
	{
		Pin<'A', 14>::setAlternateFunction<10>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupTxPin<Pin<'B', 6>>() noexcept
	{
		Pin<'B', 6>::setAlternateFunction<10>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupTxPin<Pin<'C', 0>>() noexcept
	{
		Pin<'C', 0>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupTxPin<Pin<'C', 6>>() noexcept
	{
		Pin<'C', 6>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupTxPin<Pin<'F', 2>>() noexcept
	{
		Pin<'F', 2>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupRxPin<Pin<'A', 13>>() noexcept
	{
		Pin<'A', 13>::setAlternateFunction<10>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupRxPin<Pin<'B', 7>>() noexcept
	{
		Pin<'B', 7>::setAlternateFunction<10>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupRxPin<Pin<'C', 1>>() noexcept
	{
		Pin<'C', 1>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupRxPin<Pin<'C', 7>>() noexcept
	{
		Pin<'C', 7>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupRxPin<Pin<'F', 3>>() noexcept
	{
		Pin<'F', 3>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupCtsPin<Pin<'B', 0>>() noexcept
	{
		Pin<'B', 0>::setAlternateFunction<10>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupCtsPin<Pin<'C', 8>>() noexcept
	{
		Pin<'C', 8>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupCtsPin<Pin<'D', 14>>() noexcept
	{
		Pin<'D', 14>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupRtsPin<Pin<'B', 1>>() noexcept
	{
		Pin<'B', 1>::setAlternateFunction<10>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupRtsPin<Pin<'C', 9>>() noexcept
	{
		Pin<'C', 9>::setAlternateFunction<3>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupRtsPin<Pin<'D', 15>>() noexcept
	{
		Pin<'D', 15>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void LpUart<2>::setupRtsPin<Pin<'F', 2>>() noexcept
	{
		Pin<'F', 2>::setAlternateFunction<3>();
	}

} //namespace mycel::peripherals
