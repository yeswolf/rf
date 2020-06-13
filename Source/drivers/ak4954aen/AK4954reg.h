//
// Created by jetbrains on 03.03.2020.
//

#ifndef MARI_AK4954REG_H
#define MARI_AK4954REG_H
#ifdef __cplusplus
extern "C" {
#endif

#define POWER_MAN_1_REG                   0x00

#define PMPFIL_BIT                        1 << 7
#define PMVCM_BIT                         1 << 6
#define PMBP_BIT                          1 << 5

#define LSV_BIT                           1 << 3
#define PMDAC_BIT                         1 << 2
#define PMADR_BIT                         1 << 1
#define PMADL_BIT                         1 << 0

#define POWER_MAN_2_REG                   0x01
#define PMHPR_BIT                         1 << 5
#define PMHPL_BIT                         1 << 4
#define PMPLL_BIT                         1 << 2
#define PMSL_BIT                          1 << 1
#define LOSEL_BIT                         1 << 0

#define SIGNAL_SELECT_1_REG               0x02
#define SLPSN_BIT                         1 << 7
#define DCASL_BIT                         1 << 5
#define MPSEL_BIT                         1 << 4
#define PMMP_BIT                          1 << 3
#define MGAIN2_BIT                        1 << 2
#define MGAIN1_BIT                        1 << 1
#define MGAIN0_BIT                        1 << 0

#define INPUT_GAIN_0DB                    4
#define INPUT_GAIN_6DB                    0
#define INPUT_GAIN_13DB                   1
#define INPUT_GAIN_20DB                   2
#define INPUT_GAIN_26DB                   3

enum InputGain {
  DB0,
  DB6,
  DB13,
  DB20,
  DB26
};

#define SIGNAL_SELECT_2_REG               0x03
#define SLG1_BIT                          1 << 7
#define SLG0_BIT                          1 << 6
#define INL1_BIT                          1 << 3
#define INL0_BIT                          1 << 2
#define INR1_BIT                          1 << 1
#define INR0_BIT                          1 << 0

#define INTERNAL_MIC                      1
#define EXTERNAL_MIC                      2
#define LINE_IN                           3

#define MODE_CONTROL_1_REG                0x05

#define PLL2_BIT                          1 << 6
#define PLL1_BIT                          1 << 5
#define PLL0_BIT                          1 << 4
#define BCKO_BIT                          1 << 3
#define DIF2_BIT                          1 << 2
#define DIF1_BIT                          1 << 1
#define DIF0_BIT                          1 << 0

#define MODE_CONTROL_2_REG                0x06
#define CM1_BIT                           1 << 7
#define CM0_BIT                           1 << 6
#define FS3_BIT                           1 << 3
#define FS2_BIT                           1 << 2
#define FS1_BIT                           1 << 1
#define FS0_BIT                           1 << 0

#define MODE_CONTROL_3_REG                0x07
#define OVFL_BIT                          1 << 7
#define THDET_BIT                         1 << 6
#define SMUTE_BIT                         1 << 5
#define DVOLC_BIT                         1 << 4
#define IVOLC_BIT                         1 << 2
#define LPMIC_BIT                         1 << 1
#define LPDA_BIT                          1 << 0

#define ALC_MODE_CONTROL_1                0x0b
#define ALCEQN_BIT                        1 << 7
#define ALC_BIT                           1 << 5
#define RGAIN2_BIT                        1 << 4
#define RGAIN1_BIT                        1 << 3
#define RGAIN0_BIT                        1 << 2
#define LMTH1_BIT                         1 << 1
#define LMTH0_BIT                         1 << 0


#define INPUT_VOLUME_LEFT_REG             0x0d
#define INPUT_VOLUME_RIGHT_REG            0x0e
#define INPUT_VOLUME_MAX_DB_VALUE         0xf1
#define INPUT_VOLUME_MIN_DB_VALUE         0x05
#define INPUT_VOLUME_ZERO_DB_VALUE        0x91
#define INPUT_VOLUME_DB_MIN               -52.5
#define INPUT_VOLUME_STEP                 0.375

#define OUTPUT_VOLUME_LEFT_REG            0x13
#define OUTPUT_VOLUME_RIGHT_REG           0x14
#define OUTPUT_VOLUME_MAX_DB_VALUE        0x00
#define OUTPUT_VOLUME_MIN_DB_VALUE        0x8f
#define OUTPUT_VOLUME_ZERO_DB_VALUE       0x0c
#define OUTPUT_VOLUME_DB_MAX              6.0
#define OUTPUT_VOLUME_STEP                0.5

#define BEEP_FREQUENCY_REG                0x15
#define BPCNT_BIT                         1 << 7

#define BEEP_ON_TIME_REG                  0x16
#define BEEP_OFF_TIME_REG                 0x17
#define BEEP_REPEAT_COUNT_REG             0x18

#define BEEP_VOLUME_REG                   0x19
#define BPOUT_BIT                         1 << 7

#define DIGITAL_FILTER_MODE_REG           0x1D
#define PMDRC_BIT                         1 << 7
#define PFDAC_BIT                         1 << 2
#define ADCPF_BIT                         1 << 1
#define PFSDO_BIT                         1 << 0

#define DIGITAL_FILTER_SELECT1            0x1B
#define HPFAD_BIT                         1 << 0
#define HPFC0_BIT                         1 << 1
#define HPFC1_BIT                         1 << 2
#define SDAD_BIT                          1 << 3

#ifdef __cplusplus
}
#endif
#endif //MARI_AK4954REG_H
