#include "concepts/NvicVector.hpp"
#include "concepts/Scb.hpp"
#include "concepts/Systick.hpp"
#include "concepts/ArmVector.hpp"

#include "peripherals/NvicVector.hpp"
#include "peripherals/Scb.hpp"
#include "peripherals/Systick.hpp"
#include "peripherals/ArmVector.hpp"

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
