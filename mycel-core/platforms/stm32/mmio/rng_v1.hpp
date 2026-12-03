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


namespace mycel::mmio::rng_v1
{
	//Random number generator 
	class Rng
	{
		Rng() = delete;
		~Rng() = delete;
		Rng(Rng const&) = delete;
		void operator=(Rng const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t cr;
			volatile uint32_t sr;
			volatile const uint32_t dr;
		} mmio;


		// REGISTERS:

		//control register 
		inline auto cr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr);
		}


		//data register 
		inline auto dr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.dr);
		}


		// ENUMS:


		// FIELDS & FLAGS:

		//Random number generator enable 
		inline auto rngen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 2);
		}

		//Interrupt enable 
		inline auto ie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 3);
		}

		//Clock error detection 
		inline auto ced() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 5);
		}

		//Data ready 
		inline auto drdy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 0);
		}

		//Clock error current status 
		inline auto cecs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 1);
		}

		//Seed error current status 
		inline auto secs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 2);
		}

		//Clock error interrupt status 
		inline auto ceis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 5);
		}

		//Seed error interrupt status 
		inline auto seis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 6);
		}

	};

} // mycel::mmio
