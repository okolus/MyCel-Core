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

/*
 * Clocks.cpp
 *
 *  Created on: 29.09.2026
 *      Author: developer
 */

#include "Clocks.hpp" 
 
uint32_t mycel::config::Clocks::OSC_IN_Speed __attribute__((weak)) = 0;

void mycel::config::Clocks::init()
{
	auto& flash = Flash::registers();
	auto& rcc = Rcc::registers();
	auto& pwr = Pwr::registers();

	//POWER Voltage range
	pwr.vos().write(Pwr::Vos::Range1); //Set to Range 1 for high voltage/max frequency
	while (pwr.vosf().isSet())			//Wait until internal Voltage regulator is ready
	{
	}

	//HSI
	if (rcc.sws().read() == Rcc::Sw::HSI) //System Clock == HSI
	{
		rcc.hsitrim().write(64); //Trim clock speed to default
	}
	rcc.hsidiv().write(Rcc::Hsidiv::Div1); //Devide HSI by 1 (no divide)

	//PLL
	rcc.pllon().clear();		  //Disable PLL so it can be modified
	while (rcc.pllrdy().isSet()) //Wait until PLL is fully shut down
	{
	}
	rcc.pllcfgr()
		.mergeWrite()
		.add(rcc.pllsrc(), Rcc::Pllsrc::HSI16) //HSI16 as src
		.add(rcc.plln(), uint8_t(8))			//Multiply by 8
		.add(rcc.pllr(), uint8_t(1))			//Divide by 2
		.finish();
	rcc.pllon().set();			   //Re-Enable PLL
	rcc.pllren().set();		   //enable PLLRCLK clock output
	while (!rcc.pllrdy().isSet()) //wait until PLL is stable
	{
	}

	//FLASH Latency
	if (Flash::Latency::WS2
		!= flash.latency().read()) //If Flash latency is configured less than 2 (required for 64MHZ)
	{
		flash.latency().write(Flash::Latency::WS2);		   //Set Flash latency to 2
		while (flash.latency().read() != Flash::Latency::WS2) //Wait until it is in effect
		{
		}
	}

	//PCLK
	rcc.hpre().write(Rcc::Hpre::Div1);	 //Divide SYSCLK by 1 (no divide) to get HCLK
	rcc.ppre().write(Rcc::Ppre::Div16); //Devide HCLK by 16 to get PCLK

	rcc.sw().write(Rcc::Sw::PLLRCLK);			  //Set PLLRCLK as SYSCLK
	while (rcc.sws().read() != Rcc::Sw::PLLRCLK) //wait until System clock is fully switched
	{
	}
	rcc.ppre().write(Rcc::Ppre::Div1); ////Devide HCLK by 1 (no divide) to get PCLK
};

uint32_t mycel::config::Clocks::getFrequencyPllIn()
{
	auto& rcc = Rcc::registers();
	Rcc::Pllsrc pllsrc = rcc.pllsrc().read();
	switch (pllsrc)
	{
	case Rcc::Pllsrc::DISABLE:
	{
		return 0;
	}
	case Rcc::Pllsrc::HSI16:
	{
		return getFrequencyHsi16();
	}
	case Rcc::Pllsrc::HSE:
	{
		return getFrequencyHse();
	}
	}
	return 0;
}

uint32_t mycel::config::Clocks::getFrequencySysClk()
{
	switch (Rcc::registers().sw().read())
	{
		using mmio::rcc_g0b1_g0c1::Rcc;
	case Rcc::Sw::HSI:
	{
		return getFrequencyHsi16();
	}
	case Rcc::Sw::HSE:
	{
		return getFrequencyHse();
	}
	case Rcc::Sw::PLLRCLK:
	{
		return getFrequencyPllrClk();
	}
	case Rcc::Sw::LSI:
	{
		// ToDo: implement me
		return 0;
	}
	case Rcc::Sw::LSE:
	{
		// ToDo: implement me
		return 0;
	}
	}
	return 0;
}

uint16_t mycel::config::Clocks::getHpreDiv()
{
	auto divEnum = Rcc::registers().hpre().read();
	uint8_t divBinary = static_cast<uint8_t>(divEnum);
	uint16_t div = 1;
	if (divBinary >= 0b1000)
	{
		divBinary -= 0b1000;
		div = 2;
		for (uint8_t i = 0; i < divBinary; i++)
		{
			div = div * 2;
		}
	}
	return div;
}

uint8_t mycel::config::Clocks::getPpreDiv()
{
	auto divEnum = Rcc::registers().ppre().read();
	uint8_t divBinary = static_cast<uint8_t>(divEnum);
	uint16_t div = 1;
	if (divBinary >= 0b100)
	{
		divBinary -= 0b100;
		div = 2;
		for (uint8_t i = 0; i < divBinary; i++)
		{
			div = div * 2;
		}
	}
	return div;
}
