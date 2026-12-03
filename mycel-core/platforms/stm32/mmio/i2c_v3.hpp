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


namespace mycel::mmio::i2c_v3
{
	//Inter-integrated circuit 
	class I2c
	{
		I2c() = delete;
		~I2c() = delete;
		I2c(I2c const&) = delete;
		void operator=(I2c const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t cr1;
			volatile uint32_t cr2;
			volatile uint32_t oar1;
			volatile uint32_t oar2;
			volatile uint32_t timingr;
			volatile uint32_t timeoutr;
			volatile uint32_t isr;
			volatile uint32_t icr;
			volatile const uint32_t pecr;
			volatile const uint32_t rxdr;
			volatile uint32_t txdr;
		} mmio;


		// REGISTERS:

		//Control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1);
		}


		//Control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2);
		}


		//Own address register 1 
		inline auto oar1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oar1);
		}


		//Own address register 2 
		inline auto oar2() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oar2);
		}


		//Timing register 
		inline auto timingr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.timingr);
		}


		//Timeout register 
		inline auto timeoutr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.timeoutr);
		}


		//Interrupt and Status register 
		inline auto isr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr);
		}


		//Interrupt clear register 
		inline auto icr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return WriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr);
		}


		//PEC register 
		inline auto pecr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pecr);
		}


		//Receive data register 
		inline auto rxdr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rxdr);
		}


		//Transmit data register 
		inline auto txdr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.txdr);
		}


		// ENUMS:

		enum class Dir : bool
		{
			Write = false, 	// Write transfer, slave enters receiver mode
			Read = true 	// Read transfer, slave enters transmitter mode
		};

		enum class Addmode : bool
		{
			Bit7 = false, 	// 7-bit addressing mode
			Bit10 = true 	// 10-bit addressing mode
		};


		// FIELDS & FLAGS:

		//Peripheral enable 
		inline auto pe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 0);
		}

		//TX Interrupt enable 
		inline auto txie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 1);
		}

		//RX Interrupt enable 
		inline auto rxie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 2);
		}

		//Address match interrupt enable (slave only) 
		inline auto addrie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 3);
		}

		//Not acknowledge received interrupt enable 
		inline auto nackie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 4);
		}

		//STOP detection Interrupt enable 
		inline auto stopie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 5);
		}

		//Transfer Complete interrupt enable 
		inline auto tcie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 6);
		}

		//Error interrupts enable 
		inline auto errie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 7);
		}

		//Digital noise filter 
		inline auto dnf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.cr1, 8);
		}

		//Analog noise filter OFF 
		inline auto anfoff() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 12);
		}

		//DMA transmission requests enable 
		inline auto txdmaen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 14);
		}

		//DMA reception requests enable 
		inline auto rxdmaen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 15);
		}

		//Slave byte control 
		inline auto sbc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 16);
		}

		//Clock stretching disable 
		inline auto nostretch() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 17);
		}

		//Wake-up from Stop mode enable 
		inline auto wupen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 18);
		}

		//General call enable 
		inline auto gcen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 19);
		}

		//SMBus Host address enable 
		inline auto smbhen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 20);
		}

		//SMBus Device Default address enable 
		inline auto smbden() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 21);
		}

		//SMBUS alert enable 
		inline auto alerten() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 22);
		}

		//PEC enable 
		inline auto pecen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 23);
		}

		//Fast-mode Plus 20 mA drive enable. 
		inline auto fmp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 24);
		}

		//Address match flag (ADDR) automatic clear. 
		inline auto addraclr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 30);
		}

		//STOP detection flag (STOPF) automatic clear. 
		inline auto stopfaclr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 31);
		}

		//Slave address bit (master mode) 
		inline auto sadd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 10>(this->mmio.cr2, 0);
		}

		//Transfer direction (master mode) 
		inline auto rd_wrn() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Dir>(this->mmio.cr2, 10);
		}

		//10-bit addressing mode (master mode) 
		inline auto add10() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 11);
		}

		//10-bit address header only read direction (master receiver mode) 
		inline auto head10r() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 12);
		}

		//Start generation 
		inline auto start() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 13);
		}

		//Stop generation (master mode) 
		inline auto stop() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 14);
		}

		//NACK generation (slave mode) 
		inline auto nack() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 15);
		}

		//Number of bytes 
		inline auto nbytes() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.cr2, 16);
		}

		//NBYTES reload mode 
		inline auto reload() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 24);
		}

		//Automatic end mode (master mode) 
		inline auto autoend() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 25);
		}

		//Packet error checking byte 
		inline auto pecbyte() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 26);
		}

		//Interface address 
		inline auto oa1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 10>(this->mmio.oar1, 0);
		}

		//Own Address 1 10-bit mode 
		inline auto oa1mode() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Addmode>(this->mmio.oar1, 10);
		}

		//Own Address 1 enable 
		inline auto oa1en() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oar1, 15);
		}

		//Interface address 
		inline auto oa2() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.oar2, 1);
		}

		//Own Address 2 masks 
		inline auto oa2msk() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.oar2, 8);
		}

		//Own Address 2 enable 
		inline auto oa2en() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.oar2, 15);
		}

		//SCL low period (master mode) 
		inline auto scll() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.timingr, 0);
		}

		//SCL high period (master mode) 
		inline auto sclh() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.timingr, 8);
		}

		//Data hold time 
		inline auto sdadel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.timingr, 16);
		}

		//Data setup time 
		inline auto scldel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.timingr, 20);
		}

		//Timing prescaler 
		inline auto presc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4>(this->mmio.timingr, 28);
		}

		//Bus timeout A 
		inline auto timeouta() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 12>(this->mmio.timeoutr, 0);
		}

		//Idle clock timeout detection 
		inline auto tidle() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.timeoutr, 12);
		}

		//Clock timeout enable 
		inline auto timouten() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.timeoutr, 15);
		}

		//Bus timeout B 
		inline auto timeoutb() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 12>(this->mmio.timeoutr, 16);
		}

		//Extended clock timeout enable 
		inline auto texten() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.timeoutr, 31);
		}

		//Transmit data register empty (transmitters) 
		inline auto txe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 0);
		}

		//Transmit interrupt status (transmitters) 
		inline auto txis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 1);
		}

		//Receive data register not empty (receivers) 
		inline auto rxne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 2);
		}

		//Address matched (slave mode) 
		inline auto addr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 3);
		}

		//Not acknowledge received flag 
		inline auto nackf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 4);
		}

		//Stop detection flag 
		inline auto stopf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 5);
		}

		//Transfer Complete (master mode) 
		inline auto tc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 6);
		}

		//Transfer Complete Reload 
		inline auto tcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 7);
		}

		//Bus error 
		inline auto berr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 8);
		}

		//Arbitration lost 
		inline auto arlo() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 9);
		}

		//Overrun/Underrun (slave mode) 
		inline auto ovr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 10);
		}

		//PEC Error in reception 
		inline auto pecerr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 11);
		}

		//Timeout or t_low detection flag 
		inline auto timeout() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 12);
		}

		//SMBus alert 
		inline auto alert() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 13);
		}

		//Bus busy 
		inline auto busy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 15);
		}

		//Transfer direction (Slave mode) 
		inline auto dir() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, Dir>(this->mmio.isr, 16);
		}

		//Address match code (Slave mode) 
		inline auto addcode() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.isr, 17);
		}

		//Address Matched flag clear 
		inline auto addrcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icr, 3);
		}

		//Not Acknowledge flag clear 
		inline auto nackcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icr, 4);
		}

		//Stop detection flag clear 
		inline auto stopcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icr, 5);
		}

		//Bus error flag clear 
		inline auto berrcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icr, 8);
		}

		//Arbitration lost flag clear 
		inline auto arlocf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icr, 9);
		}

		//Overrun/Underrun flag clear 
		inline auto ovrcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icr, 10);
		}

		//PEC Error flag clear 
		inline auto peccf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icr, 11);
		}

		//Timeout detection flag clear 
		inline auto timoutcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icr, 12);
		}

		//Alert flag clear 
		inline auto alertcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.icr, 13);
		}

		//Packet error checking register 
		inline auto pec() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.pecr, 0);
		}

		//8-bit receive data 
		inline auto rxdata() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.rxdr, 0);
		}

		//8-bit transmit data 
		inline auto txdata() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.txdr, 0);
		}

	};

} // mycel::mmio
