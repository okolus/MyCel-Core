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
#include "mmio/usb_v4.hpp"
#include "mmio/usbram_32_2048.hpp"


namespace mycel::peripherals
{	
	struct Usb
	{
		Usb() = delete;
		
		using mmio_t = mmio::usb_v4::Usb;
		using buffer_descriptor_t = mmio::usb_v4::Usbbufferdescriptor;
		using usbram_t = mmio::usbram_32_2048::Usbram;
		using nvicVector = NvicVector<8>;
		
		static constexpr uint8_t index = 0;
		static constexpr uint8_t nrOfEndpoints = 8;
		
		using Status = mmio_t::Status;
		using Utype = mmio_t::Utype;
		using Three_err = mmio_t::Three_err;
		using Dir = mmio_t::Dir;
		using Lpmack = mmio_t::Lpmack;
		using Sdet = mmio_t::Sdet;
		using Blsize = buffer_descriptor_t::Blsize;
		using ClkSel = mmio::rcc_g0b1_g0c1::Rcc::Usbsel;
		
		using DpPin = Pin<'A', 12>;
		using DmPin = Pin<'A', 11>;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40005C00);
		}
		
		template<uint8_t ChannelEndpoint> requires (ChannelEndpoint >= 0 && ChannelEndpoint < nrOfEndpoints)
		static __attribute__((always_inline)) inline buffer_descriptor_t* bufferDescriptor() noexcept
		{
			return reinterpret_cast<buffer_descriptor_t*>(0x40009800 + (0x08 * ChannelEndpoint));
		}
		
		static __attribute__((always_inline)) inline usbram_t* usbRam() noexcept
		{
			return reinterpret_cast<usbram_t*>(0x40009800);
		}
		
		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().usb().isSet();
		}
		
		template<concepts::Pin = Pin<'A', 0>> static inline void setupNoePin() noexcept
		{
			static_assert(false, "This Pin cannot function as USB NOE");
		}

		static __attribute__((always_inline)) inline void enableClk() noexcept
		{
			Rcc::registers().usben().set();
		}
		static __attribute__((always_inline)) inline void disableClk() noexcept
		{
			Rcc::registers().usben().clear();
		}
		static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
		{
			return Rcc::registers().usben().isSet();
		}

		static __attribute__((always_inline)) inline void enableSleepClk() noexcept
		{
			Rcc::registers().usbsmen().set();
		}
		static __attribute__((always_inline)) inline void disableSleepClk() noexcept
		{
			Rcc::registers().usbsmen().clear();
		}
		static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
		{
			return Rcc::registers().usbsmen().isSet();
		}
		
		static __attribute__((always_inline)) inline void setClkSrc(ClkSel clk) noexcept
		{
			Rcc::registers().usbsel().write(clk);
		}
		static __attribute__((always_inline)) inline ClkSel getClkSrc() noexcept
		{
			return Rcc::registers().usbsel().read();
		}

		static __attribute__((always_inline)) inline void reset() noexcept
		{
			Rcc::registers().usbrst().set();
			Rcc::registers().usbrst().clear();
		}
	};
	
	template<> __attribute__((always_inline)) inline void Usb::setupNoePin<Pin<'A', 4>>() noexcept
	{
		Pin<'A', 4>::setAlternateFunction<2>();
	}
	template<> __attribute__((always_inline)) inline void Usb::setupNoePin<Pin<'A', 13>>() noexcept
	{
		Pin<'A', 13>::setAlternateFunction<2>();
	}
	template<> __attribute__((always_inline)) inline void Usb::setupNoePin<Pin<'A', 15>>() noexcept
	{
		Pin<'A', 15>::setAlternateFunction<6>();
	}
	template<> __attribute__((always_inline)) inline void Usb::setupNoePin<Pin<'C', 9>>() noexcept
	{
		Pin<'C', 9>::setAlternateFunction<6>();
	}

} //namespace mycel::peripherals
