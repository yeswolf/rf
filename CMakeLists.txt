#THIS FILE IS AUTO GENERATED FROM THE TEMPLATE! DO NOT CHANGE!

cmake_minimum_required(VERSION 3.7)
if (NOT CMAKE_CROSSCOMPILING)
    set(CMAKE_CXX_STANDARD 11)
    PROJECT(Mari C CXX)
    add_definitions(-DTESTS)
    add_definitions(-DUSE_HAL_DRIVER -DSTM32F103xE)

    include(cmake/FindSDL2.cmake)
    find_package(SDL2 REQUIRED SDL2)

    file(GLOB_RECURSE SOURCES
            "Tests/*.*"
            "Tests/drivers/*.*"
            "Source/drivers/a7190/*.*"
            "Source/drivers/ak4954aen/*.*"
            "Source/drivers/adafruit/*.*"
            "Source/drivers/common/*.*"
            "Source/menu/*.*"
            "Source/common/*.*"
#            "Drivers/STM32F1xx_HAL_Driver/Src/*.*"
            )
    include_directories(
            ${SDL2_INCLUDE_DIRS}
            /usr/local/Cellar/sdl2/2.0.10/include
            Tests
            Tests/drivers
            Tests/drivers/common
            Inc
            Drivers/STM32F1xx_HAL_Driver/Inc
            Drivers/STM32F1xx_HAL_Driver/Inc/Legacy
            Drivers/CMSIS/Device/ST/STM32F1xx/Include
            Drivers/CMSIS/Include
            Source)

    add_executable(Tests ${SOURCES} )
    target_link_libraries(Tests PRIVATE ${SDL2_LIBRARY})
endif ()
if (CMAKE_CROSSCOMPILING)
    set(CMAKE_SYSTEM_NAME Generic)
    set(CMAKE_SYSTEM_VERSION 1)

    # specify cross compilers and tools
    set(CMAKE_C_COMPILER arm-none-eabi-gcc)
    set(CMAKE_CXX_COMPILER arm-none-eabi-g++)
    set(CMAKE_ASM_COMPILER  arm-none-eabi-gcc)
    set(CMAKE_AR arm-none-eabi-ar)
    set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
    set(CMAKE_OBJDUMP arm-none-eabi-objdump)
    set(SIZE arm-none-eabi-size)
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

    # project settings
    project(RF C CXX ASM)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_C_STANDARD 11)

    #Uncomment for hardware floating point
    #add_compile_definitions(ARM_MATH_CM4;ARM_MATH_MATRIX_CHECK;ARM_MATH_ROUNDING)
    #add_compile_options(-mfloat-abi=hard -mfpu=fpv4-sp-d16)
    #add_link_options(-mfloat-abi=hard -mfpu=fpv4-sp-d16)

    #Uncomment for software floating point
    #add_compile_options(-mfloat-abi=soft)

    add_compile_options(-mcpu=cortex-m3 -mthumb -mthumb-interwork)
    add_compile_options(-ffunction-sections -fdata-sections -fno-common -fmessage-length=0)

    # uncomment to mitigate c++17 absolute addresses warnings
    #set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-register")

    if ("${CMAKE_BUILD_TYPE}" STREQUAL "Release")
        message(STATUS "Maximum optimization for speed")
        add_compile_options(-Ofast)
    elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "RelWithDebInfo")
        message(STATUS "Maximum optimization for speed, debug info included")
        add_compile_options(-Ofast -g)
    elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "MinSizeRel")
        message(STATUS "Maximum optimization for size")
        add_compile_options(-Os)
    else ()
        message(STATUS "Minimal optimization, debug info included")
        add_compile_options(-Og -g)
    endif ()

    SET(FIRMWARE_INCLUDE_DIRECTORIES
            USB_DEVICE/App
            USB_DEVICE/Target
            Middlewares/ST/STM32_USB_Device_Library/
            Middlewares/ST/STM32_USB_Device_Library/Class
            Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc
            Middlewares/ST/STM32_USB_Device_Library/Core/Inc
            Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2
            Middlewares/Third_Party/FreeRTOS/Source/include
            Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3
            segger
            Inc
            Drivers/STM32F1xx_HAL_Driver/Inc
            Drivers/STM32F1xx_HAL_Driver/Inc/Legacy
            Drivers/CMSIS/Device/ST/STM32F1xx/Include
            Drivers/CMSIS/Include
            Source
            )

    file(GLOB_RECURSE FIRMWARE_SOURCES
            "Source/*.*"
            "Middlewares/*.*"
            "Src/*.*"
            "Drivers/*.*"
            "startup/*.*"
            "segger/*.*"
            "USB_DEVICE/*.*")

    add_definitions(-DSTM32F103xE -DUSE_HAL_DRIVER -DDEBUG)
    set(FIRMWARE_LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/STM32F103RCTx_FLASH.ld)

    add_link_options(-Wl,-gc-sections,--print-memory-usage,-Map=${PROJECT_BINARY_DIR}/${PROJECT_NAME}.map)
    add_link_options(-mcpu=cortex-m3 -mthumb -mthumb-interwork)

    #Receiver
    add_executable(${PROJECT_NAME}-recv.elf ${FIRMWARE_SOURCES} ${FIRMWARE_LINKER_SCRIPT})
    target_compile_definitions(${PROJECT_NAME}-recv.elf PRIVATE MODE=1)
    target_include_directories(${PROJECT_NAME}-recv.elf PRIVATE ${FIRMWARE_INCLUDE_DIRECTORIES})
    target_link_options(${PROJECT_NAME}-recv.elf PRIVATE -T ${FIRMWARE_LINKER_SCRIPT})
    set(HEX_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}-recv.hex)
    set(BIN_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}-recv.bin)

    add_custom_command(TARGET ${PROJECT_NAME}-recv.elf POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}-recv.elf> ${HEX_FILE}
            COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}-recv.elf> ${BIN_FILE}
            COMMENT "Building ${HEX_FILE} Building ${BIN_FILE}")

    #Transmitter
    add_executable(${PROJECT_NAME}-send.elf ${FIRMWARE_SOURCES} ${FIRMWARE_LINKER_SCRIPT})
    target_compile_definitions(${PROJECT_NAME}-send.elf PRIVATE MODE=0)
    target_include_directories(${PROJECT_NAME}-send.elf PRIVATE ${FIRMWARE_INCLUDE_DIRECTORIES})
    target_link_options(${PROJECT_NAME}-send.elf PRIVATE -T ${FIRMWARE_LINKER_SCRIPT})

    set(HEX_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}-send.hex)
    set(BIN_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}-send.bin)

    add_custom_command(TARGET ${PROJECT_NAME}-send.elf POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}-send.elf> ${HEX_FILE}
            COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}-send.elf> ${BIN_FILE}
            COMMENT "Building ${HEX_FILE} Building ${BIN_FILE}")

endif ()