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

#include "Rcc.hpp"
#include "interrupt_handling/Interrupt.hpp"
#include "mmio/timer_v3.hpp"
#include "peripherals/NvicVector.hpp"
#include "peripherals/DmaMux.hpp"

namespace mycel::peripherals
{	
	namespace timerHelper
	{
		template<uint8_t Index> struct TimerBase
		{
			static __attribute__((always_inline)) inline void enableClk() noexcept
			{
				Rcc::registers().timen<Index>().set();
			}
			static __attribute__((always_inline)) inline void disableClk() noexcept
			{
				Rcc::registers().timen<Index>().clear();
			}
			static __attribute__((always_inline)) inline bool isClkEnabled() noexcept
			{
				return Rcc::registers().timen<Index>().isSet();
			}

			static __attribute__((always_inline)) inline void enableSleepClk() noexcept
			{
				Rcc::registers().timsmen<Index>().set();
			}
			static __attribute__((always_inline)) inline void disableSleepClk() noexcept
			{
				Rcc::registers().timsmen<Index>().clear();
			}
			static __attribute__((always_inline)) inline bool isSleepClkEnabled() noexcept
			{
				return Rcc::registers().timsmen<Index>().isSet();
			}

			static __attribute__((always_inline)) inline void reset() noexcept
			{
				Rcc::registers().timrst<Index>().set();
				Rcc::registers().timrst<Index>().clear();
			}
		};
	}

	template<uint8_t Index> struct Timer;
		
	//Advanced Control Timer
	template<uint8_t Index> requires (Index == 1)
	struct Timer<Index> : private timerHelper::TimerBase<Index>
	{
		Timer() = delete;

		using mmio_t = mmio::timer_v3::Tim_adv;
		using cnt_t = uint16_t;
		static constexpr uint8_t index = Index;
		static constexpr uint8_t nrOfOutputChannels = 6;
		static constexpr uint8_t nrOfInputChannels = 4;

		using nvicVectorBrkUpTrgCom = NvicVector<13>;
		using nvicVectorCc = NvicVector<14>;

		using Dir = mmio_t::Dir;
		using Cms = mmio_t::Cms;
		using Ckd = mmio_t::Ckd;
		using Urs = mmio_t::Urs;
		using Mms2 = mmio_t::Mms2;
		using Filtervalue = mmio_t::Filtervalue;
		using Etps = mmio_t::Etps;
		using Etp = mmio_t::Etp;
		using Sms = mmio_t::Sms;
		using Ts = mmio_t::Ts;
		using Msm = mmio_t::Msm;
		using Ccs = mmio_t::Ccs;
		using Ocm = mmio_t::Ocm;
		using Bkp = mmio_t::Bkp;
		using Gc5c = mmio_t::Gc5c;
		using Bkinp = mmio_t::Bkinp;
		using Mms = mmio_t::Mms;
		using Ti1s = mmio_t::Ti1s;
		using Ccds = mmio_t::Ccds;
		using Lock = mmio_t::Lock;
		using Ossi = mmio_t::Ossi;
		using Ossr = mmio_t::Ossr;
		using ClkSel = mmio::rcc_g0b1_g0c1::Rcc::Timsel;
		
