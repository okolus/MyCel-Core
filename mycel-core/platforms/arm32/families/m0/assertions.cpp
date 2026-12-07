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

#include "concepts/NvicVector.hpp"
#include "concepts/Scb.hpp"
#include "concepts/Systick.hpp"
#include "concepts/ArmVector.hpp"

#include "peripherals/NvicVector.hpp"
#include "peripherals/Scb.hpp"
#include "peripherals/Systick.hpp"
#include "peripherals/ArmVector.hpp"
#include "peripherals/ArmIrq.hpp"

using namespace mycel;

static_assert(concepts::NvicVector<peripherals::NvicVector<0>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<1>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<2>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<3>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<4>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<5>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<6>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<7>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<8>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<9>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<10>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<11>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<12>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<13>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<14>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<15>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<16>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<17>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<18>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<19>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<20>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<21>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<22>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<23>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<24>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<25>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<26>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<27>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<28>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<29>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<30>>);
static_assert(concepts::NvicVector<peripherals::NvicVector<31>>);

static_assert(concepts::Scb<peripherals::Scb>);
static_assert(concepts::Systick<peripherals::Systick>);

static_assert(concepts::ArmVector<peripherals::ArmVector<ArmIrq::SysTick>>);
static_assert(concepts::ArmVector<peripherals::ArmVector<ArmIrq::HardFault>>);
static_assert(concepts::ArmVector<peripherals::ArmVector<ArmIrq::Nmi>>);
static_assert(concepts::ArmVector<peripherals::ArmVector<ArmIrq::PendSv>>);
static_assert(concepts::ArmVector<peripherals::ArmVector<ArmIrq::Svc>>);
