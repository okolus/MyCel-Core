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

#include "concepts/Dma.hpp"
#include "mmio/bdma_v1.hpp"
#include "Syscfg.hpp"

namespace mycel::peripherals
{

	template<concepts::Dma Dma, uint8_t Channel>
	requires((Channel >= 1) && (Channel <= Dma::nrOfChannels)) struct DmaChannel : public Dma
	{
		static constexpr uint8_t channel = Channel;
		using mmio_t = mmio::bdma_v1::Ch;

		using Dir = mmio_t::Dir;
		using Size = mmio_t::Size;
		using Prio = mmio_t::Prio;

		using nvicVector = Dma::template nvicVector<Channel>;

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return Dma::registers().template ch<Channel>();
		}

		static constexpr __attribute__((always_inline)) inline SimpleSignal& interrupt() noexcept
		{
			return Dma::template interrupt<Channel>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			if constexpr (Dma::index == 1)
			{
				return Syscfg::registers().dma1_ch<Channel>().isSet();
			}
			else if constexpr (Dma::index == 2)
			{
				return Syscfg::registers().dma2_ch<Channel>().isSet();
			}
		}

		static constexpr inline __attribute__((always_inline)) uint8_t dmaMuxChannelNr() noexcept
		{
			return Dma::template dmaMuxChannelNr<Channel>();
		}
	};

} //namespace mycel::peripherals