		enum class Pol : bool
		{
			High = false,
			Low = true
		};

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40012c00);
		}

		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& brkUpTrgComInterrupt() noexcept
		{
			return Interrupt::getInstance<nvicVectorBrkUpTrgCom>();
		}

		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& ccInterrupt() noexcept
		{
			return Interrupt::getInstance<nvicVectorCc>();
		}

		using timerHelper::TimerBase<Index>::enableClk;
		using timerHelper::TimerBase<Index>::disableClk;
		using timerHelper::TimerBase<Index>::isClkEnabled;
		using timerHelper::TimerBase<Index>::enableSleepClk;
		using timerHelper::TimerBase<Index>::disableSleepClk;
		using timerHelper::TimerBase<Index>::isSleepClkEnabled;
		using timerHelper::TimerBase<Index>::reset;
		
		static __attribute__((always_inline)) inline void setClkSrc(ClkSel clkSrc) noexcept
		{
			Rcc::registers().timsel<Index>().write(clkSrc);
		}
		static __attribute__((always_inline)) inline ClkSel getClkSrc() noexcept
		{
			return Rcc::registers().timsel<Index>().read();
		}

		static constexpr inline DmaMux::Mux getDmaMux_TrigCom() noexcept
		{
			return DmaMux::Mux::Tim1_trig_com;
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_Up() noexcept
		{
			return DmaMux::Mux::Tim1_up;
		}
	};
	
	//General Purpose Timer 32bit
	template<uint8_t Index> requires (Index == 2)
	struct Timer<Index> : private timerHelper::TimerBase<Index>
	{
		Timer() = delete;

		using mmio_t = mmio::timer_v3::Tim_gp32;
		using nvicVector =  NvicVector<15>;
		using cnt_t = uint32_t;
		static constexpr uint8_t index = Index;
		static constexpr uint8_t nrOfOutputChannels = 4;
		static constexpr uint8_t nrOfInputChannels = 0;

		using Dir = mmio_t::Dir;
		using Cms = mmio_t::Cms;
		using Ckd = mmio_t::Ckd;
		using Urs = mmio_t::Urs;
		using Filtervalue = mmio_t::Filtervalue;
		using Etps = mmio_t::Etps;
		using Etp = mmio_t::Etp;
		using Sms = mmio_t::Sms;
		using Ts = mmio_t::Ts;
		using Msm = mmio_t::Msm;
		using Ccs = mmio_t::Ccs;
		using Ocm = mmio_t::Ocm;
		using Mms = mmio_t::Mms;
		using Ti1s = mmio_t::Ti1s;
		using Ccds = mmio_t::Ccds;
		
		enum class Pol : bool
		{
			High = false,
			Low = true
		};

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40000000);
		}

		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().tim<Index>().isSet();
		}

		using timerHelper::TimerBase<Index>::enableClk;
		using timerHelper::TimerBase<Index>::disableClk;
		using timerHelper::TimerBase<Index>::isClkEnabled;
		using timerHelper::TimerBase<Index>::enableSleepClk;
		using timerHelper::TimerBase<Index>::disableSleepClk;
		using timerHelper::TimerBase<Index>::isSleepClkEnabled;
		using timerHelper::TimerBase<Index>::reset;

		static constexpr inline DmaMux::Mux getDmaMux_Trig() noexcept
		{
			return DmaMux::Mux::Tim2_trig;
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_Up() noexcept
		{
			return DmaMux::Mux::Tim2_up;
		}
	};
	
	//General Purpose Timers 16bit
	template<uint8_t Index> requires (Index >= 3 && Index <= 4)
	struct Timer<Index> : private timerHelper::TimerBase<Index>
	{
		Timer() = delete;

		using mmio_t = mmio::timer_v3::Tim_gp16;
		using nvicVector = NvicVector<16>;
		using cnt_t = uint16_t;
		static constexpr uint8_t index = Index;
		static constexpr uint8_t nrOfOutputChannels = 4;
		static constexpr uint8_t nrOfInputChannels = 0;

		using Dir = mmio_t::Dir;
		using Cms = mmio_t::Cms;
		using Ckd = mmio_t::Ckd;
		using Urs = mmio_t::Urs;
		using Filtervalue = mmio_t::Filtervalue;
		using Etps = mmio_t::Etps;
		using Etp = mmio_t::Etp;
		using Sms = mmio_t::Sms;
		using Ts = mmio_t::Ts;
		using Msm = mmio_t::Msm;
		using Ccs = mmio_t::Ccs;
		using Ocm = mmio_t::Ocm;
		using Mms = mmio_t::Mms;
		using Ti1s = mmio_t::Ti1s;
		using Ccds = mmio_t::Ccds;
		
		enum class Pol : bool
		{
			High = false,
			Low = true
		};

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40000400 + (0x400 * (Index - 3)));
		}

		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().tim<Index>().isSet();
		}

		using timerHelper::TimerBase<Index>::enableClk;
		using timerHelper::TimerBase<Index>::disableClk;
		using timerHelper::TimerBase<Index>::isClkEnabled;
		using timerHelper::TimerBase<Index>::enableSleepClk;
		using timerHelper::TimerBase<Index>::disableSleepClk;
		using timerHelper::TimerBase<Index>::isSleepClkEnabled;
		using timerHelper::TimerBase<Index>::reset;
		
		static constexpr inline DmaMux::Mux getDmaMux_Trig() noexcept
		{
			if constexpr (Index == 3)
			{
				return DmaMux::Mux::Tim3_trig;
			}
			if constexpr (Index == 4)
			{
				return DmaMux::Mux::Tim4_trig;
			}
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_Up() noexcept
		{
			if constexpr (Index == 3)
			{
				return DmaMux::Mux::Tim3_up;
			}
			if constexpr (Index == 4)
			{
				return DmaMux::Mux::Tim4_up;
			}
		}
	};
	
	//Basic Timers
	template<uint8_t Index> requires (Index >= 6 && Index <= 7)
	struct Timer<Index> : private timerHelper::TimerBase<Index>
	{
		Timer() = delete;

		using mmio_t = mmio::timer_v3::Tim_basic;
		using nvicVector = NvicVector<11 + Index /*17-18*/>;
		using cnt_t = uint16_t;
		static constexpr uint8_t index = Index;
		static constexpr uint8_t nrOfOutputChannels = 0;
		static constexpr uint8_t nrOfInputChannels = 0;

		using Urs = mmio_t::Urs;
		using Mms = mmio_t::Mms;

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40001000 + (0x400 * (Index - 6)));
		}

		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().tim<Index>().isSet();
		}

		using timerHelper::TimerBase<Index>::enableClk;
		using timerHelper::TimerBase<Index>::disableClk;
		using timerHelper::TimerBase<Index>::isClkEnabled;
		using timerHelper::TimerBase<Index>::enableSleepClk;
		using timerHelper::TimerBase<Index>::disableSleepClk;
		using timerHelper::TimerBase<Index>::isSleepClkEnabled;
		using timerHelper::TimerBase<Index>::reset;
		
		static constexpr inline DmaMux::Mux getDmaMux_Up() noexcept
		{
			if constexpr (Index == 6)
			{
				return DmaMux::Mux::Tim6_up;
			}
			if constexpr (Index == 7)
			{
				return DmaMux::Mux::Tim7_up;
			}
		}
	};
	
	//One Channel Timer
	template<uint8_t Index> requires (Index == 14)
	struct Timer<Index> : private timerHelper::TimerBase<Index>
	{
		Timer() = delete;

		using mmio_t = mmio::timer_v3::Tim_1ch;
		using nvicVector = NvicVector<19>;
		using cnt_t = uint16_t;
		static constexpr uint8_t index = Index;
		static constexpr uint8_t nrOfOutputChannels = 1;
		static constexpr uint8_t nrOfInputChannels = 0;

		using Ckd = mmio_t::Ckd;
		using Urs = mmio_t::Urs;
		using Filtervalue = mmio_t::Filtervalue;
		using Ccs = mmio_t::Ccs;
		using Ocm = mmio_t::Ocm;
		
		enum class Pol : bool
		{
			High = false,
			Low = true
		};

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40002000);
		}

		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().tim<Index>().isSet();
		}

		using timerHelper::TimerBase<Index>::enableClk;
		using timerHelper::TimerBase<Index>::disableClk;
		using timerHelper::TimerBase<Index>::isClkEnabled;
		using timerHelper::TimerBase<Index>::enableSleepClk;
		using timerHelper::TimerBase<Index>::disableSleepClk;
		using timerHelper::TimerBase<Index>::isSleepClkEnabled;
		using timerHelper::TimerBase<Index>::reset;
	};
	
	//Two Channel Timer with complementary Output
	template<uint8_t Index> requires (Index == 15)
	struct Timer<Index> : private timerHelper::TimerBase<Index>
	{
		Timer() = delete;

		using mmio_t = mmio::timer_v3::Tim_2ch_cmp;
		using nvicVector = NvicVector<20>;
		using cnt_t = uint16_t;
		static constexpr uint8_t index = Index;
		static constexpr uint8_t nrOfOutputChannels = 2;
		static constexpr uint8_t nrOfInputChannels = 0;

		using Ckd = mmio_t::Ckd;
		using Urs = mmio_t::Urs;
		using Filtervalue = mmio_t::Filtervalue;
		using Sms = mmio_t::Sms;
		using Ts = mmio_t::Ts;
		using Msm = mmio_t::Msm;
		using Ccs = mmio_t::Ccs;
		using Ocm = mmio_t::Ocm;
		using Mms = mmio_t::Mms;
		using Ti1s = mmio_t::Ti1s;
		using Ccds = mmio_t::Ccds;
		using Lock = mmio_t::Lock;
		using Ossi = mmio_t::Ossi;
		using Ossr = mmio_t::Ossr;
		using Bkp = mmio_t::Bkp;
		using Bkinp = mmio_t::Bkinp;
		using ClkSel = mmio::rcc_g0b1_g0c1::Rcc::Timsel;
		
		enum class Pol : bool
		{
			High = false,
			Low = true
		};

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40014000);
		}

		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().tim<Index>().isSet();
		}

		using timerHelper::TimerBase<Index>::enableClk;
		using timerHelper::TimerBase<Index>::disableClk;
		using timerHelper::TimerBase<Index>::isClkEnabled;
		using timerHelper::TimerBase<Index>::enableSleepClk;
		using timerHelper::TimerBase<Index>::disableSleepClk;
		using timerHelper::TimerBase<Index>::isSleepClkEnabled;
		using timerHelper::TimerBase<Index>::reset;
		
		static __attribute__((always_inline)) inline void setClkSrc(ClkSel clkSrc) noexcept
		{
			Rcc::registers().timsel<Index>().write(clkSrc);
		}
		static __attribute__((always_inline)) inline ClkSel getClkSrc() noexcept
		{
			return Rcc::registers().timsel<Index>().read();
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_TrigCom() noexcept
		{
			return DmaMux::Mux::Tim15_trig_com;
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_Up() noexcept
		{
			return DmaMux::Mux::Tim15_up;
		}
	};
	
	//One Channel Timers with complementary Output
	template<uint8_t Index> requires (Index >= 16 && Index <= 17)
	struct Timer<Index> : private timerHelper::TimerBase<Index>
	{
		Timer() = delete;

		using mmio_t = mmio::timer_v3::Tim_1ch_cmp;
		using nvicVector = NvicVector<5 + Index /*21-22*/>;
		using cnt_t = uint16_t;
		static constexpr uint8_t index = Index;
		static constexpr uint8_t nrOfOutputChannels = 1;
		static constexpr uint8_t nrOfInputChannels = 0;

		using Ckd = mmio_t::Ckd;
		using Urs = mmio_t::Urs;
		using Filtervalue = mmio_t::Filtervalue;
		using Ccs = mmio_t::Ccs;
		using Ocm = mmio_t::Ocm;
		using Ccds = mmio_t::Ccds;
		using Lock = mmio_t::Lock;
		using Ossi = mmio_t::Ossi;
		using Ossr = mmio_t::Ossr;
		using Bkp = mmio_t::Bkp;
		using Bkinp = mmio_t::Bkinp;
		
		enum class Pol : bool
		{
			High = false,
			Low = true
		};

		static __attribute__((always_inline)) inline mmio_t& registers() noexcept
		{
			return *reinterpret_cast<mmio_t*>(0x40014400 + (0x400 * (Index - 16)));
		}

		template <typename UNUSED = void>
		static __attribute__((always_inline)) constexpr SimpleSignal& interrupt() noexcept
		{
			return Interrupt::getInstance<nvicVector>();
		}
		
		static __attribute__((always_inline)) inline bool interruptPending() noexcept
		{
			return Syscfg::registers().tim<Index>().isSet();
		}

		using timerHelper::TimerBase<Index>::enableClk;
		using timerHelper::TimerBase<Index>::disableClk;
		using timerHelper::TimerBase<Index>::isClkEnabled;
		using timerHelper::TimerBase<Index>::enableSleepClk;
		using timerHelper::TimerBase<Index>::disableSleepClk;
		using timerHelper::TimerBase<Index>::isSleepClkEnabled;
		using timerHelper::TimerBase<Index>::reset;
		
		static constexpr inline DmaMux::Mux getDmaMux_Com() noexcept
		{
			if constexpr (Index == 16)
			{
				return DmaMux::Mux::Tim16_com;
			}
			if constexpr (Index == 17)
			{
				return DmaMux::Mux::Tim17_com;
			}
		}
		
		static constexpr inline DmaMux::Mux getDmaMux_Up() noexcept
		{
			if constexpr (Index == 16)
			{
				return DmaMux::Mux::Tim16_up;
			}
			if constexpr (Index == 17)
			{
				return DmaMux::Mux::Tim17_up;
			}
		}
	};

} //namespace mycel::peripherals
