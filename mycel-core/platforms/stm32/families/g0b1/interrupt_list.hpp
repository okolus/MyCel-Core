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

#include <array>
#include <cstddef>
#include <cstdint>

#include "mycelConfig.hpp"

namespace mycel::interrupts
{
	//Order matches the NVIC-IRQ-positions (0-31) of the STM32G0B1,
	//see RM0444 Table 61. Each element is the per-interrupt enable-flag
	//defined in mycelConfig.hpp.
	constexpr std::array<bool, 32> usable = {
	WWDG_usable,
	PVD_PVM_usable,
	RTC_TAMP_usable,
	FLASH_usable,
	RCC_CRS_usable,
	EXTI0_1_usable,
	EXTI2_3_usable,
	EXTI4_15_usable,
	UCPD1_UCPD2_USB_usable,
	DMA1_Channel1_usable,
	DMA1_Channel2_3_usable,
	DMA1_Channel4_5_6_7_DMAMUX_DMA2_Channel1_2_3_4_5_usable,
	ADC_COMP_usable,
	TIM1_BRK_UP_TRG_COM_usable,
	TIM1_CC_usable,
	TIM2_usable,
	TIM3_TIM4_usable,
	TIM6_DAC_LPTIM1_usable,
	TIM7_LPTIM2_usable,
	TIM14_usable,
	TIM15_usable,
	TIM16_FDCAN_IT0_usable,
	TIM17_FDCAN_IT1_usable,
	I2C1_usable,
	I2C2_I2C3_usable,
	SPI1_usable,
	SPI2_SPI3_usable,
	USART1_usable,
	USART2_LPUART2_usable,
	USART3_USART4_USART5_USART6_LPUART1_usable,
	CEC_usable,
	AES_RNG_usable
	};
	
	//NVIC-IRQ positions (0-31) of the STM32G0B1, matching the order above.
	inline constexpr uint8_t WWDG_position = 0;
	inline constexpr uint8_t PVD_PVM_position = 1;
	inline constexpr uint8_t RTC_TAMP_position = 2;
	inline constexpr uint8_t FLASH_position = 3;
	inline constexpr uint8_t RCC_CRS_position = 4;
	inline constexpr uint8_t EXTI0_1_position = 5;
	inline constexpr uint8_t EXTI2_3_position = 6;
	inline constexpr uint8_t EXTI4_15_position = 7;
	inline constexpr uint8_t UCPD1_UCPD2_USB_position = 8;
	inline constexpr uint8_t DMA1_Channel1_position = 9;
	inline constexpr uint8_t DMA1_Channel2_3_position = 10;
	inline constexpr uint8_t DMA1_Channel4_5_6_7_DMAMUX_DMA2_Channel1_2_3_4_5_position = 11;
	inline constexpr uint8_t ADC_COMP_position = 12;
	inline constexpr uint8_t TIM1_BRK_UP_TRG_COM_position = 13;
	inline constexpr uint8_t TIM1_CC_position = 14;
	inline constexpr uint8_t TIM2_position = 15;
	inline constexpr uint8_t TIM3_TIM4_position = 16;
	inline constexpr uint8_t TIM6_DAC_LPTIM1_position = 17;
	inline constexpr uint8_t TIM7_LPTIM2_position = 18;
	inline constexpr uint8_t TIM14_position = 19;
	inline constexpr uint8_t TIM15_position = 20;
	inline constexpr uint8_t TIM16_FDCAN_IT0_position = 21;
	inline constexpr uint8_t TIM17_FDCAN_IT1_position = 22;
	inline constexpr uint8_t I2C1_position = 23;
	inline constexpr uint8_t I2C2_I2C3_position = 24;
	inline constexpr uint8_t SPI1_position = 25;
	inline constexpr uint8_t SPI2_SPI3_position = 26;
	inline constexpr uint8_t USART1_position = 27;
	inline constexpr uint8_t USART2_LPUART2_position = 28;
	inline constexpr uint8_t USART3_USART4_USART5_USART6_LPUART1_position = 29;
	inline constexpr uint8_t CEC_position = 30;
	inline constexpr uint8_t AES_RNG_position = 31;
}

