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


namespace mycel::mmio::flash_g0x1
{
	//Flash 
	class Flash
	{
		Flash() = delete;
		~Flash() = delete;
		Flash(Flash const&) = delete;
		void operator=(Flash const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t acr;
		private:
			[[maybe_unused]] const uint8_t reserved0x4to0x7[4];
		public:
			volatile uint32_t keyr;
			volatile uint32_t optkeyr;
			volatile uint32_t sr;
			volatile uint32_t cr;
			volatile uint32_t eccr[2];
			volatile uint32_t optr;
			volatile uint16_t pcrop_asr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x26to0x27[2];
		public:
			volatile uint32_t pcrop_aer_1;
			volatile uint32_t wrp_ar_1;
			volatile uint32_t wrp_br_1;
			volatile uint16_t pcrop_bsr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x36to0x37[2];
		public:
			volatile uint16_t pcrop_ber_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x3Ato0x43[10];
		public:
			volatile uint16_t pcrop_asr_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x46to0x47[2];
		public:
			volatile uint16_t pcrop_aer_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Ato0x4B[2];
		public:
			volatile uint32_t wrp_ar_2;
			volatile uint32_t wrp_br_2;
			volatile uint16_t pcrop_bsr_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x56to0x57[2];
		public:
			volatile uint16_t pcrop_ber_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x5Ato0x7F[38];
		public:
			volatile uint32_t secr;
		} mmio;


		// REGISTERS:

