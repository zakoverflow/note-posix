target_sources(note_posix
    PRIVATE
        hooks.c
        mem.c
        mutex.c
        print.c
        time.c
)

target_include_directories(note_posix
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
