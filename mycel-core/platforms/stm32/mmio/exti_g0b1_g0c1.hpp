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


namespace mycel::mmio::exti_g0b1_g0c1
{
	//External interrupt/event controller 
	class Exti
	{
		Exti() = delete;
		~Exti() = delete;
		Exti(Exti const&) = delete;
		void operator=(Exti const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t rtsr_1;
			volatile uint32_t ftsr_1;
			volatile uint32_t swier_1;
			volatile uint32_t rpr_1;
			volatile uint32_t fpr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x14to0x27[20];
		public:
			volatile uint32_t rtsr_2;
			volatile uint32_t ftsr_2;
			volatile uint32_t swier_2;
			volatile uint32_t rpr_2;
			volatile uint32_t fpr_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x3Cto0x5F[36];
		public:
			volatile uint32_t exticr[4];
		private:
			[[maybe_unused]] const uint8_t reserved0x70to0x7F[16];
		public:
			volatile uint32_t imr_1;
			volatile uint32_t emr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x88to0x8F[8];
		public:
			volatile uint32_t imr_2;
			volatile uint32_t emr_2;
		} mmio;


		// REGISTERS:

		//Rising Trigger selection register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto rtsr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0 + ((Nr - 1) * 40);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rtsr_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rtsr_2);
			}
		}


		//Falling Trigger selection register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ftsr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4 + ((Nr - 1) * 40);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ftsr_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ftsr_2);
			}
		}


		//Software interrupt event register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto swier() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8 + ((Nr - 1) * 40);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.swier_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.swier_2);
			}
		}


		//Rising pending register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto rpr() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC + ((Nr - 1) * 40);
			if constexpr (Nr == 1)
			{
				return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rpr_1);
			}
			if constexpr (Nr == 2)
			{
				return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rpr_2);
			}
		}


		//Falling pending register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto fpr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10 + ((Nr - 1) * 40);
			if constexpr (Nr == 1)
			{
				return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.fpr_1);
			}
			if constexpr (Nr == 2)
			{
				return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.fpr_2);
			}
		}


		//Configuration register 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto exticr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.exticr[Nr - 1]);
		}


		//Interrupt mask register 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto imr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80 + ((Nr - 1) * 0);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.imr_1);
			}
		}


		//Interrupt mask register 
		template<int Nr = 2> requires (Nr >= 2 && Nr <= 2)
		inline auto imr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x90 + ((Nr - 2) * 0);
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.imr_2);
			}
		}


		//Event mask register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto emr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x84 + ((Nr - 1) * 16);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.emr_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.emr_2);
			}
		}


		// ENUMS:

		enum class Port : uint8_t
		{
			PA = 0x0, 	// Port A
			PB = 0x1, 	// Port B
			PC = 0x2, 	// Port C
			PD = 0x3, 	// Port D
			PE = 0x4, 	// Port E
			PF = 0x5 	// Port F
		};


		// FIELDS & FLAGS:

		//Rising Trigger Selection Bits 0-18 
		template<int Nr> requires (Nr >= 0 && Nr <= 18)
		inline auto rt() noexcept
		{
			constexpr unsigned int RegisterIndex = ((0 + (1 * (Nr - 0))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x0 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rtsr_1, (0 + 1 * (Nr - 0)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rtsr_2, (0 + 1 * (Nr - 0)) % 32);
			}
		}

		//Rising Trigger Selection Bit 20 
		template<int Nr> requires (Nr >= 20 && Nr <= 20)
		inline auto rt() noexcept
		{
			constexpr unsigned int RegisterIndex = ((20 + (1 * (Nr - 20))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x0 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rtsr_1, (20 + 1 * (Nr - 20)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rtsr_2, (20 + 1 * (Nr - 20)) % 32);
			}
		}

		//Rising Trigger Selection Bit 34 
		template<int Nr> requires (Nr >= 34 && Nr <= 34)
		inline auto rt() noexcept
		{
			constexpr unsigned int RegisterIndex = ((34 + (1 * (Nr - 34))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x0 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rtsr_1, (34 + 1 * (Nr - 34)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rtsr_2, (34 + 1 * (Nr - 34)) % 32);
			}
		}

		//Falling Trigger Selection Bits 0-18 
		template<int Nr> requires (Nr >= 0 && Nr <= 18)
		inline auto ft() noexcept
		{
			constexpr unsigned int RegisterIndex = ((0 + (1 * (Nr - 0))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x4 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ftsr_1, (0 + 1 * (Nr - 0)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ftsr_2, (0 + 1 * (Nr - 0)) % 32);
			}
		}

		//Falling Trigger Selection Bit 20 
		template<int Nr> requires (Nr >= 20 && Nr <= 20)
		inline auto ft() noexcept
		{
			constexpr unsigned int RegisterIndex = ((20 + (1 * (Nr - 20))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x4 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ftsr_1, (20 + 1 * (Nr - 20)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ftsr_2, (20 + 1 * (Nr - 20)) % 32);
			}
		}

		//Falling Trigger Selection Bit 34 
		template<int Nr> requires (Nr >= 34 && Nr <= 34)
		inline auto ft() noexcept
		{
			constexpr unsigned int RegisterIndex = ((34 + (1 * (Nr - 34))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x4 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ftsr_1, (34 + 1 * (Nr - 34)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ftsr_2, (34 + 1 * (Nr - 34)) % 32);
			}
		}

		//Software interrupt event Bits 0-18 
		template<int Nr> requires (Nr >= 0 && Nr <= 18)
		inline auto swi() noexcept
		{
			constexpr unsigned int RegisterIndex = ((0 + (1 * (Nr - 0))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x8 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.swier_1, (0 + 1 * (Nr - 0)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.swier_2, (0 + 1 * (Nr - 0)) % 32);
			}
		}

		//Software interrupt event Bit 20 
		template<int Nr> requires (Nr >= 20 && Nr <= 20)
		inline auto swi() noexcept
		{
			constexpr unsigned int RegisterIndex = ((20 + (1 * (Nr - 20))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x8 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.swier_1, (20 + 1 * (Nr - 20)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.swier_2, (20 + 1 * (Nr - 20)) % 32);
			}
		}

		//Software interrupt event Bit 34 
		template<int Nr> requires (Nr >= 34 && Nr <= 34)
		inline auto swi() noexcept
		{
			constexpr unsigned int RegisterIndex = ((34 + (1 * (Nr - 34))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x8 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.swier_1, (34 + 1 * (Nr - 34)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.swier_2, (34 + 1 * (Nr - 34)) % 32);
			}
		}

		//Rising pending Bits 0-18 
		template<int Nr> requires (Nr >= 0 && Nr <= 18)
		inline auto rpif() noexcept
		{
			constexpr unsigned int RegisterIndex = ((0 + (1 * (Nr - 0))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0xC + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.rpr_1, (0 + 1 * (Nr - 0)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.rpr_2, (0 + 1 * (Nr - 0)) % 32);
			}
		}

		//Rising pending Bit 20 
		template<int Nr> requires (Nr >= 20 && Nr <= 20)
		inline auto rpif() noexcept
		{
			constexpr unsigned int RegisterIndex = ((20 + (1 * (Nr - 20))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0xC + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.rpr_1, (20 + 1 * (Nr - 20)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.rpr_2, (20 + 1 * (Nr - 20)) % 32);
			}
		}

		//Rising pending Bit 34 
		template<int Nr> requires (Nr >= 34 && Nr <= 34)
		inline auto rpif() noexcept
		{
			constexpr unsigned int RegisterIndex = ((34 + (1 * (Nr - 34))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0xC + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.rpr_1, (34 + 1 * (Nr - 34)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.rpr_2, (34 + 1 * (Nr - 34)) % 32);
			}
		}

		//Falling pending Bits 0-18 
		template<int Nr> requires (Nr >= 0 && Nr <= 18)
		inline auto fpif() noexcept
		{
			constexpr unsigned int RegisterIndex = ((0 + (1 * (Nr - 0))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x10 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.fpr_1, (0 + 1 * (Nr - 0)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.fpr_2, (0 + 1 * (Nr - 0)) % 32);
			}
		}

		//Falling pending Bit 20 
		template<int Nr> requires (Nr >= 20 && Nr <= 20)
		inline auto fpif() noexcept
		{
			constexpr unsigned int RegisterIndex = ((20 + (1 * (Nr - 20))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x10 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.fpr_1, (20 + 1 * (Nr - 20)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.fpr_2, (20 + 1 * (Nr - 20)) % 32);
			}
		}

		//Falling pending Bit 34 
		template<int Nr> requires (Nr >= 34 && Nr <= 34)
		inline auto fpif() noexcept
		{
			constexpr unsigned int RegisterIndex = ((34 + (1 * (Nr - 34))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x10 + ((RegisterIndex - 1) * 40);
			if constexpr(RegisterIndex == 1)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.fpr_1, (34 + 1 * (Nr - 34)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.fpr_2, (34 + 1 * (Nr - 34)) % 32);
			}
		}

		//EXTI configuration bits 
		template<int Nr> requires (Nr >= 0 && Nr <= 15)
		inline auto exti() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60 + (((Nr - 0) / 4) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8, Port>(this->mmio.exticr[(Nr - 0) / 4], 0 + 8 * ((Nr - 0) % 4));
		}

		//Software interrupt mask Bits 0-31 
		template<int Nr> requires (Nr >= 0 && Nr <= 31)
		inline auto im() noexcept
		{
			constexpr unsigned int RegisterIndex = ((0 + (1 * (Nr - 0))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x80 + ((RegisterIndex - 1) * 0);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.imr_1, (0 + 1 * (Nr - 0)) % 32);
			}
		}

		//Software interrupt mask Bits 32-36 
		template<int Nr> requires (Nr >= 32 && Nr <= 36)
		inline auto im() noexcept
		{
			constexpr unsigned int RegisterIndex = ((0 + (1 * (Nr - 32))) / 32) + 2;
			constexpr unsigned int AdrOffset = 0x90 + ((RegisterIndex - 2) * 0);
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.imr_2, (0 + 1 * (Nr - 32)) % 32);
			}
		}

		//Software event mask Bits 0-36 
		template<int Nr> requires (Nr >= 0 && Nr <= 36)
		inline auto em() noexcept
		{
			constexpr unsigned int RegisterIndex = ((0 + (1 * (Nr - 0))) / 32) + 1;
			constexpr unsigned int AdrOffset = 0x84 + ((RegisterIndex - 1) * 16);
			if constexpr(RegisterIndex == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.emr_1, (0 + 1 * (Nr - 0)) % 32);
			}
			if constexpr(RegisterIndex == 2)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.emr_2, (0 + 1 * (Nr - 0)) % 32);
			}
		}

	};

} // mycel::mmio