		//Access control register 
		inline auto acr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.acr);
		}


		//Flash key register 
		inline auto keyr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return WriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.keyr);
		}


		//Option byte key register 
		inline auto optkeyr() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return WriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optkeyr);
		}


		//Status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr);
		}


		//Flash control register 
		inline auto cr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr);
		}


		//Flash ECC register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto eccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.eccr[Nr - 1]);
		}


		//Flash option register 
		inline auto optr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr);
		}


		//Flash PCROP zone A Start address register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto pcrop_asr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24 + ((Nr - 1) * 32);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.pcrop_asr_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.pcrop_asr_2);
			}
		}


		//Flash PCROP zone A End address register 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto pcrop_aer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28 + ((Nr - 1) * 0);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pcrop_aer_1);
			}
		}


		//Flash WRP area A address register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto wrp_ar() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C + ((Nr - 1) * 32);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.wrp_ar_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.wrp_ar_2);
			}
		}


		//Flash WRP area B address register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto wrp_br() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30 + ((Nr - 1) * 32);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.wrp_br_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.wrp_br_2);
			}
		}


		//Flash PCROP zone B Start address register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto pcrop_bsr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34 + ((Nr - 1) * 32);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.pcrop_bsr_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.pcrop_bsr_2);
			}
		}


		//Flash PCROP zone B End address register 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto pcrop_ber() noexcept
		{
			constexpr unsigned int AdrOffset = 0x38 + ((Nr - 1) * 32);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.pcrop_ber_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.pcrop_ber_2);
			}
		}


		//Flash PCROP zone A End address register 
		template<int Nr = 2> requires (Nr >= 2 && Nr <= 2)
		inline auto pcrop_aer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48 + ((Nr - 2) * 0);
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.pcrop_aer_2);
			}
		}


		//Flash Security register 
		inline auto secr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.secr);
		}


		// ENUMS:

		enum class Latency : uint8_t
		{
			WS0 = 0x0, 	// Zero wait states
			WS1 = 0x1, 	// One wait state
			WS2 = 0x2 	// Two wait states
		};

		enum class Rdp : uint8_t
		{
			LEVEL_0 = 0xAA, 	// Read protection not active
			LEVEL_1 = 0xBB, 	// Memories read protection active
			LEVEL_2 = 0xCC 	// Chip read protection active
		};

		enum class Borf_lev : uint8_t
		{
			FALLING_0 = 0x0, 	// BOR falling level 1 with threshold around 2.0V
			FALLING_1 = 0x1, 	// BOR falling level 2 with threshold around 2.2V
			FALLING_2 = 0x2, 	// BOR falling level 3 with threshold around 2.5V
			FALLING_3 = 0x3 	// BOR falling level 4 with threshold around 2.8V
		};

		enum class Borr_lev : uint8_t
		{
			RISING_0 = 0x0, 	// BOR rising level 1 with threshold around 2.1V
			RISING_1 = 0x1, 	// BOR rising level 2 with threshold around 2.3V
			RISING_2 = 0x2, 	// BOR rising level 3 with threshold around 2.6V
			RISING_3 = 0x3 	// BOR rising level 4 with threshold around 2.9V
		};

		enum class Nrst_mode : uint8_t
		{
			INPUT_ONLY = 0x1, 	// Reset pin is in reset input mode only
			GPIO = 0x2, 	// Reset pin is in GPIO mode only
			INPUT_OUTPUT = 0x3 	// Reset pin is in reset input and output mode
		};


		// FIELDS & FLAGS:

		//Latency 
		inline auto latency() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3, Latency>(this->mmio.acr, 0);
		}

		//Prefetch enable 
		inline auto prften() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.acr, 8);
		}

		//Instruction cache enable 
		inline auto icen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.acr, 9);
		}

		//Instruction cache reset 
		inline auto icrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.acr, 11);
		}

		//Flash User area empty 
		inline auto empty() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.acr, 16);
		}

		//Debug access software enable 
		inline auto dbg_swen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.acr, 18);
		}

		//End of operation 
		inline auto eop() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 0);
		}

		//Operation error 
		inline auto operr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 1);
		}

		//Programming error 
		inline auto progerr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 3);
		}

		//Write protected error 
		inline auto wrperr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 4);
		}

		//Programming alignment error 
		inline auto pgaerr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 5);
		}

		//Size error 
		inline auto sizerr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 6);
		}

		//Programming sequence error 
		inline auto pgserr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 7);
		}

		//Fast programming data miss error 
		inline auto miserr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 8);
		}

		//Fast programming error 
		inline auto fasterr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 9);
		}

		//PCROP read error 
		inline auto rderr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 14);
		}

		//Option and Engineering bits loading validity error 
		inline auto optverr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.sr, 15);
		}

		//Busy 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bsy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 16 + 1 * (Nr - 1));
		}

		//Programming or erase configuration busy. 
		inline auto cfgbsy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 18);
		}

		//Programming 
		inline auto pg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 0);
		}

		//Page erase 
		inline auto per() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 1);
		}

		//Mass erase 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto mer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 2 + 13 * (Nr - 1));
		}

		//Page number 
		inline auto pnb() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.cr, 3);
		}

		//Bank number 
		inline auto bker() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 13);
		}

		//Start 
		inline auto strt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 16);
		}

		//Options modification start 
		inline auto optstrt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 17);
		}

		//Fast programming 
		inline auto fstpg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 18);
		}

		//End of operation interrupt enable 
		inline auto eopie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 24);
		}

		//Error interrupt enable 
		inline auto errie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 25);
		}

		//PCROP read error interrupt enable 
		inline auto rderrie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 26);
		}

		//Force the option byte loading 
		inline auto obl_launch() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 27);
		}

		//Securable memory area protection enable 
		inline auto sec_prot() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 28);
		}

		//Options Lock 
		inline auto optlock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 30);
		}

		//FLASH_CR Lock 
		inline auto lock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 31);
		}

		//ECC fail address 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto addr_ecc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.eccr[Nr - 1], 0);
		}

		//ECC fail for Corrected ECC Error or Double ECC Error in info block 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto sysf_ecc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.eccr[Nr - 1], 20);
		}

		//ECC correction interrupt enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto eccie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.eccr[Nr - 1], 24);
		}

		//ECC correction 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto eccc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.eccr[Nr - 1], 30);
		}

		//ECC detection 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto eccd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.eccr[Nr - 1], 31);
		}

		//Read protection level 
		inline auto rdp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8, Rdp>(this->mmio.optr, 0);
		}

		//BOR reset Level 
		inline auto boren() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 8);
		}

		//These bits contain the VDD supply level threshold that activates the reset 
		inline auto borf_lev() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Borf_lev>(this->mmio.optr, 9);
		}

		//These bits contain the VDD supply level threshold that releases the reset. 
		inline auto borr_lev() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Borr_lev>(this->mmio.optr, 11);
		}

		//nRST_STOP 
		inline auto nrst_stop() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 13);
		}

		//nRST_STDBY 
		inline auto nrst_stdby() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 14);
		}

		//nRSTS_HDW 
		inline auto nrsts_hdw() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 15);
		}

		//Independent watchdog selection 
		inline auto idwg_sw() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 16);
		}

		//Independent watchdog counter freeze in Stop mode 
		inline auto iwdg_stop() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 17);
		}

		//Independent watchdog counter freeze in Standby mode 
		inline auto iwdg_stdby() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 18);
		}

		//Window watchdog selection 
		inline auto wwdg_sw() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 19);
		}

		//Bank swap configuration 
		inline auto nswap_bank() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 20);
		}

		//Dual bank operation 
		inline auto dual_bank() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 21);
		}

		//SRAM parity check control 
		inline auto ram_parity_check() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 22);
		}

		//nBOOT_SEL 
		inline auto nboot_sel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 24);
		}

		//Boot configuration 
		inline auto nboot1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 25);
		}

		//nBOOT0 option bit 
		inline auto nboot0() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 26);
		}

		//NRST_MODE 
		inline auto nrst_mode() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Nrst_mode>(this->mmio.optr, 27);
		}

		//Internal reset holder enable bit 
		inline auto irhen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.optr, 29);
		}

		//PCROPnA area start offset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto pcropa_strt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24 + ((Nr - 1) * 32);
			if constexpr(Nr == 1)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 9>(this->mmio.pcrop_asr_1, 0);
			}
			if constexpr(Nr == 2)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 9>(this->mmio.pcrop_asr_2, 0);
			}
		}

		//PCROP1A area end offset 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto pcropa_end() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28 + ((Nr - 1) * 0);
			if constexpr(Nr == 1)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 9>(this->mmio.pcrop_aer_1, 0);
			}
		}

		//PCROP area preserved when RDP level decreased 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto pcroprdp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28 + ((Nr - 1) * 0);
			if constexpr(Nr == 1)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pcrop_aer_1, 31);
			}
		}

		//WRP area A start offset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto wrpa_strt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C + ((Nr - 1) * 32);
			if constexpr(Nr == 1)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.wrp_ar_1, 0);
			}
			if constexpr(Nr == 2)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.wrp_ar_2, 0);
			}
		}

		//WRP area A end offset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto wrpa_end() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C + ((Nr - 1) * 32);
			if constexpr(Nr == 1)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.wrp_ar_1, 16);
			}
			if constexpr(Nr == 2)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.wrp_ar_2, 16);
			}
		}

		//WRP area B start offset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto wrpb_strt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30 + ((Nr - 1) * 32);
			if constexpr(Nr == 1)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.wrp_br_1, 0);
			}
			if constexpr(Nr == 2)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.wrp_br_2, 0);
			}
		}

		//WRP area B end offset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto wrpb_end() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30 + ((Nr - 1) * 32);
			if constexpr(Nr == 1)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.wrp_br_1, 16);
			}
			if constexpr(Nr == 2)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.wrp_br_2, 16);
			}
		}

		//PCROPnB area start offset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto pcropb_strt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34 + ((Nr - 1) * 32);
			if constexpr(Nr == 1)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 9>(this->mmio.pcrop_bsr_1, 0);
			}
			if constexpr(Nr == 2)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 9>(this->mmio.pcrop_bsr_2, 0);
			}
		}

		//PCROPnB area end offset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto pcropb_end() noexcept
		{
			constexpr unsigned int AdrOffset = 0x38 + ((Nr - 1) * 32);
			if constexpr(Nr == 1)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 9>(this->mmio.pcrop_ber_1, 0);
			}
			if constexpr(Nr == 2)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 9>(this->mmio.pcrop_ber_2, 0);
			}
		}

		//PCROP2A area end offset 
		template<int Nr = 2> requires (Nr >= 2 && Nr <= 2)
		inline auto pcropa_end() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48 + ((Nr - 2) * 0);
			if constexpr(Nr == 2)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 9>(this->mmio.pcrop_aer_2, 0);
			}
		}

		//Securable memory area size 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto sec_size() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.secr, 0 + 20 * (Nr - 1));
		}

		//used to force boot from user area 
		inline auto boot_lock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.secr, 16);
		}

	};

} // mycel::mmio
