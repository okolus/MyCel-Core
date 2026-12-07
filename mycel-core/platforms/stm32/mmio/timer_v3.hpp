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


// TYPE HIERARCHY OVERVIEW:

// Tim_core
// --> Tim_1ch
//     --> Tim_1ch_cmp
//         --> Tim_2ch_cmp
//             --> Tim_adv
//     --> Tim_2ch
//         --> Tim_gp16
//             --> Tim_gp32
// --> Tim_basic_no_cr2
//     --> Tim_basic

namespace mycel::mmio::timer_v3
{
	//Virtual timer for common part of TIM_BASIC and TIM_1CH 
	namespace Tim_core
	{
		enum class Urs : bool
		{
			//Any of counter overflow/underflow, setting UG, or update through slave mode, generates an update 
			//interrupt or DMA request 
			AnyEvent = false,
			CounterOnly = true 	// Only counter overflow/underflow generates an update interrupt or DMA request
		};

	} // Tim_core

	//1-channel timers 
	class Tim_1ch
	{
		Tim_1ch() = delete;
		~Tim_1ch() = delete;
		Tim_1ch(Tim_1ch const&) = delete;
		void operator=(Tim_1ch const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint16_t cr1;
		private:
			[[maybe_unused]] const uint8_t reserved0x2to0xB[10];
		public:
			volatile uint16_t dier;
		private:
			[[maybe_unused]] const uint8_t reserved0xEto0xF[2];
		public:
			volatile uint16_t sr;
		private:
			[[maybe_unused]] const uint8_t reserved0x12to0x13[2];
		public:
			volatile uint16_t egr;
		private:
			[[maybe_unused]] const uint8_t reserved0x16to0x17[2];
		public:
			union {
				volatile uint32_t ccmr_input[1];
				volatile uint32_t ccmr_output[1];
			};
		private:
			[[maybe_unused]] const uint8_t reserved0x1Cto0x1F[4];
		public:
			volatile uint16_t ccer;
		private:
			[[maybe_unused]] const uint8_t reserved0x22to0x23[2];
		public:
			volatile uint32_t cntr;
			volatile uint16_t psc;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Ato0x2B[2];
		public:
			volatile uint16_t arr;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Eto0x33[6];
		public:
			volatile uint16_t ccr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x36to0x4F[26];
		public:
			volatile uint32_t oreg;
		private:
			[[maybe_unused]] const uint8_t reserved0x54to0x67[20];
		public:
			volatile uint32_t tisel;
		} mmio;


		// REGISTERS:

		//control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1);
		}


