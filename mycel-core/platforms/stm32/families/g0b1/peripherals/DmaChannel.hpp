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
