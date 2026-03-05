# Examples

This directory contains standalone example programs that demonstrate how to use `note-posix` to communicate with the Blues Notecard from a POSIX system.

Each example links against the `note_posix` static library and can be run independently once a Notecard is connected via serial (USB) or I2C.

---

## Examples

| Example | Description |
|---|---|
| [`hub-status`](hub-status/) | Connects to the Notecard and prints the full `card.status` and `hub.status` responses. Useful for verifying connectivity and checking sync state. |
| [`note-add`](note-add/) | Adds a Note to a notefile on the Notecard, with an optional JSON body and optional immediate sync to Notehub. Good starting point for data ingest use cases. |
| [`note-repl`](note-repl/) | An interactive JSON REPL that reads raw JSON request objects from stdin and prints the Notecard's response. Ideal for exploring the Notecard API interactively or scripting via pipes. |

---

## Building

From the repository root:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DNOTE_POSIX_BUILD_EXAMPLES=ON
cmake --build build --parallel $(nproc)
```

Binaries are placed in:

```
build/examples/hub-status/hub-status
build/examples/note-add/note-add
build/examples/note-repl/note-repl
```
