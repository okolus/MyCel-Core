#pragma once

#include "Extis.hpp"
#include "Syscfg.hpp"
#include "concepts/Pin.hpp"
#include "interrupt_handling/Interrupt.hpp"


namespace mycel::peripherals
{

	//Helpers
	namespace helper
	{
		template<typename Pin>
		requires concepts::Port<typename Pin::Port> constexpr Exti<Pin::pinNumber>::mmio_t::Port portToExtiCrValue() noexcept
		{
			return static_cast<Exti<Pin::pinNumber>::mmio_t::Port>(Pin::Port::index - 'A');
		}

	} //namespace helper

	// EXTI Pins
	template<concepts::Pin Pin> 
	struct ExtiPin : Exti<Pin::pinNumber>, Pin
	{
		ExtiPin() = delete;
		
		enum class TriggerEdge
		{
			Rising,
			Falling,
			Any
		};
		
		static __attribute__((always_inline)) inline void configurePort() noexcept {
			Exti<Pin::pinNumber>::registers().template exti<Pin::pinNumber>().write(helper::portToExtiCrValue<Pin>());
		}
		
		static __attribute__((always_inline)) inline void enableRisingEdgeDetection() noexcept
		{
			Exti<Pin::pinNumber>::registers().template rt<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline void disableRisingEdgeDetection() noexcept
		{
			Exti<Pin::pinNumber>::registers().template rt<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline bool isRisingEdgeDetectionEnabled() noexcept
		{
			return Exti<Pin::pinNumber>::registers().template rt<Pin::pinNumber>().isSet();
		}
		
		static __attribute__((always_inline)) inline void enableFallingEdgeDetection() noexcept
		{
			Exti<Pin::pinNumber>::registers().template ft<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline void disableFallingEdgeDetection() noexcept
		{
			Exti<Pin::pinNumber>::registers().template ft<Pin::pinNumber>().clear();
		}
		
		static __attribute__((always_inline)) inline bool isFallingEdgeDetectionEnabled() noexcept
		{
			return Exti<Pin::pinNumber>::registers().template ft<Pin::pinNumber>().isSet();
		}
		
		static __attribute__((always_inline)) inline void triggerRisingEdge() noexcept
		{
			Exti<Pin::pinNumber>::registers().template swi<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline bool isRisingEdgePending() noexcept
		{
			return Exti<Pin::pinNumber>::registers().template rpif<Pin::pinNumber>().isSet();
		}
		
		static __attribute__((always_inline)) inline bool isFallingEdgePending() noexcept
		{
			return Exti<Pin::pinNumber>::registers().template fpif<Pin::pinNumber>().isSet();
		}
		
		static __attribute__((always_inline)) inline void clearRisingEdgePending() noexcept
		{
			Exti<Pin::pinNumber>::registers().template rpif<Pin::pinNumber>().set();
		}
		
		static __attribute__((always_inline)) inline void clearFallingEdgePending() noexcept
		{
			Exti<Pin::pinNumber>::registers().template fpif<Pin::pinNumber>().set();
		}
		
		static constexpr __attribute__((always_inline)) inline SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<typename Exti<Pin::pinNumber>::nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().exti<Pin::pinNumber>().isSet();
		}
	};

} //namespace mycel::peripherals