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

#include "mmio/nvic_m0.hpp"


namespace mycel::peripherals
{
	template<uint8_t Vector>
	requires(Vector < 32) struct NvicVector
	{
		NvicVector() = delete;
		
		using mmio_t = mmio::nvic_m0::Nvic;
		
		static constexpr uint8_t vector = Vector;		
		using Priority = mmio_t::Priority;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0xE000E100);
		}
				
		static __attribute__((always_inline)) inline void enable() noexcept
		{
			registers().template setena<Vector>().set();
		}
		static __attribute__((always_inline)) inline void disable() noexcept
		{
			registers().template clrena<Vector>().set();
		}
		static __attribute__((always_inline)) inline bool isPending() noexcept
		{
			return registers().template clrpend<Vector>().isSet();
		}
		static __attribute__((always_inline)) inline void setPending() noexcept
		{
			registers().template setpend<Vector>().set();
		}
		static __attribute__((always_inline)) inline void clearPending() noexcept
		{
			registers().template clrpend<Vector>().set();
		}
		static __attribute__((always_inline)) inline void setPriority(Priority prio) noexcept
		{
			registers().template ip<Vector>().write(prio);
		}
		static __attribute__((always_inline)) inline Priority getPriority() noexcept
		{
			return registers().template ip<Vector>().read();
		}
	};

} //namespace mycel::peripherals
