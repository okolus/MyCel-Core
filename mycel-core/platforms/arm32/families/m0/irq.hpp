#pragma once

#include "peripherals/ArmIrq.hpp"

template<unsigned int Vector> void __attribute__((weak)) isr() noexcept;

template<mycel::ArmIrq Irq> void __attribute__((weak)) isr() noexcept;

