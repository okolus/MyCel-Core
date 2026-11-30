#include "interrupt_handling/Interrupt.hpp"
#include "interrupt_handling/default_isr.hpp"
#include "peripherals/NvicVector.hpp"
#include "peripherals/ArmVector.hpp"

using namespace mycel;
using namespace peripherals;

extern "C" [[noreturn]] void reset_handler() noexcept;

template<unsigned int Vector>
requires (Vector < 32)
void isr() noexcept
{
	if (!Interrupt::invoke<NvicVector<Vector>>())
	{
		unhandled_handler();
	}
}

template<ArmIrq Irq>
void isr() noexcept
{
	if (!Interrupt::invoke<ArmVector<Irq>>())
	{
		unhandled_handler();
	}
}

template<>
void __attribute__((weak)) isr<ArmIrq::HardFault>() noexcept
{
	// TODO: __disable_irq();
	Interrupt::invoke<ArmVector<ArmIrq::HardFault>>();
	error_handler();
}

extern uint32_t _estack; //End address for RAM as initial stack pointer

extern __attribute__((used, section(".isr_vector_core"))) void (*const isr_vector_core[])(void) = {
	reinterpret_cast<void (*)()>(&_estack), //Initial stack pointer
	&reset_handler,
	&isr<ArmIrq::Nmi>,
	&isr<ArmIrq::HardFault>,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	&isr<ArmIrq::Svc>,
	0,
	0,
	&isr<ArmIrq::PendSv>,
	&isr<ArmIrq::SysTick>
};

extern __attribute__((used, section(".isr_vector_nvic"))) void (*const isr_vector_nvic[])(void) = {
	&isr<0>,
	&isr<1>,
	&isr<2>,
	&isr<3>,
	&isr<4>,
	&isr<5>,
	&isr<6>,
	&isr<7>,
	&isr<8>,
	&isr<9>,
	&isr<10>,
	&isr<11>,
	&isr<12>,
	&isr<13>,
	&isr<14>,
	&isr<15>,
	&isr<16>,
	&isr<17>,
	&isr<18>,
	&isr<19>,
	&isr<20>,
	&isr<21>,
	&isr<22>,
	&isr<23>,
	&isr<24>,
	&isr<25>,
	&isr<26>,
	&isr<27>,
	&isr<28>,
	&isr<29>,
	&isr<30>,
	&isr<31>
};
