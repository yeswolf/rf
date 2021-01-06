// This file is required by the index.html file and will
// be executed in the renderer process for that window.
// All of the Node.js APIs are available in this process.

const SerialPort = require('serialport')
const Constants = require('./constants');
const Readline = require('@serialport/parser-readline')
const $ = global.jQuery = require('./lib/jquery-3.5.1');
const Fs = require('fs');
const {promisify} = require('util');
const Path = require('path');
const readFile = promisify(Fs.readFile);
const Mustache = global.Mustache = require('./lib/mustache')
var serialPortInstance;
var devices;

SerialPort.list().then(ports => {
    console.log('ports', ports);
    if (ports.length === 0) {
        $('#error').text("No ports discovered");
    } else {
        $('#error').text("");
    }
    $('#status').text("Not connected");
    $('#syncBtn').hide();
    for (let index in ports) {
        let port = ports[index]
        if (port.vendorId === Constants.Device.Vid && port.productId === Constants.Device.Pid) {
            $('#status').text("Connected");
            $('#statusrow').addClass("alert-success");
            $('#statusrow').removeClass("alert-danger");
            $('#syncBtn').show();
            serialPortInstance = new SerialPort(port.path, {baudRate: 115200})
            const parser = serialPortInstance.pipe(new Readline({delimiter: '\r\n'}))
            parser.on('data', processMessage)
            serialPortInstance.write(getSettingsRequest());
            break
        }
    }
}, err => {
    $('#error').text(err.message);
});

$("#syncBtn").click(function () {
    console.log(saveSettingsRequest());
    serialPortInstance.write(saveSettingsRequest(), function(err) {
        if (err) {
            return console.log('Error on write: ', err.message)
        }
        console.log('message written')
    });
});

function getSettingsRequest() {
    var request = {};
    request["command"] = "getSettings";
    console.log(request);
    return JSON.stringify(request);
}
function saveSettingsRequest(){
    var request = {};
    request["command"] = "saveSettings";
    for (let index in devices) {
        let device = devices[index];
        device["name"] = $("#"+device.deviceId0+" div > #name").val();
        device["mute"] = $("#"+device.deviceId0+" div > #mute").prop('checked');
        device["inputSource"] = parseInt($("#"+device.deviceId0 +" > div > #inputSource").val());
        device["inputGain"] = parseInt($("#"+device.deviceId0 +" > div > #inputGain").val())
        device["inputVolume"] = parseInt($("#"+device.deviceId0 +" > div > #inputVolume").val())
        device["outputSource"] = parseInt($("#"+device.deviceId0 +" > div > #outputSource").val())
        device["outputVolume"] = parseInt($("#"+device.deviceId0 +" > div > #outputVolume").val())
    }
    request["devices"] = devices;
    return JSON.stringify(request);
}
async function readTemplate(template) {
    const rendered = await readFile(Path.join(__dirname, template));
    return rendered.toString();
}

function processMessage(buffer) {
    console.log(buffer);
    let response = JSON.parse(buffer);
    let command = response["command"];
    if (command === "getSettings") {
        devices = response["devices"];
        let deviceUI = $('#devices');
        readTemplate("templates/device.mustache").then(template => {
            for (let index in devices) {
                let device = devices[index];
                let rendered = Mustache.render(template, device);
                deviceUI.html(rendered);
                let deviceId = device.deviceId0;
                $("#inputGain-" + deviceId).val(device.inputGain);
            }
        });
    }
}