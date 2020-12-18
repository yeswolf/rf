#THIS FILE IS AUTO GENERATED FROM THE TEMPLATE! DO NOT CHANGE!

cmake_minimum_required(VERSION 3.7)
if (NOT CMAKE_CROSSCOMPILING)
    set(CMAKE_CXX_STANDARD 11)
    PROJECT(RF C CXX)
    add_definitions(-DTESTS)
    add_definitions(-DUSE_HAL_DRIVER -DSTM32F103xE)

    include(Firmware/cmake/FindSDL2.cmake)
    find_package(SDL2 REQUIRED SDL2)

    file(GLOB_RECURSE TEST_SOURCES
            "Firmware/Tests/*.*"
            "Firmware/Tests/drivers/*.*"
            "Firmware/Source/drivers/a7190/*.*"
            "Firmware/Source/drivers/ak4954aen/*.*"
            "Firmware/Source/drivers/adafruit/*.*"
            "Firmware/Source/drivers/common/*.*"
            "Firmware/Source/menu/*.*"
            "Firmware/Source/common/*.*"
            )
    file(GLOB_RECURSE SIM_SOURCES
            "Simulator/*.*"
            "Firmware/Tests/drivers/*.*"
            "Firmware/Source/drivers/a7190/*.*"
            "Firmware/Source/drivers/ak4954aen/*.*"
            "Firmware/Source/drivers/adafruit/*.*"
            "Firmware/Source/drivers/common/*.*"
            "Firmware/Source/menu/*.*"
            "Firmware/Source/common/*.*"
            )
    include_directories(
            ${SDL2_INCLUDE_DIRS}
            /usr/local/Cellar/sdl2/2.0.12_1/include
            Firmware/Tests
            Firmware/Tests/drivers
            Firmware/Tests/drivers/common
            Firmware/Inc
            Firmware/Drivers/STM32F1xx_HAL_Driver/Inc
            Firmware/Drivers/STM32F1xx_HAL_Driver/Inc/Legacy
            Firmware/Drivers/CMSIS/Device/ST/STM32F1xx/Include
            Firmware/Drivers/CMSIS/Include
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/include
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3
            Firmware/Source)

    add_executable(Tests ${TEST_SOURCES} )
    add_executable(Simulator ${SIM_SOURCES} Simulator/main.cpp)

    target_link_libraries(Tests PRIVATE ${SDL2_LIBRARY})
    target_link_libraries(Simulator PRIVATE ${SDL2_LIBRARY})
endif ()
if (CMAKE_CROSSCOMPILING)
    SET(CMAKE_SYSTEM_NAME Generic)
    SET(CMAKE_SYSTEM_VERSION 1)
    # specify cross compilers and tools
    SET(CMAKE_C_COMPILER_WORKS 1)
    SET(CMAKE_C_COMPILER arm-none-eabi-gcc)
    SET(CMAKE_CXX_COMPILER_WORKS 1)
    SET(CMAKE_CXX_COMPILER arm-none-eabi-g++)
    set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
    set(CMAKE_AR arm-none-eabi-ar)
    set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
    set(CMAKE_OBJDUMP arm-none-eabi-objdump)
    set(SIZE arm-none-eabi-size)

    SET(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/Firmware/STM32F103RCTx_FLASH.ld)

    #Uncomment for hardware floating point
    #SET(FPU_FLAGS "-mfloat-abi=hard -mfpu=fpv4-sp-d16")
    #add_definitions(-DARM_MATH_CM4 -DARM_MATH_MATRIX_CHECK -DARM_MATH_ROUNDING -D__FPU_PRESENT=1)

    #Uncomment for software floating point
    #SET(FPU_FLAGS "-mfloat-abi=soft")

    SET(COMMON_FLAGS
            "-mcpu=cortex-m3 ${FPU_FLAGS} -mthumb -mthumb-interwork -ffunction-sections -fdata-sections \
    -g -fno-common -fmessage-length=0 -specs=nosys.specs -specs=nano.specs")

    SET(CMAKE_CXX_FLAGS_INIT "${COMMON_FLAGS} -std=c++11")
    SET(CMAKE_C_FLAGS_INIT "${COMMON_FLAGS} -std=gnu99")
    SET(CMAKE_EXE_LINKER_FLAGS_INIT "-Wl,-gc-sections,--print-memory-usage -T ${LINKER_SCRIPT}")

    PROJECT(RF C CXX ASM)
    set(CMAKE_CXX_STANDARD 11)

    #add_definitions(-DARM_MATH_CM4 -DARM_MATH_MATRIX_CHECK -DARM_MATH_ROUNDING -D__FPU_PRESENT=1)
    add_definitions(-DUSE_HAL_DRIVER -DSTM32F103xE)

    file(GLOB_RECURSE SOURCES
            "Firmware/Middlewares/*.*"
            "Firmware/startup/*.*"
            "Firmware/Drivers/*.*"
            "Firmware/Src/*.*"
            "Firmware/Source/*.*"
            "Firmware/segger/*.*"
            )

    include_directories(
            Firmware/Inc
            Firmware/Drivers/STM32F1xx_HAL_Driver/Inc
            Firmware/Drivers/STM32F1xx_HAL_Driver/Inc/Legacy
            Firmware/Drivers/CMSIS/Device/ST/STM32F1xx/Include
            Firmware/Drivers/CMSIS/Include
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/include
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3
            Firmware/Middlewares/ST/STM32_USB_Device_Library/
            Firmware/Middlewares/ST/STM32_USB_Device_Library/Class
            Firmware/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc
            Firmware/Middlewares/ST/STM32_USB_Device_Library/Core/Inc
            Firmware/Source
            Firmware/segger
    )

    add_executable(${PROJECT_NAME}.elf ${SOURCES} ${LINKER_SCRIPT})

    set(CMAKE_EXE_LINKER_FLAGS
            "${CMAKE_EXE_LINKER_FLAGS} -Wl,-Map=${PROJECT_BINARY_DIR}/${PROJECT_NAME}.map")

    set(HEX_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.hex)
    set(BIN_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.bin)

    add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${HEX_FILE}
            COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}.elf> ${BIN_FILE}
            COMMENT "Building ${HEX_FILE}
Building ${BIN_FILE}")
endif ()
