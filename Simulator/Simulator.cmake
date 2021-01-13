include(Simulator/cmake/FindSDL2.cmake)
find_package(SDL2 REQUIRED SDL2)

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
        "Firmware/Source/settings/*.*"
        "Firmware/Source/common/Globals.cpp"
        "Firmware/Source/common/Globals_C.cpp"
        "Firmware/Source/common/Localization.cpp"
        "Firmware/Source/codec/*.*"
        "Firmware/Source/requests/*.*"
        "Firmware/Source/json/cJSON.c"
        "Firmware/Source/logging/*.*"
        )

add_executable(Simulator ${SIM_SOURCES} Simulator/main.cpp)
target_compile_definitions(Simulator PRIVATE MODE=0)
target_link_libraries(Simulator PRIVATE ${SDL2_LIBRARY})
