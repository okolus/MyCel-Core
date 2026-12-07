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
 * main_pin_test.cpp
 *
 *  Test-Application: Button-Interrupt -> LED-Toggle
 *
 *  A button-pin (configured as EXTI-input) is wired via the
 *  Signal/Slot-mechanism of MyCel to a handler which toggles a
 *  LED-pin (GPIO output) on every detected edge.
 *
 *  The Pin-types are passed to init_application() as
 *  template-parameters, validated by the Pin-concepts of MyCel.
 */

#include "SignalSlot.hpp"
#include "concepts/ExtiPin.hpp"
#include "concepts/Pin.hpp"
#include "peripherals.hpp"
#include "peripherals/ArmVector.hpp"
#include "setup/sys_init.hpp"

using namespace mycel;
using namespace peripherals;


/**
 * @brief  Button-Interrupt -> LED-Toggle controller for a fixed Pin-pair.
 *
 * @details
 *  Binds a Button-Pin (EXTI-input) to a LED-Pin (GPIO-output) through the
 *  Signal/Slot-mechanism of MyCel. On every detected edge of the Button-Pin
 *  the connected ISR-handler toggles the LED-Pin.
 *
 * @tparam ButtonPin  The Button-Pin type; must satisfy the ExtiPin-concept
 *                    (an EXTI-capable pin, e.g. mycel::peripherals::ExtiPin<Pin<...>>).
 * @tparam LedPin     The LED-Pin type; must satisfy the Pin-concept
 *                    (a GPIO pin, e.g. mycel::peripherals::Pin<...>).
 *
 * ------------------------------------------------------------------------
 * This shows how the concepts of the peripherals can be used to propagate
 * the types in any classes and functions independent of the one used on creation.
 * ------------------------------------------------------------------------
 */
template<concepts::ExtiPin ButtonPin, concepts::Pin LedPin> class PinControl
{
	/**
	 * @brief  ISR-handler bound to the Interrupt-Signal of the Button-Pin.
	 *
	 * @details
	 *  Invoked through the Slot whenever the EXTI-line of the Button-Pin
	 *  detects an edge. Clears the pending EXTI-flags (so the interrupt can
	 *  re-trigger) and toggles the LED-Pin.
	 * ------------------------------------------------------------------------
	 * This shows how interrupts can be bound to a function or method.
	 * Multiple Slots can be used with one Signal and all bound Slots are called.
	 * This offers the possibility to use interrupts which affects multiple 
	 * peripheries (e.g. USART2 and USART3) with each of them.
	 * Just check in the ISR for the right interrupt source.
	 *
	 * Alternatively you can still overwrite the interrupt directly.
	 * Instead of the old C-stype "weak" mechanism, C++-style template specialization
	 * is used to do this. For the given functionality, this would been done by
	 * creating a function outside the class which looks like this:
	 * @code
	 * // The interrupt positions are defined in the file "interrupt_list.hpp" ("ArmIrq.hpp" for the arm interrupts).
	 * template<>
	 * void isr<interrupts::EXTI4_15_position>() noexcept
	 * {
	 *  ...
	 * }
	 * @endcode
	 * This approach is a bit faster and needs less memory than using the signal.
	 * But it breaks the object oriented pattern and reduces the reusability.
	 * So its mainly meant for interrupts which are called often and are rarely changed,
	 * like the ones used for the operating system.
	 * ------------------------------------------------------------------------
	 */
	void onButtonInterrupt() noexcept
	{
		//Clear the pending EXTI-flag, so the interrupt can re-trigger
		ButtonPin::clearFallingEdgePending();

		//Toggle the LED
		LedPin::toggle();
	}

	/// Slot that connects the ISR-handler to the Interrupt-Signal of the Button-Pin.
	SimpleSlot<&PinControl::onButtonInterrupt> buttonSlot {*this, &ButtonPin::interrupt()};

public:
	/**
	 * @brief  Initializes the Pin-pair and wires the ISR-handler.
	 *
	 * @details
	 *  - Enables the clocks of both GPIO-ports.
	 *  - Configures the LED-Pin as push-pull output (LED on at start).
	 *  - Configures the Button-Pin as EXTI-input with pull-up.
	 *  - Enables rising- and falling-edge detection on the EXTI-line.
	 *  - Enables the NVIC-vector and connects the Slot to the Interrupt-Signal.
	 *
	 * @note   Must be called exactly once, before the interrupt can fire.
	 *
	 * ------------------------------------------------------------------------
	 * This shows how the device level is used.
	 * Setting fields is done with type save enum types.
	 * Connections between peripherals are used via subtypes or calls to the type.
	 * e.g. "LedPin::Port::enableClk()": Pin-Type -> Port-Type -> call to RCC
	 * ------------------------------------------------------------------------
	 */
	void init()
	{
		//Enable clock of both ports
		ButtonPin::Pin::Port::enableClk();
		LedPin::Port::enableClk();

		//LED-Pin: Output push-pull, low speed, LED on at start
		LedPin::setMode(LedPin::Mode::Output);
		LedPin::setOutputType(LedPin::Outputtype::PushPull);
		LedPin::setSpeed(LedPin::Speed::Low);
		LedPin::set();

		//Button-Pin: Interrupt input with pull-up
		ButtonPin::setMode(ButtonPin::Mode::Input);
		ButtonPin::setPull(ButtonPin::Pull::PullUp);

		//EXTI: map the pin, detect falling edge, enable the interrupt line
		ButtonPin::configurePort();
		ButtonPin::enableFallingEdgeDetection();
		ButtonPin::enableInterrupt();
		ButtonPin::nvicVector::enable();
	}
};

/*
* ------------------------------------------------------------------------
* This shows how the types for the periphery can be used.
* Using invalid instances leads to compile-time errors.
* ------------------------------------------------------------------------
*/
using buttonpin = ExtiPin<Pin<'C', 13>>;
using ledpin = Pin<'A', 5>;
// Create the Instance
PinControl<buttonpin, ledpin> myPinControl;

int main()
{
	FlashPrefetch_Init(); //Enable Flash instruction prefetch
	SystemClock_Config(); //Set SYSCLK & PCLK to 64MHZ

	// call the init method
	myPinControl.init();

	while (true)
	{
		__asm__ volatile("wfi"); //Wait for Interrupt
	}
}
