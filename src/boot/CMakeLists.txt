cmake_minimum_required(VERSION 3.20)
project(boot16 LANGUAGES NONE)

find_program(NASM nasm REQUIRED)
find_program(OBJDUMP objdump REQUIRED)
find_program(LD NAMES ld.lld ld REQUIRED)

set(ENTRY    "${CMAKE_CURRENT_SOURCE_DIR}/boot.asm")
set(OUT      "${CMAKE_CURRENT_BINARY_DIR}/boot.bin")
set(BINLST   "${CMAKE_CURRENT_BINARY_DIR}/boot.lst")
set(DEBUG_MAP "boot.map")
set(BINMAP   "${CMAKE_CURRENT_BINARY_DIR}/${DEBUG_MAP}")

add_custom_command(
    OUTPUT "${OUT}"
    BYPRODUCTS
        "$<$<CONFIG:Debug>:${BINLST}>"
        "$<$<CONFIG:Debug>:${BINMAP}>"
    COMMAND "${NASM}" -f bin
        "$<$<CONFIG:Debug>:-DDEBUG>"
        "$<$<CONFIG:Debug>:-DDEBUG_MAP=${DEBUG_MAP}>"
        "$<$<CONFIG:Debug>:-l>"
        "$<$<CONFIG:Debug>:${BINLST}>"
        -o "${OUT}" "${ENTRY}"
    DEPENDS "${ENTRY}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    COMMENT "Make binary"
    VERBATIM
)

add_custom_target(boot ALL DEPENDS "${OUT}")

