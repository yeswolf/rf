// This file is required by the index.html file and will
// be executed in the renderer process for that window.
// All of the Node.js APIs are available in this process.

const SerialPort = require('serialport')
const Constants = require('./constants');
const Readline = require('@serialport/parser-readline')
const $ = global.jQuery = require('./lib/jquery-3.5.1');
const Fs = require('fs');
const { promisify } = require('util');
const Path = require('path');
const readFile = promisify(Fs.readFile);
const Mustache = global.Mustache = require('./lib/mustache')

SerialPort.list((err, ports) => {
    console.log('ports', ports);
    if (err) {
        $('#error').text(err.message);
    } else {
        if (ports.length === 0) {
            $('#error').text("No ports discovered");
        } else {
            $('#error').text("");
        }
        $('#status').text("Not connected");
        for (let index in ports) {
            let port = ports[index]
            if (port.vendorId === Constants.Device.Vid && port.productId === Constants.Device.Pid) {
                $('#status').text("Connected");
                const serialPort = new SerialPort(port.comName, {baudRate: 115200})
                const parser = serialPort.pipe(new Readline({ delimiter: '\r\n' }))
                parser.on('data', processMessage)
                serialPort.write("settings");
                break
            }
        }
        let deviceUI = $('#devices');
        deviceUI.html('<div id="device"></div>')

    }
})

async function readTemplate(template) {
    const rendered = await readFile(Path.join(__dirname, template));
    return rendered.toString();
}

function processMessage(buffer) {
    console.log(buffer);
    let devices = JSON.parse(buffer);
    let deviceUI = $('#devices');
    readTemplate("templates/device.mustache").then(template => {
        for (let index in devices) {
            let device = devices[index];
            let rendered = Mustache.render(template, device);
            console.log(rendered);
            deviceUI.html(rendered);
            // deviceUI.html(
            //     '<div id="device-' + device.deviceId0 + '">' +
            //     '<div id="serial">' + device.deviceId0 + '</div>' +
            //     '<div id="type">' + device.type + '</div>' +
            //     '<div id="name">' + device.name + '</div>' +
            //     '<div id="mute">' + device.mute + '</div>' +
            //     '</div>'
            // )
        }
    });


}