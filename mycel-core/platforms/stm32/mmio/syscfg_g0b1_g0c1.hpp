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


namespace mycel::mmio::syscfg_g0b1_g0c1
{
	//System configuration controller 
	class Syscfg
	{
		Syscfg() = delete;
		~Syscfg() = delete;
		Syscfg(Syscfg const&) = delete;
		void operator=(Syscfg const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t cfgr1;
		private:
			[[maybe_unused]] const uint8_t reserved0x4to0x17[20];
		public:
			volatile uint32_t cfgr2;
		private:
			[[maybe_unused]] const uint8_t reserved0x1Cto0x7F[100];
		public:
			volatile const uint32_t itline_0;
			volatile const uint32_t itline_1;
			volatile const uint32_t itline_2;
			volatile const uint32_t itline_3;
			volatile const uint32_t itline_4;
			volatile const uint32_t itline_5;
			volatile const uint32_t itline_6;
			volatile const uint32_t itline_7;
			volatile const uint32_t itline_8;
			volatile const uint32_t itline_9;
			volatile const uint32_t itline_10;
			volatile const uint32_t itline_11;
			volatile const uint32_t itline_12;
			volatile const uint32_t itline_13;
			volatile const uint32_t itline_14;
			volatile const uint32_t itline_15;
			volatile const uint32_t itline_16;
			volatile const uint32_t itline_17;
			volatile const uint32_t itline_18;
			volatile const uint32_t itline_19;
			volatile const uint32_t itline_20;
			volatile const uint32_t itline_21;
			volatile const uint32_t itline_22;
			volatile const uint32_t itline_23;
			volatile const uint32_t itline_24;
			volatile const uint32_t itline_25;
			volatile const uint32_t itline_26;
			volatile const uint32_t itline_27;
			volatile const uint32_t itline_28;
			volatile const uint32_t itline_29;
			volatile const uint32_t itline_30;
			volatile const uint32_t itline_31;
		} mmio;


		// REGISTERS:

