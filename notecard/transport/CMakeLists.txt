target_sources(note_posix
    PRIVATE
        transport_serial.c
        transport_i2c.c
)

target_include_directories(note_posix
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
