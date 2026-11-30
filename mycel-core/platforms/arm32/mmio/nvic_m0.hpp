#pragma once

#include <cstdint>
#include "mmio.hpp"


namespace mycel::mmio::nvic_m0
{
	//Nested Vectored Interrupt Controller 
	class Nvic
	{
		Nvic() = delete;
		~Nvic() = delete;
		Nvic(Nvic const&) = delete;
		void operator=(Nvic const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t iser;
		private:
			[[maybe_unused]] const uint8_t reserved0x4to0x7F[124];
		public:
			volatile uint32_t icer;
		private:
			[[maybe_unused]] const uint8_t reserved0x84to0xFF[124];
		public:
			volatile uint32_t ispr;
		private:
			[[maybe_unused]] const uint8_t reserved0x104to0x17F[124];
		public:
			volatile uint32_t icpr;
		private:
			[[maybe_unused]] const uint8_t reserved0x184to0x2FF[380];
		public:
			volatile uint32_t ipr[8];
		} mmio;


		// REGISTERS:

		//Interrupt Set-enable Register 
		inline auto iser() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.iser);
		}


		//Interrupt Clear-enable Register 
		inline auto icer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80;
			return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icer);
		}


		//Interrupt Set-pending Register 
		inline auto ispr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x100;
			return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ispr);
		}


		//Interrupt Clear-pending Register 
		inline auto icpr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x180;
			return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icpr);
		}


		//Interrupt Priority Registers 
		template<int Nr> requires (Nr >= 0 && Nr <= 7)
		inline auto ipr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x300 + ((Nr - 0) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ipr[Nr - 0]);
		}


		// ENUMS:

		enum class Priority : uint8_t
		{
			HIGH = 0x0,
			MEDIUM_HIGH = 0x40,
			MEDIUM_LOW = 0x80,
			LOW = 0xC0
		};


		// FIELDS & FLAGS:

		//Interrupt set-enable bits 
		template<int Nr> requires (Nr >= 0 && Nr <= 31)
		inline auto setena() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.iser, 0 + 1 * (Nr - 0));
		}

		//Interrupt clear-enable bits 
		template<int Nr> requires (Nr >= 0 && Nr <= 31)
		inline auto clrena() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icer, 0 + 1 * (Nr - 0));
		}

		//Interrupt set-pending bits 
		template<int Nr> requires (Nr >= 0 && Nr <= 31)
		inline auto setpend() noexcept
		{
			constexpr unsigned int AdrOffset = 0x100;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ispr, 0 + 1 * (Nr - 0));
		}

		//Interrupt clear-pending bits 
		template<int Nr> requires (Nr >= 0 && Nr <= 31)
		inline auto clrpend() noexcept
		{
			constexpr unsigned int AdrOffset = 0x180;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icpr, 0 + 1 * (Nr - 0));
		}

		//Each priority field holds a priority value 
		template<int Nr> requires (Nr >= 0 && Nr <= 31)
		inline auto ip() noexcept
		{
			constexpr unsigned int AdrOffset = 0x300 + (((Nr - 0) / 4) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8, Priority>(this->mmio.ipr[(Nr - 0) / 4], 0 + 8 * ((Nr - 0) % 4));
		}

	};

} // mycel::mmio
