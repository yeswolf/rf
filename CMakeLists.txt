#THIS FILE IS AUTO GENERATED FROM THE TEMPLATE! DO NOT CHANGE!

cmake_minimum_required(VERSION 3.17)
if (NOT CMAKE_CROSSCOMPILING)
    set(CMAKE_CXX_STANDARD 11)
    PROJECT(RF C CXX)
    add_definitions(-DTESTS)
    add_definitions(-DUSE_HAL_DRIVER -DSTM32F103xE)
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
    include(Simulator/Simulator.cmake)
    include(Firmware/Tests/Tests.cmake)
endif ()
if (CMAKE_CROSSCOMPILING)
    include(Firmware/RF.cmake)
endif ()
