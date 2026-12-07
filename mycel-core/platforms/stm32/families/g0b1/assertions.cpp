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

#include "concepts/Flash.hpp"
#include "concepts/Rcc.hpp"
#include "concepts/Pin.hpp"
#include "concepts/Port.hpp"
#include "concepts/Pwr.hpp"
#include "concepts/Syscfg.hpp"
#include "concepts/VrefBuf.hpp"
#include "concepts/Exti.hpp"
#include "concepts/ExtiPin.hpp"
#include "concepts/Timer.hpp"
#include "concepts/TimerChannel.hpp"
#include "concepts/Spi.hpp"
#include "concepts/Dma.hpp"
#include "concepts/DmaMux.hpp"
#include "concepts/DmaChannel.hpp"
#include "concepts/Usart.hpp"
#include "concepts/LpUart.hpp"
#include "concepts/Usb.hpp"
#include "concepts/I2c.hpp"
#include "concepts/Rng.hpp"

#include "peripherals/Flash.hpp"
#include "peripherals/Rcc.hpp"
#include "peripherals/Pins.hpp"
#include "peripherals/Ports.hpp"
#include "peripherals/Pwr.hpp"
#include "peripherals/Syscfg.hpp"
#include "peripherals/VrefBuf.hpp"
#include "peripherals/Extis.hpp"
#include "peripherals/ExtiPins.hpp"
#include "peripherals/Timers.hpp"
#include "peripherals/TimerChannels.hpp"
#include "peripherals/Spis.hpp"
#include "peripherals/DmaMux.hpp"
#include "peripherals/Dmas.hpp"
#include "peripherals/DmaChannel.hpp"
#include "peripherals/Usarts.hpp"
#include "peripherals/Usbs.hpp"
#include "peripherals/I2cs.hpp"
#include "peripherals/Rng.hpp"

using namespace mycel;

static_assert(concepts::Flash<peripherals::Flash>);
static_assert(concepts::Rcc<peripherals::Rcc>);
static_assert(concepts::Pwr<peripherals::Pwr>);
static_assert(concepts::Syscfg<peripherals::Syscfg>);
static_assert(concepts::VrefBuf<peripherals::VrefBuf>);

static_assert(concepts::Port<peripherals::Port<'A'>>);
static_assert(concepts::Port<peripherals::Port<'B'>>);
static_assert(concepts::Port<peripherals::Port<'C'>>);
static_assert(concepts::Port<peripherals::Port<'D'>>);
static_assert(concepts::Port<peripherals::Port<'E'>>);
static_assert(concepts::Port<peripherals::Port<'F'>>);

static_assert(concepts::Pin<peripherals::Pin<'A', 0>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 1>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 2>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 3>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 4>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 5>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 6>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 7>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 8>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 9>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 10>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 11>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 12>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 13>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 14>>);
static_assert(concepts::Pin<peripherals::Pin<'A', 15>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 0>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 1>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 2>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 3>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 4>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 5>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 6>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 7>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 8>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 9>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 10>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 11>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 12>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 13>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 14>>);
static_assert(concepts::Pin<peripherals::Pin<'B', 15>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 0>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 1>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 2>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 3>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 4>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 5>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 6>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 7>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 8>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 9>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 10>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 11>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 12>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 13>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 14>>);
static_assert(concepts::Pin<peripherals::Pin<'C', 15>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 0>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 1>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 2>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 3>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 4>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 5>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 6>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 7>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 8>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 9>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 10>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 11>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 12>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 13>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 14>>);
static_assert(concepts::Pin<peripherals::Pin<'D', 15>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 0>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 1>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 2>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 3>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 4>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 5>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 6>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 7>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 8>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 9>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 10>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 11>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 12>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 13>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 14>>);
static_assert(concepts::Pin<peripherals::Pin<'E', 15>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 0>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 1>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 2>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 3>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 4>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 5>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 6>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 7>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 8>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 9>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 10>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 11>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 12>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 13>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 14>>);
static_assert(concepts::Pin<peripherals::Pin<'F', 15>>);

static_assert(concepts::Exti<peripherals::Exti<0>>);
static_assert(concepts::Exti<peripherals::Exti<1>>);
static_assert(concepts::Exti<peripherals::Exti<2>>);
static_assert(concepts::Exti<peripherals::Exti<3>>);
static_assert(concepts::Exti<peripherals::Exti<4>>);
static_assert(concepts::Exti<peripherals::Exti<5>>);
static_assert(concepts::Exti<peripherals::Exti<6>>);
static_assert(concepts::Exti<peripherals::Exti<7>>);
static_assert(concepts::Exti<peripherals::Exti<8>>);
static_assert(concepts::Exti<peripherals::Exti<9>>);
static_assert(concepts::Exti<peripherals::Exti<10>>);
static_assert(concepts::Exti<peripherals::Exti<11>>);
static_assert(concepts::Exti<peripherals::Exti<12>>);
static_assert(concepts::Exti<peripherals::Exti<13>>);
static_assert(concepts::Exti<peripherals::Exti<14>>);
static_assert(concepts::Exti<peripherals::Exti<15>>);
static_assert(concepts::Exti<peripherals::Exti<16>>);
static_assert(concepts::Exti<peripherals::Exti<17>>);
static_assert(concepts::Exti<peripherals::Exti<18>>);
static_assert(concepts::Exti<peripherals::Exti<19>>);
static_assert(concepts::Exti<peripherals::Exti<20>>);
static_assert(concepts::Exti<peripherals::Exti<21>>);
static_assert(concepts::Exti<peripherals::Exti<22>>);
static_assert(concepts::Exti<peripherals::Exti<23>>);
static_assert(concepts::Exti<peripherals::Exti<24>>);
static_assert(concepts::Exti<peripherals::Exti<25>>);
static_assert(concepts::Exti<peripherals::Exti<26>>);
static_assert(concepts::Exti<peripherals::Exti<27>>);
static_assert(concepts::Exti<peripherals::Exti<28>>);
static_assert(concepts::Exti<peripherals::Exti<29>>);
static_assert(concepts::Exti<peripherals::Exti<30>>);
static_assert(concepts::Exti<peripherals::Exti<31>>);
static_assert(concepts::Exti<peripherals::Exti<32>>);
static_assert(concepts::Exti<peripherals::Exti<33>>);
static_assert(concepts::Exti<peripherals::Exti<34>>);
static_assert(concepts::Exti<peripherals::Exti<35>>);
static_assert(concepts::Exti<peripherals::Exti<36>>);

