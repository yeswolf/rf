// This file is required by the index.html file and will
// be executed in the renderer process for that window.
// All of the Node.js APIs are available in this process.

const serialport = require('serialport')
const tableify = require('tableify')
const MARI_PID = "5740";
const MARI_VID = "0488";
serialport.list((err, ports) => {
    console.log('ports', ports);
    if (err) {
        document.getElementById('error').textContent = err.message
        return
    } else {
        if (ports.length === 0) {
            document.getElementById('error').textContent = 'No ports discovered'
        } else {
            document.getElementById('error').textContent = ''
        }
        document.getElementById('ports').innerHTML = "Not connected"
                for (let index in ports) {
            let port = ports[index]
            if (port.vendorId === MARI_VID && port.productId === MARI_PID) {
                document.getElementById('ports').innerHTML = "Connected"
                break
            }
        }
        // document.getElementById('ports').innerHTML = tableify(ports)
    }
})
