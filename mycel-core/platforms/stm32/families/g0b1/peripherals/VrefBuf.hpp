#pragma once

#include "mmio/vrefbuf_g0.hpp"

namespace mycel::peripherals
{
	struct VrefBuf
	{
		VrefBuf() = delete;
		
		using mmio_t = mmio::vrefbuf_g0::Vrefbuf;
		
		using Vrs = mmio_t::Vrs;
		
		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40010030);
		}
	};

} //namespace mycel::peripherals