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


namespace mycel::mmio::gpio_v2
{
	//General-purpose I/Os 
	class Gpio
	{
		Gpio() = delete;
		~Gpio() = delete;
		Gpio(Gpio const&) = delete;
		void operator=(Gpio const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t moder;
			volatile uint32_t otyper;
			volatile uint32_t ospeedr;
			volatile uint32_t pupdr;
			volatile const uint32_t idr;
			volatile uint32_t odr;
			volatile uint32_t bsrr;
			volatile uint32_t lckr;
			volatile uint32_t afr[2];
			volatile uint32_t brr;
		} mmio;


		// REGISTERS:

		//GPIO port mode register 
		inline auto moder() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.moder);
		}


		//GPIO port output type register 
		inline auto otyper() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.otyper);
		}


		//GPIO port output speed register 
		inline auto ospeedr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ospeedr);
		}


		//GPIO port pull-up/pull-down register 
		inline auto pupdr() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pupdr);
		}


		//GPIO port input data register 
		inline auto idr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.idr);
		}


		//GPIO port output data register 
		inline auto odr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.odr);
		}


		//GPIO port bit set/reset register 
		inline auto bsrr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bsrr);
		}


		//GPIO port configuration lock register 
		inline auto lckr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.lckr);
		}


		//GPIO alternate function registers. The register described in the datasheet as AFRL is index 0 in 
		//this array, and AFRH is index 1. Note that when operating on AFRH, you need to subtract 8 from any 
		//operations on the field array it contains -- the alternate function for pin 9 is at index 1, for 
		//instance. 
		template<int Nr> requires (Nr >= 0 && Nr <= 1)
		inline auto afr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20 + ((Nr - 0) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.afr[Nr - 0]);
		}


		//GPIO port bit reset register 
		inline auto brr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.brr);
		}


		// ENUMS:

		enum class Mode : uint8_t
		{
			Input = 0x0, 	// Input mode (reset state)
			Output = 0x1, 	// General purpose output mode
			Alternate = 0x2, 	// Alternate function mode
			Analog = 0x3 	// Analog mode
		};

		enum class Outputtype : bool
		{
			PushPull = false, 	// Output push-pull (reset state)
			OpenDrain = true 	// Output open-drain
		};

		enum class Speed : uint8_t
		{
			Low = 0x0, 	// Low speed
			Medium = 0x1, 	// Medium speed
			High = 0x2, 	// High speed
			VeryHigh = 0x3 	// Very high speed
		};

		enum class Pull : uint8_t
		{
			Floating = 0x0, 	// No pull-up, pull-down
			PullUp = 0x1, 	// Pull-up
			PullDown = 0x2 	// Pull-down
		};


		// FIELDS & FLAGS:

		//Port x configuration bits (y = 0..15) 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto mode() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Mode>(this->mmio.moder, 0 + 2 * (Nr - 0));
		}

		//Port x configuration bits (y = 0..15) 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto ot() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Outputtype>(this->mmio.otyper, 0 + 1 * (Nr - 0));
		}

		//Port x configuration bits (y = 0..15) 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto ospeed() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Speed>(this->mmio.ospeedr, 0 + 2 * (Nr - 0));
		}

		//Port x configuration bits (y = 0..15) 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto pupd() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Pull>(this->mmio.pupdr, 0 + 2 * (Nr - 0));
		}

		//Port input data (y = 0..15) 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto id() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.idr, 0 + 1 * (Nr - 0));
		}

		//Port output data (y = 0..15) 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto od() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.odr, 0 + 1 * (Nr - 0));
		}

		//Port x set bit y (y= 0..15) 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto bs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.bsrr, 0 + 1 * (Nr - 0));
		}

		//Port x set bit y (y= 0..15) 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto br() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.bsrr, 16 + 1 * (Nr - 0));
		}

		//Port configuration locked 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto lck() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.lckr, 0 + 1 * (Nr - 0));
		}

		//Port configuration lock key active 
		inline auto lckk() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.lckr, 16);
		}

		//Alternate function selection for one of the pins controlled by this register. 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto afsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20 + (((Nr - 0) / 8) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.afr[(Nr - 0) / 8], 0 + 4 * ((Nr - 0) % 8));
		}

	};

} // mycel::mmio