		//DMA/Interrupt enable register 
		inline auto dier() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr);
		}


		//event generation register 
		inline auto egr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.egr);
		}


		//capture/compare mode register 1 (input mode) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccmr_input() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_input[Nr - 1]);
		}


		//capture/compare mode register 1 (output mode) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccmr_output() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[Nr - 1]);
		}


		//capture/compare enable register 
		inline auto ccer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer);
		}


		//capture/compare register x (x=1) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34 + ((Nr - 1) * 4);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_1);
			}
		}


		//input selection register 
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.tisel);
		}


		//Option register 1 Note: Check Reference Manual to parse this register content 
		inline auto oreg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oreg);
		}


		//counter 
		inline auto cntr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr);
		}


		//prescaler 
		inline auto psc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.psc);
		}


		//auto-reload register 
		inline auto arr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.arr);
		}


		// ENUMS:

		enum class Ckd : uint8_t
		{
			Div1 = 0x0, 	// t_DTS = t_CK_INT
			Div2 = 0x1, 	// t_DTS = 2 × t_CK_INT
			Div4 = 0x2 	// t_DTS = 4 × t_CK_INT
		};

		enum class Ccs : uint8_t
		{
			Output = 0x0, 	// CCn channel is configured as output

			//CCn channel is configured as input connected to Tx (x = different for each Timer/Channel, see 
			//manual) 
			Input1_Tx = 0x1,

			//Optional, CCn channel is configured as input connected to Tx (x = different for each Timer/Channel, 
			//see manual) 
			Input2_Tx = 0x2,

			//Optional, CCn channel is configured as input connected to TRC. This mode is working only if an 
			//internal trigger input is selected through TS bit 
			Input3_TRC = 0x1
		};

		enum class Filtervalue : uint8_t
		{
			NoFilter = 0x0, 	// No filter, sampling is done at fDTS
			FCK_INT_N2 = 0x1, 	// fSAMPLING=fCK_INT, N=2
			FCK_INT_N4 = 0x2, 	// fSAMPLING=fCK_INT, N=4
			FCK_INT_N8 = 0x3, 	// fSAMPLING=fCK_INT, N=8
			FDTS_Div2_N6 = 0x4, 	// fSAMPLING=fDTS/2, N=6
			FDTS_Div2_N8 = 0x5, 	// fSAMPLING=fDTS/2, N=8
			FDTS_Div4_N6 = 0x6, 	// fSAMPLING=fDTS/4, N=6
			FDTS_Div4_N8 = 0x7, 	// fSAMPLING=fDTS/4, N=8
			FDTS_Div8_N6 = 0x8, 	// fSAMPLING=fDTS/8, N=6
			FDTS_Div8_N8 = 0x9, 	// fSAMPLING=fDTS/8, N=8
			FDTS_Div16_N5 = 0xA, 	// fSAMPLING=fDTS/16, N=5
			FDTS_Div16_N6 = 0xB, 	// fSAMPLING=fDTS/16, N=6
			FDTS_Div16_N8 = 0xC, 	// fSAMPLING=fDTS/16, N=8
			FDTS_Div32_N5 = 0xD, 	// fSAMPLING=fDTS/32, N=5
			FDTS_Div32_N6 = 0xE, 	// fSAMPLING=fDTS/32, N=6
			FDTS_Div32_N8 = 0xF 	// fSAMPLING=fDTS/32, N=8
		};

		enum class Ocm : uint8_t
		{
			//The comparison between the output compare register TIMx_CCRy and the counter TIMx_CNT has no effect 
			//on the outputs 
			Frozen = 0x0,

			//Set channel to active level on match. OCyREF signal is forced high when the counter matches the 
			//capture/compare register 
			ActiveOnMatch = 0x1,

			//Set channel to inactive level on match. OCyREF signal is forced low when the counter matches the 
			//capture/compare register 
			InactiveOnMatch = 0x2,
			Toggle = 0x3, 	// OCyREF toggles when TIMx_CNT=TIMx_CCRy
			ForceInactive = 0x4, 	// OCyREF is forced low
			ForceActive = 0x5, 	// OCyREF is forced high

			//In upcounting, channel is active as long as TIMx_CNT < TIMx_CCRy else inactive. In downcounting, 
			//channel is inactive as long as TIMx_CNT > TIMx_CCRy else active 
			PwmMode1 = 0x6,
			PwmMode2 = 0x7 	// Inversely to PwmMode1
		};

		using Urs = Tim_core::Urs;


		// FIELDS & FLAGS:

		//Clock division 
		inline auto ckd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Ckd>(this->mmio.cr1, 8);
		}

		//Counter enable 
		inline auto cen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 0);
		}

		//Update disable 
		inline auto udis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 1);
		}

		//Update request source 
		inline auto urs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Urs>(this->mmio.cr1, 2);
		}

		//One-pulse mode enabled 
		inline auto opm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 3);
		}

		//Auto-reload preload enable 
		inline auto arpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 7);
		}

		//UIF status bit remapping enable 
		inline auto uifremap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 11);
		}

		//Capture/Compare x (x=1) interrupt enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 1 + 1 * (Nr - 1));
		}

		//Update interrupt enable 
		inline auto uie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 0);
		}

		//Capture/compare x (x=1) interrupt flag 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 1 + 1 * (Nr - 1));
		}

		//Capture/Compare x (x=1) overcapture flag 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 9 + 1 * (Nr - 1));
		}

		//Update interrupt flag 
		inline auto uif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 0);
		}

		//Capture/compare x (x=1) generation 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 1 + 1 * (Nr - 1));
		}

		//Update generation 
		inline auto ug() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 0);
		}

		//Input capture y prescaler 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto icpsc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2>(this->mmio.ccmr_input[(Nr - 1) / 1], 2 + 8 * ((Nr - 1) % 1));
		}

		//Input capture y filter 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto icf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.ccmr_input[(Nr - 1) / 1], 4 + 8 * ((Nr - 1) % 1));
		}

		//Capture/Compare y selection 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Ccs>(this->mmio.ccmr_output[(Nr - 1) / 1], 0 + 8 * ((Nr - 1) % 1));
		}

		//Output compare y fast enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ocfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 1], 2 + 8 * ((Nr - 1) % 1));
		}

		//Output compare y preload enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ocpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 1], 3 + 8 * ((Nr - 1) % 1));
		}

		//Output compare y mode 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ocm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Ocm>(this->mmio.ccmr_output[(Nr - 1) / 1], 4 + 8 * ((Nr - 1) % 1));
		}

		//Capture/Compare x (x=1) output enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto cce() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 0 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1) output Polarity 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 1 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1) output Polarity 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccnp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 3 + 4 * (Nr - 1));
		}

		//Selects TIM_TIx (x=1) input (different values for each Timer/Channel, see manual) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.tisel, 0 + 8 * (Nr - 1));
		}

		//counter value 
		inline auto cnt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.cntr, 0);
		}

		//UIF copy 
		inline auto uifcpy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr, 31);
		}

	};

	//1-channel with one complementary output timers 
	class Tim_1ch_cmp
	{
		Tim_1ch_cmp() = delete;
		~Tim_1ch_cmp() = delete;
		Tim_1ch_cmp(Tim_1ch_cmp const&) = delete;
		void operator=(Tim_1ch_cmp const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint16_t cr1;
		private:
			[[maybe_unused]] const uint8_t reserved0x2to0x3[2];
		public:
			volatile uint16_t cr2;
		private:
			[[maybe_unused]] const uint8_t reserved0x6to0xB[6];
		public:
			volatile uint16_t dier;
		private:
			[[maybe_unused]] const uint8_t reserved0xEto0xF[2];
		public:
			volatile uint16_t sr;
		private:
			[[maybe_unused]] const uint8_t reserved0x12to0x13[2];
		public:
			volatile uint16_t egr;
		private:
			[[maybe_unused]] const uint8_t reserved0x16to0x17[2];
		public:
			union {
				volatile uint32_t ccmr_input[1];
				volatile uint32_t ccmr_output[1];
			};
		private:
			[[maybe_unused]] const uint8_t reserved0x1Cto0x1F[4];
		public:
			volatile uint16_t ccer;
		private:
			[[maybe_unused]] const uint8_t reserved0x22to0x23[2];
		public:
			volatile uint32_t cntr;
			volatile uint16_t psc;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Ato0x2B[2];
		public:
			volatile uint16_t arr;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Eto0x2F[2];
		public:
			union {
				volatile uint16_t rcr;
				volatile uint8_t rep;
			};
		private:
			[[maybe_unused]] const uint8_t reserved0x32to0x33[2];
		public:
			volatile uint16_t ccr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x36to0x43[14];
		public:
			volatile uint32_t bdtr;
			volatile uint16_t dcr;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Ato0x4B[2];
		public:
			volatile uint16_t dmar;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Eto0x4F[2];
		public:
			volatile uint32_t oreg;
		private:
			[[maybe_unused]] const uint8_t reserved0x54to0x5F[12];
		public:
			volatile uint32_t af1;
		private:
			[[maybe_unused]] const uint8_t reserved0x64to0x67[4];
		public:
			volatile uint32_t tisel;
		} mmio;


		// REGISTERS:

		//control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2);
		}


		//DMA/Interrupt enable register 
		inline auto dier() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr);
		}


		//event generation register 
		inline auto egr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.egr);
		}


		//capture/compare enable register 
		inline auto ccer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer);
		}


		//repetition counter register 
		inline auto rcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.rcr);
		}


		//repetition counter 
		inline auto rep() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Register<RegisterID<AdrOffset, Mmio>, uint8_t>(this->mmio.rep);
		}


		//break and dead-time register 
		inline auto bdtr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr);
		}


		//DMA control register 
		inline auto dcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dcr);
		}


		//DMA address for full transfer 
		inline auto dmar() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dmar);
		}


		//alternate function register 1 
		inline auto af1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1);
		}


		//control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1);
		}


		//capture/compare mode register 1 (input mode) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccmr_input() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_input[Nr - 1]);
		}


		//capture/compare mode register 1 (output mode) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccmr_output() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[Nr - 1]);
		}


		//capture/compare register x (x=1) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34 + ((Nr - 1) * 4);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_1);
			}
		}


		//input selection register 
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.tisel);
		}


		//Option register 1 Note: Check Reference Manual to parse this register content 
		inline auto oreg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oreg);
		}


		//counter 
		inline auto cntr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr);
		}


		//prescaler 
		inline auto psc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.psc);
		}


		//auto-reload register 
		inline auto arr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.arr);
		}


		// ENUMS:

		enum class Ccds : bool
		{
			OnCompare = false, 	// CCx DMA request sent when CCx event occurs
			OnUpdate = true 	// CCx DMA request sent when update event occurs
		};

		enum class Lock : uint8_t
		{
			Disabled = 0x0, 	// No bit is write protected

			//DTG bits in TIMx_BDTR register, OISx and OISxN bits in TIMx_CR2 register and BKBID/BKE/BKP/AOE bits 
			//in TIMx_BDTR register can no longer be written 
			Level1 = 0x1,

			//LOCK Level 1 + CC Polarity bits (CCxP/CCxNP bits in TIMx_CCER register, as long as the related 
			//channel is configured in output through the CCxS bits) as well as OSSR and OSSI bits can no longer 
			//be written. 
			Level2 = 0x2,

			//LOCK Level 2 + CC Control bits (OCxM and OCxPE bits in TIMx_CCMRx registers, as long as the related 
			//channel is configured in output through the CCxS bits) can no longer be written. 
			Level3 = 0x3
		};

		enum class Ossi : bool
		{
			Disabled = false, 	// When inactive, OC/OCN outputs are disabled
			IdleLevel = true 	// When inactive, OC/OCN outputs are forced to idle level
		};

		enum class Ossr : bool
		{
			Disabled = false, 	// When inactive, OC/OCN outputs are disabled
			IdleLevel = true 	// When inactive, OC/OCN outputs are enabled with their inactive level
		};

		enum class Bkp : bool
		{
			ActiveLow = false, 	// Break input tim_brk is active low
			ActiveHigh = true 	// Break input tim_brk is active high
		};

		using Filtervalue = Tim_1ch::Filtervalue;

		enum class Bkinp : bool
		{
			//input polarity is not inverted (active low if BKxP = 0, active high if BKxP = 1) 
			NotInverted = false,
			Inverted = true 	// input polarity is inverted (active high if BKxP = 0, active low if BKxP = 1)
		};

		using Ckd = Tim_1ch::Ckd;

		using Urs = Tim_core::Urs;

		using Ccs = Tim_1ch::Ccs;

		using Ocm = Tim_1ch::Ocm;


		// FIELDS & FLAGS:

		//Capture/compare preloaded control 
		inline auto ccpc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2, 0);
		}

		//Capture/compare control update selection 
		inline auto ccus() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2, 2);
		}

		//Capture/compare DMA selection 
		inline auto ccds() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Ccds>(this->mmio.cr2, 3);
		}

		//Output Idle state x (x=1) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ois() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2, 8 + 2 * (Nr - 1));
		}

		//Output Idle state x (x=1) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto oisn() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2, 9 + 2 * (Nr - 1));
		}

		//COM interrupt enable 
		inline auto comie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 5);
		}

		//Break interrupt enable 
		inline auto bie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 7);
		}

		//Update DMA request enable 
		inline auto ude() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 8);
		}

		//Capture/Compare x (x=1) DMA request enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 9 + 1 * (Nr - 1));
		}

		//Capture/Compare x (x=1) interrupt enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 1 + 1 * (Nr - 1));
		}

		//Update interrupt enable 
		inline auto uie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 0);
		}

		//COM interrupt flag 
		inline auto comif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 5);
		}

		//Break x (x=1) interrupt flag 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 7 + 1 * (Nr - 1));
		}

		//Capture/compare x (x=1) interrupt flag 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 1 + 1 * (Nr - 1));
		}

		//Capture/Compare x (x=1) overcapture flag 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 9 + 1 * (Nr - 1));
		}

		//Update interrupt flag 
		inline auto uif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 0);
		}

		//Capture/Compare control update generation 
		inline auto comg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 5);
		}

		//Break x (x=1) generation 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 7 + 1 * (Nr - 1));
		}

		//Capture/compare x (x=1) generation 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 1 + 1 * (Nr - 1));
		}

		//Update generation 
		inline auto ug() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 0);
		}

		//Capture/Compare x (x=1) complementary output enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 2 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1) output enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto cce() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 0 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1) output Polarity 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 1 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1) output Polarity 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccnp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 3 + 4 * (Nr - 1));
		}

		//Dead-time generator setup 
		inline auto dtg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.bdtr, 0);
		}

		//Lock configuration 
		inline auto lock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Lock>(this->mmio.bdtr, 8);
		}

		//Off-state selection for Idle mode 
		inline auto ossi() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Ossi>(this->mmio.bdtr, 10);
		}

		//Off-state selection for Run mode 
		inline auto ossr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Ossr>(this->mmio.bdtr, 11);
		}

		//Break x (x=1) enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bke() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr, 12 + 12 * (Nr - 1));
		}

		//Break x (x=1) polarity 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bkp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkp>(this->mmio.bdtr, 13 + 12 * (Nr - 1));
		}

		//Automatic output enable 
		inline auto aoe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr, 14);
		}

		//Main output enable 
		inline auto moe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr, 15);
		}

		//Break x (x=1) filter 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bkf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.bdtr, 16 + 4 * (Nr - 1));
		}

		//DMA base address 
		inline auto dba() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 0);
		}

		//DMA burst length 
		inline auto dbl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 8);
		}

		//DMA register for burst accesses 
		inline auto dmab() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 16>(this->mmio.dmar, 0);
		}

		//TIMx_BKIN input enable 
		inline auto bkine() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1, 0);
		}

		//TIM_BRK_CMPx (x=1-2) enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bkcmpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1, 1 + 1 * (Nr - 1));
		}

		//TIMx_BKIN input polarity 
		inline auto bkinp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkinp>(this->mmio.af1, 9);
		}

		//TIM_BRK_CMPx (x=1-2) input polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bkcmpp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkinp>(this->mmio.af1, 10 + 1 * (Nr - 1));
		}

		//Clock division 
		inline auto ckd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Ckd>(this->mmio.cr1, 8);
		}

		//Counter enable 
		inline auto cen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 0);
		}

		//Update disable 
		inline auto udis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 1);
		}

		//Update request source 
		inline auto urs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Urs>(this->mmio.cr1, 2);
		}

		//One-pulse mode enabled 
		inline auto opm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 3);
		}

		//Auto-reload preload enable 
		inline auto arpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 7);
		}

		//UIF status bit remapping enable 
		inline auto uifremap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 11);
		}

		//Input capture y prescaler 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto icpsc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2>(this->mmio.ccmr_input[(Nr - 1) / 1], 2 + 8 * ((Nr - 1) % 1));
		}

		//Input capture y filter 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto icf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.ccmr_input[(Nr - 1) / 1], 4 + 8 * ((Nr - 1) % 1));
		}

		//Capture/Compare y selection 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Ccs>(this->mmio.ccmr_output[(Nr - 1) / 1], 0 + 8 * ((Nr - 1) % 1));
		}

		//Output compare y fast enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ocfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 1], 2 + 8 * ((Nr - 1) % 1));
		}

		//Output compare y preload enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ocpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 1], 3 + 8 * ((Nr - 1) % 1));
		}

		//Output compare y mode 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ocm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 1) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Ocm>(this->mmio.ccmr_output[(Nr - 1) / 1], 4 + 8 * ((Nr - 1) % 1));
		}

		//Selects TIM_TIx (x=1) input (different values for each Timer/Channel, see manual) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.tisel, 0 + 8 * (Nr - 1));
		}

		//counter value 
		inline auto cnt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.cntr, 0);
		}

		//UIF copy 
		inline auto uifcpy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr, 31);
		}

	};

	//2-channel timers 
	class Tim_2ch
	{
		Tim_2ch() = delete;
		~Tim_2ch() = delete;
		Tim_2ch(Tim_2ch const&) = delete;
		void operator=(Tim_2ch const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint16_t cr1;
		private:
			[[maybe_unused]] const uint8_t reserved0x2to0x3[2];
		public:
			volatile uint16_t cr2;
		private:
			[[maybe_unused]] const uint8_t reserved0x6to0x7[2];
		public:
			volatile uint32_t smcr;
			volatile uint16_t dier;
		private:
			[[maybe_unused]] const uint8_t reserved0xEto0xF[2];
		public:
			volatile uint16_t sr;
		private:
			[[maybe_unused]] const uint8_t reserved0x12to0x13[2];
		public:
			volatile uint16_t egr;
		private:
			[[maybe_unused]] const uint8_t reserved0x16to0x17[2];
		public:
			union {
				volatile uint32_t ccmr_input[1];
				volatile uint32_t ccmr_output[1];
			};
		private:
			[[maybe_unused]] const uint8_t reserved0x1Cto0x1F[4];
		public:
			volatile uint16_t ccer;
		private:
			[[maybe_unused]] const uint8_t reserved0x22to0x23[2];
		public:
			volatile uint32_t cntr;
			volatile uint16_t psc;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Ato0x2B[2];
		public:
			volatile uint16_t arr;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Eto0x33[6];
		public:
			volatile uint16_t ccr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x36to0x37[2];
		public:
			volatile uint16_t ccr_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x3Ato0x4F[22];
		public:
			volatile uint32_t oreg;
		private:
			[[maybe_unused]] const uint8_t reserved0x54to0x67[20];
		public:
			volatile uint32_t tisel;
		} mmio;


		// REGISTERS:

		//control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2);
		}


		//slave mode control register 
		inline auto smcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.smcr);
		}


		//DMA/Interrupt enable register 
		inline auto dier() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr);
		}


		//event generation register 
		inline auto egr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.egr);
		}


		//capture/compare mode register 1 (input mode) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccmr_input() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_input[Nr - 1]);
		}


		//capture/compare mode register 1 (output mode) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccmr_output() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[Nr - 1]);
		}


		//capture/compare enable register 
		inline auto ccer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer);
		}


		//capture/compare register x (x=1-2) 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34 + ((Nr - 1) * 4);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_2);
			}
		}


		//input selection register 
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.tisel);
		}


		//control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1);
		}


		//Option register 1 Note: Check Reference Manual to parse this register content 
		inline auto oreg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oreg);
		}


		//counter 
		inline auto cntr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr);
		}


		//prescaler 
		inline auto psc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.psc);
		}


		//auto-reload register 
		inline auto arr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.arr);
		}


		// ENUMS:

		enum class Mms : uint8_t
		{
			Reset = 0x0, 	// The UG bit from the TIMx_EGR register is used as trigger output
			Enable = 0x1, 	// The counter enable signal, CNT_EN, is used as trigger output
			Update = 0x2, 	// The update event is selected as trigger output

			//The trigger output send a positive pulse when the CC1IF flag it to be set, as soon as a capture or 
			//a compare match occurred 
			ComparePulse = 0x3,
			CompareOC1 = 0x4, 	// OC1REF signal is used as trigger output
			CompareOC2 = 0x5, 	// OC2REF signal is used as trigger output
			CompareOC3 = 0x6, 	// OC3REF signal is used as trigger output
			CompareOC4 = 0x7 	// OC4REF signal is used as trigger output
		};

		enum class Ti1s : bool
		{
			Normal = false, 	// The TIMx_CH1 pin is connected to TI1 input
			XOR = true 	// The TIMx_CH1, CH2, CH3 pins are connected to TI1 input
		};

		enum class Sms : uint8_t
		{
			//Slave mode disabled - if CEN = '1' then the prescaler is clocked directly by the internal clock. 
			Disabled = 0x0,

			//Encoder mode 1 - Counter counts up/down on TI2FP1 edge depending on TI1FP2 level. 
			Encoder_Mode_1 = 0x1,

			//Encoder mode 2 - Counter counts up/down on TI1FP2 edge depending on TI2FP1 level. 
			Encoder_Mode_2 = 0x2,

			//Encoder mode 3 - Counter counts up/down on both TI1FP1 and TI2FP2 edges depending on the level of 
			//the other input. 
			Encoder_Mode_3 = 0x3,

			//Reset Mode - Rising edge of the selected trigger input (TRGI) reinitializes the counter and 
			//generates an update of the registers. 
			Reset_Mode = 0x4,

			//Gated Mode - The counter clock is enabled when the trigger input (TRGI) is high. The counter stops 
			//(but is not reset) as soon as the trigger becomes low. Both start and stop of the counter are 
			//controlled. 
			Gated_Mode = 0x5,

			//Trigger Mode - The counter starts at a rising edge of the trigger TRGI (but it is not reset). Only 
			//the start of the counter is controlled. 
			Trigger_Mode = 0x6,

			//External Clock Mode 1 - Rising edges of the selected trigger (TRGI) clock the counter. 
			Ext_Clock_Mode = 0x7,

			//Rising edge of the selected trigger input (tim_trgi) reinitializes the counter, generates an update 
			//of the registers and starts the counter. 
			Combined_Reset_Trigger = 0x8
		};

		enum class Ts : uint8_t
		{
			ITR0 = 0x0, 	// Internal Trigger 0
			ITR1 = 0x1, 	// Internal Trigger 1
			ITR2 = 0x2, 	// Internal Trigger 2
			ITR3 = 0x3, 	// Internal Trigger 3
			TI1F_ED = 0x4, 	// TI1 Edge Detector
			TI1FP1 = 0x5, 	// Filtered Timer Input 1
			TI2FP2 = 0x6, 	// Filtered Timer Input 2
			ETRF = 0x7, 	// External Trigger input
			ITR4 = 0x8, 	// Internal Trigger 4
			ITR5 = 0x9, 	// Internal Trigger 5
			ITR6 = 0xA, 	// Internal Trigger 6
			ITR7 = 0xB, 	// Internal Trigger 7
			ITR8 = 0xC, 	// Internal Trigger 8
			ITR9 = 0xD, 	// Internal Trigger 9
			ITR10 = 0xE, 	// Internal Trigger 10
			ITR11 = 0xF, 	// Internal Trigger 11
			ITR12 = 0x10, 	// Internal Trigger 12
			ITR13 = 0x11, 	// Internal Trigger 13
			ITR14 = 0x12, 	// Internal Trigger 14
			ITR15 = 0x13 	// Internal Trigger 15
		};

		enum class Msm : bool
		{
			NoSync = false, 	// No action

			//The effect of an event on the trigger input (TRGI) is delayed to allow a perfect synchronization 
			//between the current timer and its slaves (through TRGO). It is useful if we want to synchronize 
			//several timers on a single external event. 
			Sync = true
		};

		using Ccs = Tim_1ch::Ccs;

		using Filtervalue = Tim_1ch::Filtervalue;

		using Ocm = Tim_1ch::Ocm;

		using Ckd = Tim_1ch::Ckd;

		using Urs = Tim_core::Urs;


		// FIELDS & FLAGS:

		//Master mode selection 
		inline auto mms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 3, Mms>(this->mmio.cr2, 4);
		}

		//TI1 selection 
		inline auto ti1s() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Ti1s>(this->mmio.cr2, 7);
		}

		//Slave mode selection 
		inline auto sms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Sms, FieldSection<16, 1>, FieldSection<0, 3>>(this->mmio.smcr);
		}

		//Trigger selection 
		inline auto ts() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ts, FieldSection<20, 2>, FieldSection<4, 3>>(this->mmio.smcr);
		}

		//Master/Slave mode 
		inline auto msm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Msm>(this->mmio.smcr, 7);
		}

		//Capture/Compare x (x=1-2) interrupt enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 1 + 1 * (Nr - 1));
		}

		//Trigger interrupt enable 
		inline auto tie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 6);
		}

		//Update interrupt enable 
		inline auto uie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 0);
		}

		//Capture/compare x (x=1-2) interrupt flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 1 + 1 * (Nr - 1));
		}

		//Trigger interrupt flag 
		inline auto tif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 6);
		}

		//Capture/Compare x (x=1-2) overcapture flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 9 + 1 * (Nr - 1));
		}

		//Update interrupt flag 
		inline auto uif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 0);
		}

		//Capture/compare x (x=1-2) generation 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 1 + 1 * (Nr - 1));
		}

		//Trigger generation 
		inline auto tg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 6);
		}

		//Update generation 
		inline auto ug() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 0);
		}

		//Input capture y prescaler 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto icpsc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2>(this->mmio.ccmr_input[(Nr - 1) / 2], 2 + 8 * ((Nr - 1) % 2));
		}

		//Input capture y filter 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto icf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.ccmr_input[(Nr - 1) / 2], 4 + 8 * ((Nr - 1) % 2));
		}

		//Capture/Compare y selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Ccs>(this->mmio.ccmr_output[(Nr - 1) / 2], 0 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y fast enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ocfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 2 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y preload enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ocpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 3 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ocm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ocm, FieldSection<16 + (8 * ((Nr - 1) % 2)), 1>, FieldSection<4 + (8 * ((Nr - 1) % 2)), 3>>(this->mmio.ccmr_output[(Nr - 1) / 2]);
		}

		//Capture/Compare x (x=1-2) output enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto cce() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 0 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-2) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 1 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-2) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccnp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 3 + 4 * (Nr - 1));
		}

		//Selects TIM_TIx (x=1-2) input 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.tisel, 0 + 8 * (Nr - 1));
		}

		//Clock division 
		inline auto ckd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Ckd>(this->mmio.cr1, 8);
		}

		//Counter enable 
		inline auto cen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 0);
		}

		//Update disable 
		inline auto udis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 1);
		}

		//Update request source 
		inline auto urs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Urs>(this->mmio.cr1, 2);
		}

		//One-pulse mode enabled 
		inline auto opm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 3);
		}

		//Auto-reload preload enable 
		inline auto arpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 7);
		}

		//UIF status bit remapping enable 
		inline auto uifremap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 11);
		}

		//counter value 
		inline auto cnt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.cntr, 0);
		}

		//UIF copy 
		inline auto uifcpy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr, 31);
		}

	};

	//2-channel with one complementary output timers 
	class Tim_2ch_cmp
	{
		Tim_2ch_cmp() = delete;
		~Tim_2ch_cmp() = delete;
		Tim_2ch_cmp(Tim_2ch_cmp const&) = delete;
		void operator=(Tim_2ch_cmp const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint16_t cr1;
		private:
			[[maybe_unused]] const uint8_t reserved0x2to0x3[2];
		public:
			volatile uint16_t cr2;
		private:
			[[maybe_unused]] const uint8_t reserved0x6to0x7[2];
		public:
			volatile uint32_t smcr;
			volatile uint16_t dier;
		private:
			[[maybe_unused]] const uint8_t reserved0xEto0xF[2];
		public:
			volatile uint16_t sr;
		private:
			[[maybe_unused]] const uint8_t reserved0x12to0x13[2];
		public:
			volatile uint16_t egr;
		private:
			[[maybe_unused]] const uint8_t reserved0x16to0x17[2];
		public:
			union {
				volatile uint32_t ccmr_input;
				volatile uint32_t ccmr_output;
			};
		private:
			[[maybe_unused]] const uint8_t reserved0x1Cto0x1F[4];
		public:
			volatile uint16_t ccer;
		private:
			[[maybe_unused]] const uint8_t reserved0x22to0x23[2];
		public:
			volatile uint32_t cntr;
			volatile uint16_t psc;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Ato0x2B[2];
		public:
			volatile uint16_t arr;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Eto0x2F[2];
		public:
			union {
				volatile uint16_t rcr;
				volatile uint8_t rep;
			};
		private:
			[[maybe_unused]] const uint8_t reserved0x32to0x33[2];
		public:
			volatile uint16_t ccr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x36to0x37[2];
		public:
			volatile uint16_t ccr_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x3Ato0x43[10];
		public:
			volatile uint32_t bdtr;
			volatile uint16_t dcr;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Ato0x4B[2];
		public:
			volatile uint16_t dmar;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Eto0x4F[2];
		public:
			volatile uint32_t oreg;
		private:
			[[maybe_unused]] const uint8_t reserved0x54to0x5F[12];
		public:
			volatile uint32_t af1;
		private:
			[[maybe_unused]] const uint8_t reserved0x64to0x67[4];
		public:
			volatile uint32_t tisel;
		} mmio;


		// REGISTERS:

		//control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2);
		}


		//slave mode control register 
		inline auto smcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.smcr);
		}


		//DMA/Interrupt enable register 
		inline auto dier() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr);
		}


		//event generation register 
		inline auto egr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.egr);
		}


		//capture/compare mode register 1 (input mode) 
		inline auto ccmr_input() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_input);
		}


		//capture/compare mode register 1 (output mode) 
		inline auto ccmr_output() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output);
		}


		//capture/compare enable register 
		inline auto ccer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer);
		}


		//capture/compare register x (x=1-2) 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34 + ((Nr - 1) * 4);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_2);
			}
		}


		//break and dead-time register 
		inline auto bdtr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr);
		}


		//input selection register 
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.tisel);
		}


		//repetition counter register 
		inline auto rcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.rcr);
		}


		//repetition counter 
		inline auto rep() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Register<RegisterID<AdrOffset, Mmio>, uint8_t>(this->mmio.rep);
		}


		//DMA control register 
		inline auto dcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dcr);
		}


		//DMA address for full transfer 
		inline auto dmar() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dmar);
		}


		//alternate function register 1 
		inline auto af1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1);
		}


		//control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1);
		}


		//Option register 1 Note: Check Reference Manual to parse this register content 
		inline auto oreg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oreg);
		}


		//counter 
		inline auto cntr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr);
		}


		//prescaler 
		inline auto psc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.psc);
		}


		//auto-reload register 
		inline auto arr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.arr);
		}


		// ENUMS:

		enum class Mms : uint8_t
		{
			Reset = 0x0, 	// The UG bit from the TIMx_EGR register is used as trigger output
			Enable = 0x1, 	// The counter enable signal, CNT_EN, is used as trigger output
			Update = 0x2, 	// The update event is selected as trigger output

			//The trigger output send a positive pulse when the CC1IF flag it to be set, as soon as a capture or 
			//a compare match occurred 
			ComparePulse = 0x3,
			CompareOC1 = 0x4, 	// OC1REF signal is used as trigger output
			CompareOC2 = 0x5, 	// OC2REF signal is used as trigger output
			CompareOC3 = 0x6, 	// OC3REF signal is used as trigger output
			CompareOC4 = 0x7 	// OC4REF signal is used as trigger output
		};

		enum class Ti1s : bool
		{
			Normal = false, 	// The TIMx_CH1 pin is connected to TI1 input
			XOR = true 	// The TIMx_CH1, CH2, CH3 pins are connected to TI1 input
		};

		enum class Sms : uint8_t
		{
			//Slave mode disabled - if CEN = '1' then the prescaler is clocked directly by the internal clock. 
			Disabled = 0x0,

			//Encoder mode 1 - Counter counts up/down on TI2FP1 edge depending on TI1FP2 level. 
			Encoder_Mode_1 = 0x1,

			//Encoder mode 2 - Counter counts up/down on TI1FP2 edge depending on TI2FP1 level. 
			Encoder_Mode_2 = 0x2,

			//Encoder mode 3 - Counter counts up/down on both TI1FP1 and TI2FP2 edges depending on the level of 
			//the other input. 
			Encoder_Mode_3 = 0x3,

			//Reset Mode - Rising edge of the selected trigger input (TRGI) reinitializes the counter and 
			//generates an update of the registers. 
			Reset_Mode = 0x4,

			//Gated Mode - The counter clock is enabled when the trigger input (TRGI) is high. The counter stops 
			//(but is not reset) as soon as the trigger becomes low. Both start and stop of the counter are 
			//controlled. 
			Gated_Mode = 0x5,

			//Trigger Mode - The counter starts at a rising edge of the trigger TRGI (but it is not reset). Only 
			//the start of the counter is controlled. 
			Trigger_Mode = 0x6,

			//External Clock Mode 1 - Rising edges of the selected trigger (TRGI) clock the counter. 
			Ext_Clock_Mode = 0x7,

			//Rising edge of the selected trigger input (tim_trgi) reinitializes the counter, generates an update 
			//of the registers and starts the counter. 
			Combined_Reset_Trigger = 0x8
		};

		enum class Ts : uint8_t
		{
			ITR0 = 0x0, 	// Internal Trigger 0
			ITR1 = 0x1, 	// Internal Trigger 1
			ITR2 = 0x2, 	// Internal Trigger 2
			ITR3 = 0x3, 	// Internal Trigger 3
			TI1F_ED = 0x4, 	// TI1 Edge Detector
			TI1FP1 = 0x5, 	// Filtered Timer Input 1
			TI2FP2 = 0x6, 	// Filtered Timer Input 2
			ETRF = 0x7, 	// External Trigger input
			ITR4 = 0x8, 	// Internal Trigger 4
			ITR5 = 0x9, 	// Internal Trigger 5
			ITR6 = 0xA, 	// Internal Trigger 6
			ITR7 = 0xB, 	// Internal Trigger 7
			ITR8 = 0xC, 	// Internal Trigger 8
			ITR9 = 0xD, 	// Internal Trigger 9
			ITR10 = 0xE, 	// Internal Trigger 10
			ITR11 = 0xF, 	// Internal Trigger 11
			ITR12 = 0x10, 	// Internal Trigger 12
			ITR13 = 0x11, 	// Internal Trigger 13
			ITR14 = 0x12, 	// Internal Trigger 14
			ITR15 = 0x13 	// Internal Trigger 15
		};

		enum class Msm : bool
		{
			NoSync = false, 	// No action

			//The effect of an event on the trigger input (TRGI) is delayed to allow a perfect synchronization 
			//between the current timer and its slaves (through TRGO). It is useful if we want to synchronize 
			//several timers on a single external event. 
			Sync = true
		};

		using Ccs = Tim_1ch::Ccs;

		using Filtervalue = Tim_1ch::Filtervalue;

		using Ocm = Tim_1ch::Ocm;

		using Lock = Tim_1ch_cmp::Lock;

		using Ossi = Tim_1ch_cmp::Ossi;

		using Ossr = Tim_1ch_cmp::Ossr;

		using Bkp = Tim_1ch_cmp::Bkp;

		using Bkinp = Tim_1ch_cmp::Bkinp;

		using Ckd = Tim_1ch::Ckd;

		using Urs = Tim_core::Urs;

		using Ccds = Tim_1ch_cmp::Ccds;


		// FIELDS & FLAGS:

		//Master mode selection 
		inline auto mms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 3, Mms>(this->mmio.cr2, 4);
		}

		//TI1 selection 
		inline auto ti1s() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Ti1s>(this->mmio.cr2, 7);
		}

		//Output Idle state x (x=1,2) 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ois() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2, 8 + 2 * (Nr - 1));
		}

		//Capture/compare preloaded control 
		inline auto ccpc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2, 0);
		}

		//Capture/compare control update selection 
		inline auto ccus() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2, 2);
		}

		//Capture/compare DMA selection 
		inline auto ccds() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Ccds>(this->mmio.cr2, 3);
		}

		//Output Idle state x (x=1) 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto oisn() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2, 9 + 2 * (Nr - 1));
		}

		//Slave mode selection 
		inline auto sms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Sms, FieldSection<16, 1>, FieldSection<0, 3>>(this->mmio.smcr);
		}

		//Trigger selection 
		inline auto ts() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ts, FieldSection<20, 2>, FieldSection<4, 3>>(this->mmio.smcr);
		}

		//Master/Slave mode 
		inline auto msm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Msm>(this->mmio.smcr, 7);
		}

		//Trigger interrupt enable 
		inline auto tie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 6);
		}

		//COM DMA request enable 
		inline auto comde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 13);
		}

		//Trigger DMA request enable 
		inline auto tde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 14);
		}

		//COM interrupt enable 
		inline auto comie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 5);
		}

		//Break interrupt enable 
		inline auto bie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 7);
		}

		//Update DMA request enable 
		inline auto ude() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 8);
		}

		//Capture/Compare x (x=1) DMA request enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 9 + 1 * (Nr - 1));
		}

		//Capture/Compare x (x=1) interrupt enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 1 + 1 * (Nr - 1));
		}

		//Update interrupt enable 
		inline auto uie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 0);
		}

		//Capture/compare x (x=1,2) interrupt flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 1 + 1 * (Nr - 1));
		}

		//Trigger interrupt flag 
		inline auto tif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 6);
		}

		//Capture/Compare x (x=1,2) overcapture flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 9 + 1 * (Nr - 1));
		}

		//COM interrupt flag 
		inline auto comif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 5);
		}

		//Break x (x=1) interrupt flag 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 7 + 1 * (Nr - 1));
		}

		//Update interrupt flag 
		inline auto uif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 0);
		}

		//Capture/compare x (x=1,2) generation 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 1 + 1 * (Nr - 1));
		}

		//Trigger generation 
		inline auto tg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 6);
		}

		//Capture/Compare control update generation 
		inline auto comg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 5);
		}

		//Break x (x=1) generation 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 7 + 1 * (Nr - 1));
		}

		//Update generation 
		inline auto ug() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 0);
		}

		//Input capture y prescaler 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto icpsc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2>(this->mmio.ccmr_input, 2 + 8 * (Nr - 1));
		}

		//Input capture y filter 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto icf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.ccmr_input, 4 + 8 * (Nr - 1));
		}

		//Capture/Compare y selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Ccs>(this->mmio.ccmr_output, 0 + 8 * (Nr - 1));
		}

		//Output compare y fast enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ocfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output, 2 + 8 * (Nr - 1));
		}

		//Output compare y preload enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ocpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output, 3 + 8 * (Nr - 1));
		}

		//Output compare y mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ocm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ocm, FieldSection<16 + (8 * (Nr - 1)), 1>, FieldSection<4 + (8 * (Nr - 1)), 3>>(this->mmio.ccmr_output);
		}

		//Capture/Compare x (x=1) complementary output enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto ccne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 2 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-2) output enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto cce() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 0 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-2) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 1 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-2) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccnp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 3 + 4 * (Nr - 1));
		}

		//Dead-time generator setup 
		inline auto dtg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.bdtr, 0);
		}

		//Lock configuration 
		inline auto lock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Lock>(this->mmio.bdtr, 8);
		}

		//Off-state selection for Idle mode 
		inline auto ossi() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Ossi>(this->mmio.bdtr, 10);
		}

		//Off-state selection for Run mode 
		inline auto ossr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Ossr>(this->mmio.bdtr, 11);
		}

		//Break x (x=1) enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bke() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr, 12 + 12 * (Nr - 1));
		}

		//Break x (x=1) polarity 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bkp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkp>(this->mmio.bdtr, 13 + 12 * (Nr - 1));
		}

		//Automatic output enable 
		inline auto aoe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr, 14);
		}

		//Main output enable 
		inline auto moe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr, 15);
		}

		//Break x (x=1) filter 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto bkf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.bdtr, 16 + 4 * (Nr - 1));
		}

		//Selects TIM_TIx (x=1-2) input 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.tisel, 0 + 8 * (Nr - 1));
		}

		//DMA base address 
		inline auto dba() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 0);
		}

		//DMA burst length 
		inline auto dbl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 8);
		}

		//DMA register for burst accesses 
		inline auto dmab() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 16>(this->mmio.dmar, 0);
		}

		//TIMx_BKIN input enable 
		inline auto bkine() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1, 0);
		}

		//TIM_BRK_CMPx (x=1-2) enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bkcmpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1, 1 + 1 * (Nr - 1));
		}

		//TIMx_BKIN input polarity 
		inline auto bkinp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkinp>(this->mmio.af1, 9);
		}

		//TIM_BRK_CMPx (x=1-2) input polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bkcmpp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkinp>(this->mmio.af1, 10 + 1 * (Nr - 1));
		}

		//Clock division 
		inline auto ckd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Ckd>(this->mmio.cr1, 8);
		}

		//Counter enable 
		inline auto cen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 0);
		}

		//Update disable 
		inline auto udis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 1);
		}

		//Update request source 
		inline auto urs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Urs>(this->mmio.cr1, 2);
		}

		//One-pulse mode enabled 
		inline auto opm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 3);
		}

		//Auto-reload preload enable 
		inline auto arpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 7);
		}

		//UIF status bit remapping enable 
		inline auto uifremap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 11);
		}

		//counter value 
		inline auto cnt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.cntr, 0);
		}

		//UIF copy 
		inline auto uifcpy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr, 31);
		}

	};

	//Virtual Basic timers without CR2 register for common part of TIM_BASIC and TIM_1CH_CMP 
	namespace Tim_basic_no_cr2
	{
		using Urs = Tim_core::Urs;

	} // Tim_basic_no_cr2

	//Basic timers 
	class Tim_basic
	{
		Tim_basic() = delete;
		~Tim_basic() = delete;
		Tim_basic(Tim_basic const&) = delete;
		void operator=(Tim_basic const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint16_t cr1;
		private:
			[[maybe_unused]] const uint8_t reserved0x2to0x3[2];
		public:
			volatile uint32_t cr2;
		private:
			[[maybe_unused]] const uint8_t reserved0x8to0xB[4];
		public:
			volatile uint16_t dier;
		private:
			[[maybe_unused]] const uint8_t reserved0xEto0xF[2];
		public:
			volatile uint16_t sr;
		private:
			[[maybe_unused]] const uint8_t reserved0x12to0x13[2];
		public:
			volatile uint16_t egr;
		private:
			[[maybe_unused]] const uint8_t reserved0x16to0x23[14];
		public:
			volatile uint32_t cntr;
			volatile uint16_t psc;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Ato0x2B[2];
		public:
			volatile uint16_t arr;
		} mmio;


		// REGISTERS:

		//control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2);
		}


		//DMA/Interrupt enable register 
		inline auto dier() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier);
		}


		//control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr);
		}


		//event generation register 
		inline auto egr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.egr);
		}


		//counter 
		inline auto cntr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr);
		}


		//prescaler 
		inline auto psc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.psc);
		}


		//auto-reload register 
		inline auto arr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.arr);
		}


		// ENUMS:

		enum class Mms : uint8_t
		{
			Reset = 0x0, 	// The UG bit from the TIMx_EGR register is used as trigger output
			Enable = 0x1, 	// The counter enable signal, CNT_EN, is used as trigger output
			Update = 0x2, 	// The update event is selected as trigger output

			//The trigger output send a positive pulse when the CC1IF flag it to be set, as soon as a capture or 
			//a compare match occurred 
			ComparePulse = 0x3,
			CompareOC1 = 0x4, 	// OC1REF signal is used as trigger output
			CompareOC2 = 0x5, 	// OC2REF signal is used as trigger output
			CompareOC3 = 0x6, 	// OC3REF signal is used as trigger output
			CompareOC4 = 0x7 	// OC4REF signal is used as trigger output
		};

		using Urs = Tim_core::Urs;


		// FIELDS & FLAGS:

		//Master mode selection 
		inline auto mms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3, Mms>(this->mmio.cr2, 4);
		}

		//Update DMA request enable 
		inline auto ude() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 8);
		}

		//Update interrupt enable 
		inline auto uie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 0);
		}

		//Counter enable 
		inline auto cen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 0);
		}

		//Update disable 
		inline auto udis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 1);
		}

		//Update request source 
		inline auto urs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Urs>(this->mmio.cr1, 2);
		}

		//One-pulse mode enabled 
		inline auto opm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 3);
		}

		//Auto-reload preload enable 
		inline auto arpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 7);
		}

		//UIF status bit remapping enable 
		inline auto uifremap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 11);
		}

		//Update interrupt flag 
		inline auto uif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 0);
		}

		//Update generation 
		inline auto ug() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 0);
		}

		//counter value 
		inline auto cnt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.cntr, 0);
		}

		//UIF copy 
		inline auto uifcpy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr, 31);
		}

	};

	//General purpose 16-bit timers 
	class Tim_gp16
	{
		Tim_gp16() = delete;
		~Tim_gp16() = delete;
		Tim_gp16(Tim_gp16 const&) = delete;
		void operator=(Tim_gp16 const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint16_t cr1;
		private:
			[[maybe_unused]] const uint8_t reserved0x2to0x3[2];
		public:
			volatile uint16_t cr2;
		private:
			[[maybe_unused]] const uint8_t reserved0x6to0x7[2];
		public:
			volatile uint32_t smcr;
			volatile uint16_t dier;
		private:
			[[maybe_unused]] const uint8_t reserved0xEto0xF[2];
		public:
			volatile uint16_t sr;
		private:
			[[maybe_unused]] const uint8_t reserved0x12to0x13[2];
		public:
			volatile uint16_t egr;
		private:
			[[maybe_unused]] const uint8_t reserved0x16to0x17[2];
		public:
			union {
				volatile uint32_t ccmr_input[2];
				volatile uint32_t ccmr_output[2];
			};
			volatile uint16_t ccer;
		private:
			[[maybe_unused]] const uint8_t reserved0x22to0x23[2];
		public:
			volatile uint32_t cntr;
			volatile uint16_t psc;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Ato0x2B[2];
		public:
			volatile uint16_t arr;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Eto0x33[6];
		public:
			volatile uint16_t ccr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x36to0x37[2];
		public:
			volatile uint16_t ccr_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x3Ato0x3B[2];
		public:
			volatile uint16_t ccr_3;
		private:
			[[maybe_unused]] const uint8_t reserved0x3Eto0x3F[2];
		public:
			volatile uint16_t ccr_4;
		private:
			[[maybe_unused]] const uint8_t reserved0x42to0x47[6];
		public:
			volatile uint16_t dcr;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Ato0x4B[2];
		public:
			volatile uint16_t dmar;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Eto0x4F[2];
		public:
			volatile uint32_t oreg;
		private:
			[[maybe_unused]] const uint8_t reserved0x54to0x5F[12];
		public:
			volatile uint32_t af1;
		private:
			[[maybe_unused]] const uint8_t reserved0x64to0x67[4];
		public:
			volatile uint32_t tisel;
		} mmio;


		// REGISTERS:

		//control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1);
		}


		//control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2);
		}


		//slave mode control register 
		inline auto smcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.smcr);
		}


		//DMA/Interrupt enable register 
		inline auto dier() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr);
		}


		//event generation register 
		inline auto egr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.egr);
		}


		//capture/compare mode register 1-2 (input mode) 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccmr_input() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_input[Nr - 1]);
		}


		//capture/compare mode register 1-2 (output mode) 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccmr_output() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[Nr - 1]);
		}


		//capture/compare enable register 
		inline auto ccer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer);
		}


		//capture/compare register x (x=1-4) 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34 + ((Nr - 1) * 4);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_2);
			}
			if constexpr (Nr == 3)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_3);
			}
			if constexpr (Nr == 4)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_4);
			}
		}


		//DMA control register 
		inline auto dcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dcr);
		}


		//DMA address for full transfer 
		inline auto dmar() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dmar);
		}


		//alternate function register 1 
		inline auto af1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1);
		}


		//input selection register 
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.tisel);
		}


		//Option register 1 Note: Check Reference Manual to parse this register content 
		inline auto oreg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oreg);
		}


		//counter 
		inline auto cntr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr);
		}


		//prescaler 
		inline auto psc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.psc);
		}


		//auto-reload register 
		inline auto arr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.arr);
		}


		// ENUMS:

		enum class Dir : bool
		{
			Up = false, 	// Counter used as upcounter
			Down = true 	// Counter used as downcounter
		};

		enum class Cms : uint8_t
		{
			EdgeAligned = 0x0, 	// The counter counts up or down depending on the direction bit

			//The counter counts up and down alternatively. Output compare interrupt flags are set only when the 
			//counter is counting down. 
			CenterAligned1 = 0x1,

			//The counter counts up and down alternatively. Output compare interrupt flags are set only when the 
			//counter is counting up. 
			CenterAligned2 = 0x2,

			//The counter counts up and down alternatively. Output compare interrupt flags are set both when the 
			//counter is counting up or down. 
			CenterAligned3 = 0x3
		};

		using Ckd = Tim_1ch::Ckd;

		enum class Ccds : bool
		{
			OnCompare = false, 	// CCx DMA request sent when CCx event occurs
			OnUpdate = true 	// CCx DMA request sent when update event occurs
		};

		using Ti1s = Tim_2ch::Ti1s;

		using Filtervalue = Tim_1ch::Filtervalue;

		enum class Etps : uint8_t
		{
			Div1 = 0x0, 	// Prescaler OFF
			Div2 = 0x1, 	// ETRP frequency divided by 2
			Div4 = 0x2, 	// ETRP frequency divided by 4
			Div8 = 0x3 	// ETRP frequency divided by 8
		};

		enum class Etp : bool
		{
			NotInverted = false, 	// ETR is noninverted, active at high level or rising edge
			Inverted = true 	// ETR is inverted, active at low level or falling edge
		};

		using Ccs = Tim_1ch::Ccs;

		using Ocm = Tim_1ch::Ocm;

		using Mms = Tim_2ch::Mms;

		using Sms = Tim_2ch::Sms;

		using Ts = Tim_2ch::Ts;

		using Msm = Tim_2ch::Msm;

		using Urs = Tim_core::Urs;


		// FIELDS & FLAGS:

		//Direction 
		inline auto dir() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Dir>(this->mmio.cr1, 4);
		}

		//Center-aligned mode selection 
		inline auto cms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Cms>(this->mmio.cr1, 5);
		}

		//Clock division 
		inline auto ckd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Ckd>(this->mmio.cr1, 8);
		}

		//Counter enable 
		inline auto cen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 0);
		}

		//Update disable 
		inline auto udis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 1);
		}

		//Update request source 
		inline auto urs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Urs>(this->mmio.cr1, 2);
		}

		//One-pulse mode enabled 
		inline auto opm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 3);
		}

		//Auto-reload preload enable 
		inline auto arpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 7);
		}

		//UIF status bit remapping enable 
		inline auto uifremap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 11);
		}

		//Capture/compare DMA selection 
		inline auto ccds() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Ccds>(this->mmio.cr2, 3);
		}

		//TI1 selection 
		inline auto ti1s() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Ti1s>(this->mmio.cr2, 7);
		}

		//Master mode selection 
		inline auto mms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 3, Mms>(this->mmio.cr2, 4);
		}

		//External trigger filter 
		inline auto etf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.smcr, 8);
		}

		//External trigger prescaler 
		inline auto etps() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Etps>(this->mmio.smcr, 12);
		}

		//External clock mode 2 enable 
		inline auto ece() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.smcr, 14);
		}

		//External trigger polarity 
		inline auto etp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Etp>(this->mmio.smcr, 15);
		}

		//Slave mode selection 
		inline auto sms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Sms, FieldSection<16, 1>, FieldSection<0, 3>>(this->mmio.smcr);
		}

		//Trigger selection 
		inline auto ts() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ts, FieldSection<20, 2>, FieldSection<4, 3>>(this->mmio.smcr);
		}

		//Master/Slave mode 
		inline auto msm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Msm>(this->mmio.smcr, 7);
		}

		//Capture/Compare x (x=1-4) interrupt enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 1 + 1 * (Nr - 1));
		}

		//Trigger interrupt enable 
		inline auto tie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 6);
		}

		//Capture/Compare x (x=1-4) DMA request enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 9 + 1 * (Nr - 1));
		}

		//Trigger DMA request enable 
		inline auto tde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 14);
		}

		//Update DMA request enable 
		inline auto ude() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 8);
		}

		//Update interrupt enable 
		inline auto uie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 0);
		}

		//Capture/compare x (x=1-4) interrupt flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 1 + 1 * (Nr - 1));
		}

		//Trigger interrupt flag 
		inline auto tif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 6);
		}

		//Capture/Compare x (x=1-4) overcapture flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 9 + 1 * (Nr - 1));
		}

		//Update interrupt flag 
		inline auto uif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 0);
		}

		//Capture/compare x (x=1-4) generation 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 1 + 1 * (Nr - 1));
		}

		//Trigger generation 
		inline auto tg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 6);
		}

		//Update generation 
		inline auto ug() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 0);
		}

		//Input capture y prescaler 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto icpsc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2>(this->mmio.ccmr_input[(Nr - 1) / 2], 2 + 8 * ((Nr - 1) % 2));
		}

		//Input capture y filter 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto icf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.ccmr_input[(Nr - 1) / 2], 4 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ocm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ocm, FieldSection<16 + (8 * ((Nr - 1) % 2)), 1>, FieldSection<4 + (8 * ((Nr - 1) % 2)), 3>>(this->mmio.ccmr_output[(Nr - 1) / 2]);
		}

		//Output compare y clear enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto occe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 7 + 8 * ((Nr - 1) % 2));
		}

		//Capture/Compare y selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Ccs>(this->mmio.ccmr_output[(Nr - 1) / 2], 0 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y fast enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ocfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 2 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y preload enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ocpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 3 + 8 * ((Nr - 1) % 2));
		}

		//Capture/Compare x (x=1-4) output enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto cce() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 0 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-4) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 1 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-4) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccnp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 3 + 4 * (Nr - 1));
		}

		//DMA base address 
		inline auto dba() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 0);
		}

		//DMA burst length 
		inline auto dbl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 8);
		}

		//DMA register for burst accesses 
		inline auto dmab() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 16>(this->mmio.dmar, 0);
		}

		//etr_in source selection 
		inline auto etrsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.af1, 14);
		}

		//Selects TIM_TIx (x=1-4) input 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.tisel, 0 + 8 * (Nr - 1));
		}

		//counter value 
		inline auto cnt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.cntr, 0);
		}

		//UIF copy 
		inline auto uifcpy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr, 31);
		}

	};

	//General purpose 32-bit timers 
	class Tim_gp32
	{
		Tim_gp32() = delete;
		~Tim_gp32() = delete;
		Tim_gp32(Tim_gp32 const&) = delete;
		void operator=(Tim_gp32 const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint16_t cr1;
		private:
			[[maybe_unused]] const uint8_t reserved0x2to0x3[2];
		public:
			volatile uint16_t cr2;
		private:
			[[maybe_unused]] const uint8_t reserved0x6to0x7[2];
		public:
			volatile uint32_t smcr;
			volatile uint16_t dier;
		private:
			[[maybe_unused]] const uint8_t reserved0xEto0xF[2];
		public:
			volatile uint16_t sr;
		private:
			[[maybe_unused]] const uint8_t reserved0x12to0x13[2];
		public:
			volatile uint16_t egr;
		private:
			[[maybe_unused]] const uint8_t reserved0x16to0x17[2];
		public:
			union {
				volatile uint32_t ccmr_input[2];
				volatile uint32_t ccmr_output[2];
			};
			volatile uint16_t ccer;
		private:
			[[maybe_unused]] const uint8_t reserved0x22to0x23[2];
		public:
			volatile uint32_t cntr;
			volatile uint16_t psc;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Ato0x2B[2];
		public:
			volatile uint32_t arr;
		private:
			[[maybe_unused]] const uint8_t reserved0x30to0x33[4];
		public:
			volatile uint32_t ccr[4];
		private:
			[[maybe_unused]] const uint8_t reserved0x44to0x47[4];
		public:
			volatile uint16_t dcr;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Ato0x4B[2];
		public:
			volatile uint16_t dmar;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Eto0x4F[2];
		public:
			volatile uint32_t oreg;
		private:
			[[maybe_unused]] const uint8_t reserved0x54to0x5F[12];
		public:
			volatile uint32_t af1;
		private:
			[[maybe_unused]] const uint8_t reserved0x64to0x67[4];
		public:
			volatile uint32_t tisel;
		} mmio;


		// REGISTERS:

		//counter 
		inline auto cntr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr);
		}


		//auto-reload register 
		inline auto arr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.arr);
		}


		//capture/compare register x (x=1-4) 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccr[Nr - 1]);
		}


		//control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1);
		}


		//control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr2);
		}


		//slave mode control register 
		inline auto smcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.smcr);
		}


		//DMA/Interrupt enable register 
		inline auto dier() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr);
		}


		//event generation register 
		inline auto egr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.egr);
		}


		//capture/compare mode register 1-2 (input mode) 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccmr_input() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_input[Nr - 1]);
		}


		//capture/compare mode register 1-2 (output mode) 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccmr_output() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[Nr - 1]);
		}


		//capture/compare enable register 
		inline auto ccer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer);
		}


		//DMA control register 
		inline auto dcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dcr);
		}


		//DMA address for full transfer 
		inline auto dmar() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dmar);
		}


		//alternate function register 1 
		inline auto af1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1);
		}


		//input selection register 
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.tisel);
		}


		//Option register 1 Note: Check Reference Manual to parse this register content 
		inline auto oreg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oreg);
		}


		//prescaler 
		inline auto psc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.psc);
		}


		// ENUMS:

		using Dir = Tim_gp16::Dir;

		using Cms = Tim_gp16::Cms;

		using Ckd = Tim_1ch::Ckd;

		using Urs = Tim_core::Urs;

		using Ccds = Tim_gp16::Ccds;

		using Ti1s = Tim_2ch::Ti1s;

		using Mms = Tim_2ch::Mms;

		using Filtervalue = Tim_1ch::Filtervalue;

		using Etps = Tim_gp16::Etps;

		using Etp = Tim_gp16::Etp;

		using Sms = Tim_2ch::Sms;

		using Ts = Tim_2ch::Ts;

		using Msm = Tim_2ch::Msm;

		using Ccs = Tim_1ch::Ccs;

		using Ocm = Tim_1ch::Ocm;


		// FIELDS & FLAGS:

		//counter value 
		inline auto cnt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 31>(this->mmio.cntr, 0);
		}

		//UIF copy 
		inline auto uifcpy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr, 31);
		}

		//Direction 
		inline auto dir() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Dir>(this->mmio.cr1, 4);
		}

		//Center-aligned mode selection 
		inline auto cms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Cms>(this->mmio.cr1, 5);
		}

		//Clock division 
		inline auto ckd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Ckd>(this->mmio.cr1, 8);
		}

		//Counter enable 
		inline auto cen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 0);
		}

		//Update disable 
		inline auto udis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 1);
		}

		//Update request source 
		inline auto urs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Urs>(this->mmio.cr1, 2);
		}

		//One-pulse mode enabled 
		inline auto opm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 3);
		}

		//Auto-reload preload enable 
		inline auto arpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 7);
		}

		//UIF status bit remapping enable 
		inline auto uifremap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 11);
		}

		//Capture/compare DMA selection 
		inline auto ccds() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Ccds>(this->mmio.cr2, 3);
		}

		//TI1 selection 
		inline auto ti1s() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Ti1s>(this->mmio.cr2, 7);
		}

		//Master mode selection 
		inline auto mms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 3, Mms>(this->mmio.cr2, 4);
		}

		//External trigger filter 
		inline auto etf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.smcr, 8);
		}

		//External trigger prescaler 
		inline auto etps() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Etps>(this->mmio.smcr, 12);
		}

		//External clock mode 2 enable 
		inline auto ece() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.smcr, 14);
		}

		//External trigger polarity 
		inline auto etp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Etp>(this->mmio.smcr, 15);
		}

		//Slave mode selection 
		inline auto sms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Sms, FieldSection<16, 1>, FieldSection<0, 3>>(this->mmio.smcr);
		}

		//Trigger selection 
		inline auto ts() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ts, FieldSection<20, 2>, FieldSection<4, 3>>(this->mmio.smcr);
		}

		//Master/Slave mode 
		inline auto msm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Msm>(this->mmio.smcr, 7);
		}

		//Capture/Compare x (x=1-4) interrupt enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 1 + 1 * (Nr - 1));
		}

		//Trigger interrupt enable 
		inline auto tie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 6);
		}

		//Capture/Compare x (x=1-4) DMA request enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 9 + 1 * (Nr - 1));
		}

		//Trigger DMA request enable 
		inline auto tde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 14);
		}

		//Update DMA request enable 
		inline auto ude() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 8);
		}

		//Update interrupt enable 
		inline auto uie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 0);
		}

		//Capture/compare x (x=1-4) interrupt flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 1 + 1 * (Nr - 1));
		}

		//Trigger interrupt flag 
		inline auto tif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 6);
		}

		//Capture/Compare x (x=1-4) overcapture flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 9 + 1 * (Nr - 1));
		}

		//Update interrupt flag 
		inline auto uif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.sr, 0);
		}

		//Capture/compare x (x=1-4) generation 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 1 + 1 * (Nr - 1));
		}

		//Trigger generation 
		inline auto tg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 6);
		}

		//Update generation 
		inline auto ug() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 0);
		}

		//Input capture y prescaler 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto icpsc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2>(this->mmio.ccmr_input[(Nr - 1) / 2], 2 + 8 * ((Nr - 1) % 2));
		}

		//Input capture y filter 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto icf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.ccmr_input[(Nr - 1) / 2], 4 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ocm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ocm, FieldSection<16 + (8 * ((Nr - 1) % 2)), 1>, FieldSection<4 + (8 * ((Nr - 1) % 2)), 3>>(this->mmio.ccmr_output[(Nr - 1) / 2]);
		}

		//Output compare y clear enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto occe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 7 + 8 * ((Nr - 1) % 2));
		}

		//Capture/Compare y selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Ccs>(this->mmio.ccmr_output[(Nr - 1) / 2], 0 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y fast enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ocfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 2 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y preload enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ocpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 3 + 8 * ((Nr - 1) % 2));
		}

		//Capture/Compare x (x=1-4) output enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto cce() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 0 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-4) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 1 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-4) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccnp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccer, 3 + 4 * (Nr - 1));
		}

		//DMA base address 
		inline auto dba() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 0);
		}

		//DMA burst length 
		inline auto dbl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 8);
		}

		//DMA register for burst accesses 
		inline auto dmab() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 16>(this->mmio.dmar, 0);
		}

		//etr_in source selection 
		inline auto etrsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.af1, 14);
		}

		//Selects TIM_TIx (x=1-4) input 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.tisel, 0 + 8 * (Nr - 1));
		}

	};

	//Advanced Control timers 
	class Tim_adv
	{
		Tim_adv() = delete;
		~Tim_adv() = delete;
		Tim_adv(Tim_adv const&) = delete;
		void operator=(Tim_adv const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint16_t cr1;
		private:
			[[maybe_unused]] const uint8_t reserved0x2to0x3[2];
		public:
			volatile uint32_t cr2;
			volatile uint32_t smcr;
			volatile uint16_t dier;
		private:
			[[maybe_unused]] const uint8_t reserved0xEto0xF[2];
		public:
			volatile uint32_t sr;
			volatile uint16_t egr;
		private:
			[[maybe_unused]] const uint8_t reserved0x16to0x17[2];
		public:
			union {
				volatile uint32_t ccmr_input[2];
				volatile uint32_t ccmr_output[2];
			};
			volatile uint32_t ccer;
			volatile uint32_t cntr;
			volatile uint16_t psc;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Ato0x2B[2];
		public:
			volatile uint16_t arr;
		private:
			[[maybe_unused]] const uint8_t reserved0x2Eto0x2F[2];
		public:
			union {
				volatile uint16_t rcr;
				volatile uint16_t rep;
			};
		private:
			[[maybe_unused]] const uint8_t reserved0x32to0x33[2];
		public:
			volatile uint16_t ccr_1;
		private:
			[[maybe_unused]] const uint8_t reserved0x36to0x37[2];
		public:
			volatile uint16_t ccr_2;
		private:
			[[maybe_unused]] const uint8_t reserved0x3Ato0x3B[2];
		public:
			volatile uint16_t ccr_3;
		private:
			[[maybe_unused]] const uint8_t reserved0x3Eto0x3F[2];
		public:
			volatile uint16_t ccr_4;
		private:
			[[maybe_unused]] const uint8_t reserved0x42to0x43[2];
		public:
			volatile uint32_t bdtr;
			volatile uint16_t dcr;
		private:
			[[maybe_unused]] const uint8_t reserved0x4Ato0x4B[2];
		public:
			volatile uint32_t dmar;
			volatile uint32_t oreg;
			volatile uint32_t ccmr_output_3;
			volatile uint32_t ccr_5;
			volatile uint32_t ccr_6;
			volatile uint32_t af1;
			volatile uint32_t af2;
			volatile uint32_t tisel;
		} mmio;


		// REGISTERS:

		//control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1);
		}


		//control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2);
		}


		//slave mode control register 
		inline auto smcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.smcr);
		}


		//DMA/Interrupt enable register 
		inline auto dier() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr);
		}


		//event generation register 
		inline auto egr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.egr);
		}


		//capture/compare mode register 1-2 (input mode) 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccmr_input() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_input[Nr - 1]);
		}


		//capture/compare mode register 1-2 (output mode) 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ccmr_output() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + ((Nr - 1) * 4);
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[Nr - 1]);
		}


		//capture/compare enable register 
		inline auto ccer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccer);
		}


		//repetition counter register 
		inline auto rcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.rcr);
		}


		//repetition counter 
		inline auto rep() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.rep);
		}


		//capture/compare register x (x=1-4) 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34 + ((Nr - 1) * 4);
			if constexpr (Nr == 1)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_1);
			}
			if constexpr (Nr == 2)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_2);
			}
			if constexpr (Nr == 3)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_3);
			}
			if constexpr (Nr == 4)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.ccr_4);
			}
		}


		//break and dead-time register 
		inline auto bdtr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr);
		}


		//DMA address for full transfer 
		inline auto dmar() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.dmar);
		}


		//capture/compare mode register 3 
		template<int Nr = 3> requires (Nr >= 3 && Nr <= 3)
		inline auto ccmr_output() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54 + ((Nr - 3) * 0);
			if constexpr (Nr == 3)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output_3);
			}
		}


		//capture/compare register 6 
		template<int Nr = 6> requires (Nr >= 6 && Nr <= 6)
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C + ((Nr - 6) * 0);
			if constexpr (Nr == 6)
			{
				return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccr_6);
			}
		}


		//alternate function register 1 
		inline auto af1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1);
		}


		//alternate function register 2 
		inline auto af2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x64;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af2);
		}


		//input selection register 
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.tisel);
		}


		//DMA control register 
		inline auto dcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dcr);
		}


		//Option register 1 Note: Check Reference Manual to parse this register content 
		inline auto oreg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oreg);
		}


		//counter 
		inline auto cntr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr);
		}


		//prescaler 
		inline auto psc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.psc);
		}


		//auto-reload register 
		inline auto arr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.arr);
		}


		// ENUMS:

		enum class Dir : bool
		{
			Up = false, 	// Counter used as upcounter
			Down = true 	// Counter used as downcounter
		};

		enum class Cms : uint8_t
		{
			EdgeAligned = 0x0, 	// The counter counts up or down depending on the direction bit

			//The counter counts up and down alternatively. Output compare interrupt flags are set only when the 
			//counter is counting down. 
			CenterAligned1 = 0x1,

			//The counter counts up and down alternatively. Output compare interrupt flags are set only when the 
			//counter is counting up. 
			CenterAligned2 = 0x2,

			//The counter counts up and down alternatively. Output compare interrupt flags are set both when the 
			//counter is counting up or down. 
			CenterAligned3 = 0x3
		};

		using Ckd = Tim_1ch::Ckd;

		using Urs = Tim_core::Urs;

		enum class Mms2 : uint8_t
		{
			Reset = 0x0, 	// The UG bit from the TIMx_EGR register is used as TRGO2
			Enable = 0x1, 	// The counter enable signal, CNT_EN, is used as TRGO2
			Update = 0x2, 	// The update event is selected as TRGO2

			//TRGO2 send a positive pulse when the CC1IF flag it to be set, as soon as a capture or a compare 
			//match occurred 
			ComparePulse = 0x3,
			CompareOC1 = 0x4, 	// OC1REF signal is used as TRGO2
			CompareOC2 = 0x5, 	// OC2REF signal is used as TRGO2
			CompareOC3 = 0x6, 	// OC3REF signal is used as TRGO2
			CompareOC4 = 0x7, 	// OC4REF signal is used as TRGO2
			CompareOC5 = 0x8, 	// OC5REF signal is used as TRGO2
			CompareOC6 = 0x9, 	// OC6REF signal is used as TRGO2
			ComparePulse_OC4 = 0xA, 	// OC4REF rising or falling edges generate pulses on TRGO2
			ComparePulse_OC6 = 0xB, 	// OC6REF rising or falling edges generate pulses on TRGO2
			ComparePulse_OC4_Or_OC6_Rising = 0xC, 	// OC4REF or OC6REF rising edges generate pulses on TRGO2
			ComparePulse_OC4_Rising_Or_OC6_Falling = 0xD, 	// OC4REF rising or OC6REF falling edges generate pulses on TRGO2
			ComparePulse_OC5_Or_OC6_Rising = 0xE, 	// OC5REF or OC6REF rising edges generate pulses on TRGO2
			ComparePulse_OC5_Rising_Or_OC6_Falling = 0xF 	// OC5REF rising or OC6REF falling edges generate pulses on TRGO2
		};

		using Filtervalue = Tim_1ch::Filtervalue;

		enum class Etps : uint8_t
		{
			Div1 = 0x0, 	// Prescaler OFF
			Div2 = 0x1, 	// ETRP frequency divided by 2
			Div4 = 0x2, 	// ETRP frequency divided by 4
			Div8 = 0x3 	// ETRP frequency divided by 8
		};

		enum class Etp : bool
		{
			NotInverted = false, 	// ETR is noninverted, active at high level or rising edge
			Inverted = true 	// ETR is inverted, active at low level or falling edge
		};

		using Sms = Tim_2ch_cmp::Sms;

		using Ts = Tim_2ch_cmp::Ts;

		using Msm = Tim_2ch_cmp::Msm;

		using Ccs = Tim_1ch::Ccs;

		using Ocm = Tim_1ch::Ocm;

		using Bkp = Tim_1ch_cmp::Bkp;

		enum class Gc5c : bool
		{
			NoEffect = false, 	// No effect of TIM_OC5REF on TIM_OCxREFC (x=1-3)
			LogicalAND = true 	// TIM_OCxREFC is the logical AND of TIM_OCxREF and TIM_OC5REF
		};

		using Bkinp = Tim_1ch_cmp::Bkinp;

		using Mms = Tim_2ch_cmp::Mms;

		using Ti1s = Tim_2ch_cmp::Ti1s;

		using Ccds = Tim_1ch_cmp::Ccds;

		using Lock = Tim_1ch_cmp::Lock;

		using Ossi = Tim_1ch_cmp::Ossi;

		using Ossr = Tim_1ch_cmp::Ossr;


		// FIELDS & FLAGS:

		//Direction 
		inline auto dir() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Dir>(this->mmio.cr1, 4);
		}

		//Center-aligned mode selection 
		inline auto cms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Cms>(this->mmio.cr1, 5);
		}

		//Clock division 
		inline auto ckd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 2, Ckd>(this->mmio.cr1, 8);
		}

		//Counter enable 
		inline auto cen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 0);
		}

		//Update disable 
		inline auto udis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 1);
		}

		//Update request source 
		inline auto urs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t, Urs>(this->mmio.cr1, 2);
		}

		//One-pulse mode enabled 
		inline auto opm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 3);
		}

		//Auto-reload preload enable 
		inline auto arpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 7);
		}

		//UIF status bit remapping enable 
		inline auto uifremap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.cr1, 11);
		}

		//Output Idle state x (x=1-6) 
		template<int Nr> requires (Nr >= 1 && Nr <= 6)
		inline auto ois() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 8 + 2 * (Nr - 1));
		}

		//Output Idle state x N x (x=1-4) 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto oisn() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 9 + 2 * (Nr - 1));
		}

		//Master mode selection 2 
		inline auto mms2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Mms2>(this->mmio.cr2, 20);
		}

		//Master mode selection 
		inline auto mms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3, Mms>(this->mmio.cr2, 4);
		}

		//TI1 selection 
		inline auto ti1s() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Ti1s>(this->mmio.cr2, 7);
		}

		//Capture/compare preloaded control 
		inline auto ccpc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 0);
		}

		//Capture/compare control update selection 
		inline auto ccus() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 2);
		}

		//Capture/compare DMA selection 
		inline auto ccds() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Ccds>(this->mmio.cr2, 3);
		}

		//External trigger filter 
		inline auto etf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.smcr, 8);
		}

		//External trigger prescaler 
		inline auto etps() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Etps>(this->mmio.smcr, 12);
		}

		//External clock mode 2 enable 
		inline auto ece() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.smcr, 14);
		}

		//External trigger polarity 
		inline auto etp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Etp>(this->mmio.smcr, 15);
		}

		//Slave mode selection 
		inline auto sms() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Sms, FieldSection<16, 1>, FieldSection<0, 3>>(this->mmio.smcr);
		}

		//Trigger selection 
		inline auto ts() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ts, FieldSection<20, 2>, FieldSection<4, 3>>(this->mmio.smcr);
		}

		//Master/Slave mode 
		inline auto msm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Msm>(this->mmio.smcr, 7);
		}

		//Capture/Compare x (x=1-4) interrupt enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 1 + 1 * (Nr - 1));
		}

		//Capture/Compare x (x=1-4) DMA request enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 9 + 1 * (Nr - 1));
		}

		//Trigger interrupt enable 
		inline auto tie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 6);
		}

		//COM DMA request enable 
		inline auto comde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 13);
		}

		//Trigger DMA request enable 
		inline auto tde() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 14);
		}

		//COM interrupt enable 
		inline auto comie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 5);
		}

		//Break interrupt enable 
		inline auto bie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 7);
		}

		//Update DMA request enable 
		inline auto ude() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 8);
		}

		//Update interrupt enable 
		inline auto uie() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dier, 0);
		}

		//Capture/compare x (x=1-4) interrupt flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 1 + 1 * (Nr - 1));
		}

		//Break x (x=1,2) interrupt flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 7 + 1 * (Nr - 1));
		}

		//Capture/Compare x (x=1-4) overcapture flag 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 9 + 1 * (Nr - 1));
		}

		//System break interrupt flag 
		inline auto sbif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 13);
		}

		//Capture/compare x (x=5-6) interrupt flag 
		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto ccif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 16 + 1 * (Nr - 5));
		}

		//Trigger interrupt flag 
		inline auto tif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 6);
		}

		//COM interrupt flag 
		inline auto comif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 5);
		}

		//Update interrupt flag 
		inline auto uif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 0);
		}

		//Capture/compare x (x=1-4) generation 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 1 + 1 * (Nr - 1));
		}

		//Break x (x=1-2) generation 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 7 + 1 * (Nr - 1));
		}

		//Trigger generation 
		inline auto tg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 6);
		}

		//Capture/Compare control update generation 
		inline auto comg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 5);
		}

		//Update generation 
		inline auto ug() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint16_t, 0x0>(this->mmio.egr, 0);
		}

		//Input capture y prescaler 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto icpsc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2>(this->mmio.ccmr_input[(Nr - 1) / 2], 2 + 8 * ((Nr - 1) % 2));
		}

		//Input capture y filter 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto icf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.ccmr_input[(Nr - 1) / 2], 4 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ocm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ocm, FieldSection<16 + (8 * ((Nr - 1) % 2)), 1>, FieldSection<4 + (8 * ((Nr - 1) % 2)), 3>>(this->mmio.ccmr_output[(Nr - 1) / 2]);
		}

		//Output compare y clear enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto occe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 7 + 8 * ((Nr - 1) % 2));
		}

		//Capture/Compare y selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Ccs>(this->mmio.ccmr_output[(Nr - 1) / 2], 0 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y fast enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ocfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 2 + 8 * ((Nr - 1) % 2));
		}

		//Output compare y preload enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ocpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18 + (((Nr - 1) / 2) * 4);
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output[(Nr - 1) / 2], 3 + 8 * ((Nr - 1) % 2));
		}

		//Capture/Compare x (x=1-6) output enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 6)
		inline auto cce() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccer, 0 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-6) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 6)
		inline auto ccp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccer, 1 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-3) complementary output enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 3)
		inline auto ccne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccer, 2 + 4 * (Nr - 1));
		}

		//Capture/Compare x (x=1-4) output Polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto ccnp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccer, 3 + 4 * (Nr - 1));
		}

		//Break x (x=1,2) enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bke() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr, 12 + 12 * (Nr - 1));
		}

		//Break x (x=1,2) polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bkp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkp>(this->mmio.bdtr, 13 + 12 * (Nr - 1));
		}

		//Break x (x=1,2) filter 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bkf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Filtervalue>(this->mmio.bdtr, 16 + 4 * (Nr - 1));
		}

		//Dead-time generator setup 
		inline auto dtg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.bdtr, 0);
		}

		//Lock configuration 
		inline auto lock() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Lock>(this->mmio.bdtr, 8);
		}

		//Off-state selection for Idle mode 
		inline auto ossi() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Ossi>(this->mmio.bdtr, 10);
		}

		//Off-state selection for Run mode 
		inline auto ossr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Ossr>(this->mmio.bdtr, 11);
		}

		//Automatic output enable 
		inline auto aoe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr, 14);
		}

		//Main output enable 
		inline auto moe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdtr, 15);
		}

		//Output compare x (x=5,6) fast enable 
		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto ocfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54 + (((Nr - 5) / 2) * 0);
			if constexpr(((Nr - 5) / 2) == 0)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output_3, 2 + 8 * ((Nr - 5) % 2));
			}
		}

		//Output compare x (x=5,6) preload enable 
		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto ocpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54 + (((Nr - 5) / 2) * 0);
			if constexpr(((Nr - 5) / 2) == 0)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output_3, 3 + 8 * ((Nr - 5) % 2));
			}
		}

		//Output compare x (x=5,6) mode 
		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto ocm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54 + (((Nr - 5) / 2) * 0);
			if constexpr(((Nr - 5) / 2) == 0)
			{
				return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Ocm, FieldSection<16 + (8 * ((Nr - 5) % 2)), 1>, FieldSection<4 + (8 * ((Nr - 5) % 2)), 3>>(this->mmio.ccmr_output_3);
			}
		}

		//Output compare x (x=5,6) clear enable 
		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto occe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54 + (((Nr - 5) / 2) * 0);
			if constexpr(((Nr - 5) / 2) == 0)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccmr_output_3, 7 + 8 * ((Nr - 5) % 2));
			}
		}

		//Capture/Compare 5 value 
		template<int Nr> requires (Nr >= 5 && Nr <= 5)
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x58 + (((Nr - 5) / 1) * 0);
			if constexpr(((Nr - 5) / 1) == 0)
			{
				return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.ccr_5, 0 + 16 * ((Nr - 5) % 1));
			}
		}

		//Group channel 5 and channel x (x=1-3) 
		template<int Nr> requires (Nr >= 5 && Nr <= 7)
		inline auto gc5c() noexcept
		{
			constexpr unsigned int AdrOffset = 0x58 + (((Nr - 5) / 3) * 0);
			if constexpr(((Nr - 5) / 3) == 0)
			{
				return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Gc5c>(this->mmio.ccr_5, 29 + 1 * ((Nr - 5) % 3));
			}
		}

		//etr_in source selection 
		inline auto etrsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.af1, 14);
		}

		//TIMx_BKIN input enable 
		inline auto bkine() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1, 0);
		}

		//TIM_BRK_CMPx (x=1-2) enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bkcmpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af1, 1 + 1 * (Nr - 1));
		}

		//TIMx_BKIN input polarity 
		inline auto bkinp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkinp>(this->mmio.af1, 9);
		}

		//TIM_BRK_CMPx (x=1-2) input polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto bkcmpp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkinp>(this->mmio.af1, 10 + 1 * (Nr - 1));
		}

		//TIMx_BKIN2 input enable 
		inline auto bk2ine() noexcept
		{
			constexpr unsigned int AdrOffset = 0x64;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af2, 0);
		}

		//TIM_BRK2_CMPx (x=1-8) enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 3)
		inline auto bk2cmpe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x64;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.af2, 1 + 1 * (Nr - 1));
		}

		//TIMx_BK2IN input polarity 
		inline auto bk2inp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x64;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkinp>(this->mmio.af2, 9);
		}

		//TIM_BRK2_CMPx (x=1-4) input polarity 
		template<int Nr> requires (Nr >= 1 && Nr <= 3)
		inline auto bk2cmpp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x64;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Bkinp>(this->mmio.af2, 10 + 1 * (Nr - 1));
		}

		//Selects TIM_TIx (x=1-4) input 
		template<int Nr> requires (Nr >= 1 && Nr <= 4)
		inline auto tisel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x68;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.tisel, 0 + 8 * (Nr - 1));
		}

		//DMA base address 
		inline auto dba() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 0);
		}

		//DMA burst length 
		inline auto dbl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Field<RegisterID<AdrOffset, Mmio>, uint16_t, 5>(this->mmio.dcr, 8);
		}

		//counter value 
		inline auto cnt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.cntr, 0);
		}

		//UIF copy 
		inline auto uifcpy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cntr, 31);
		}

	};

} // mycel::mmio
