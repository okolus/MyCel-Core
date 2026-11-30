#pragma once

#include "SignalSlot.hpp"
#include "concepts/NvicVector.hpp"
#include "concepts/ArmVector.hpp"

namespace mycel
{
	///Callback specialization for Interrupts
	class Interrupt final
	{
	public:	
		Interrupt() = delete;

		///Access the Callback instance for a specific Interrupt Source
		///@param Target Value specifying the Interrupt Vector to access (negative Values used for System Core Exceptions).
		///@returns A reference to the Callback instance associated with the Interrupt Source.
		template<typename Target>
		requires (concepts::NvicVector<Target> || concepts::ArmVector<Target>)
		constexpr inline __attribute__((always_inline)) static SimpleSignal& getInstance() noexcept
		{
			static constinit SimpleSignal signal; //constinit removes necessity of guard variable
			return signal;
		}

		///Invokes a Callback instance for a specific Interrupt Source
		///@param Target Value specifying the Interrupt Vector to invoke (negative Values used for System Core Exceptions).
		///@returns true if the Interrupt Callback was invoked, false if no callback is registered.
		template<typename Target>
		requires (concepts::NvicVector<Target> || concepts::ArmVector<Target>)
		inline __attribute__((always_inline)) static bool invoke() noexcept
		{
			SimpleSignal& signal = getInstance<Target>();
			return signal.trigger();
		}
	};

} //namespace mycel
