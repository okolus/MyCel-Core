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


namespace mycel::mmio::spi_v3_i2s
{
	//Serial peripheral interface 
	class Spi
	{
		Spi() = delete;
		~Spi() = delete;
		Spi(Spi const&) = delete;
		void operator=(Spi const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t cr1;
			volatile uint32_t cr2;
			volatile uint32_t sr;
			union {
				volatile uint16_t dr16;
				volatile uint8_t dr8;
			};
		private:
			[[maybe_unused]] const uint8_t reserved0xEto0xF[2];
		public:
			volatile uint32_t crcpr;
			volatile const uint32_t rxcrcr;
			volatile const uint32_t txcrcr;
			volatile uint32_t i2scfgr;
			volatile uint32_t i2spr;
		} mmio;


		// REGISTERS:

		//control register 1 
		inline auto cr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1);
		}


		//control register 2 
		inline auto cr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2);
		}


		//status register 
		inline auto sr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr);
		}


		//data register - half-word sized 
		inline auto dr16() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint16_t>(this->mmio.dr16);
		}


		//data register - byte sized 
		inline auto dr8() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint8_t>(this->mmio.dr8);
		}


		//CRC polynomial register 
		inline auto crcpr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.crcpr);
		}


		//RX CRC register 
		inline auto rxcrcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.rxcrcr);
		}


		//TX CRC register 
		inline auto txcrcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.txcrcr);
		}


		//I2S configuration register 
		inline auto i2scfgr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.i2scfgr);
		}


		//I2S prescaler register 
		inline auto i2spr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.i2spr);
		}


		// ENUMS:

		enum class Cpha : bool
		{
			FirstEdge = false, 	// The first clock transition is the first data capture edge
			SecondEdge = true 	// The second clock transition is the first data capture edge
		};

		enum class Br : uint8_t
		{
			Div2 = 0x0, 	// f_PCLK / 2
			Div4 = 0x1, 	// f_PCLK / 4
			Div8 = 0x2, 	// f_PCLK / 8
			Div16 = 0x3, 	// f_PCLK / 16
			Div32 = 0x4, 	// f_PCLK / 32
			Div64 = 0x5, 	// f_PCLK / 64
			Div128 = 0x6, 	// f_PCLK / 128
			Div256 = 0x7 	// f_PCLK / 256
		};

		enum class Crcl : bool
		{
			Bits8 = false, 	// 8-bit CRC length
			Bits16 = true 	// 16-bit CRC length
		};

		enum class Frf : bool
		{
			Motorola = false, 	// SPI Motorola mode
			TI = true 	// SPI TI mode
		};

		enum class Ds : uint8_t
		{
			Bits4 = 0x3, 	// 4-bit
			Bits5 = 0x4, 	// 5-bit
			Bits6 = 0x5, 	// 6-bit
			Bits7 = 0x6, 	// 7-bit
			Bits8 = 0x7, 	// 8-bit
			Bits9 = 0x8, 	// 9-bit
			Bits10 = 0x9, 	// 10-bit
			Bits11 = 0xA, 	// 11-bit
			Bits12 = 0xB, 	// 12-bit
			Bits13 = 0xC, 	// 13-bit
			Bits14 = 0xD, 	// 14-bit
			Bits15 = 0xE, 	// 15-bit
			Bits16 = 0xF 	// 16-bit
		};

		enum class Frxth : bool
		{
			//RXNE event is generated if the FIFO level is greater than or equal to 1/2 (16-bit) 
			Half = false,

			//RXNE event is generated if the FIFO level is greater than or equal to 1/4 (8-bit) 
			Quarter = true
		};

		enum class Parity : bool
		{
			Even = false, 	// Number of data to transfer for receive is even
			Odd = true 	// Number of data to transfer for receive is odd
		};

		enum class Chside : bool
		{
			Left = false, 	// Channel left has to be transmitted or has been received
			Right = true 	// Channel right has to be transmitted or has been received
		};

		enum class Flvl : uint8_t
		{
			Empty = 0x0, 	// Rx FIFO Empty
			Quarter = 0x1, 	// Rx 1/4 FIFO
			Half = 0x2, 	// Rx 1/2 FIFO
			Full = 0x3 	// Rx FIFO full
		};

		enum class Chlen : bool
		{
			Bits16 = false, 	// 16-bit wide
			Bits32 = true 	// 32-bit wide
		};

		enum class Datlen : uint8_t
		{
			Bits16 = 0x0, 	// 16-bit data length
			Bits24 = 0x1, 	// 24-bit data length
			Bits32 = 0x2 	// 32-bit data length
		};

		enum class I2sstd : uint8_t
		{
			Philips = 0x0, 	// I2S Philips standard
			MSB = 0x1, 	// MSB justified standard
			LSB = 0x2, 	// LSB justified standard
			PCM = 0x3 	// PCM standard
		};

		enum class Pcmsync : bool
		{
			Short = false, 	// Short frame synchronisation
			Long = true 	// Long frame synchronisation
		};

		enum class I2scfg : uint8_t
		{
			SlaveTx = 0x0, 	// Slave - transmit
			SlaveRx = 0x1, 	// Slave - receive
			MasterTx = 0x2, 	// Master - transmit
			MasterRx = 0x3 	// Master - receive
		};


		// FIELDS & FLAGS:

		//Clock phase 
		inline auto cpha() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Cpha>(this->mmio.cr1, 0);
		}

		//Clock polarity 
		inline auto cpol() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 1);
		}

		//Master selection 
		inline auto mstr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 2);
		}

		//Baud rate control 
		inline auto br() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3, Br>(this->mmio.cr1, 3);
		}

		//SPI enable 
		inline auto spe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 6);
		}

		//Frame format 
		inline auto lsbfirst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 7);
		}

		//Internal slave select 
		inline auto ssi() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 8);
		}

		//Software slave management 
		inline auto ssm() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 9);
		}

		//Receive only 
		inline auto rxonly() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 10);
		}

		//CRC length 
		inline auto crcl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Crcl>(this->mmio.cr1, 11);
		}

		//CRC transfer next 
		inline auto crcnext() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 12);
		}

		//Hardware CRC calculation enable 
		inline auto crcen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 13);
		}

		//Select the direction of transfer in bidirectional mode 
		inline auto bidioe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 14);
		}

		//Bidirectional data mode enable 
		inline auto bidimode() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr1, 15);
		}

		//Rx buffer DMA enable 
		inline auto rxdmaen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 0);
		}

		//Tx buffer DMA enable 
		inline auto txdmaen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 1);
		}

		//SS output enable 
		inline auto ssoe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 2);
		}

		//NSS pulse management 
		inline auto nssp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 3);
		}

		//Frame format 
		inline auto frf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Frf>(this->mmio.cr2, 4);
		}

		//Error interrupt enable 
		inline auto errie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 5);
		}

		//RX buffer not empty interrupt enable 
		inline auto rxneie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 6);
		}

		//Tx buffer empty interrupt enable 
		inline auto txeie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr2, 7);
		}

		//Data size 
		inline auto ds() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Ds>(this->mmio.cr2, 8);
		}

		//FIFO reception threshold 
		inline auto frxth() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Frxth>(this->mmio.cr2, 12);
		}

		//Last DMA transfer for reception 
		inline auto ldma_rx() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Parity>(this->mmio.cr2, 13);
		}

		//Last DMA transfer for transmission 
		inline auto ldma_tx() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Parity>(this->mmio.cr2, 14);
		}

		//Receive buffer not empty 
		inline auto rxne() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 0);
		}

		//Transmit buffer empty 
		inline auto txe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 1);
		}

		//Channel side 
		inline auto chside() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, Chside>(this->mmio.sr, 2);
		}

		//Underrun flag 
		inline auto udr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 3);
		}

		//CRC error flag 
		inline auto crcerr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 4);
		}

		//Mode fault 
		inline auto modf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 5);
		}

		//Overrun flag 
		inline auto ovr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 6);
		}

		//Busy flag 
		inline auto bsy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 7);
		}

		//frame format error 
		inline auto fre() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.sr, 8);
		}

		//FIFO reception level 
		inline auto frlvl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Flvl>(this->mmio.sr, 9);
		}

		//FIFO Transmission Level 
		inline auto ftlvl() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Flvl>(this->mmio.sr, 11);
		}

		//CRC polynomial register 
		inline auto crcpoly() noexcept
		{
			constexpr unsigned int AdrOffset = 0x10;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.crcpr, 0);
		}

		//Rx CRC register 
		inline auto rxcrc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.rxcrcr, 0);
		}

		//Tx CRC register 
		inline auto txcrc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 16>(this->mmio.txcrcr, 0);
		}

		//Channel length (number of bits per audio channel) 
		inline auto chlen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Chlen>(this->mmio.i2scfgr, 0);
		}

		//Data length to be transferred 
		inline auto datlen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Datlen>(this->mmio.i2scfgr, 1);
		}

		//Steady state clock polarity 
		inline auto ckpol() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.i2scfgr, 3);
		}

		//I2S standard selection 
		inline auto i2sstd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, I2sstd>(this->mmio.i2scfgr, 4);
		}

		//PCM frame synchronization 
		inline auto pcmsync() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Pcmsync>(this->mmio.i2scfgr, 7);
		}

		//I2S configuration mode 
		inline auto i2scfg() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, I2scfg>(this->mmio.i2scfgr, 8);
		}

		//I2S Enabled 
		inline auto i2se() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.i2scfgr, 10);
		}

		//I2S mode selection 
		inline auto i2smod() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.i2scfgr, 11);
		}

		//Asynchronous start enable 
		inline auto astrten() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.i2scfgr, 12);
		}

		//I2S Linear prescaler 
		inline auto i2sdiv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.i2spr, 0);
		}

		//Odd factor for the prescaler 
		inline auto odd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Parity>(this->mmio.i2spr, 8);
		}

		//Master clock output enable 
		inline auto mckoe() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.i2spr, 9);
		}

	};

} // mycel::mmio
