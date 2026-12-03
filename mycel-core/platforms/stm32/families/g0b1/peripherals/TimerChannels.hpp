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

#include "concepts/Pin.hpp"
#include "concepts/Timer.hpp"
#include "peripherals/Pins.hpp"
#include "Timers.hpp"

namespace mycel::peripherals
{
	//Timer Channels (As individual parts of Timers)
	template<uint8_t Index, concepts::Timer Timer>
	requires(Index > 0 && Index <= Timer::nrOfOutputChannels)
	struct TimerChannel : Timer
	{
		TimerChannel() = delete;
	
		static constexpr uint8_t index = Index;
		
		static constexpr inline auto getDmaMux_Ch() noexcept
		{
			static_assert(false, "TimerX ChannelX has no connection to DmaMux");
			return false;
		}
	
		template<concepts::Pin = Pin<'A', 0>> static inline void setupPin() noexcept
		{
			static_assert(false, "This Pin cannot function as TimerX ChannelX Output");
		}
		template<concepts::Pin = Pin<'A', 0>> static inline constexpr bool isComplementaryPin() noexcept
		{
			return false;
		}
	};
	
	//Timer 1 Channel 1
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<1, Timer<1>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim1_ch1;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<1>>::setupPin<Pin<'A', 7>>() noexcept
	{
		Pin<'A', 7>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<1>>::isComplementaryPin<Pin<'A', 7>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<1>>::setupPin<Pin<'A', 8>>() noexcept
	{
		Pin<'A', 8>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<1>>::setupPin<Pin<'B', 13>>() noexcept
	{
		Pin<'B', 13>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<1>>::isComplementaryPin<Pin<'B', 13>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<1>>::setupPin<Pin<'C', 8>>() noexcept
	{
		Pin<'C', 8>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<1>>::setupPin<Pin<'D', 2>>() noexcept
	{
		Pin<'D', 2>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<1>>::isComplementaryPin<Pin<'D', 2>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<1>>::setupPin<Pin<'E', 8>>() noexcept
	{
		Pin<'E', 8>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<1>>::isComplementaryPin<Pin<'E', 8>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<1>>::setupPin<Pin<'E', 9>>() noexcept
	{
		Pin<'E', 9>::setAlternateFunction<1>();
	}

	//Timer 1 Channel 2
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<2, Timer<1>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim1_ch2;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<1>>::setupPin<Pin<'A', 9>>() noexcept
	{
		Pin<'A', 9>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<1>>::setupPin<Pin<'B', 0>>() noexcept
	{
		Pin<'B', 0>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<2, Timer<1>>::isComplementaryPin<Pin<'B', 0>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<1>>::setupPin<Pin<'B', 3>>() noexcept
	{
		Pin<'B', 3>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<1>>::setupPin<Pin<'B', 14>>() noexcept
	{
		Pin<'B', 14>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<2, Timer<1>>::isComplementaryPin<Pin<'B', 14>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<1>>::setupPin<Pin<'C', 9>>() noexcept
	{
		Pin<'C', 9>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<1>>::setupPin<Pin<'D', 3>>() noexcept
	{
		Pin<'D', 3>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<2, Timer<1>>::isComplementaryPin<Pin<'D', 3>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<1>>::setupPin<Pin<'E', 10>>() noexcept
	{
		Pin<'E', 10>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<2, Timer<1>>::isComplementaryPin<Pin<'E', 10>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<1>>::setupPin<Pin<'E', 11>>() noexcept
	{
		Pin<'E', 11>::setAlternateFunction<1>();
	}

	//Timer 1 Channel 3
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<3, Timer<1>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim1_ch3;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<1>>::setupPin<Pin<'A', 10>>() noexcept
	{
		Pin<'A', 10>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<1>>::setupPin<Pin<'B', 1>>() noexcept
	{
		Pin<'B', 1>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<3, Timer<1>>::isComplementaryPin<Pin<'B', 1>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<1>>::setupPin<Pin<'B', 6>>() noexcept
	{
		Pin<'B', 6>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<1>>::setupPin<Pin<'B', 15>>() noexcept
	{
		Pin<'B', 15>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<3, Timer<1>>::isComplementaryPin<Pin<'B', 15>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<1>>::setupPin<Pin<'C', 10>>() noexcept
	{
		Pin<'C', 10>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<1>>::setupPin<Pin<'D', 4>>() noexcept
	{
		Pin<'D', 4>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<3, Timer<1>>::isComplementaryPin<Pin<'D', 4>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<1>>::setupPin<Pin<'E', 12>>() noexcept
	{
		Pin<'E', 12>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<3, Timer<1>>::isComplementaryPin<Pin<'E', 12>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<1>>::setupPin<Pin<'E', 13>>() noexcept
	{
		Pin<'E', 13>::setAlternateFunction<1>();
	}

	//Timer 1 Channel 4
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<4, Timer<1>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim1_ch4;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<1>>::setupPin<Pin<'A', 11>>() noexcept
	{
		Pin<'A', 11>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<1>>::setupPin<Pin<'C', 11>>() noexcept
	{
		Pin<'C', 11>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<1>>::setupPin<Pin<'E', 14>>() noexcept
	{
		Pin<'E', 14>::setAlternateFunction<1>();
	}
	
	//Timer 2 Channel 1
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<1, Timer<2>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim2_ch1;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<2>>::setupPin<Pin<'A', 0>>() noexcept
	{
		Pin<'A', 0>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<2>>::setupPin<Pin<'A', 5>>() noexcept
	{
		Pin<'A', 5>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<2>>::setupPin<Pin<'A', 15>>() noexcept
	{
		Pin<'A', 15>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<2>>::setupPin<Pin<'C', 4>>() noexcept
	{
		Pin<'C', 4>::setAlternateFunction<2>();
	}

	//Timer 2 Channel 2
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<2, Timer<2>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim2_ch2;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<2>>::setupPin<Pin<'A', 1>>() noexcept
	{
		Pin<'A', 1>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<2>>::setupPin<Pin<'B', 3>>() noexcept
	{
		Pin<'B', 3>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<2>>::setupPin<Pin<'C', 5>>() noexcept
	{
		Pin<'C', 5>::setAlternateFunction<2>();
	}

	//Timer 2 Channel 3
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<3, Timer<2>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim2_ch3;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<2>>::setupPin<Pin<'A', 2>>() noexcept
	{
		Pin<'A', 2>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<2>>::setupPin<Pin<'B', 10>>() noexcept
	{
		Pin<'B', 10>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<2>>::setupPin<Pin<'C', 6>>() noexcept
	{
		Pin<'C', 6>::setAlternateFunction<2>();
	}

	//Timer 2 Channel 4
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<4, Timer<2>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim2_ch4;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<2>>::setupPin<Pin<'A', 3>>() noexcept
	{
		Pin<'A', 3>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<2>>::setupPin<Pin<'B', 11>>() noexcept
	{
		Pin<'B', 11>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<2>>::setupPin<Pin<'C', 7>>() noexcept
	{
		Pin<'C', 7>::setAlternateFunction<2>();
	}
	
	//Timer 3 Channel 1
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<1, Timer<3>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim3_ch1;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<3>>::setupPin<Pin<'A', 6>>() noexcept
	{
		Pin<'A', 6>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<3>>::setupPin<Pin<'B', 4>>() noexcept
	{
		Pin<'B', 4>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<3>>::setupPin<Pin<'C', 6>>() noexcept
	{
		Pin<'C', 6>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<3>>::setupPin<Pin<'E', 3>>() noexcept
	{
		Pin<'E', 3>::setAlternateFunction<1>();
	}

	//Timer 3 Channel 2
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<2, Timer<3>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim3_ch2;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<3>>::setupPin<Pin<'A', 7>>() noexcept
	{
		Pin<'A', 7>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<3>>::setupPin<Pin<'B', 5>>() noexcept
	{
		Pin<'B', 5>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<3>>::setupPin<Pin<'C', 7>>() noexcept
	{
		Pin<'C', 7>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<3>>::setupPin<Pin<'E', 4>>() noexcept
	{
		Pin<'E', 4>::setAlternateFunction<1>();
	}

	//Timer 3 Channel 3
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<3, Timer<3>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim3_ch3;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<3>>::setupPin<Pin<'B', 0>>() noexcept
	{
		Pin<'B', 0>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<3>>::setupPin<Pin<'C', 8>>() noexcept
	{
		Pin<'C', 8>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<3>>::setupPin<Pin<'E', 5>>() noexcept
	{
		Pin<'E', 5>::setAlternateFunction<1>();
	}

	//Timer 3 Channel 4
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<4, Timer<3>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim3_ch4;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<3>>::setupPin<Pin<'B', 1>>() noexcept
	{
		Pin<'B', 1>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<3>>::setupPin<Pin<'C', 9>>() noexcept
	{
		Pin<'C', 9>::setAlternateFunction<1>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<3>>::setupPin<Pin<'E', 6>>() noexcept
	{
		Pin<'E', 6>::setAlternateFunction<1>();
	}

	//Timer 4 Channel 1
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<1, Timer<4>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim4_ch1;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<4>>::setupPin<Pin<'B', 6>>() noexcept
	{
		Pin<'B', 6>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<4>>::setupPin<Pin<'D', 12>>() noexcept
	{
		Pin<'D', 12>::setAlternateFunction<2>();
	}

	//Timer 4 Channel 2
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<2, Timer<4>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim4_ch2;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<4>>::setupPin<Pin<'B', 7>>() noexcept
	{
		Pin<'B', 7>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<4>>::setupPin<Pin<'D', 13>>() noexcept
	{
		Pin<'D', 13>::setAlternateFunction<2>();
	}

	//Timer 4 Channel 3
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<3, Timer<4>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim4_ch3;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<4>>::setupPin<Pin<'B', 8>>() noexcept
	{
		Pin<'B', 8>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<3, Timer<4>>::setupPin<Pin<'D', 14>>() noexcept
	{
		Pin<'D', 14>::setAlternateFunction<2>();
	}

	//Timer 4 Channel 4
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<4, Timer<4>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim4_ch4;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<4>>::setupPin<Pin<'B', 9>>() noexcept
	{
		Pin<'B', 9>::setAlternateFunction<9>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<4, Timer<4>>::setupPin<Pin<'D', 15>>() noexcept
	{
		Pin<'D', 15>::setAlternateFunction<2>();
	}
		
	//Timer 14 Channel 1
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<14>>::setupPin<Pin<'A', 4>>() noexcept
	{
		Pin<'A', 4>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<14>>::setupPin<Pin<'A', 7>>() noexcept
	{
		Pin<'A', 7>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<14>>::setupPin<Pin<'B', 1>>() noexcept
	{
		Pin<'B', 1>::setAlternateFunction<0>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<14>>::setupPin<Pin<'C', 12>>() noexcept
	{
		Pin<'C', 12>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<14>>::setupPin<Pin<'F', 0>>() noexcept
	{
		Pin<'F', 0>::setAlternateFunction<2>();
	}	
	
	//Timer 15 Channel 1
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<1, Timer<15>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim15_ch1;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<15>>::setupPin<Pin<'A', 1>>() noexcept
	{
		Pin<'A', 1>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<15>>::isComplementaryPin<Pin<'A', 1>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<15>>::setupPin<Pin<'A', 2>>() noexcept
	{
		Pin<'A', 2>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<15>>::setupPin<Pin<'B', 13>>() noexcept
	{
		Pin<'B', 13>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<15>>::isComplementaryPin<Pin<'B', 13>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<15>>::setupPin<Pin<'B', 14>>() noexcept
	{
		Pin<'B', 14>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<15>>::setupPin<Pin<'B', 15>>() noexcept
	{
		Pin<'B', 15>::setAlternateFunction<4>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<15>>::isComplementaryPin<Pin<'B', 15>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<15>>::setupPin<Pin<'C', 1>>() noexcept
	{
		Pin<'C', 1>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<15>>::setupPin<Pin<'F', 1>>() noexcept
	{
		Pin<'F', 1>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<15>>::isComplementaryPin<Pin<'F', 1>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<15>>::setupPin<Pin<'F', 12>>() noexcept
	{
		Pin<'F', 12>::setAlternateFunction<0>();
	}

	//Timer 15 Channel 2
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<2, Timer<15>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim15_ch2;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<15>>::setupPin<Pin<'A', 3>>() noexcept
	{
		Pin<'A', 3>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<15>>::setupPin<Pin<'B', 15>>() noexcept
	{
		Pin<'B', 15>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<15>>::setupPin<Pin<'C', 2>>() noexcept
	{
		Pin<'C', 2>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<2, Timer<15>>::setupPin<Pin<'F', 13>>() noexcept
	{
		Pin<'F', 13>::setAlternateFunction<0>();
	}	
	
	//Timer 16 Channel 1
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<1, Timer<16>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim16_ch1;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<16>>::setupPin<Pin<'A', 6>>() noexcept
	{
		Pin<'A', 6>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<16>>::setupPin<Pin<'B', 6>>() noexcept
	{
		Pin<'B', 6>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<16>>::isComplementaryPin<Pin<'B', 6>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<16>>::setupPin<Pin<'B', 8>>() noexcept
	{
		Pin<'B', 8>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<16>>::setupPin<Pin<'D', 0>>() noexcept
	{
		Pin<'D', 0>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<16>>::setupPin<Pin<'E', 0>>() noexcept
	{
		Pin<'E', 0>::setAlternateFunction<0>();
	}

	//Timer 17 Channel 1
	template<> __attribute__((always_inline)) inline constexpr auto TimerChannel<1, Timer<17>>::getDmaMux_Ch() noexcept
	{
		return DmaMux::Mux::Tim17_ch1;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<17>>::setupPin<Pin<'A', 7>>() noexcept
	{
		Pin<'A', 7>::setAlternateFunction<5>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<17>>::setupPin<Pin<'B', 7>>() noexcept
	{
		Pin<'B', 7>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline constexpr bool TimerChannel<1, Timer<17>>::isComplementaryPin<Pin<'B', 7>>() noexcept
	{
		return true;
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<17>>::setupPin<Pin<'B', 9>>() noexcept
	{
		Pin<'B', 9>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<17>>::setupPin<Pin<'D', 1>>() noexcept
	{
		Pin<'D', 1>::setAlternateFunction<2>();
	}
	template<> template<> __attribute__((always_inline)) inline void TimerChannel<1, Timer<17>>::setupPin<Pin<'E', 1>>() noexcept
	{
		Pin<'E', 1>::setAlternateFunction<0>();
	}
}