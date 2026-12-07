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

// IWYU pragma: begin_exports

//ARM
#include "peripherals/NvicVector.hpp"
#include "peripherals/Scb.hpp"
#include "peripherals/Systick.hpp"
#include "peripherals/ArmVector.hpp"

//STM
#include "peripherals/Flash.hpp"
#include "peripherals/Pwr.hpp"
#include "peripherals/Rcc.hpp"
#include "peripherals/Syscfg.hpp"
#include "peripherals/VrefBuf.hpp"
#include "peripherals/Ports.hpp"
#include "peripherals/Pins.hpp"
#include "peripherals/Extis.hpp"
#include "peripherals/ExtiPins.hpp"
#include "peripherals/Timers.hpp"
#include "peripherals/TimerChannels.hpp"
#include "peripherals/Spis.hpp"
#include "peripherals/DmaMux.hpp"
#include "peripherals/Dmas.hpp"
#include "peripherals/Usarts.hpp"
#include "peripherals/Usbs.hpp"
#include "peripherals/I2cs.hpp"
#include "peripherals/Rng.hpp"

// IWYU pragma: end_exports
