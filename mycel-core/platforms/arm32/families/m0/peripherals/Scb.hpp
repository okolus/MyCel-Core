#pragma once

#include "mmio/scb_m0.hpp"

namespace mycel::peripherals
{
	struct Scb
	{
		Scb() = delete;
		
		using mmio_t = mmio::scb_m0::Scb;
		
		using Priority = mmio_t::Priority;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0xE000ED00);
		}
	};

} //namespace mycel::peripherals