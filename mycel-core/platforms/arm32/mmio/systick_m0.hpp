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


namespace mycel::mmio::systick_m0
{
	//Optional system timer, SysTick 
	class Systick
	{
		Systick() = delete;
		~Systick() = delete;
		Systick(Systick const&) = delete;
		void operator=(Systick const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t csr;
			volatile uint32_t rvr;
			volatile uint32_t cvr;
			volatile const uint32_t calib;
		} mmio;


		// REGISTERS:

		//SysTick Control and Status Register 
		inline auto csr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr);
		}


		//SysTick Reload Value Register 
		inline auto rvr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rvr);
		}


		//SysTick Current Value Register 
		inline auto cvr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cvr);
		}


		//SysTick Calibration Value Register 
		inline auto calib() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.calib);
		}


		// ENUMS:

		enum class Clocksource : bool
		{
			REFERENCE_CLOCK = false,
			PROCESSOR_CLOCK = true
		};


		// FIELDS & FLAGS:

		//Enables the counter 
		inline auto enable() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 0);
		}

		//Enables SysTick exception request 
		inline auto tickint() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 1);
		}

		//Selects the SysTick timer clock source 
		inline auto clksource() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Clocksource>(this->mmio.csr, 2);
		}

		//Returns 1 if timer counted to 0 since the last read of this register 
		inline auto countflag() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 16);
		}

		//Value to load into the SYST_CVR when the counter is enabled and when it reaches 0 
		inline auto reload() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 24>(this->mmio.rvr, 0);
		}

		//Reads return the current value of the SysTick counter. A write of any value clears the field to 0, 
		//and also clears the COUNTFLAG bit to 0 
		inline auto current() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 24>(this->mmio.cvr, 0);
		}

		//Reload value for 10ms (100Hz) timing, subject to system clock skew errors. If the value reads as 
		//zero, the calibration value is not known 
		inline auto tenms() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 24>(this->mmio.calib, 1);
		}

		//Indicates whether the TENMS value is exact. 0 = TENMS value is exact, 1 = TENMS value is inexact, 
		//or not given. An inexact TENMS value can affect the suitability of SysTick as a software real time 
		//clock 
		inline auto skew() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.calib, 30);
		}

		//Indicates whether the device provides a reference clock to the processor 
		inline auto noref() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.calib, 31);
		}

	};

} // mycel::mmio
