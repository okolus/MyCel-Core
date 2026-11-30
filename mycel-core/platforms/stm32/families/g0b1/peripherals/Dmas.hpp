#pragma once

#include "Rcc.hpp"
#include "interrupt_handling/Interrupt.hpp"
#include "mmio/bdma_v1.hpp"
#include "peripherals/DmaMux.hpp"
#include "peripherals/NvicVector.hpp"

namespace mycel::peripherals
{
	namespace helper
	{
		template<uint8_t Index> struct DmaBase
		{
			static __attribute__((always_inline)) inline void enableClk() noexcept
			{
				Rcc::registers().dmaen<Index>().set();
			}
			static __attribute__((always_inline)) inline void disableClk() noexcept
			{
				Rcc::registers().dmaen<Index>().clear();
			}
			static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
			{
				return Rcc::registers().dmaen<Index>().isSet();
			}

			static __attribute__((always_inline)) inline void enableSleepClk() noexcept
			{
				Rcc::registers().dmasmen<Index>().set();
			}
			static __attribute__((always_inline)) inline void disableSleepClk() noexcept
			{
				Rcc::registers().dmasmen<Index>().clear();
			}
			static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
			{
				return Rcc::registers().dmasmen<Index>().isSet();
			}

			static __attribute__((always_inline)) inline void reset() noexcept
			{
				Rcc::registers().dmarst<Index>().set();
				Rcc::registers().dmarst<Index>().clear();
			}
		};
	} //namespace helper

	template<uint8_t Index> struct Dma;

	template<uint8_t Index>
	requires(Index == 1) struct Dma<Index> : private helper::DmaBase<Index>
	{
		static constexpr uint8_t nrOfChannels = 7;
		using mmio_t = mmio::bdma_v1::Dma<nrOfChannels>;
		static constexpr uint8_t index = Index;

		using Dir = mmio::bdma_v1::Ch::Dir;
		using Size = mmio::bdma_v1::Ch::Size;
		using Prio = mmio::bdma_v1::Ch::Prio;
		
		using dmaMux = DmaMux;
		template<uint8_t Channel>
		requires(Channel >= 1 && Channel <= nrOfChannels)
		using nvicVector = NvicVector < Channel == 1 ? 9 : (Channel <= 3 ? 10 : 11) > ;

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40020000);
		}

		template<uint8_t Channel>
		requires(Channel >= 1 && Channel <= nrOfChannels)
		static constexpr inline __attribute__((always_inline)) uint8_t dmaMuxChannelNr() noexcept
		{
			return Channel - 1;
		}

		template<uint8_t Channel>
		requires(Channel >= 1 && Channel <= nrOfChannels)
		static constexpr __attribute__((always_inline)) inline SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector<Channel>>();
		}
		
		using helper::DmaBase<Index>::enableClk;
		using helper::DmaBase<Index>::disableClk;
		using helper::DmaBase<Index>::isClkEnabled;
		using helper::DmaBase<Index>::enableSleepClk;
		using helper::DmaBase<Index>::disableSleepClk;
		using helper::DmaBase<Index>::isSleepClkEnabled;
		using helper::DmaBase<Index>::reset;
	};

	template<uint8_t Index>
	requires(Index == 2) struct Dma<Index> : private helper::DmaBase<Index>
	{
		static constexpr uint8_t nrOfChannels = 5;
		using mmio_t = mmio::bdma_v1::Dma<nrOfChannels>;
		static constexpr uint8_t index = Index;
		
		using dmaMux = DmaMux;
		template<uint8_t Channel>
		requires(Channel >= 1 && Channel <= nrOfChannels) using nvicVector = NvicVector<11>;

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40020400);
		}

		template<uint8_t Channel>
		requires(Channel >= 1 && Channel <= nrOfChannels)
		static constexpr inline __attribute__((always_inline)) uint8_t dmaMuxChannelNr() noexcept
		{
			return Channel + 6;
		}

		template<uint8_t Channel>
		requires(Channel >= 1 && Channel <= nrOfChannels)
		static constexpr __attribute__((always_inline)) inline SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector<Channel>>();
		}

		using helper::DmaBase<Index>::enableClk;
		using helper::DmaBase<Index>::disableClk;
		using helper::DmaBase<Index>::isClkEnabled;
		using helper::DmaBase<Index>::enableSleepClk;
		using helper::DmaBase<Index>::disableSleepClk;
		using helper::DmaBase<Index>::isSleepClkEnabled;
		using helper::DmaBase<Index>::reset;
	};

} //namespace mycel::peripherals
