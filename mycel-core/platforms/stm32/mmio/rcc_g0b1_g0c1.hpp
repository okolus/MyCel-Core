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


namespace mycel::mmio::rcc_g0b1_g0c1
{
	//Reset and clock control 
	class Rcc
	{
		Rcc() = delete;
		~Rcc() = delete;
		Rcc(Rcc const&) = delete;
		void operator=(Rcc const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
		public:
			volatile uint32_t cr;
			volatile uint32_t icscr;
			volatile uint32_t cfgr;
			volatile uint32_t pllcfgr;
		private:
			[[maybe_unused]] const uint8_t reserved0x10to0x13[4];
		public:
			volatile const uint32_t crrcr;
			volatile uint32_t cier;
			volatile const uint32_t cifr;
			volatile uint32_t cicr;
			volatile uint32_t ioprstr;
			volatile uint32_t ahbrstr;
			volatile uint32_t apbrstr1;
			volatile uint32_t apbrstr2;
			volatile uint32_t iopenr;
			volatile uint32_t ahbenr;
			volatile uint32_t apbenr1;
			volatile uint32_t apbenr2;
			volatile uint32_t iopsmenr;
			volatile uint32_t ahbsmenr;
			volatile uint32_t apbsmenr1;
			volatile uint32_t apbsmenr2;
			volatile uint32_t ccipr;
			volatile uint32_t ccipr2;
			volatile uint32_t bdcr;
			volatile uint32_t csr;
		} mmio;


		// REGISTERS:

