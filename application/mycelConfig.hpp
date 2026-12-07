/*
 * MyCel-Core configuration file 
 */
#pragma once


namespace mycel::interrupts
{
	/*
	 * ------------------------------------------------------------------------
	 * The interrupt signals can be disabled and enabled here.
	 * Each enabled signal needs 8 Byte of RAM and 68 Bytes of FLASH, even when not used.
	 * Trying to use a disabled signal leads to a compilation error.
	 * So you can either disable all and enable just the ones you use.
	 * Or just enable all if you have enough RAM and FLASH, and don't want to care.
	 * ------------------------------------------------------------------------
	 */
	 
	// ARM interrupts
	inline constexpr bool NMI_usable                                    = false;
	inline constexpr bool HARD_FAULT_usable                             = false;
	inline constexpr bool SVC_usable                                    = false;
	inline constexpr bool PEND_SV_usable                                = false;
	inline constexpr bool SYS_TICK_usable                               = false;
	
	// STM32 interrupts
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
