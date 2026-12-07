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


namespace mycel::mmio::scb_m0
{
	//System Control Block 
	class Scb
	{
		Scb() = delete;
		~Scb() = delete;
		Scb(Scb const&) = delete;
		void operator=(Scb const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile const uint32_t cpuid;
			volatile uint32_t icsr;
		private:
			[[maybe_unused]] const uint8_t reserved0x8to0xB[4];
		public:
			volatile uint32_t aircr;
			volatile uint32_t scr;
			volatile const uint32_t ccr;
		private:
			[[maybe_unused]] const uint8_t reserved0x18to0x1B[4];
		public:
			volatile uint32_t shpr2;
			volatile uint32_t shpr3;
		} mmio;


		// REGISTERS:

		//CPUID Register 
		inline auto cpuid() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cpuid);
		}


		//Interrupt Control and State Register 
		inline auto icsr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icsr);
		}


		//Application Interrupt and Reset Control Register 
		inline auto aircr() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.aircr);
		}


		//System Control Register 
		inline auto scr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.scr);
		}


		//Configuration and Control Register 
		inline auto ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccr);
		}


		//System Handler Priority Register 2 
		inline auto shpr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.shpr2);
		}


		//System Handler Priority Register 3 
		inline auto shpr3() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.shpr3);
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

		//Revision number, the p value in the rnpn product revision identifier. 0x0 corresponds to patch 0 
		inline auto revision() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.cpuid, 0);
		}

		//Part number of the processor. 0xC20 corresponds to Cortex-M0 
		inline auto partno() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 12>(this->mmio.cpuid, 4);
		}

		//Constant that defines the architecture of the processor. 0xC corresponds to ARMv6-M architecture 
		inline auto constant() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.cpuid, 16);
		}

		//Variant number, the r value in the rnpn product revision identifier. 0x0 corresponds to revision 0 
		inline auto variant() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.cpuid, 20);
		}

		//Implementer code. 0x41 corresponds to ARM 
		inline auto implementer() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.cpuid, 24);
		}

		//Contains the active exception number. 0 = Thread mode, Nonzero = The exception number[a] of the 
		//currently active exception. 
		inline auto vectactive() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 6>(this->mmio.icsr, 0);
		}

		//Indicates the exception number of the highest priority pending enabled exception 
		inline auto vectpending() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 6>(this->mmio.icsr, 12);
		}

		//Interrupt pending flag, excluding NMI and Faults 
		inline auto isrpending() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icsr, 22);
		}

		//SysTick exception clear-pending bit 
		inline auto pendstclr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icsr, 25);
		}

		//SysTick exception set-pending bit 
		inline auto pendstset() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icsr, 26);
		}

		//PendSV clear-pending bit 
		inline auto pendsvclr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icsr, 27);
		}

		//PendSV set-pending bit 
		inline auto pendsvset() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icsr, 28);
		}

		//NMI set-pending bit 
		inline auto nmipendset() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icsr, 31);
		}

		//System reset request 
		inline auto sysresetreq() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.aircr, 2);
		}

		//Data endianness implemented 
		inline auto endianess() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.aircr, 12);
		}

		//Register key. On writes, write 0x05FA to VECTKEY, otherwise the write is ignored. 
		inline auto vectkey() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.aircr, 16);
		}

		//Indicates sleep-on-exit when returning from Handler mode to Thread mode 
		inline auto sleeponexit() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.scr, 1);
		}

		//Controls whether the processor uses sleep or deep sleep as its low power mode 
		inline auto sleepdeep() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.scr, 2);
		}

		//Send Event on Pending bit 
		inline auto sevonpend() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.scr, 4);
		}

		//Always reads as one, indicates that all unaligned accesses generate a HardFault 
		inline auto unalign_trp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccr, 3);
		}

		//Always reads as one, indicates 8-byte stack alignment on exception entry 
		inline auto stkalign() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccr, 9);
		}

		//Priority of system handler 11, SVCall 
		inline auto svcall_priority() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8, Priority>(this->mmio.shpr2, 24);
		}

		//Priority of system handler 15, SysTick exception 
		inline auto systick_priority() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8, Priority>(this->mmio.shpr3, 24);
		}

		//Priority of system handler 14, PendSV 
		inline auto pendsv_priority() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8, Priority>(this->mmio.shpr3, 16);
		}

	};

} // mycel::mmio
