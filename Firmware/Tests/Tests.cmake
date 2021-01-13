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
        "Firmware/Source/common/Globals.cpp"
        "Firmware/Source/common/Globals_C.cpp"
        "Firmware/Source/common/Localization.cpp"
        "Firmware/Source/codec/*.*"
        "Firmware/Source/requests/*.*"
        "Firmware/Source/json/cJSON.c"
        "Firmware/Source/logging/*.*"
        "Firmware/Source/settings/*.*"
        "Firmware/segger"
        )

add_executable(Tests ${TEST_SOURCES} )


target_compile_definitions(Tests PRIVATE MODE=0)


target_link_libraries(Tests PRIVATE ${SDL2_LIBRARY})