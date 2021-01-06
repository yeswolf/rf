#THIS FILE IS AUTO GENERATED FROM THE TEMPLATE! DO NOT CHANGE!

cmake_minimum_required(VERSION 3.17)
if (NOT CMAKE_CROSSCOMPILING)
    set(CMAKE_CXX_STANDARD 11)
    PROJECT(RF C CXX)
    add_definitions(-DTESTS)
    add_definitions(-DUSE_HAL_DRIVER -DSTM32F103xE)

    include(Simulator/cmake/FindSDL2.cmake)
    find_package(SDL2 REQUIRED SDL2)

    file(GLOB_RECURSE TEST_SOURCES
            "Firmware/Tests/*.*"
            "Firmware/Tests/drivers/*.*"
            "Firmware/Source/drivers/a7190/*.*"
            "Firmware/Source/drivers/ak4954aen/*.*"
            "Firmware/Source/drivers/adafruit/*.*"
            "Firmware/Source/drivers/common/*.*"
            "Firmware/Source/menu/*.*"
            "Firmware/Source/common"
            "Firmware/Source/common/data/IStringSource.cpp"
            "Firmware/Source/common/Settings.cpp"
            "Firmware/Source/common/Globals.cpp"
            "Firmware/Source/common/Globals_C.cpp"
            "Firmware/Source/common/Localization.cpp"
            "Firmware/Source/codec/*.*"
            "Firmware/Source/requests/*.*"
            "Firmware/Source/json/cJSON.c"
            "Firmware/Source/logging/*.*"
            "Firmware/segger"
            )
    file(GLOB_RECURSE SIM_SOURCES
            "Simulator/*.*"
            "Firmware/Tests/drivers/*.*"
            "Firmware/Tests/common/data/*.*"
            "Firmware/Tests/usb/data/*.*"
            "Firmware/Source/drivers/a7190/*.*"
            "Firmware/Source/drivers/ak4954aen/*.*"
            "Firmware/Source/drivers/adafruit/*.*"
            "Firmware/Source/drivers/common/*.*"
            "Firmware/Source/menu/*.*"
            "Firmware/Source/common"
            "Firmware/Source/common/data/IStringSource.cpp"
            "Firmware/Source/common/Settings.cpp"
            "Firmware/Source/common/Settings.cpp"
            "Firmware/Source/common/Globals.cpp"
            "Firmware/Source/common/Globals_C.cpp"
            "Firmware/Source/common/Localization.cpp"
            "Firmware/Source/codec/*.*"
            "Firmware/Source/requests/*.*"
            "Firmware/Source/json/cJSON.c"
            "Firmware/Source/logging/*.*"
            )
    include_directories(
            ${SDL2_INCLUDE_DIRS}
            /usr/local/Cellar/sdl2/2.0.14/include
            Firmware/Tests
            Firmware/Tests/common
            Firmware/Source/codec
            Firmware/Tests/drivers
            Firmware/Tests/drivers/common
            Firmware/USB_DEVICE/App
            Firmware/USB_DEVICE/Target
            Firmware/Middlewares/ST/STM32_USB_Device_Library/
            Firmware/Middlewares/ST/STM32_USB_Device_Library/Class
            Firmware/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc
            Firmware/Middlewares/ST/STM32_USB_Device_Library/Core/Inc
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/include
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3
            Firmware/segger
            Firmware/Core/Inc
            Firmware/Drivers/STM32F1xx_HAL_Driver/Inc
            Firmware/Drivers/STM32F1xx_HAL_Driver/Inc/Legacy
            Firmware/Drivers/CMSIS/Device/ST/STM32F1xx/Include
            Firmware/Drivers/CMSIS/Include
            Firmware/Source
    )

    add_executable(Tests ${TEST_SOURCES} )
    add_executable(Simulator ${SIM_SOURCES} Simulator/main.cpp)
    target_compile_definitions(Tests PRIVATE MODE=0)
    target_compile_definitions(Simulator PRIVATE MODE=0)

    target_link_libraries(Tests PRIVATE ${SDL2_LIBRARY})
    target_link_libraries(Simulator PRIVATE ${SDL2_LIBRARY})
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
            Firmware/USB_DEVICE/App
            Firmware/USB_DEVICE/Target
            Firmware/Middlewares/ST/STM32_USB_Device_Library/
            Firmware/Middlewares/ST/STM32_USB_Device_Library/Class
            Firmware/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc
            Firmware/Middlewares/ST/STM32_USB_Device_Library/Core/Inc
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/include
            Firmware/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3
            Firmware/segger
            Firmware/Core/Inc
            Firmware/Drivers/STM32F1xx_HAL_Driver/Inc
            Firmware/Drivers/STM32F1xx_HAL_Driver/Inc/Legacy
            Firmware/Drivers/CMSIS/Device/ST/STM32F1xx/Include
            Firmware/Drivers/CMSIS/Include
            Firmware/Source
    )

    file(GLOB_RECURSE FIRMWARE_SOURCES
            "Firmware/Source/*.*"
            "Firmware/Middlewares/*.*"
            "Firmware/Core/*.*"
            "Firmware/Drivers/*.*"
            "Firmware/segger/*.*"
            "Firmware/USB_DEVICE/*.*")

    file(GLOB_RECURSE BOOTLOADER_SOURCES
            "Bootloader/Middlewares/*.*"
            "Bootloader/Core/*.*"
            "Bootloader/startup/*.*"
            "Bootloader/Drivers/*.*"
            "Bootloader/USB_DEVICE/*.*"
            )

    SET(BOOTLOADER_INCLUDE_DIRECTORIES
            Bootloader/Core/Inc
            Bootloader/USB_DEVICE/App
            Bootloader/USB_DEVICE/Target
            Bootloader/Drivers/STM32F1xx_HAL_Driver/Inc
            Bootloader/Drivers/STM32F1xx_HAL_Driver/Inc/Legacy
            Bootloader/Middlewares/ST/STM32_USB_Device_Library/Core/Inc
            Bootloader/Middlewares/ST/STM32_USB_Device_Library/Class/DFU/Inc
            Bootloader/Drivers/CMSIS/Device/ST/STM32F1xx/Include
            Bootloader/Drivers/CMSIS/Include
            )


    add_definitions(-DSTM32F103xE -DUSE_HAL_DRIVER -DDEBUG)
    set(FIRMWARE_LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/Firmware/STM32F103RCTX_FLASH.ld)
    set(BOOTLOADER_LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/Bootloader/STM32F103RCTX_FLASH.ld)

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
    #Bootloader
    add_executable(${PROJECT_NAME}-bootloader.elf ${BOOTLOADER_SOURCES} ${BOOTLOADER_LINKER_SCRIPT})
    target_compile_definitions(${PROJECT_NAME}-bootloader.elf PRIVATE MODE=0)
    target_include_directories(${PROJECT_NAME}-bootloader.elf PRIVATE ${BOOTLOADER_INCLUDE_DIRECTORIES})
    target_link_options(${PROJECT_NAME}-bootloader.elf PRIVATE -T ${BOOTLOADER_LINKER_SCRIPT})

    set(HEX_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}-bootloader.hex)
    set(BIN_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}-bootloader.bin)

    add_custom_command(TARGET ${PROJECT_NAME}-bootloader.elf POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}-bootloader.elf> ${HEX_FILE}
            COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}-bootloader.elf> ${BIN_FILE}
            COMMENT "Building ${HEX_FILE} Building ${BIN_FILE}")
endif ()