static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 0>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 0>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 0>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 0>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 0>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 0>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 1>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 1>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 1>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 1>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 1>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 1>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 2>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 2>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 2>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 2>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 2>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 2>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 3>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 3>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 3>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 3>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 3>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 3>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 4>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 4>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 4>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 4>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 4>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 4>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 5>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 5>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 5>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 5>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 5>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 5>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 6>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 6>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 6>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 6>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 6>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 6>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 7>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 7>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 7>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 7>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 7>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 7>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 8>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 8>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 8>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 8>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 8>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 8>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 9>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 9>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 9>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 9>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 9>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 9>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 10>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 10>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 10>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 10>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 10>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 10>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 11>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 11>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 11>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 11>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 11>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 11>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 12>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 12>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 12>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 12>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 12>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 12>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 13>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 13>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 13>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 13>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 13>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 13>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 14>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 14>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 14>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 14>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 14>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 14>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'A', 15>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'B', 15>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'C', 15>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'D', 15>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'E', 15>>>);
static_assert(concepts::ExtiPin<peripherals::ExtiPin<peripherals::Pin<'F', 15>>>);

static_assert(concepts::AdvTimer<peripherals::Timer<1>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<1, peripherals::Timer<1>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<2, peripherals::Timer<1>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<3, peripherals::Timer<1>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<4, peripherals::Timer<1>>>);
static_assert(concepts::TimerChannel<peripherals::TimerChannel<5, peripherals::Timer<1>>>);
static_assert(concepts::TimerChannel<peripherals::TimerChannel<6, peripherals::Timer<1>>>);
static_assert(concepts::GpTimer<peripherals::Timer<2>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<1, peripherals::Timer<2>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<2, peripherals::Timer<2>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<3, peripherals::Timer<2>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<4, peripherals::Timer<2>>>);
static_assert(concepts::GpTimer<peripherals::Timer<3>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<1, peripherals::Timer<3>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<2, peripherals::Timer<3>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<3, peripherals::Timer<3>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<4, peripherals::Timer<3>>>);
static_assert(concepts::GpTimer<peripherals::Timer<4>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<1, peripherals::Timer<4>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<2, peripherals::Timer<4>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<3, peripherals::Timer<4>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<4, peripherals::Timer<4>>>);
static_assert(concepts::BasicTimer<peripherals::Timer<6>>);
static_assert(concepts::BasicTimer<peripherals::Timer<7>>);
static_assert(concepts::GpTimer<peripherals::Timer<14>>);
static_assert(concepts::TimerChannel<peripherals::TimerChannel<1, peripherals::Timer<14>>>);
static_assert(concepts::GpTimer<peripherals::Timer<15>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<1, peripherals::Timer<15>>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<2, peripherals::Timer<15>>>);
static_assert(concepts::GpTimer<peripherals::Timer<16>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<1, peripherals::Timer<16>>>);
static_assert(concepts::GpTimer<peripherals::Timer<17>>);
static_assert(concepts::TimerChannelWithDma<peripherals::TimerChannel<1, peripherals::Timer<17>>>);

static_assert(concepts::Spi<peripherals::Spi<1>>);
static_assert(concepts::Spi<peripherals::Spi<2>>);
static_assert(concepts::Spi<peripherals::Spi<3>>);

static_assert(concepts::DmaMux<peripherals::DmaMux>);
static_assert(concepts::Dma<peripherals::Dma<1>>);
static_assert(concepts::Dma<peripherals::Dma<2>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<1>, 1>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<1>, 2>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<1>, 3>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<1>, 4>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<1>, 5>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<1>, 6>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<1>, 7>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<2>, 1>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<2>, 2>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<2>, 3>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<2>, 4>>);
static_assert(concepts::DmaChannel<peripherals::DmaChannel<peripherals::Dma<2>, 5>>);

static_assert(concepts::Usart<peripherals::Usart<1>>);
static_assert(concepts::Usart<peripherals::Usart<2>>);
static_assert(concepts::Usart<peripherals::Usart<3>>);
static_assert(concepts::Usart<peripherals::Usart<4>>);
static_assert(concepts::Usart<peripherals::Usart<5>>);
static_assert(concepts::Usart<peripherals::Usart<6>>);
static_assert(concepts::LpUart<peripherals::LpUart<1>>);
static_assert(concepts::LpUart<peripherals::LpUart<2>>);

static_assert(concepts::I2c<peripherals::I2c<1>>);
static_assert(concepts::I2c<peripherals::I2c<2>>);
static_assert(concepts::I2c<peripherals::I2c<3>>);

static_assert(concepts::Usb<peripherals::Usb>);
static_assert(concepts::Rng<peripherals::Rng>);
