#pragma once

#include "Ports.hpp"


namespace mycel::peripherals
{
	// GPIO Pins:
	template<char Index, uint8_t PinNumber>
	requires(PinNumber < 16) struct Pin : Port<Index>
	{
		Pin() = delete;
		
		static constexpr uint8_t pinNumber = PinNumber;
		
		using Mode = Port<Index>::Mode;
		using Speed = Port<Index>::Speed;
		using Outputtype = Port<Index>::Outputtype;
		using Pull = Port<Index>::Pull;

		static __attribute__((always_inline)) inline bool read() noexcept
		{
			return Port<Index>::registers().template id<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void set() noexcept
		{
			Port<Index>::registers().template bs<PinNumber>().set();
		}
		static __attribute__((always_inline)) inline void clear() noexcept
		{
			Port<Index>::registers().template br<PinNumber>().set();
		}
		static __attribute__((always_inline)) inline void toggle() noexcept
		{
			Port<Index>::registers().template od<PinNumber>().toggle();
		}
		static __attribute__((always_inline)) inline Port<Index>::Mode getMode() noexcept
		{
			return Port<Index>::registers().template mode<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void setMode(Port<Index>::Mode mode) noexcept
		{
			Port<Index>::registers().template mode<PinNumber>().write(mode);
		}
		static __attribute__((always_inline)) inline Port<Index>::Outputtype getOutputType() noexcept
		{
			return Port<Index>::registers().template ot<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void setOutputType(Port<Index>::Outputtype type) noexcept
		{
			Port<Index>::registers().template ot<PinNumber>().write(type);
		}
		static __attribute__((always_inline)) inline Port<Index>::Speed getSpeed() noexcept
		{
			return Port<Index>::registers().template ospeed<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void setSpeed(Port<Index>::Speed speed) noexcept
		{
			Port<Index>::registers().template ospeed<PinNumber>().write(speed);
		}
		static __attribute__((always_inline)) inline Port<Index>::Pull getPull() noexcept
		{
			return Port<Index>::registers().template pupd<PinNumber>().read();
		}
		static __attribute__((always_inline)) inline void setPull(Port<Index>::Pull pull) noexcept
		{
			Port<Index>::registers().template pupd<PinNumber>().write(pull);
		}
		template<uint8_t AfSelectionValue>
		requires(AfSelectionValue < 16) static __attribute__((always_inline)) inline void setAlternateFunction() noexcept
		{
			Port<Index>::registers().template afsel<PinNumber>().write(AfSelectionValue);
		}
	};
}