# MyCel-Core

## Description

This example project shows the concept for a C++23-based alternative of the [CMSIS-Core](https://arm-software.github.io/CMSIS_6/latest/Core/index.html) with the following design goals:
- Improved structure and readability
- No macro usage
- Type-save accesses everywhere
- Invalid code does not compile (fields to register mapping, field array bounds, ...)
- Minimal code-size and runtime overhead
- Optimized for object oriented usage
- Generatable from resource files (SVD / DTS)

## Building the project

The example is created for the STM32-G0B1 microcontroller and can be used with the according [Nucleo-development-board](https://www.st.com/en/evaluation-tools/nucleo-g0b1re.html). It just toggles the LED if the button is pressed.
To build it
- install the [arm-none-eabi-gcc Toolchain](https://github.com/marketplace/actions/arm-none-eabi-gcc-gnu-arm-embedded-toolchain)
- install `cmake`
- clone the project with `git`
- execute the `cmake` build commands inside of the project folder

### Debug build
cmake -S . -B buildDebug/
cmake --build buildDebug/

### Release build
cmake -DCMAKE_BUILD_TYPE=Release -S . -B buildRelease/
cmake --build buildRelease/

## Details

The example shows how the `MyCel-Core` is implemented and used.
Important notices are placed into hyphen blocks. 
```cpp
/*
 * ------------------------------------------------------------------------
 * Proof-of-concept information
 * ------------------------------------------------------------------------
 */
```

### Register access with Memory-mapped-IO

Registers can be accessed type save via wrapper objects accessing an underlying Memory-mapped-IO structure.
The usage is shown for example in the file [system and clock initialization](application/setup/sys_init.cpp).

### Periphery configuration

Periphery structures allow the access to all related peripherals and registers by using one single type.
This approach is inspired by [Svd2cppObjects](https://github.com/otukka/Svd2cppObjects).
C++-Concepts for this structures allow reusable object oriented implementations, regardless of the used periphery instance.
The usage is shown in [main application](application/main.cpp).

### Signal-slot-based interrupt system

The interrupt handling system is realized with a template based [signal-slot-implementation](mycel-core/utilities/SignalSlot.hpp).
The usage shown in the [main application](application/main.cpp). To minimize the memory footprint the signals can be disabled in the [configuration file](application/mycelConfig.hpp). Using the signals while they are disabled leads to a compile-time error.

## Flash and RAM size

For minimal code size and best performance the implementation relies on compiler optimizations.

Compilation size results with GCC (v13.2.1):

|Optimization|Flash size|RAM size|
| :--- | :---: | ---: |
|O0|6796|56|
|O1|1632|56|
|O2|1840|56|
|O3|1820|56|
|Os|1672|56|

## Future

We developed this example in our spare time and we are currently trying to acquire the resources that will allow scaling the implementation for a wide selection of common microcontrollers.
If you want to support us in any way (e.g. donations or improvement suggestions), contact "developer@philipp.rimmele.de".

