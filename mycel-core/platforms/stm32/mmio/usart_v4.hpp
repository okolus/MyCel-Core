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

// Lpuart
// --> Usart

namespace mycel::mmio::usart_v4
{
	//Low-power Universal synchronous asynchronous receiver transmitter 
	class Lpuart
	{
		Lpuart() = delete;
		~Lpuart() = delete;
		Lpuart(Lpuart const&) = delete;
		void operator=(Lpuart const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t cr1;
			volatile uint32_t cr2;
			volatile uint32_t cr3;
			volatile uint32_t brr;
		private:
			[[maybe_unused]] const uint8_t reserved0x10to0x17[8];
		public:
			volatile uint32_t rqr;
			volatile const uint32_t isr;
			volatile uint32_t icr;
			volatile const uint32_t rdr;
			volatile uint32_t tdr;
			volatile uint32_t presc;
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


		//Control register 3 
		inline auto cr3() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3);
		}


		//Baud rate register 
		inline auto brr() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.brr);
		}


		//Request register 
		inline auto rqr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr);
		}


		//Interrupt & status register 
		inline auto isr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr);
		}


		//Interrupt flag clear register 
		inline auto icr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr);
		}


		//Receive data register 
		inline auto rdr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rdr);
		}


		//Transmit data register 
		inline auto tdr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return WriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.tdr);
		}


		//Prescaler register 
		inline auto presc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.presc);
		}


		// ENUMS:

		enum class Parity : bool
		{
			Even = false, 	// Even parity
			Odd = true 	// Odd parity
		};

		enum class Wakeup : bool
		{
			IdleLine = false, 	// USART wakeup on idle line
			AddressMark = true 	// USART wakeup on address mark
		};

		enum class Wordlength : uint8_t
		{
			Bit7 = 0x2, 	// 1 start bit, 8 data bits, n stop bits
			Bit8 = 0x0, 	// 1 start bit, 8 data bits, n stop bits
			Bit9 = 0x1 	// 1 start bit, 9 data bits, n stop bits
		};

		enum class Addm : bool
		{
			Bit4 = false, 	// 4-bit address detection
			Bit7 = true 	// 7-bit address detection
		};

		enum class Stop : uint8_t
		{
			Stop1 = 0x0, 	// 1 stop bit
			Stop0p5 = 0x1, 	// 0.5 stop bits
			Stop2 = 0x2, 	// 2 stop bits
			Stop1p5 = 0x3 	// 1.5 stop bits
		};

		enum class Depol : bool
		{
			High = false, 	// DE signal is active high
			Low = true 	// DE signal is active low
		};

		enum class Wus : uint8_t
		{
			Address = 0x0, 	// WUF active on address match
			Start = 0x2, 	// WuF active on Start bit detection
			RXNE = 0x3 	// WUF active on RXNE
		};

		enum class Rwu : bool
		{
			Active = false, 	// Receiver in active mode
			Mute = true 	// Receiver in mute mode
		};

		enum class Presc : uint8_t
		{
			Div1 = 0x0, 	// input clock not divided
			Div2 = 0x1, 	// input clock divided by 2
			Div4 = 0x2, 	// input clock divided by 4
			Div6 = 0x3, 	// input clock divided by 6
			Div8 = 0x4, 	// input clock divided by 8
			Div10 = 0x5, 	// input clock divided by 10
			Div12 = 0x6, 	// input clock divided by 12
			Div16 = 0x7, 	// input clock divided by 16
			Div32 = 0x8, 	// input clock divided by 32
			Div64 = 0x9, 	// input clock divided by 64
			Div128 = 0xA, 	// input clock divided by 128
			Div256 = 0xB 	// input clock divided by 256
		};


		// FIELDS & FLAGS:

		//USART enable 
		inline auto ue() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 0);
		}

		//USART enable in Stop mode 
		inline auto uesm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 1);
		}

		//Receiver enable 
		inline auto re() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 2);
		}

		//Transmitter enable 
		inline auto te() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 3);
		}

		//IDLE interrupt enable 
		inline auto idleie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 4);
		}

		//RXNE interrupt enable 
		inline auto rxneie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 5);
		}

		//RXFIFO not empty interrupt enable 
		inline auto rxfneie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 5);
		}

		//Transmission complete interrupt enable 
		inline auto tcie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 6);
		}

		//TXE interrupt enable 
		inline auto txeie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 7);
		}

		//TXFIFO not-full interrupt enable 
		inline auto txfnfie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 7);
		}

		//PE interrupt enable 
		inline auto peie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 8);
		}

		//Parity selection 
		inline auto ps() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Parity>(this->mmio.cr1, 9);
		}

		//Parity control enable 
		inline auto pce() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 10);
		}

		//Receiver wakeup method 
		inline auto wake() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Wakeup>(this->mmio.cr1, 11);
		}

		//Word length 
		inline auto m() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Wordlength, FieldSection<28, 1>, FieldSection<12, 1>>(this->mmio.cr1);
		}

		//Mute mode enable 
		inline auto mme() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 13);
		}

		//Character match interrupt enable 
		inline auto cmie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 14);
		}

		//Driver Enable deassertion time 
		inline auto dedt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 5>(this->mmio.cr1, 16);
		}

		//Driver Enable assertion time 
		inline auto deat() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 5>(this->mmio.cr1, 21);
		}

		//FIFO mode enable 
		inline auto fifoen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 29);
		}

		//TXFIFO empty interrupt enable 
		inline auto txfeie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 30);
		}

		//RXFIFO Full interrupt enable 
		inline auto rxffie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 31);
		}

		//7-bit Address Detection/4-bit Address Detection 
		inline auto addm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Addm>(this->mmio.cr2, 4);
		}

		//STOP bits 
		inline auto stop() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Stop>(this->mmio.cr2, 12);
		}

		//Swap TX/RX pins 
		inline auto swap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 15);
		}

		//RX pin active level inversion 
		inline auto rxinv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 16);
		}

		//TX pin active level inversion 
		inline auto txinv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 17);
		}

		//Binary data inversion 
		inline auto datainv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 18);
		}

		//Most significant bit first 
		inline auto msbfirst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 19);
		}

		//Address of the USART node 
		inline auto add() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.cr2, 24);
		}

		//Error interrupt enable 
		inline auto eie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 0);
		}

		//Half-duplex selection 
		inline auto hdsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 3);
		}

		//DMA enable receiver 
		inline auto dmar() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 6);
		}

		//DMA enable transmitter 
		inline auto dmat() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 7);
		}

		//RTS enable 
		inline auto rtse() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 8);
		}

		//CTS enable 
		inline auto ctse() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 9);
		}

		//CTS interrupt enable 
		inline auto ctsie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 10);
		}

		//Overrun Disable 
		inline auto ovrdis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 12);
		}

		//DMA Disable on Reception Error 
		inline auto ddre() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 13);
		}

		//Driver enable mode 
		inline auto dem() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 14);
		}

		//Driver enable polarity selection 
		inline auto dep() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Depol>(this->mmio.cr3, 15);
		}

		//Wakeup from Stop mode interrupt flag selection 
		inline auto wus() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Wus>(this->mmio.cr3, 20);
		}

		//Wakeup from Stop mode interrupt enable 
		inline auto wufie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 22);
		}

		//TXFIFO threshold interrupt enable 
		inline auto txftie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 23);
		}

		//Receive FIFO threshold configuration 
		inline auto rxftcfg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.cr3, 25);
		}

		//RXFIFO threshold interrupt enable 
		inline auto rxftie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 28);
		}

		//TXFIFO threshold configuration 
		inline auto txftcfg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.cr3, 29);
		}

		//USART baud rate 
		inline auto br() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 19>(this->mmio.brr, 0);
		}

		//Send break request. Sets the SBKF flag and request to send a BREAK on the line, as soon as the 
		//transmit machine is available 
		inline auto sbkrq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr, 1);
		}

		//Mute mode request. Puts the USART in mute mode and sets the RWU flag. 
		inline auto mmrq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr, 2);
		}

		//Receive data flush request. Clears the RXNE flag. This allows to discard the received data without 
		//reading it, and avoid an overrun condition 
		inline auto rxfrq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr, 3);
		}

		//Transmit data flush request. Sets the TXE flags. This allows to discard the transmit data. 
		inline auto txfrq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr, 4);
		}

		//Parity error 
		inline auto pe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 0);
		}

		//Framing error 
		inline auto fe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 1);
		}

		//Noise error flag 
		inline auto ne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 2);
		}

		//Overrun error 
		inline auto ore() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 3);
		}

		//Idle line detected 
		inline auto idle() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 4);
		}

		//Read data register not empty 
		inline auto rxne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 5);
		}

		//RXFIFO not empty 
		inline auto rxfne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 5);
		}

		//Transmission complete 
		inline auto tc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 6);
		}

		//Transmit data register empty 
		inline auto txe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 7);
		}

		//TXFIFO not full 
		inline auto txfnf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 7);
		}

		//CTS interrupt flag 
		inline auto ctsif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 9);
		}

		//CTS flag 
		inline auto cts() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 10);
		}

		//Busy flag 
		inline auto busy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 16);
		}

		//character match flag 
		inline auto cmf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 17);
		}

		//Send break flag 
		inline auto sbkf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 18);
		}

		//Receiver wakeup from Mute mode 
		inline auto rwu() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, Rwu>(this->mmio.isr, 19);
		}

		//Wakeup from Stop mode flag 
		inline auto wuf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 20);
		}

		//Transmit enable acknowledge flag 
		inline auto teack() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 21);
		}

		//Receive enable acknowledge flag 
		inline auto reack() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 22);
		}

		//TXFIFO Empty 
		inline auto txfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 23);
		}

		//RXFIFO Full 
		inline auto rxff() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 24);
		}

		//RXFIFO threshold flag 
		inline auto rxft() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 26);
		}

		//TXFIFO threshold flag 
		inline auto txft() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 27);
		}

		//Parity error clear flag 
		inline auto pecf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 0);
		}

		//Framing error clear flag 
		inline auto fecf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 1);
		}

		//Noise error clear flag 
		inline auto necf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 2);
		}

		//Overrun error clear flag 
		inline auto orecf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 3);
		}

		//Idle line detected clear flag 
		inline auto idlecf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 4);
		}

		//Transmission complete clear flag 
		inline auto tccf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 6);
		}

		//CTS clear flag 
		inline auto ctscf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 9);
		}

		//Character match clear flag 
		inline auto cmcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 17);
		}

		//Wakeup from Stop mode clear flag 
		inline auto wucf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 20);
		}

		//Data receive value 
		inline auto rd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 9>(this->mmio.rdr, 0);
		}

		//Data transmit value 
		inline auto td() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 9>(this->mmio.tdr, 0);
		}

		//Clock prescaler 
		inline auto prescaler() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Presc>(this->mmio.presc, 0);
		}

	};

	//Universal synchronous asynchronous receiver transmitter 
	class Usart
	{
		Usart() = delete;
		~Usart() = delete;
		Usart(Usart const&) = delete;
		void operator=(Usart const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t cr1;
			volatile uint32_t cr2;
			volatile uint32_t cr3;
			volatile uint32_t brr;
			volatile uint32_t gtpr;
			volatile uint32_t rtor;
			volatile uint32_t rqr;
			volatile const uint32_t isr;
			volatile uint32_t icr;
			volatile const uint32_t rdr;
			volatile uint32_t tdr;
			volatile uint32_t presc;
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


		//Control register 3 
		inline auto cr3() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3);
		}


		//Baud rate register 
		inline auto brr() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.brr);
		}


		//Guard time and prescaler register 
		inline auto gtpr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.gtpr);
		}


		//Receiver timeout register 
		inline auto rtor() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rtor);
		}


		//Request register 
		inline auto rqr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr);
		}


		//Interrupt & status register 
		inline auto isr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr);
		}


		//Interrupt flag clear register 
		inline auto icr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr);
		}


		//Receive data register 
		inline auto rdr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rdr);
		}


		//Transmit data register 
		inline auto tdr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return WriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.tdr);
		}


		//Prescaler register 
		inline auto presc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.presc);
		}


		// ENUMS:

		enum class Oversampling : bool
		{
			Oversampling16 = false, 	// Oversampling by 16
			Oversampling8 = true 	// Oversampling by 8
		};

		enum class Lbdl : bool
		{
			Bit10 = false, 	// 10-bit break detection
			Bit11 = true 	// 11-bit break detection
		};

		enum class Cpha : bool
		{
			First = false, 	// The first clock transition is the first data capture edge
			Second = true 	// The second clock transition is the first data capture edge
		};

		enum class Cpol : bool
		{
			Low = false, 	// Steady low value on CK pin outside transmission window
			High = true 	// Steady high value on CK pin outside transmission window
		};

		enum class Abrmod : uint8_t
		{
			Start = 0x0, 	// Measurement of the start bit is used to detect the baud rate
			Edge = 0x1, 	// Falling edge to falling edge measurement
			Frame7F = 0x2, 	// 0x7F frame detection
			Frame55 = 0x3 	// 0x55 frame detection
		};

		using Presc = Lpuart::Presc;

		using Parity = Lpuart::Parity;

		using Wakeup = Lpuart::Wakeup;

		using Wordlength = Lpuart::Wordlength;

		using Addm = Lpuart::Addm;

		using Stop = Lpuart::Stop;

		using Depol = Lpuart::Depol;

		using Wus = Lpuart::Wus;

		using Rwu = Lpuart::Rwu;


		// FIELDS & FLAGS:

		//Oversampling mode 
		inline auto over8() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Oversampling>(this->mmio.cr1, 15);
		}

		//Receiver timeout interrupt enable 
		inline auto rtoie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 26);
		}

		//End of Block interrupt enable 
		inline auto eobie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 27);
		}

		//USART enable 
		inline auto ue() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 0);
		}

		//USART enable in Stop mode 
		inline auto uesm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 1);
		}

		//Receiver enable 
		inline auto re() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 2);
		}

		//Transmitter enable 
		inline auto te() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 3);
		}

		//IDLE interrupt enable 
		inline auto idleie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 4);
		}

		//RXNE interrupt enable 
		inline auto rxneie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 5);
		}

		//RXFIFO not empty interrupt enable 
		inline auto rxfneie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 5);
		}

		//Transmission complete interrupt enable 
		inline auto tcie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 6);
		}

		//TXE interrupt enable 
		inline auto txeie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 7);
		}

		//TXFIFO not-full interrupt enable 
		inline auto txfnfie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 7);
		}

		//PE interrupt enable 
		inline auto peie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 8);
		}

		//Parity selection 
		inline auto ps() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Parity>(this->mmio.cr1, 9);
		}

		//Parity control enable 
		inline auto pce() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 10);
		}

		//Receiver wakeup method 
		inline auto wake() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Wakeup>(this->mmio.cr1, 11);
		}

		//Word length 
		inline auto m() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return SpreadField<RegisterID<AdrOffset, Mmio>, uint32_t, Wordlength, FieldSection<28, 1>, FieldSection<12, 1>>(this->mmio.cr1);
		}

		//Mute mode enable 
		inline auto mme() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 13);
		}

		//Character match interrupt enable 
		inline auto cmie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 14);
		}

		//Driver Enable deassertion time 
		inline auto dedt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 5>(this->mmio.cr1, 16);
		}

		//Driver Enable assertion time 
		inline auto deat() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 5>(this->mmio.cr1, 21);
		}

		//FIFO mode enable 
		inline auto fifoen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 29);
		}

		//TXFIFO empty interrupt enable 
		inline auto txfeie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 30);
		}

		//RXFIFO Full interrupt enable 
		inline auto rxffie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 31);
		}

		//Synchronous slave mode enable 
		inline auto slven() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 0);
		}

		//NSS pin disable 
		inline auto dis_nss() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 3);
		}

		//Line break detection length 
		inline auto lbdl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Lbdl>(this->mmio.cr2, 5);
		}

		//LIN break detection interrupt enable 
		inline auto lbdie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 6);
		}

		//Last bit clock pulse 
		inline auto lbcl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 8);
		}

		//Clock phase 
		inline auto cpha() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Cpha>(this->mmio.cr2, 9);
		}

		//Clock polarity 
		inline auto cpol() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Cpol>(this->mmio.cr2, 10);
		}

		//Clock enable 
		inline auto clken() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 11);
		}

		//LIN mode enable 
		inline auto linen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 14);
		}

		//Auto baud rate enable 
		inline auto abren() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 20);
		}

		//Auto baud rate mode 
		inline auto abrmod() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Abrmod>(this->mmio.cr2, 21);
		}

		//Receiver timeout enable 
		inline auto rtoen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 23);
		}

		//7-bit Address Detection/4-bit Address Detection 
		inline auto addm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Addm>(this->mmio.cr2, 4);
		}

		//STOP bits 
		inline auto stop() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Stop>(this->mmio.cr2, 12);
		}

		//Swap TX/RX pins 
		inline auto swap() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 15);
		}

		//RX pin active level inversion 
		inline auto rxinv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 16);
		}

		//TX pin active level inversion 
		inline auto txinv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 17);
		}

		//Binary data inversion 
		inline auto datainv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 18);
		}

		//Most significant bit first 
		inline auto msbfirst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 19);
		}

		//Address of the USART node 
		inline auto add() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.cr2, 24);
		}

		//IrDA mode enable 
		inline auto iren() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 1);
		}

		//IrDA low-power enable 
		inline auto irlp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 2);
		}

		//Smartcard NACK enable 
		inline auto nack() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 4);
		}

		//Smartcard mode enable 
		inline auto scen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 5);
		}

		//One sample bit method enable 
		inline auto onebit() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 11);
		}

		//Smartcard auto-retry count 
		inline auto scarcnt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.cr3, 17);
		}

		//Transmission complete before guard time, interrupt enable 
		inline auto tcbgtie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 24);
		}

		//Error interrupt enable 
		inline auto eie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 0);
		}

		//Half-duplex selection 
		inline auto hdsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 3);
		}

		//DMA enable receiver 
		inline auto dmar() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 6);
		}

		//DMA enable transmitter 
		inline auto dmat() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 7);
		}

		//RTS enable 
		inline auto rtse() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 8);
		}

		//CTS enable 
		inline auto ctse() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 9);
		}

		//CTS interrupt enable 
		inline auto ctsie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 10);
		}

		//Overrun Disable 
		inline auto ovrdis() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 12);
		}

		//DMA Disable on Reception Error 
		inline auto ddre() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 13);
		}

		//Driver enable mode 
		inline auto dem() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 14);
		}

		//Driver enable polarity selection 
		inline auto dep() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Depol>(this->mmio.cr3, 15);
		}

		//Wakeup from Stop mode interrupt flag selection 
		inline auto wus() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Wus>(this->mmio.cr3, 20);
		}

		//Wakeup from Stop mode interrupt enable 
		inline auto wufie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 22);
		}

		//TXFIFO threshold interrupt enable 
		inline auto txftie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 23);
		}

		//Receive FIFO threshold configuration 
		inline auto rxftcfg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.cr3, 25);
		}

		//RXFIFO threshold interrupt enable 
		inline auto rxftie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr3, 28);
		}

		//TXFIFO threshold configuration 
		inline auto txftcfg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.cr3, 29);
		}

		//USART baud rate 
		inline auto br() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.brr, 0);
		}

		//Prescaler value 
		inline auto psc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.gtpr, 0);
		}

		//Guard time value 
		inline auto gt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.gtpr, 8);
		}

		//Receiver timeout value 
		inline auto rto() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 24>(this->mmio.rtor, 0);
		}

		//Block Length 
		inline auto blen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.rtor, 24);
		}

		//Auto baud rate request. Resets the ABRF flag in the USART_ISR and request an automatic baud rate 
		//measurement on the next received data frame. 
		inline auto abrrq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr, 0);
		}

		//Send break request. Sets the SBKF flag and request to send a BREAK on the line, as soon as the 
		//transmit machine is available 
		inline auto sbkrq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr, 1);
		}

		//Mute mode request. Puts the USART in mute mode and sets the RWU flag. 
		inline auto mmrq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr, 2);
		}

		//Receive data flush request. Clears the RXNE flag. This allows to discard the received data without 
		//reading it, and avoid an overrun condition 
		inline auto rxfrq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr, 3);
		}

		//Transmit data flush request. Sets the TXE flags. This allows to discard the transmit data. 
		inline auto txfrq() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rqr, 4);
		}

		//LIN break detection flag 
		inline auto lbdf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 8);
		}

		//Receiver timeout 
		inline auto rtof() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 11);
		}

		//End of block flag 
		inline auto eobf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 12);
		}

		//SPI slave underrun error flag 
		inline auto udr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 13);
		}

		//Auto baud rate error 
		inline auto abre() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 14);
		}

		//Auto baud rate flag 
		inline auto abrf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 15);
		}

		//Transmission complete before guard time flag 
		inline auto tcbgt() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 25);
		}

		//Parity error 
		inline auto pe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 0);
		}

		//Framing error 
		inline auto fe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 1);
		}

		//Noise error flag 
		inline auto ne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 2);
		}

		//Overrun error 
		inline auto ore() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 3);
		}

		//Idle line detected 
		inline auto idle() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 4);
		}

		//Read data register not empty 
		inline auto rxne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 5);
		}

		//RXFIFO not empty 
		inline auto rxfne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 5);
		}

		//Transmission complete 
		inline auto tc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 6);
		}

		//Transmit data register empty 
		inline auto txe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 7);
		}

		//TXFIFO not full 
		inline auto txfnf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 7);
		}

		//CTS interrupt flag 
		inline auto ctsif() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 9);
		}

		//CTS flag 
		inline auto cts() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 10);
		}

		//Busy flag 
		inline auto busy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 16);
		}

		//character match flag 
		inline auto cmf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 17);
		}

		//Send break flag 
		inline auto sbkf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 18);
		}

		//Receiver wakeup from Mute mode 
		inline auto rwu() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, Rwu>(this->mmio.isr, 19);
		}

		//Wakeup from Stop mode flag 
		inline auto wuf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 20);
		}

		//Transmit enable acknowledge flag 
		inline auto teack() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 21);
		}

		//Receive enable acknowledge flag 
		inline auto reack() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 22);
		}

		//TXFIFO Empty 
		inline auto txfe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 23);
		}

		//RXFIFO Full 
		inline auto rxff() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 24);
		}

		//RXFIFO threshold flag 
		inline auto rxft() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 26);
		}

		//TXFIFO threshold flag 
		inline auto txft() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.isr, 27);
		}

		//TXFIFO empty clear flag 
		inline auto txfecf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 5);
		}

		//Transmission complete before Guard time clear flag 
		inline auto tcbgtcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 7);
		}

		//LIN break detection clear flag 
		inline auto lbdcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 8);
		}

		//Receiver timeout clear flag 
		inline auto rtofcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 11);
		}

		//End of block clear flag 
		inline auto eobfcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 12);
		}

		//SPI slave underrun clear flag 
		inline auto udrcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 13);
		}

		//Parity error clear flag 
		inline auto pecf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 0);
		}

		//Framing error clear flag 
		inline auto fecf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 1);
		}

		//Noise error clear flag 
		inline auto necf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 2);
		}

		//Overrun error clear flag 
		inline auto orecf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 3);
		}

		//Idle line detected clear flag 
		inline auto idlecf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 4);
		}

		//Transmission complete clear flag 
		inline auto tccf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 6);
		}

		//CTS clear flag 
		inline auto ctscf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 9);
		}

		//Character match clear flag 
		inline auto cmcf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 17);
		}

		//Wakeup from Stop mode clear flag 
		inline auto wucf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return WriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icr, 20);
		}

		//Data receive value 
		inline auto rd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 9>(this->mmio.rdr, 0);
		}

		//Data transmit value 
		inline auto td() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 9>(this->mmio.tdr, 0);
		}

		//Clock prescaler 
		inline auto prescaler() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Presc>(this->mmio.presc, 0);
		}

	};

} // mycel::mmio
