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


namespace mycel::mmio::pwr_g0x1
{
	//Power control 
	class Pwr
	{
		Pwr() = delete;
		~Pwr() = delete;
		Pwr(Pwr const&) = delete;
		void operator=(Pwr const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t cr1;
			volatile uint32_t cr2;
			volatile uint32_t cr3;
			volatile uint32_t cr4;
			volatile const uint32_t sr1;
			volatile const uint32_t sr2;
			volatile uint32_t scr;
		private:
			[[maybe_unused]] const uint8_t reserved0x1Cto0x1F[4];
		public:
			volatile uint32_t pucr_A;
			volatile uint32_t pdcr_A;
			volatile uint32_t pucr_B;
			volatile uint32_t pdcr_B;
			volatile uint32_t pucr_C;
			volatile uint32_t pdcr_C;
			volatile uint32_t pucr_D;
			volatile uint32_t pdcr_D;
			volatile uint32_t pucr_E;
			volatile uint32_t pdcr_E;
			volatile uint32_t pucr_F;
			volatile uint32_t pdcr_F;
		} mmio;


		// REGISTERS:

		//Power control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1);
		}


		//Power control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2);
		}


		//Power control register 3 
		inline auto cr3() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3);
		}


		//Power control register 4 
		inline auto cr4() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr4);
		}


		//Power status register 1 
		inline auto sr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr1);
		}


		//Power status register 2 
		inline auto sr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr2);
		}


		//Power status clear register 
		inline auto scr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.scr);
		}


		//Power Port pull-up control register 
		template<char Nr> requires (Nr >= 'A' && Nr <= 'F')
		inline auto pucr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20 + ((Nr - 'A') * 8);
			if constexpr (Nr == 'A')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_A);
			}
			if constexpr (Nr == 'B')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_B);
			}
			if constexpr (Nr == 'C')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_C);
			}
			if constexpr (Nr == 'D')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_D);
			}
			if constexpr (Nr == 'E')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_E);
			}
			if constexpr (Nr == 'F')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_F);
			}
		}


		//Power Port pull-down control register 
		template<char Nr> requires (Nr >= 'A' && Nr <= 'F')
		inline auto pdcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24 + ((Nr - 'A') * 8);
			if constexpr (Nr == 'A')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_A);
			}
			if constexpr (Nr == 'B')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_B);
			}
			if constexpr (Nr == 'C')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_C);
			}
			if constexpr (Nr == 'D')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_D);
			}
			if constexpr (Nr == 'E')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_E);
			}
			if constexpr (Nr == 'F')
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_F);
			}
		}


		// ENUMS:

		enum class Vos : uint8_t
		{
			Range1 = 0x1,
			Range2 = 0x2
		};

		enum class Pvm_vddio2 : uint8_t
		{
			Disabled = 0x0,
			Enabled = 0x1,
			Bypassed = 0x6
		};


		// FIELDS & FLAGS:

		//Low-power mode selection 
		inline auto lpms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.cr1, 0);
		}

		//Flash memory powered down during Stop mode 
		inline auto fpd_stop() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 3);
		}

		//Flash memory powered down during Low-power run mode 
		inline auto fpd_lprun() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 4);
		}

		//Flash memory powered down during Low-power sleep mode 
		inline auto fpd_lpslp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 5);
		}

		//Disable backup domain write protection 
		inline auto dbp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 8);
		}

		//Voltage scaling range selection 
		inline auto vos() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Vos>(this->mmio.cr1, 9);
		}

		//Low-power run 
		inline auto lpr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 14);
		}

		//Power voltage detector enable 
		inline auto pvde() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 0);
		}

		//Power voltage detector falling threshold selection 
		inline auto pvdft() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.cr2, 1);
		}

		//Power voltage detector rising threshold selection 
		inline auto pvdrt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.cr2, 4);
		}

		//DAC supply voltage monitoring enable 
		inline auto pvmendac() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 7);
		}

		//VDDIO2 supply voltage monitoring 
		inline auto pvm_vddio2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3, Pvm_vddio2>(this->mmio.cr2, 8);
		}

		//Enable Wakeup pin 
		template<int Nr> requires (Nr >= 1 && Nr <= 6)
		inline auto ewup() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 0 + 1 * (Nr - 1));
		}

		//SRAM retention in Standby mode 
		inline auto rrs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 8);
		}

		//Enable the periodical sampling mode for PDR detection 
		inline auto ulpen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 9);
		}

		//Apply pull-up and pull-down configuration 
		inline auto apc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 10);
		}

		//Enable internal wakeup line 
		inline auto eiwul() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 15);
		}

		//Wakeup pin WKUP1 polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 6)
		inline auto wp() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr4, 0 + 1 * (Nr - 1));
		}

		//VBAT battery charging enable 
		inline auto vbe() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr4, 8);
		}

		//VBAT battery charging resistor selection 
		inline auto vbrs() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr4, 9);
		}

		//Wakeup flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 6)
		inline auto wuf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr1, 0 + 1 * (Nr - 1));
		}

		//Standby flag 
		inline auto sbf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr1, 8);
		}

		//Wakeup flag internal 
		inline auto wufi() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr1, 15);
		}

		//Flash ready flag 
		inline auto flash_rdy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr2, 7);
		}

		//Low-power regulator started 
		inline auto reglps() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr2, 8);
		}

		//Low-power regulator flag 
		inline auto reglpf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr2, 9);
		}

		//Voltage scaling flag 
		inline auto vosf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr2, 10);
		}

		//Power voltage detector output 
		inline auto pvdo() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr2, 11);
		}

		//VDDIO2 supply voltage monitoring output flag 
		inline auto pvmovddio2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr2, 13);
		}

		//VDDA monitoring output flag 
		inline auto pvmodac() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr2, 15);
		}

		//Clear Wakeup flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 6)
		inline auto cwuf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.scr, 0 + 1 * (Nr - 1));
		}

		//Clear standby flag 
		inline auto csbf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.scr, 8);
		}

		//Port pull up bit y (y=0..15) 
		template<char RegNr, int FieldNr> requires (RegNr >= 'A' && RegNr <= 'F' && FieldNr >= 0 && FieldNr <= 15)
		inline auto pu() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20 + ((RegNr - 'A') * 8);
			if constexpr(RegNr == 'A')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_A, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'B')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_B, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'C')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_C, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'D')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_D, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'E')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_E, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'F')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pucr_F, 0 + 1 * (FieldNr - 0));
			}
		}

		//Port pull down bit y (y=0..15) 
		template<char RegNr, int FieldNr> requires (RegNr >= 'A' && RegNr <= 'F' && FieldNr >= 0 && FieldNr <= 15)
		inline auto pd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24 + ((RegNr - 'A') * 8);
			if constexpr(RegNr == 'A')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_A, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'B')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_B, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'C')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_C, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'D')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_D, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'E')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_E, 0 + 1 * (FieldNr - 0));
			}
			if constexpr(RegNr == 'F')
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pdcr_F, 0 + 1 * (FieldNr - 0));
			}
		}

	};

} // mycel::mmio
