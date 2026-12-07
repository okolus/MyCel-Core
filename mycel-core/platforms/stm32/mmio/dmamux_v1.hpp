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

#include <cstdint>
#include "mmio.hpp"


namespace mycel::mmio::dmamux_v1
{
	//DMAMUX 
	template<uint8_t Channels, uint8_t Generators, typename TriggerEnum, typename SyncEnum, typename MuxEnum>
	requires((Channels >= 5 && Channels <= 16) && (Generators >= 1 && Generators <= 8))
	class Dmamux
	{
		Dmamux() = delete;
		~Dmamux() = delete;
		Dmamux(Dmamux const&) = delete;
		void operator=(Dmamux const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t ccr[16];
		private:
			[[maybe_unused]] const uint8_t reserved0x40to0x7F[64];
		public:
			volatile const uint32_t csr;
			volatile uint32_t cfr;
		private:
			[[maybe_unused]] const uint8_t reserved0x88to0xFF[120];
		public:
			volatile uint32_t rgcr[8];
		private:
			[[maybe_unused]] const uint8_t reserved0x120to0x13F[32];
		public:
			volatile const uint32_t rgsr;
			volatile uint32_t rgcfr;
		} mmio;


		// REGISTERS:

		//DMAMux - DMA request line multiplexer channel x control register 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 0) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccr[Nr - 0]);
		}


		//DMAMUX request line multiplexer interrupt channel status register 
		inline auto csr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr);
		}


		//DMAMUX request line multiplexer interrupt clear flag register 
		inline auto cfr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x84;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfr);
		}


		//DMAMux - DMA request generator channel x control register 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Generators - 1))
		inline auto rgcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x100 + ((Nr - 0) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rgcr[Nr - 0]);
		}


		//DMAMux - DMA request generator status register 
		inline auto rgsr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x140;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rgsr);
		}


		//DMAMux - DMA request generator clear flag register 
		inline auto rgcfr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x144;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rgcfr);
		}


		// ENUMS:

		using Mux = MuxEnum;

		enum class Pol : uint8_t
		{
			None = 0x0, 	// No event, i.e. no synchronization nor detection
			Rising = 0x1, 	// Rising edge
			Falling = 0x2, 	// Falling edge
			Both = 0x3 	// Rising and falling edges
		};

		using Sync = SyncEnum;

		using Trigger = TriggerEnum;


		// FIELDS & FLAGS:

		//Input DMA request line selected 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto dmareq_id() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 0) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8, Mux>(this->mmio.ccr[Nr - 0], 0);
		}

		//Interrupt enable at synchronization event overrun 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto soie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 0) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccr[Nr - 0], 8);
		}

		//Event generation enable/disable 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto ege() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 0) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccr[Nr - 0], 9);
		}

		//Synchronous operating mode enable/disable 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto se() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 0) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccr[Nr - 0], 16);
		}

		//Synchronization event type selector Defines the synchronization event on the selected 
		//synchronization input: 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto spol() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 0) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Pol>(this->mmio.ccr[Nr - 0], 17);
		}

		//Number of DMA requests to forward Defines the number of DMA requests forwarded before output event 
		//is generated. In synchronous mode, it also defines the number of DMA requests to forward after a 
		//synchronization event, then stop forwarding. The actual number of DMA requests forwarded is 
		//NBREQ+1. Note: This field can only be written when both SE and EGE bits are reset. 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto nbreq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 0) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 5>(this->mmio.ccr[Nr - 0], 19);
		}

		//Synchronization input selected 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto sync_id() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 0) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 5, Sync>(this->mmio.ccr[Nr - 0], 24);
		}

		//Synchronization overrun event flag 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto sof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 0 + 1 * (Nr - 0));
		}

		//Clear synchronization overrun event flag 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Channels - 1))
		inline auto csof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x84;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.cfr, 0 + 1 * (Nr - 0));
		}

		//DMA request trigger input selected 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Generators - 1))
		inline auto sig_id() noexcept
		{
			constexpr unsigned int AdrOffset = 0x100 + ((Nr - 0) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 5, Trigger>(this->mmio.rgcr[Nr - 0], 0);
		}

		//Interrupt enable at trigger event overrun 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Generators - 1))
		inline auto oie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x100 + ((Nr - 0) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rgcr[Nr - 0], 8);
		}

		//DMA request generator channel enable/disable 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Generators - 1))
		inline auto ge() noexcept
		{
			constexpr unsigned int AdrOffset = 0x100 + ((Nr - 0) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rgcr[Nr - 0], 16);
		}

		//DMA request generator trigger event type selection Defines the trigger event on the selected DMA 
		//request trigger input 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Generators - 1))
		inline auto gpol() noexcept
		{
			constexpr unsigned int AdrOffset = 0x100 + ((Nr - 0) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Pol>(this->mmio.rgcr[Nr - 0], 17);
		}

		//Number of DMA requests to generate Defines the number of DMA requests generated after a trigger 
		//event, then stop generating. The actual number of generated DMA requests is GNBREQ+1. Note: This 
		//field can only be written when GE bit is reset. 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Generators - 1))
		inline auto gnbreq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x100 + ((Nr - 0) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 5>(this->mmio.rgcr[Nr - 0], 19);
		}

		//Trigger event overrun flag. The flag is set when a trigger event occurs on DMA request generator 
		//channel x, while the DMA request generator counter value is lower than GNBREQ. 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Generators - 1))
		inline auto of() noexcept
		{
			constexpr unsigned int AdrOffset = 0x140;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rgsr, 0 + 1 * (Nr - 0));
		}

		//Trigger event clear flag. The flag is cleared by writing 1 to the corresponding COFx bit. 
		template<int Nr> requires (Nr >= 0 && Nr <= (0 + Generators - 1))
		inline auto cof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x144;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.rgcfr, 0 + 1 * (Nr - 0));
		}

	};

} // mycel::mmio
