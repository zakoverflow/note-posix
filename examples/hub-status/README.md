# hub-status

Connect to the Notecard and print the output of `card.status` and `hub.status`.

This is the simplest way to verify that your `note-posix` setup is working correctly and that the Notecard can communicate with Notehub.

---

## Usage

```
./hub-status [options]

  Transport (one required):
    --serial <port>   Serial port (e.g. /dev/ttyUSB0)
    --i2c   <device>  I2C bus device (e.g. /dev/i2c-1)

  Options:
    --baud  <rate>    Baud rate for serial (default: 9600)
    --addr  <addr>    I2C address in decimal (default: 23 = 0x17)
    --uid   <uid>     Notehub product UID to configure (optional)
    --help            Show this message
```

### Serial (USB)

```bash
./build/examples/hub-status/hub-status --serial /dev/ttyUSB0
```

### Serial (AUX UART at 115200 baud)

```bash
./build/examples/hub-status/hub-status --serial /dev/ttyUSB0 --baud 115200
```

### I2C (Raspberry Pi, default address)

```bash
./build/examples/hub-status/hub-status --i2c /dev/i2c-1
```

### With Notehub product UID

```bash
./build/examples/hub-status/hub-status --serial /dev/ttyUSB0 \
    --uid "com.your-company.your-project:your-device"
```

---

## Sample Output

```
Connected via serial: /dev/ttyUSB0 @ 9600 baud

--- card.status ---
  status    : {connected}
  usb       : true
  connected : true
  cell      : false
  sync      : false
  storage   : 0%
  time      : 1741200000
  inbound   : 0
  outbound  : 0

--- hub.status ---
  status    : connected
  connected : true
```
