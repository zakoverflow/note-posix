set(NOTE_C_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../note-c)

# Compile note-c upstream sources as a separate object library so they don't
# inherit our strict warning flags. note-c is a third-party dependency and
# it's not our place to enforce -Werror on code we don't own.
add_library(note_c_objects OBJECT)

target_sources(note_c_objects
    PRIVATE
        ${NOTE_C_DIR}/n_atof.c
        ${NOTE_C_DIR}/n_b64.c
        ${NOTE_C_DIR}/n_cjson.c
        ${NOTE_C_DIR}/n_cjson_helpers.c
        ${NOTE_C_DIR}/n_cobs.c
        ${NOTE_C_DIR}/n_const.c
        ${NOTE_C_DIR}/n_ftoa.c
        ${NOTE_C_DIR}/n_helpers.c
        ${NOTE_C_DIR}/n_hooks.c
        ${NOTE_C_DIR}/n_i2c.c
        ${NOTE_C_DIR}/n_md5.c
        ${NOTE_C_DIR}/n_printf.c
        ${NOTE_C_DIR}/n_request.c
        ${NOTE_C_DIR}/n_serial.c
        ${NOTE_C_DIR}/n_str.c
        ${NOTE_C_DIR}/n_ua.c
)

target_include_directories(note_c_objects
    PUBLIC
        ${NOTE_C_DIR}
)

# note_posix: our own platform-adaptation sources compiled with strict warnings.
add_library(note_posix STATIC)

target_sources(note_posix
    PRIVATE
        notecard.c
        $<TARGET_OBJECTS:note_c_objects>
)

target_include_directories(note_posix
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${NOTE_C_DIR}
)

target_compile_options(note_posix
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
)

target_link_libraries(note_posix
    PUBLIC
        Threads::Threads
)

add_subdirectory(hooks)
add_subdirectory(transport)
