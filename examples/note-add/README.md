# note-add

Add a Note (with optional JSON body) to a notefile on the Notecard.

This example demonstrates the core data-ingest pattern: constructing a `note.add` request, attaching a JSON body, and optionally requesting an immediate sync to Notehub.

---

## Usage

```
./note-add [options]

  Transport (one required):
    --serial <port>     Serial port (e.g. /dev/ttyUSB0)
    --i2c   <device>    I2C bus device (e.g. /dev/i2c-1)

  Options:
    --baud   <rate>     Baud rate for serial (default: 9600)
    --addr   <addr>     I2C address in decimal (default: 23 = 0x17)
    --file   <notefile> Target notefile (default: data.qo)
    --body   <json>     JSON body (e.g. '{"temp":22.5}')
    --sync              Request immediate sync to Notehub
    --help              Show this message
```

---

## Examples

### Add a note with sensor data

```bash
./build/examples/note-add/note-add \
    --serial /dev/ttyUSB0 \
    --body '{"temperature":22.5,"humidity":58.1}'
```

### Add to a custom notefile and request sync

```bash
./build/examples/note-add/note-add \
    --serial /dev/ttyUSB0 \
    --file sensors.qo \
    --body '{"voltage":3.28,"current":0.12}' \
    --sync
```

### Add via I2C with GPS data

```bash
./build/examples/note-add/note-add \
    --i2c /dev/i2c-1 \
    --file gps.qo \
    --body '{"lat":47.6062,"lon":-122.3321,"alt":56.0}'
```

### Add an empty note (no body)

```bash
./build/examples/note-add/note-add --serial /dev/ttyUSB0
```

---

## Sample Output

```
Note added to data.qo
```

```
Note added to sensors.qo (sync requested)
```
