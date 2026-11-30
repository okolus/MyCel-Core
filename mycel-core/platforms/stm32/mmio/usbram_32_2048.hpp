#pragma once

#include <cstdint>
#include "mmio.hpp"


namespace mycel::mmio::usbram_32_2048
{
	//USB Endpoint memory 
	class Usbram
	{
		Usbram() = delete;
		~Usbram() = delete;
		Usbram(Usbram const&) = delete;
		void operator=(Usbram const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t mem[512];
		} mmio;


		// REGISTERS:

		//USB Endpoint memory 
		template<int Nr> requires (Nr >= 0 && Nr <= 511)
		inline auto mem() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 0) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.mem[Nr - 0]);
		}


		// ENUMS:


		// FIELDS & FLAGS:

	};

} // mycel::mmio