		//configuration register 1 
		inline auto cfgr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1);
		}


		//configuration register 1 
		inline auto cfgr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2);
		}


		//interrupt line 0 status register 
		template<int Nr = 0> requires (Nr >= 0 && Nr <= 0)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80 + ((Nr - 0) * 0);
			if constexpr (Nr == 0)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_0);
			}
		}


		//interrupt line 1 status register 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0x84 + ((Nr - 1) * 0);
			if constexpr (Nr == 1)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_1);
			}
		}


		//interrupt line 2 status register 
		template<int Nr = 2> requires (Nr >= 2 && Nr <= 2)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0x88 + ((Nr - 2) * 0);
			if constexpr (Nr == 2)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_2);
			}
		}


		//interrupt line 3 status register 
		template<int Nr = 3> requires (Nr >= 3 && Nr <= 3)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8C + ((Nr - 3) * 0);
			if constexpr (Nr == 3)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_3);
			}
		}


		//interrupt line 4 status register 
		template<int Nr = 4> requires (Nr >= 4 && Nr <= 4)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0x90 + ((Nr - 4) * 0);
			if constexpr (Nr == 4)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_4);
			}
		}


		//interrupt line 5 status register 
		template<int Nr = 5> requires (Nr >= 5 && Nr <= 5)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0x94 + ((Nr - 5) * 0);
			if constexpr (Nr == 5)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_5);
			}
		}


		//interrupt line 6 status register 
		template<int Nr = 6> requires (Nr >= 6 && Nr <= 6)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0x98 + ((Nr - 6) * 0);
			if constexpr (Nr == 6)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_6);
			}
		}


		//interrupt line 7 status register 
		template<int Nr = 7> requires (Nr >= 7 && Nr <= 7)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0x9C + ((Nr - 7) * 0);
			if constexpr (Nr == 7)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_7);
			}
		}


		//interrupt line 8 status register 
		template<int Nr = 8> requires (Nr >= 8 && Nr <= 8)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xA0 + ((Nr - 8) * 0);
			if constexpr (Nr == 8)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_8);
			}
		}


		//interrupt line 9 status register 
		template<int Nr = 9> requires (Nr >= 9 && Nr <= 9)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xA4 + ((Nr - 9) * 0);
			if constexpr (Nr == 9)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_9);
			}
		}


		//interrupt line 10 status register 
		template<int Nr = 10> requires (Nr >= 10 && Nr <= 10)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xA8 + ((Nr - 10) * 0);
			if constexpr (Nr == 10)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_10);
			}
		}


		//interrupt line 11 status register 
		template<int Nr = 11> requires (Nr >= 11 && Nr <= 11)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xAC + ((Nr - 11) * 0);
			if constexpr (Nr == 11)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_11);
			}
		}


		//interrupt line 12 status register 
		template<int Nr = 12> requires (Nr >= 12 && Nr <= 12)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB0 + ((Nr - 12) * 0);
			if constexpr (Nr == 12)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_12);
			}
		}


		//interrupt line 13 status register 
		template<int Nr = 13> requires (Nr >= 13 && Nr <= 13)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB4 + ((Nr - 13) * 0);
			if constexpr (Nr == 13)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_13);
			}
		}


		//interrupt line 14 status register 
		template<int Nr = 14> requires (Nr >= 14 && Nr <= 14)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB8 + ((Nr - 14) * 0);
			if constexpr (Nr == 14)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_14);
			}
		}


		//interrupt line 15 status register 
		template<int Nr = 15> requires (Nr >= 15 && Nr <= 15)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xBC + ((Nr - 15) * 0);
			if constexpr (Nr == 15)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_15);
			}
		}


		//interrupt line 16 status register 
		template<int Nr = 16> requires (Nr >= 16 && Nr <= 16)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC0 + ((Nr - 16) * 0);
			if constexpr (Nr == 16)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_16);
			}
		}


		//interrupt line 17 status register 
		template<int Nr = 17> requires (Nr >= 17 && Nr <= 17)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC4 + ((Nr - 17) * 0);
			if constexpr (Nr == 17)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_17);
			}
		}


		//interrupt line 18 status register 
		template<int Nr = 18> requires (Nr >= 18 && Nr <= 18)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC8 + ((Nr - 18) * 0);
			if constexpr (Nr == 18)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_18);
			}
		}


		//interrupt line 19 status register 
		template<int Nr = 19> requires (Nr >= 19 && Nr <= 19)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xCC + ((Nr - 19) * 0);
			if constexpr (Nr == 19)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_19);
			}
		}


		//interrupt line 20 status register 
		template<int Nr = 20> requires (Nr >= 20 && Nr <= 20)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xD0 + ((Nr - 20) * 0);
			if constexpr (Nr == 20)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_20);
			}
		}


		//interrupt line 21 status register 
		template<int Nr = 21> requires (Nr >= 21 && Nr <= 21)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xD4 + ((Nr - 21) * 0);
			if constexpr (Nr == 21)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_21);
			}
		}


		//interrupt line 22 status register 
		template<int Nr = 22> requires (Nr >= 22 && Nr <= 22)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xD8 + ((Nr - 22) * 0);
			if constexpr (Nr == 22)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_22);
			}
		}


		//interrupt line 23 status register 
		template<int Nr = 23> requires (Nr >= 23 && Nr <= 23)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xDC + ((Nr - 23) * 0);
			if constexpr (Nr == 23)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_23);
			}
		}


		//interrupt line 24 status register 
		template<int Nr = 24> requires (Nr >= 24 && Nr <= 24)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xE0 + ((Nr - 24) * 0);
			if constexpr (Nr == 24)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_24);
			}
		}


		//interrupt line 25 status register 
		template<int Nr = 25> requires (Nr >= 25 && Nr <= 25)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xE4 + ((Nr - 25) * 0);
			if constexpr (Nr == 25)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_25);
			}
		}


		//interrupt line 26 status register 
		template<int Nr = 26> requires (Nr >= 26 && Nr <= 26)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xE8 + ((Nr - 26) * 0);
			if constexpr (Nr == 26)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_26);
			}
		}


		//interrupt line 27 status register 
		template<int Nr = 27> requires (Nr >= 27 && Nr <= 27)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xEC + ((Nr - 27) * 0);
			if constexpr (Nr == 27)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_27);
			}
		}


		//interrupt line 28 status register 
		template<int Nr = 28> requires (Nr >= 28 && Nr <= 28)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xF0 + ((Nr - 28) * 0);
			if constexpr (Nr == 28)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_28);
			}
		}


		//interrupt line 29 status register 
		template<int Nr = 29> requires (Nr >= 29 && Nr <= 29)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xF4 + ((Nr - 29) * 0);
			if constexpr (Nr == 29)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_29);
			}
		}


		//interrupt line 30 status register 
		template<int Nr = 30> requires (Nr >= 30 && Nr <= 30)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xF8 + ((Nr - 30) * 0);
			if constexpr (Nr == 30)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_30);
			}
		}


		//interrupt line 31 status register 
		template<int Nr = 31> requires (Nr >= 31 && Nr <= 31)
		inline auto itline() noexcept
		{
			constexpr unsigned int AdrOffset = 0xFC + ((Nr - 31) * 0);
			if constexpr (Nr == 31)
			{
				return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_31);
			}
		}


		// ENUMS:

		enum class Mem_mode : uint8_t
		{
			MainFlash = 0x0, 	// Main Flash memory mapped at address 0
			SystemFlash = 0x1, 	// System Flash memory mapped at address 0
			MainFlash_alt = 0x2, 	// Main Flash memory mapped at address 0 (alternate encoding)
			Sram = 0x3 	// Embedded SRAM mapped at address 0
		};

		enum class Ir_pol : bool
		{
			NotInverted = false, 	// Output of IRTIM (IR_OUT) is not inverted
			Inverted = true 	// Output of IRTIM (IR_OUT) is inverted
		};

		enum class Ir_mod : uint8_t
		{
			Timer16 = 0x0,
			Usart1 = 0x1,
			Usart4 = 0x2
		};


		// FIELDS & FLAGS:

		//Memory mapping selection bits. This bitfield controlled by software selects the memory internally 
		//mapped at the address 0x0000_0000. Its reset value is determined by the boot mode configuration. 
		//Refer to Reference Manual section 2.5 for more details. 
		inline auto mem_mode() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Mem_mode>(this->mmio.cfgr1, 0);
		}

		//PA11 pin remapping This bit is set and cleared by software. When set, it remaps the PA11 pin to 
		//operate as PA9 GPIO port, instead as PA11 GPIO port. 
		inline auto pa11_rmp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1, 3);
		}

		//PA12 pin remapping This bit is set and cleared by software. When set, it remaps the PA12 pin to 
		//operate as PA10 GPIO port, instead as PA12 GPIO port. 
		inline auto pa12_rmp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1, 4);
		}

		//IR output polarity selection 
		inline auto ir_pol() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Ir_pol>(this->mmio.cfgr1, 5);
		}

		//IR Modulation Envelope signal selection. 
		inline auto ir_mod() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Ir_mod>(this->mmio.cfgr1, 6);
		}

		//I/O analog switch voltage booster enable 
		inline auto boosten() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1, 8);
		}

		//Strobe signal bit for UCPD1 
		inline auto ucpd1_strobe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1, 9);
		}

		//Strobe signal bit for UCPD2 
		inline auto ucpd2_strobe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1, 10);
		}

		//Fast Mode Plus (FM+) driving capability activation bits 
		template<int Nr> requires (Nr >= 6 && Nr <= 9)
		inline auto i2c_pb_fmp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1, 16 + 1 * (Nr - 6));
		}

		//FM+ driving capability activation for I2Cn 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto i2c_fmp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1, 20 + 1 * (Nr - 1));
		}

		//FM+ driving capability activation for I2Cn 
		template<int Nr = 3> requires (Nr >= 3 && Nr <= 3)
		inline auto i2c_fmp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1, 24 + 1 * (Nr - 3));
		}

		//Fast Mode Plus (FM+) driving capability activation bits 
		template<int Nr> requires (Nr >= 9 && Nr <= 10)
		inline auto i2c_pa_fmp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr1, 22 + 1 * (Nr - 9));
		}

		//Cortex-M0+ LOCKUP bit enable bit 
		inline auto lockup_lock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 0);
		}

		//SRAM parity lock bit 
		inline auto sram_parity_lock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 1);
		}

		//PVD lock enable bit 
		inline auto pvd_lock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 2);
		}

		//ECC error lock bit 
		inline auto ecc_lock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 3);
		}

		//SRAM parity error flag 
		inline auto sram_pef() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 8);
		}

		//PAn clamping diode enable bit 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto pa_cden() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 16 + 1 * (Nr - 1));
		}

		//PAn clamping diode enable bit 
		template<int Nr = 3> requires (Nr >= 3 && Nr <= 3)
		inline auto pa_cden() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 17 + 1 * (Nr - 3));
		}

		//PAn clamping diode enable bit 
		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto pa_cden() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 18 + 1 * (Nr - 5));
		}

		//PAn clamping diode enable bit 
		template<int Nr = 13> requires (Nr >= 13 && Nr <= 13)
		inline auto pa_cden() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 20 + 1 * (Nr - 13));
		}

		//PBn clamping diode enable bit 
		template<int Nr> requires (Nr >= 0 && Nr <= 2)
		inline auto pb_cden() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr2, 21 + 1 * (Nr - 0));
		}

		//Window watchdog interrupt pending flag 
		inline auto wwdg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x80;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_0, 0);
		}

		//PVD supply monitoring interrupt request pending (EXTI line 16). 
		inline auto pvdout() noexcept
		{
			constexpr unsigned int AdrOffset = 0x84;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_1, 0);
		}

		//VDDIO2 supply monitoring interrupt request pending (EXTI line 34). 
		inline auto pvmout() noexcept
		{
			constexpr unsigned int AdrOffset = 0x84;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_1, 1);
		}

		//TAMP 
		inline auto tamp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x88;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_2, 0);
		}

		//RTC 
		inline auto rtc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x88;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_2, 1);
		}

		//FLASH_ECC 
		inline auto flash_ecc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_3, 0);
		}

		//FLASH_ITF 
		inline auto flash_itf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_3, 1);
		}

		//RCC 
		inline auto rcc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x90;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_4, 0);
		}

		//CRS 
		inline auto crs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x90;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_4, 1);
		}

		//EXTIn 
		template<int Nr> requires (Nr >= 0 && Nr <= 1)
		inline auto exti() noexcept
		{
			constexpr unsigned int AdrOffset = 0x94;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_5, 0 + 1 * (Nr - 0));
		}

		//EXTIn 
		template<int Nr> requires (Nr >= 2 && Nr <= 3)
		inline auto exti() noexcept
		{
			constexpr unsigned int AdrOffset = 0x98;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_6, 0 + 1 * (Nr - 2));
		}

		//EXTIn 
		template<int Nr> requires (Nr >= 4 && Nr <= 15)
		inline auto exti() noexcept
		{
			constexpr unsigned int AdrOffset = 0x9C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_7, 0 + 1 * (Nr - 4));
		}

		//UCPDn 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ucpd() noexcept
		{
			constexpr unsigned int AdrOffset = 0xA0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_8, 0 + 1 * (Nr - 1));
		}

		//USB 
		inline auto usb() noexcept
		{
			constexpr unsigned int AdrOffset = 0xA0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_8, 2);
		}

		//DMA1_CHn 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto dma1_ch() noexcept
		{
			constexpr unsigned int AdrOffset = 0xA4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_9, 0 + 1 * (Nr - 1));
		}

		//DMA1 channel n interrupt request pending 
		template<int Nr> requires (Nr >= 2 && Nr <= 3)
		inline auto dma1_ch() noexcept
		{
			constexpr unsigned int AdrOffset = 0xA8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_10, 0 + 1 * (Nr - 2));
		}

		//DMAMUX 
		inline auto dmamux() noexcept
		{
			constexpr unsigned int AdrOffset = 0xAC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_11, 0);
		}

		//DMA1 channel n interrupt request pending 
		template<int Nr> requires (Nr >= 4 && Nr <= 7)
		inline auto dma1_ch() noexcept
		{
			constexpr unsigned int AdrOffset = 0xAC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_11, 1 + 1 * (Nr - 4));
		}

		//DMA2 channel n interrupt request pending 
		template<int Nr> requires (Nr >= 1 && Nr <= 5)
		inline auto dma2_ch() noexcept
		{
			constexpr unsigned int AdrOffset = 0xAC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_11, 5 + 1 * (Nr - 1));
		}

		//ADC 
		inline auto adc() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_12, 0);
		}

		//COMPn 
		template<int Nr> requires (Nr >= 1 && Nr <= 3)
		inline auto comp() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_12, 1 + 1 * (Nr - 1));
		}

		//TIM1_CCU 
		inline auto tim1_ccu() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_13, 0);
		}

		//TIM1_TRG 
		inline auto tim1_trg() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_13, 1);
		}

		//TIM1_UPD 
		inline auto tim1_upd() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_13, 2);
		}

		//TIM1_BRK 
		inline auto tim1_brk() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_13, 3);
		}

		//TIM1_CC 
		inline auto tim1_cc() noexcept
		{
			constexpr unsigned int AdrOffset = 0xB8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_14, 0);
		}

		//TIMn 
		template<int Nr = 2> requires (Nr >= 2 && Nr <= 2)
		inline auto tim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xBC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_15, 0 + 1 * (Nr - 2));
		}

		//TIMn 
		template<int Nr> requires (Nr >= 3 && Nr <= 4)
		inline auto tim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_16, 0 + 1 * (Nr - 3));
		}

		//TIMn 
		template<int Nr = 6> requires (Nr >= 6 && Nr <= 6)
		inline auto tim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_17, 0 + 1 * (Nr - 6));
		}

		//DAC 
		inline auto dac() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_17, 1);
		}

		//LPTIMn 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto lptim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_17, 2 + 1 * (Nr - 1));
		}

		//TIMn 
		template<int Nr = 7> requires (Nr >= 7 && Nr <= 7)
		inline auto tim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_18, 0 + 1 * (Nr - 7));
		}

		//LPTIMn 
		template<int Nr = 2> requires (Nr >= 2 && Nr <= 2)
		inline auto lptim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_18, 1 + 1 * (Nr - 2));
		}

		//TIMn 
		template<int Nr = 14> requires (Nr >= 14 && Nr <= 14)
		inline auto tim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xCC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_19, 0 + 1 * (Nr - 14));
		}

		//TIMn 
		template<int Nr = 15> requires (Nr >= 15 && Nr <= 15)
		inline auto tim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xD0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_20, 0 + 1 * (Nr - 15));
		}

		//TIMn 
		template<int Nr = 16> requires (Nr >= 16 && Nr <= 16)
		inline auto tim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xD4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_21, 0 + 1 * (Nr - 16));
		}

		//FDCANn interrupt request pending 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto fdcan_it0() noexcept
		{
			constexpr unsigned int AdrOffset = 0xD4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_21, 1 + 1 * (Nr - 1));
		}

		//TIMn 
		template<int Nr = 17> requires (Nr >= 17 && Nr <= 17)
		inline auto tim() noexcept
		{
			constexpr unsigned int AdrOffset = 0xD8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_22, 0 + 1 * (Nr - 17));
		}

		//FDCAN1n interrupt request pending 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto fdcan_it1() noexcept
		{
			constexpr unsigned int AdrOffset = 0xD8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_22, 1 + 1 * (Nr - 1));
		}

		//I2Cn 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto i2c() noexcept
		{
			constexpr unsigned int AdrOffset = 0xDC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_23, 0 + 1 * (Nr - 1));
		}

		//I2Cn 
		template<int Nr> requires (Nr >= 2 && Nr <= 3)
		inline auto i2c() noexcept
		{
			constexpr unsigned int AdrOffset = 0xE0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_24, 0 + 1 * (Nr - 2));
		}

		//SPIn 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto spi() noexcept
		{
			constexpr unsigned int AdrOffset = 0xE4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_25, 0 + 1 * (Nr - 1));
		}

		//SPIn 
		template<int Nr> requires (Nr >= 2 && Nr <= 3)
		inline auto spi() noexcept
		{
			constexpr unsigned int AdrOffset = 0xE8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_26, 0 + 1 * (Nr - 2));
		}

		//USARTn 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto usart() noexcept
		{
			constexpr unsigned int AdrOffset = 0xEC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_27, 0 + 1 * (Nr - 1));
		}

		//USARTn 
		template<int Nr = 2> requires (Nr >= 2 && Nr <= 2)
		inline auto usart() noexcept
		{
			constexpr unsigned int AdrOffset = 0xF0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_28, 0 + 1 * (Nr - 2));
		}

		//LPUARTn 
		template<int Nr = 2> requires (Nr >= 2 && Nr <= 2)
		inline auto lpuart() noexcept
		{
			constexpr unsigned int AdrOffset = 0xF0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_28, 1 + 1 * (Nr - 2));
		}

		template<int Nr> requires (Nr >= 3 && Nr <= 4)
		inline auto usart() noexcept
		{
			constexpr unsigned int AdrOffset = 0xF4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_29, 0 + 1 * (Nr - 3));
		}

		//LPUARTn 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto lpuart() noexcept
		{
			constexpr unsigned int AdrOffset = 0xF4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_29, 2 + 1 * (Nr - 1));
		}

		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto usart() noexcept
		{
			constexpr unsigned int AdrOffset = 0xF4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_29, 3 + 1 * (Nr - 5));
		}

		//CEC 
		inline auto cec() noexcept
		{
			constexpr unsigned int AdrOffset = 0xF8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_30, 0);
		}

		//RNG 
		inline auto rng() noexcept
		{
			constexpr unsigned int AdrOffset = 0xFC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_31, 0);
		}

		//AES 
		inline auto aes() noexcept
		{
			constexpr unsigned int AdrOffset = 0xFC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.itline_31, 1);
		}

	};

} // mycel::mmio
