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

#include "SignalSlot.hpp"
#include "arm_interrupt_list.hpp"
#include "concepts/ArmVector.hpp"
#include "concepts/NvicVector.hpp"
#include "interrupt_list.hpp"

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
		requires(concepts::NvicVector<Target> || concepts::ArmVector<Target>)
		inline __attribute__((always_inline)) static SimpleSignal& getInstance() noexcept
		{
			if constexpr(concepts::NvicVector<Target>)
			{
				static_assert(mycel::interrupts::usable[Target::vector],
					"Interrupt signal is disabled! If you want to use it, enable it in mycelConfig.hpp.");
			}
			else {
				static_assert(mycel::interrupts::armUsable.at(Target::vector),
									"Interrupt signal is disabled! If you want to use it, enable it in mycelConfig.hpp.");
			}
			static constinit SimpleSignal signal; //constinit removes necessity of guard variable
			return signal;
		}

		///Invokes a Callback instance for a specific Interrupt Source
		///@param Target Value specifying the Interrupt Vector to invoke (negative Values used for System Core Exceptions).
		///@returns true if the Interrupt Callback was invoked, false if no callback is registered.
		template<typename Target>
		requires(concepts::NvicVector<Target> || concepts::ArmVector<Target>)
		inline __attribute__((always_inline)) static bool invoke() noexcept
		{
			SimpleSignal& signal = getInstance<Target>();
			return signal.trigger();
		}
	};

} //namespace mycel
