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

/**
 * @brief  Per-interrupt enable flags for the STM32G0B1.
 *
 * @details
 *  Each flag names the corresponding NVIC-IRQ (positions 0-31, see RM0444
 *  Table 61) and controls whether its ISR is wired up.
 *  Set to `true` to enable, `false` to leave the vector as a no-op.
 */

namespace mycel::interrupts
{
	inline constexpr bool WWDG_usable                                   = false;
	inline constexpr bool PVD_PVM_usable                                = false;
	inline constexpr bool RTC_TAMP_usable                               = false;
	inline constexpr bool FLASH_usable                                  = false;
	inline constexpr bool RCC_CRS_usable                                = false;
	inline constexpr bool EXTI0_1_usable                                = false;
	inline constexpr bool EXTI2_3_usable                                = false;
	inline constexpr bool EXTI4_15_usable                               = true;
	inline constexpr bool UCPD1_UCPD2_USB_usable                        = false;
	inline constexpr bool DMA1_Channel1_usable                          = false;
	inline constexpr bool DMA1_Channel2_3_usable                        = false;
	inline constexpr bool DMA1_Channel4_5_6_7_DMAMUX_DMA2_Channel1_2_3_4_5_usable = false;
	inline constexpr bool ADC_COMP_usable                               = false;
	inline constexpr bool TIM1_BRK_UP_TRG_COM_usable                    = false;
	inline constexpr bool TIM1_CC_usable                                = false;
	inline constexpr bool TIM2_usable                                   = false;
	inline constexpr bool TIM3_TIM4_usable                              = false;
	inline constexpr bool TIM6_DAC_LPTIM1_usable                        = false;
	inline constexpr bool TIM7_LPTIM2_usable                            = false;
	inline constexpr bool TIM14_usable                                  = false;
	inline constexpr bool TIM15_usable                                  = false;
	inline constexpr bool TIM16_FDCAN_IT0_usable                        = false;
	inline constexpr bool TIM17_FDCAN_IT1_usable                        = false;
	inline constexpr bool I2C1_usable                                   = false;
	inline constexpr bool I2C2_I2C3_usable                              = false;
	inline constexpr bool SPI1_usable                                   = false;
	inline constexpr bool SPI2_SPI3_usable                              = false;
	inline constexpr bool USART1_usable                                 = false;
	inline constexpr bool USART2_LPUART2_usable                         = false;
	inline constexpr bool USART3_USART4_USART5_USART6_LPUART1_usable    = false;
	inline constexpr bool CEC_usable                                    = false;
	inline constexpr bool AES_RNG_usable                                = false;
}
