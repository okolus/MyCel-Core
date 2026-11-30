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
