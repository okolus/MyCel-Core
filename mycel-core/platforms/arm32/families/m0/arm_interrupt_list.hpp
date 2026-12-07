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

#include "mycelConfig.hpp"
#include "peripherals/ArmIrq.hpp"




namespace mycel::interrupts
{
	template <typename Key, typename Value, std::size_t Size>
	struct ConstexprMap {
	    std::pair<Key, Value> data[Size];

	    // 'consteval' guarantees compile-time evaluation and fails compilation
	    // with the helper's name in the error message if the key is missing.
	    consteval Value at(Key key) const {
	        for (const auto& [k, v] : data) {
	            if (k == key) return v;
	        }
	        key_not_found_in_ConstexprMap(); // Undefined non-constexpr function -> compile error!
	        return {};
	    }

	private:
	    static void key_not_found_in_ConstexprMap(); // Intentionally undefined
	};
	
	
	constexpr ConstexprMap armUsable {{
	    std::pair{ArmIrq::Nmi,       NMI_usable},
	    std::pair{ArmIrq::HardFault, HARD_FAULT_usable},
	    std::pair{ArmIrq::Svc,       SVC_usable},
	    std::pair{ArmIrq::PendSv,    PEND_SV_usable},
	    std::pair{ArmIrq::SysTick,   SYS_TICK_usable}
	}};
	
	
}