		//Clock control register 
		inline auto cr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr);
		}


		//Internal clock sources calibration register 
		inline auto icscr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.icscr);
		}


		//Clock configuration register 
		inline auto cfgr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cfgr);
		}


		//PLL configuration register 
		inline auto pllcfgr() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pllcfgr);
		}


		//RCC clock recovery RC register 
		inline auto crrcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.crrcr);
		}


		//Clock interrupt enable register 
		inline auto cier() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cier);
		}


		//Clock interrupt flag register 
		inline auto cifr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cifr);
		}


		//Clock interrupt clear register 
		inline auto cicr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cicr);
		}


		//GPIO reset register 
		inline auto ioprstr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ioprstr);
		}


		//AHB peripheral reset register 
		inline auto ahbrstr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbrstr);
		}


		//APB peripheral reset register 1 
		inline auto apbrstr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbrstr1);
		}


		//APB peripheral reset register 2 
		inline auto apbrstr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return IgnorantWriteRegister<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbrstr2);
		}


		//GPIO clock enable register 
		inline auto iopenr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.iopenr);
		}


		//AHB peripheral clock enable register 
		inline auto ahbenr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x38;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbenr);
		}


		//APB peripheral clock enable register 1 
		inline auto apbenr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1);
		}


		//APB peripheral clock enable register 2 
		inline auto apbenr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x40;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr2);
		}


		//GPIO in Sleep mode clock enable register 
		inline auto iopsmenr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.iopsmenr);
		}


		//AHB peripheral clock enable in Sleep mode register 
		inline auto ahbsmenr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbsmenr);
		}


		//APB peripheral clock enable in Sleep mode register 1 
		inline auto apbsmenr1() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1);
		}


		//APB peripheral clock enable in Sleep mode register 2 
		inline auto apbsmenr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr2);
		}


		//Peripherals independent clock configuration register 
		inline auto ccipr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccipr);
		}


		//Peripherals independent clock configuration register 2 
		inline auto ccipr2() noexcept
		{
			constexpr unsigned int AdrOffset = 0x58;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ccipr2);
		}


		//RTC domain control register 
		inline auto bdcr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdcr);
		}


		//Control/status register 
		inline auto csr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr);
		}


		// ENUMS:

		enum class Hsidiv : uint8_t
		{
			Div1 = 0x0, 	// HSI clock is not divided
			Div2 = 0x1, 	// HSI clock is divided by 2
			Div4 = 0x2, 	// HSI clock is divided by 4
			Div8 = 0x3, 	// HSI clock is divided by 8
			Div16 = 0x4, 	// HSI clock is divided by 16
			Div32 = 0x5, 	// HSI clock is divided by 32
			Div64 = 0x6, 	// HSI clock is divided by 64
			Div128 = 0x7 	// HSI clock is divided by 128
		};

		enum class Sw : uint8_t
		{
			HSI = 0x0, 	// HSI selected as system clock
			HSE = 0x1, 	// HSE selected as system clock
			PLLRCLK = 0x2, 	// PLLRCLK selected as system clock
			LSI = 0x3, 	// LSI selected as system clock
			LSE = 0x4 	// LSE selected as system clock
		};

		enum class Hpre : uint8_t
		{
			Div1 = 0x0, 	// SYSCLK not divided
			Div2 = 0x8, 	// SYSCLK is divided by 2
			Div4 = 0x9, 	// SYSCLK is divided by 4
			Div8 = 0xA, 	// SYSCLK is divided by 8
			Div16 = 0xB, 	// SYSCLK is divided by 16
			Div64 = 0xC, 	// SYSCLK is divided by 64
			Div128 = 0xD, 	// SYSCLK is divided by 128
			Div256 = 0xE, 	// SYSCLK is divided by 256
			Div512 = 0xF 	// SYSCLK is divided by 512
		};

		enum class Ppre : uint8_t
		{
			Div1 = 0x0, 	// HCLK not divided
			Div2 = 0x4, 	// HCLK is divided by 2
			Div4 = 0x5, 	// HCLK is divided by 4
			Div8 = 0x6, 	// HCLK is divided by 8
			Div16 = 0x7 	// HCLK is divided by 16
		};

		enum class Mcosel : uint8_t
		{
			DISABLE = 0x0, 	// No clock, MCO output disabled
			SYSCLK = 0x1, 	// SYSCLK selected as MCO source
			HSI48 = 0x2, 	// HSI48 selected as MCO source
			HSI16 = 0x3, 	// HSI16 selected as MCO source
			HSE = 0x4, 	// HSE selected as MCO source
			PLLRCLK = 0x5, 	// PLLRCLK selected as MCO source
			LSI = 0x6, 	// LSI selected as MCO source
			LSE = 0x7, 	// LSE selected as MCO source
			PLLPCLK = 0x8, 	// PLLPCLK selected as MCO source
			PLLQCLK = 0x9, 	// PLLQCLK selected as MCO source
			RTCCLK = 0xA, 	// RTCCLK selected as MCO source
			RTC_WKUP = 0xB 	// RTC_Wakeup selected as MCO source
		};

		enum class Mcopre : uint8_t
		{
			Div1 = 0x0, 	// MCO not divided
			Div2 = 0x1, 	// MCO clock is divided by 2
			Div4 = 0x2, 	// MCO clock is divided by 4
			Div8 = 0x3, 	// MCO clock is divided by 8
			Div16 = 0x4, 	// MCO clock is divided divided by 16
			Div32 = 0x5, 	// MCO clock is divided divided by 32
			Div64 = 0x6, 	// MCO clock is divided divided by 64
			Div128 = 0x7, 	// MCO clock is divided divided by 128
			Div256 = 0x8, 	// MCO clock is divided divided by 256
			Div512 = 0x9, 	// MCO clock is divided divided by 512
			Div1024 = 0xA 	// MCO clock is divided divided by 1024
		};

		enum class Pllsrc : uint8_t
		{
			DISABLE = 0x0, 	// No clock selected as PLL entry clock source
			HSI16 = 0x2, 	// HSI selected as PLL entry clock source
			HSE = 0x3 	// HSE selected as PLL entry clock source
		};

		enum class Usartsel : uint8_t
		{
			PCLK = 0x0, 	// PCLK used as USART clock source
			SYSCLK = 0x1, 	// SYSCLK used as USART clock source
			HSI16 = 0x2, 	// HSI16 used as USART clock source
			LSE = 0x3 	// LSE used as USART clock source
		};

		enum class Cecsel : bool
		{
			HSI_DIV_488 = false, 	// HSI divided by 488 used as CEC clock
			LSE = true 	// LSE used as CEC clock
		};

		enum class Lpuartsel : uint8_t
		{
			PCLK = 0x0, 	// PCLK used as LPUART clock source
			SYSCLK = 0x1, 	// SYSCLK used as LPUART clock source
			HSI16 = 0x2, 	// HSI16 used as LPUART clock source
			LSE = 0x3 	// LSE used as LPUART clock source
		};

		enum class I2csel : uint8_t
		{
			PCLK = 0x0, 	// PCLK used as I2C clock source
			SYSCLK = 0x1, 	// SYSCLK used as I2C clock source
			HSI16 = 0x2 	// HSI16 used as I2C clock source
		};

		enum class Lptimsel : uint8_t
		{
			PCLK = 0x0, 	// PCLK used as LPTIM clock source
			LSI = 0x1, 	// LSI used as LPTIM clock source
			HSI16 = 0x2, 	// HSI16 used as LPTIM clock source
			LSE = 0x3 	// LSE used as LPTIM clock source
		};

		enum class Timsel : bool
		{
			TIMPCLK = false, 	// TIMPCLK used as TIM clock source
			PLLQCLK = true 	// PLLQCLK used as TIM clock source
		};

		enum class Rngsel : uint8_t
		{
			DISABLE = 0x0, 	// No clock used as RNG clock source
			HSI16 = 0x1, 	// HSI16 divided by 8 used as RNG clock source
			SYSCLK = 0x2, 	// SYSCLK used as RNG clock source
			PLLQCLK = 0x3 	// PLLQCLK used as RNG clock source
		};

		enum class Rngdiv : uint8_t
		{
			Div1 = 0x0, 	// RNG clock is not divided
			Div2 = 0x1, 	// RNG clock is divided by 2
			Div4 = 0x2, 	// RNG clock is divided by 4
			Div8 = 0x3 	// RNG clock is divided by 8
		};

		enum class Adcsel : uint8_t
		{
			SYSCLK = 0x0, 	// SYSCLK used as ADC clock source
			PLLPCLK = 0x1, 	// PLLPCLK used as ADC clock source
			HSI16 = 0x2 	// HSI16 used as ADC clock source
		};

		enum class I2ssel : uint8_t
		{
			SYSCLK = 0x0, 	// SYSCLK used as I2S clock source
			PLLPCLK = 0x1, 	// PLLPCLK used as I2S clock source
			HSI16 = 0x2, 	// HSI16 used as I2S clock source
			I2S_CKIN = 0x3 	// External clock used as I2S clock source
		};

		enum class Fdcansel : uint8_t
		{
			PCLK = 0x0, 	// PCLK used as FDCAN clock source
			PLLQCLK = 0x1, 	// PLLQCLK used as FDCAN clock source
			HSE = 0x2 	// HSE used as FDCAN clock source
		};

		enum class Usbsel : uint8_t
		{
			HSI48 = 0x0, 	// HSI48 used as USB clock source
			HSE = 0x1, 	// HSE used as USB clock source
			PLLQCLK = 0x2 	// PLLQCLK used as USB clock source
		};

		enum class Lsedrv : uint8_t
		{
			Low = 0x0, 	// Low driving capability
			MediumLow = 0x1, 	// Medium low driving capability
			MediumHigh = 0x2, 	// Medium high driving capability
			High = 0x3 	// High driving capability
		};

		enum class Rtcsel : uint8_t
		{
			DISABLE = 0x0, 	// No clock used as RTC clock
			LSE = 0x1, 	// LSE used as RTC clock
			LSI = 0x2, 	// LSI used as RTC clock
			HSE_DIV_32 = 0x3 	// HSE divided by 32 used as RTC clock
		};

		enum class Lscosel : bool
		{
			LSI = false,
			LSE = true
		};


		// FIELDS & FLAGS:

		//HSI clock enable 
		inline auto hsion() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 8);
		}

		//HSI always enable for peripheral kernels 
		inline auto hsikeron() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 9);
		}

		//HSI clock ready flag 
		inline auto hsirdy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 10);
		}

		//HSI clock division factor 
		inline auto hsidiv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3, Hsidiv>(this->mmio.cr, 11);
		}

		//HSE clock enable 
		inline auto hseon() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 16);
		}

		//HSE clock ready flag 
		inline auto hserdy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 17);
		}

		//HSE crystal oscillator bypass 
		inline auto hsebyp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 18);
		}

		//Clock security system enable 
		inline auto csson() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 19);
		}

		//HSI48ON 
		inline auto hsi48on() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 22);
		}

		//HSI48RDY 
		inline auto hsi48rdy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 23);
		}

		//PLL enable 
		inline auto pllon() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 24);
		}

		//PLL clock ready flag 
		inline auto pllrdy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x0;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cr, 25);
		}

		//HSI clock calibration 
		inline auto hsical() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 8>(this->mmio.icscr, 0);
		}

		//HSI clock trimming 
		inline auto hsitrim() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.icscr, 8);
		}

		//System clock switch 
		inline auto sw() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3, Sw>(this->mmio.cfgr, 0);
		}

		//System clock switch status 
		inline auto sws() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3, Sw>(this->mmio.cfgr, 3);
		}

		//AHB prescaler 
		inline auto hpre() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Hpre>(this->mmio.cfgr, 8);
		}

		//APB prescaler 
		inline auto ppre() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3, Ppre>(this->mmio.cfgr, 12);
		}

		//Microcontroller clock output 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto mcosel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Mcosel>(this->mmio.cfgr, 24 + -8 * (Nr - 1));
		}

		//Microcontroller clock output prescaler 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto mcopre() noexcept
		{
			constexpr unsigned int AdrOffset = 0x8;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 4, Mcopre>(this->mmio.cfgr, 28 + -8 * (Nr - 1));
		}

		//PLL input clock source 
		inline auto pllsrc() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Pllsrc>(this->mmio.pllcfgr, 0);
		}

		//Division factor M of the PLL input clock divider 
		inline auto pllm() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.pllcfgr, 4);
		}

		//PLL frequency multiplication factor N 
		inline auto plln() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 7>(this->mmio.pllcfgr, 8);
		}

		//PLLPCLK clock output enable 
		inline auto pllpen() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pllcfgr, 16);
		}

		//PLL VCO division factor P for PLLPCLK clock output 
		inline auto pllp() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 5>(this->mmio.pllcfgr, 17);
		}

		//PLLQCLK clock output enable 
		inline auto pllqen() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pllcfgr, 24);
		}

		//PLL VCO division factor Q for PLLQCLK clock output 
		inline auto pllq() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.pllcfgr, 25);
		}

		//PLLRCLK clock output enable 
		inline auto pllren() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.pllcfgr, 28);
		}

		//PLL VCO division factor R for PLLRCLK clock output 
		inline auto pllr() noexcept
		{
			constexpr unsigned int AdrOffset = 0xC;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 3>(this->mmio.pllcfgr, 29);
		}

		//HSI48 clock calibration 
		inline auto hsi48cal() noexcept
		{
			constexpr unsigned int AdrOffset = 0x14;
			return ReadonlyField<RegisterID<AdrOffset, Mmio>, uint32_t, 9>(this->mmio.crrcr, 0);
		}

		//LSI ready interrupt enable 
		inline auto lsirdyie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cier, 0);
		}

		//LSE ready interrupt enable 
		inline auto lserdyie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cier, 1);
		}

		//HSI ready interrupt enable 
		inline auto hsirdyie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cier, 3);
		}

		//HSE ready interrupt enable 
		inline auto hserdyie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cier, 4);
		}

		//PLL ready interrupt enable 
		inline auto pllsysrdyie() noexcept
		{
			constexpr unsigned int AdrOffset = 0x18;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cier, 5);
		}

		//LSI ready interrupt flag 
		inline auto lsirdyf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cifr, 0);
		}

		//LSE ready interrupt flag 
		inline auto lserdyf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cifr, 1);
		}

		//HSI48RDYF 
		inline auto hsi48rdyf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cifr, 2);
		}

		//HSI ready interrupt flag 
		inline auto hsirdyf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cifr, 3);
		}

		//HSE ready interrupt flag 
		inline auto hserdyf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cifr, 4);
		}

		//PLL ready interrupt flag 
		inline auto pllsysrdyf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cifr, 5);
		}

		//Clock security system interrupt flag 
		inline auto cssf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cifr, 8);
		}

		//LSE Clock security system interrupt flag 
		inline auto lsecssf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x1C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.cifr, 9);
		}

		//LSI ready interrupt clear 
		inline auto lsirdyc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.cicr, 0);
		}

		//LSE ready interrupt clear 
		inline auto lserdyc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.cicr, 1);
		}

		//HSI48RDYC 
		inline auto hsi48rdyc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.cicr, 2);
		}

		//HSI ready interrupt clear 
		inline auto hsirdyc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.cicr, 3);
		}

		//HSE ready interrupt clear 
		inline auto hserdyc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.cicr, 4);
		}

		//PLL ready interrupt clear 
		inline auto pllsysrdyc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.cicr, 5);
		}

		//Clock security system interrupt clear 
		inline auto cssc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.cicr, 8);
		}

		//LSE Clock security system interrupt clear 
		inline auto lsecssc() noexcept
		{
			constexpr unsigned int AdrOffset = 0x20;
			return StrictWriteonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.cicr, 9);
		}

		//I/O port A-F reset 
		template<char Nr> requires (Nr >= 'A' && Nr <= 'F')
		inline auto gpiorst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x24;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ioprstr, 0 + 1 * (Nr - 'A'));
		}

		//DMA reset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto dmarst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ahbrstr, 0 + 1 * (Nr - 1));
		}

		//FLASH reset 
		inline auto flashrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ahbrstr, 8);
		}

		//CRC reset 
		inline auto crcrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ahbrstr, 12);
		}

		//AES hardware accelerator reset 
		inline auto aesrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ahbrstr, 16);
		}

		//Random number generator reset 
		inline auto rngrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x28;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.ahbrstr, 18);
		}

		//TIM2-4 timer reset 
		template<int Nr> requires (Nr >= 2 && Nr <= 4)
		inline auto timrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 0 + 1 * (Nr - 2));
		}

		//TIM6-7 timer reset 
		template<int Nr> requires (Nr >= 6 && Nr <= 7)
		inline auto timrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 4 + 1 * (Nr - 6));
		}

		//USART5-6 timer reset 
		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto usartrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 8 + 1 * (Nr - 5));
		}

		//FDCANRST 
		inline auto fdcanrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 12);
		}

		//USBRST 
		inline auto usbrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 13);
		}

		//SPI2-3 reset 
		template<int Nr> requires (Nr >= 2 && Nr <= 3)
		inline auto spirst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 14 + 1 * (Nr - 2));
		}

		//CRSRST 
		inline auto crsrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 16);
		}

		//USART2-4 reset 
		template<int Nr> requires (Nr >= 2 && Nr <= 4)
		inline auto usartrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 17 + 1 * (Nr - 2));
		}

		//LPUART1-2 reset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto lpuartrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 20 + -13 * (Nr - 1));
		}

		//I2C1-3 reset 
		template<int Nr> requires (Nr >= 1 && Nr <= 3)
		inline auto i2crst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 21 + 1 * (Nr - 1));
		}

		//HDMI CEC reset 
		inline auto cecrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 24);
		}

		//UCPD1-2 reset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ucpdrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 25 + 1 * (Nr - 1));
		}

		//Debug support reset 
		inline auto dbgrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 27);
		}

		//Power interface reset 
		inline auto pwrrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 28);
		}

		//DAC1 interface reset 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto dacrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 29 + 1 * (Nr - 1));
		}

		//Low Power Timer 1-2 reset 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto lptimrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x2C;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr1, 31 + -1 * (Nr - 1));
		}

		//SYSCFG, COMP and VREFBUF reset 
		inline auto syscfgrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr2, 0);
		}

		//TIM1 timer reset 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto timrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr2, 11 + 1 * (Nr - 1));
		}

		//SPI1 reset 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto spirst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr2, 12 + 1 * (Nr - 1));
		}

		//USART1 reset 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto usartrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr2, 14 + 1 * (Nr - 1));
		}

		//TIM14-17 timer reset 
		template<int Nr> requires (Nr >= 14 && Nr <= 17)
		inline auto timrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr2, 15 + 1 * (Nr - 14));
		}

		//ADC reset 
		inline auto adcrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return IgnorantWriteFlag<RegisterID<AdrOffset, Mmio>, uint32_t, 0x0>(this->mmio.apbrstr2, 20);
		}

		//I/O port A-F clock enable 
		template<char Nr> requires (Nr >= 'A' && Nr <= 'F')
		inline auto gpioen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.iopenr, 0 + 1 * (Nr - 'A'));
		}

		//DMA clock enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto dmaen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x38;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbenr, 0 + 1 * (Nr - 1));
		}

		//Flash memory interface clock enable 
		inline auto flashen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x38;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbenr, 8);
		}

		//CRC clock enable 
		inline auto crcen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x38;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbenr, 12);
		}

		//AES hardware accelerator 
		inline auto aesen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x38;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbenr, 16);
		}

		//Random number generator clock enable 
		inline auto rngen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x38;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbenr, 18);
		}

		//TIM2-4 timer clock enable 
		template<int Nr> requires (Nr >= 2 && Nr <= 4)
		inline auto timen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 0 + 1 * (Nr - 2));
		}

		//TIM6-7 timer clock enable 
		template<int Nr> requires (Nr >= 6 && Nr <= 7)
		inline auto timen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 4 + 1 * (Nr - 6));
		}

		//USART5-6 clock enable 
		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto usarten() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 8 + 1 * (Nr - 5));
		}

		//RTC APB clock enable 
		inline auto rtcapben() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 10);
		}

		//WWDG clock enable 
		inline auto wwdgen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 11);
		}

		//FDCANEN 
		inline auto fdcanen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 12);
		}

		//USBEN 
		inline auto usben() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 13);
		}

		//SPI2-3 clock enable 
		template<int Nr> requires (Nr >= 2 && Nr <= 3)
		inline auto spien() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 14 + 1 * (Nr - 2));
		}

		//CRSEN 
		inline auto crsen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 16);
		}

		//USART2-4 clock enable 
		template<int Nr> requires (Nr >= 2 && Nr <= 4)
		inline auto usarten() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 17 + 1 * (Nr - 2));
		}

		//LPUART1-2 clock enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto lpuarten() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 20 + -13 * (Nr - 1));
		}

		//I2C1-3 clock enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 3)
		inline auto i2cen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 21 + 1 * (Nr - 1));
		}

		//HDMI CEC clock enable 
		inline auto cecen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 24);
		}

		//UCPD1-2 clock enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ucpden() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 25 + 1 * (Nr - 1));
		}

		//Debug support clock enable 
		inline auto dbgen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 27);
		}

		//Power interface clock enable 
		inline auto pwren() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 28);
		}

		//DAC1 interface clock enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto dacen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 29 + 1 * (Nr - 1));
		}

		//LPTIM1-2 clock enable 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto lptimen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x3C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr1, 31 + -1 * (Nr - 1));
		}

		//SYSCFG, COMP and VREFBUF clock enable 
		inline auto syscfgen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x40;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr2, 0);
		}

		//TIM1 timer clock enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto timen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x40;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr2, 11 + 1 * (Nr - 1));
		}

		//SPI1 clock enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto spien() noexcept
		{
			constexpr unsigned int AdrOffset = 0x40;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr2, 12 + 1 * (Nr - 1));
		}

		//USART1 clock enable 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto usarten() noexcept
		{
			constexpr unsigned int AdrOffset = 0x40;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr2, 14 + 1 * (Nr - 1));
		}

		//TIM14-17 timer clock enable 
		template<int Nr> requires (Nr >= 14 && Nr <= 17)
		inline auto timen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x40;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr2, 15 + 1 * (Nr - 14));
		}

		//ADC clock enable 
		inline auto adcen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x40;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbenr2, 20);
		}

		//I/O port A-F clock enable during Sleep mode 
		template<char Nr> requires (Nr >= 'A' && Nr <= 'F')
		inline auto gpiosmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x44;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.iopsmenr, 0 + 1 * (Nr - 'A'));
		}

		//DMA clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto dmasmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbsmenr, 0 + 1 * (Nr - 1));
		}

		//Flash memory interface clock enable during Sleep mode 
		inline auto flashsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbsmenr, 8);
		}

		//SRAM clock enable during Sleep mode 
		inline auto sramsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbsmenr, 9);
		}

		//CRC clock enable during Sleep mode 
		inline auto crcsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbsmenr, 12);
		}

		//AES hardware accelerator clock enable during Sleep mode 
		inline auto aessmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbsmenr, 16);
		}

		//Random number generator clock enable during Sleep mode 
		inline auto rngsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x48;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.ahbsmenr, 18);
		}

		//TIM2-4 timer clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 2 && Nr <= 4)
		inline auto timsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 0 + 1 * (Nr - 2));
		}

		//TIM6-7 timer clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 6 && Nr <= 7)
		inline auto timsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 4 + 1 * (Nr - 6));
		}

		//USART5-6 clock enable 
		template<int Nr> requires (Nr >= 5 && Nr <= 6)
		inline auto usartsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 8 + 1 * (Nr - 5));
		}

		//RTC APB clock enable during Sleep mode 
		inline auto rtcapbsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 10);
		}

		//WWDG clock enable during Sleep mode 
		inline auto wwdgsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 11);
		}

		//FDCAN clock enable during Sleep mode 
		inline auto fdcansmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 12);
		}

		//USB clock enable during Sleep mode 
		inline auto usbsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 13);
		}

		//SPI2-3 clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 2 && Nr <= 3)
		inline auto spismen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 14 + 1 * (Nr - 2));
		}

		//CRSS clock enable during Sleep mode 
		inline auto crsssmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 16);
		}

		//USART2-4 clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 2 && Nr <= 4)
		inline auto usartsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 17 + 1 * (Nr - 2));
		}

		//LPUART1-2 clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto lpuartsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 20 + -13 * (Nr - 1));
		}

		//I2C1-3 clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 3)
		inline auto i2csmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 21 + 1 * (Nr - 1));
		}

		//HDMI CEC clock enable during Sleep mode 
		inline auto cecsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 24);
		}

		//UCPD1-2 clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto ucpdsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 25 + 1 * (Nr - 1));
		}

		//Debug support clock enable during Sleep mode 
		inline auto dbgsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 27);
		}

		//Power interface clock enable during Sleep mode 
		inline auto pwrsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 28);
		}

		//DAC1 interface clock enable during Sleep mode 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto dacsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 29 + 1 * (Nr - 1));
		}

		//Low Power Timer 1-2 clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto lptimsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x4C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr1, 31 + -1 * (Nr - 1));
		}

		//SYSCFG, COMP and VREFBUF clock enable during Sleep mode 
		inline auto syscfgsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr2, 0);
		}

		//TIM1 timer clock enable during Sleep mode 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto timsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr2, 11 + 1 * (Nr - 1));
		}

		//SPI1 clock enable during Sleep mode 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto spismen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr2, 12 + 1 * (Nr - 1));
		}

		//USART1 clock enable during Sleep mode 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto usartsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr2, 14 + 1 * (Nr - 1));
		}

		//TIM14-17 timer clock enable during Sleep mode 
		template<int Nr> requires (Nr >= 14 && Nr <= 17)
		inline auto timsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr2, 15 + 1 * (Nr - 14));
		}

		//ADC clock enable during Sleep mode 
		inline auto adcsmen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x50;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.apbsmenr2, 20);
		}

		//USART1-3 clock source selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 6)
		inline auto usartsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Usartsel>(this->mmio.ccipr, 0 + 2 * (Nr - 1));
		}

		//HDMI CEC clock source selection 
		inline auto cecsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Cecsel>(this->mmio.ccipr, 6);
		}

		//LPUART1-2 clock source selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto lpuartsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Lpuartsel>(this->mmio.ccipr, 10 + -2 * (Nr - 1));
		}

		//I2C clock source selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto i2csel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, I2csel>(this->mmio.ccipr, 12 + 2 * (Nr - 1));
		}

		//LPTIM1-2 clock source selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto lptimsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Lptimsel>(this->mmio.ccipr, 18 + 2 * (Nr - 1));
		}

		//TIM1 clock source selection 
		template<int Nr = 1> requires (Nr >= 1 && Nr <= 1)
		inline auto timsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Timsel>(this->mmio.ccipr, 22 + 1 * (Nr - 1));
		}

		//TIM15 clock source selection 
		template<int Nr = 15> requires (Nr >= 15 && Nr <= 15)
		inline auto timsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Timsel>(this->mmio.ccipr, 24 + 1 * (Nr - 15));
		}

		//RNG clock source selection 
		inline auto rngsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Rngsel>(this->mmio.ccipr, 26);
		}

		//Division factor of RNG clock divider 
		inline auto rngdiv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Rngdiv>(this->mmio.ccipr, 28);
		}

		//ADCs clock source selection 
		inline auto adcsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x54;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Adcsel>(this->mmio.ccipr, 30);
		}

		//I2S1-2 clock source selection 
		template<int Nr> requires (Nr >= 1 && Nr <= 2)
		inline auto i2ssel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x58;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, I2ssel>(this->mmio.ccipr2, 0 + 2 * (Nr - 1));
		}

		//FDCANSEL 
		inline auto fdcansel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x58;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Fdcansel>(this->mmio.ccipr2, 8);
		}

		//USBSEL 
		inline auto usbsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x58;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Usbsel>(this->mmio.ccipr2, 12);
		}

		//LSE oscillator enable 
		inline auto lseon() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdcr, 0);
		}

		//LSE oscillator ready 
		inline auto lserdy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdcr, 1);
		}

		//LSE oscillator bypass 
		inline auto lsebyp() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdcr, 2);
		}

		//LSE oscillator drive capability 
		inline auto lsedrv() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Lsedrv>(this->mmio.bdcr, 3);
		}

		//CSS on LSE enable 
		inline auto lsecsson() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdcr, 5);
		}

		//CSS on LSE failure Detection 
		inline auto lsecssd() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdcr, 6);
		}

		//RTC clock source selection 
		inline auto rtcsel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 2, Rtcsel>(this->mmio.bdcr, 8);
		}

		//RTC clock enable 
		inline auto rtcen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdcr, 15);
		}

		//RTC domain software reset 
		inline auto bdrst() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdcr, 16);
		}

		//Low-speed clock output (LSCO) enable 
		inline auto lscoen() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.bdcr, 24);
		}

		//Low-speed clock output selection 
		inline auto lscosel() noexcept
		{
			constexpr unsigned int AdrOffset = 0x5C;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Lscosel>(this->mmio.bdcr, 25);
		}

		//LSI oscillator enable 
		inline auto lsion() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 0);
		}

		//LSI oscillator ready 
		inline auto lsirdy() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 1);
		}

		//Remove reset flags 
		inline auto rmvf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 23);
		}

		//Option byte loader reset flag 
		inline auto oblrstf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 25);
		}

		//Pin reset flag 
		inline auto pinrstf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 26);
		}

		//BOR or POR/PDR flag 
		inline auto pwrrstf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 27);
		}

		//Software reset flag 
		inline auto sftrstf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 28);
		}

		//Independent window watchdog reset flag 
		inline auto iwdgrstf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 29);
		}

		//Window watchdog reset flag 
		inline auto wwdgrstf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 30);
		}

		//Low-power reset flag 
		inline auto lpwrrstf() noexcept
		{
			constexpr unsigned int AdrOffset = 0x60;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.csr, 31);
		}

	};

} // mycel::mmio
