cmake_minimum_required(VERSION 3.22)
# Enable CMake support for ASM and C languages
enable_language(CXX ASM)

set(MyCel_Include_Dirs
	${CMAKE_CURRENT_SOURCE_DIR}/platforms/arm32/
	${CMAKE_CURRENT_SOURCE_DIR}/platforms/arm32/families/m0/	
	${CMAKE_CURRENT_SOURCE_DIR}/platforms/stm32/
	${CMAKE_CURRENT_SOURCE_DIR}/platforms/stm32/families/g0b1/
    

    ${CMAKE_CURRENT_SOURCE_DIR}/utilities/
    ${CMAKE_CURRENT_SOURCE_DIR}/)

set(MyCel_Src
    ${CMAKE_CURRENT_SOURCE_DIR}/utilities/interrupt_handling/default_isr.cpp
    
    ${CMAKE_CURRENT_SOURCE_DIR}/platforms/arm32/families/m0/startup.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/platforms/arm32/families/m0/irq.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/platforms/arm32/families/m0/assertions.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/platforms/stm32/families/g0b1/assertions.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/platforms/stm32/families/g0b1/config/Clocks.cpp
)

add_library(MyCel)

target_include_directories(MyCel PUBLIC ${MyCel_Include_Dirs})
target_sources(MyCel PRIVATE ${MyCel_Src})

# Get the config file from outside the library
target_link_libraries(MyCel
    PRIVATE mycel_config
)
