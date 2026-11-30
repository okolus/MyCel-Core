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
