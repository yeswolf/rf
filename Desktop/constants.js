const SettingsKeys = {
    Mode : 0,
    Mute: 1,
    InputSource: 2,
    OutputSource: 3,
    InputGain: 4,
    InputVolume: 5,
    OutputVolume: 6,
    NameLength: 7
};
const IntKeysLength = 8;

const Device = {
    Vid: "0488",
    Pid: "5740"
}

module.exports = {
    SettingsKeys: SettingsKeys,
    Device: Device
};