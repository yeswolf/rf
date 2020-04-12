//
// Created by jetbrains on 11.03.2020.
//

#include "Localization.h"

LC currentLocale = EN;

LocalizedItem en[] = {
    {ID_RADIO,         "Radio"},
    {ID_MODE,          "Mode"},
    {ID_AUDIO,         "Audio"},
    {ID_MUTE,          "Mute"},
    {ID_ABOUT,         "About"},
    {ID_INPUT_SOURCE,  "Input Source"},
    {ID_INPUT_GAIN,    "Input Gain"},
    {ID_INPUT_VOLUME,  "Input Volume"},
    {ID_OUTPUT_SOURCE, "Output Source"},
    {ID_OUTPUT_VOLUME, "Output Volume"},
    {ID_EQUALIZER,     "Equalizer"},
    {ID_LINE_IN,       "Line"},
    {ID_MIC_IN,        "Mic"},
    {ID_SPEAKERS,      "SPK"},
    {ID_HEADPHONES,    "HP"},
    {ID_LINE_OUT,      "LN"},
    {ID_EQ,            "="},
    {ID_RX,            "RX"},
    {ID_TX,            "TX"},
    {ID_ON,            "ON"},
    {ID_OFF,           "OFF"},
    {ID_DB,            "db"}

};

LocalizedItem *locales[] = {en};