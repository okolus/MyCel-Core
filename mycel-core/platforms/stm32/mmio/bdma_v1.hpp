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


namespace mycel::mmio::bdma_v1
{
	//Channel cluster: CCR?, CNDTR?, CPAR?, and CMAR? registers 
	class Ch
	{
		Ch() = delete;
		~Ch() = delete;
		Ch(Ch const&) = delete;
		void operator=(Ch const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t cr;
			volatile uint32_t ndtr;
			volatile uint32_t par;
			volatile uint32_t mar;
		} mmio;


		// REGISTERS:

		//DMA channel configuration register (DMA_CCR) 
		inline auto cr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr);
		}


		//DMA channel number of data register 
		inline auto ndtr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ndtr);
		}


		//DMA channel peripheral address register 
		inline auto par() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.par);
		}


		//DMA channel memory address register 
		inline auto mar() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.mar);
		}


		// ENUMS:

		enum class Dir : bool
		{
			FromPeripheral = false, 	// Read from peripheral
			FromMemory = true 	// Read from memory
		};

		enum class Size : uint8_t
		{
			Bits8 = 0x0, 	// 8-bit size
			Bits16 = 0x1, 	// 16-bit size
			Bits32 = 0x2 	// 32-bit size
		};

		enum class Prio : uint8_t
		{
			Low = 0x0, 	// Low priority
			Medium = 0x1, 	// Medium priority
			High = 0x2, 	// High priority
			VeryHigh = 0x3 	// Very high priority
		};


		// FIELDS & FLAGS:

		//Channel enable 
		inline auto en() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 0);
		}

		//Transfer complete interrupt enable 
		inline auto tcie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 1);
		}

		//Half Transfer interrupt enable 
		inline auto htie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 2);
		}

		//Transfer error interrupt enable 
		inline auto teie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 3);
		}

		//Data transfer direction 
		inline auto dir() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Dir>(this->mmio.cr, 4);
		}

		//Circular mode enabled 
		inline auto circ() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 5);
		}

		//Peripheral increment mode enabled 
		inline auto pinc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 6);
		}

		//Memory increment mode enabled 
		inline auto minc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 7);
		}

		//Peripheral size 
		inline auto psize() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Size>(this->mmio.cr, 8);
		}

		//Memory size 
		inline auto msize() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Size>(this->mmio.cr, 10);
		}

		//Channel Priority level 
		inline auto pl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Prio>(this->mmio.cr, 12);
		}

		//Memory to memory mode enabled 
		inline auto mem2mem() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 14);
		}

		//Number of data to transfer 
		inline auto ndt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.ndtr, 0);
		}

	};

	//DMA controller 
	template<uint8_t Channels>
	requires(Channels >= 1 && Channels <= 8)
	class Dma
	{
		Dma() = delete;
		//~Dma() = delete;
		//Dma(Dma const&) = delete;
		void operator=(Dma const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile const uint32_t isr;
			volatile uint32_t ifcr;
			Ch ch_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x18to0x1B[4];
		public:
			Ch ch_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Cto0x2F[4];
		public:
			Ch ch_3;
		private:
			[[maybe_unused]] const uint8_t reserved0x40to0x43[4];
		public:
			Ch ch_4;
		private:
			[[maybe_unused]] const uint8_t reserved0x54to0x57[4];
		public:
			Ch ch_5;
		private:
			[[maybe_unused]] const uint8_t reserved0x68to0x6B[4];
		public:
			Ch ch_6;
		private:
			[[maybe_unused]] const uint8_t reserved0x7Cto0x7F[4];
		public:
			Ch ch_7;
		private:
			[[maybe_unused]] const uint8_t reserved0x90to0x93[4];
		public:
			Ch ch_8;
		} mmio;


		// REGISTERS:

		//DMA interrupt status register (DMA_ISR) 
		inline auto isr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr);
		}


		//DMA interrupt flag clear register (DMA_IFCR) 
		inline auto ifcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ifcr);
		}


		//Channel cluster: CCR?, CNDTR?, CPAR?, and CMAR? registers 
		template<int Nr> requires (Nr >= 1 && Nr <= (1 + Channels - 1))
		inline Ch& ch() noexcept
		{
			static_assert(sizeof(Ch) == 16);
			if constexpr (Nr == 1)
			{
			return (this->mmio.ch_1);
			}
			if constexpr (Nr == 2)
			{
			return (this->mmio.ch_2);
			}
			if constexpr (Nr == 3)
			{
			return (this->mmio.ch_3);
			}
			if constexpr (Nr == 4)
			{
			return (this->mmio.ch_4);
			}
			if constexpr (Nr == 5)
			{
			return (this->mmio.ch_5);
			}
			if constexpr (Nr == 6)
			{
			return (this->mmio.ch_6);
			}
			if constexpr (Nr == 7)
			{
			return (this->mmio.ch_7);
			}
			if constexpr (Nr == 8)
			{
			return (this->mmio.ch_8);
			}
		}


		// ENUMS:


		// FIELDS & FLAGS:

		//Channel 1 Global interrupt flag 
		template<int Nr> requires (Nr >= 1 && Nr <= (1 + Channels - 1))
		inline auto gif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 0 + 4 * (Nr - 1));
		}

		//Channel 1 Transfer Complete flag 
		template<int Nr> requires (Nr >= 1 && Nr <= (1 + Channels - 1))
		inline auto tcif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 1 + 4 * (Nr - 1));
		}

		//Channel 1 Half Transfer Complete flag 
		template<int Nr> requires (Nr >= 1 && Nr <= (1 + Channels - 1))
		inline auto htif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 2 + 4 * (Nr - 1));
		}

		//Channel 1 Transfer Error flag 
		template<int Nr> requires (Nr >= 1 && Nr <= (1 + Channels - 1))
		inline auto teif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 3 + 4 * (Nr - 1));
		}

		//Channel 1 Global interrupt flag 
		template<int Nr> requires (Nr >= 1 && Nr <= (1 + Channels - 1))
		inline auto cgif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ifcr, 0 + 4 * (Nr - 1));
		}

		//Channel 1 Transfer Complete flag 
		template<int Nr> requires (Nr >= 1 && Nr <= (1 + Channels - 1))
		inline auto ctcif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ifcr, 1 + 4 * (Nr - 1));
		}

		//Channel 1 Half Transfer Complete flag 
		template<int Nr> requires (Nr >= 1 && Nr <= (1 + Channels - 1))
		inline auto chtif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ifcr, 2 + 4 * (Nr - 1));
		}

		//Channel 1 Transfer Error flag 
		template<int Nr> requires (Nr >= 1 && Nr <= (1 + Channels - 1))
		inline auto cteif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ifcr, 3 + 4 * (Nr - 1));
		}

	};

} // mycel::mmio
