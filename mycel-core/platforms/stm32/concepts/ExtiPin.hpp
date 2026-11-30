#pragma once

#include <concepts>
#include "Exti.hpp"
#include "Pin.hpp"
#include "SignalSlot.hpp"

namespace mycel::concepts
{
	//Concept of "ExtiPin" - STM32 Periphery
	template<typename P>
	concept ExtiPin = requires {
		requires Exti<typename P::Exti>;
		requires Pin<typename P::Pin>;
		requires std::is_enum<typename P::TriggerEdge>::value;
		{ P::configurePort() } -> std::same_as<void>;
		{ P::enableRisingEdgeDetection() } -> std::same_as<void>;
		{ P::disableRisingEdgeDetection() } -> std::same_as<void>;
		{ P::isRisingEdgeDetectionEnabled() } -> std::same_as<bool>;
		{ P::enableFallingEdgeDetection() } -> std::same_as<void>;
		{ P::disableFallingEdgeDetection() } -> std::same_as<void>;
		{ P::isFallingEdgeDetectionEnabled() } -> std::same_as<bool>;
		{ P::triggerRisingEdge() } -> std::same_as<void>;
		{ P::isRisingEdgePending() } -> std::same_as<bool>;
		{ P::isFallingEdgePending() } -> std::same_as<bool>;
		{ P::clearRisingEdgePending() } -> std::same_as<void>;
		{ P::clearFallingEdgePending() } -> std::same_as<void>;
		{ P::interrupt() } -> std::same_as<SimpleSignal&>;
		{ P::interruptPending() } -> std::same_as<bool>;
	};

} //namespace mycel::concepts
