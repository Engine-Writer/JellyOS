find_program(NASM_EXECUTABLE nasm REQUIRED)
find_program(LD_EXECUTABLE ld REQUIRED)
find_program(OBJCOPY_EXECUTABLE objcopy REQUIRED)

file(GLOB KERNEL_ASM CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.asm"
)

file(GLOB KERNEL_C CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
)

file(GLOB KERNEL_CXX CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c++"
)

set(KERNEL_OBJECTS)

# NASM assembly
foreach(SOURCE IN LISTS KERNEL_ASM)
    get_filename_component(NAME "${SOURCE}" NAME_WE)
    set(OBJECT "${CMAKE_CURRENT_BINARY_DIR}/${NAME}_asm.o")

    add_custom_command(
        OUTPUT "${OBJECT}"
        COMMAND "${NASM_EXECUTABLE}"
            -f elf32
            -g -F dwarf
            "${SOURCE}"
            -o "${OBJECT}"
        DEPENDS "${SOURCE}"
        VERBATIM
    )

    list(APPEND KERNEL_OBJECTS "${OBJECT}")
endforeach()

# C compilation
foreach(SOURCE IN LISTS KERNEL_C)
    get_filename_component(NAME "${SOURCE}" NAME_WE)
    set(OBJECT "${CMAKE_CURRENT_BINARY_DIR}/${NAME}_c.o")

    add_custom_command(
        OUTPUT "${OBJECT}"
        COMMAND "${CMAKE_C_COMPILER}"
            -m32
            -march=i386
            -ffreestanding
            -fno-pie
            -fno-pic
            -fno-stack-protector
            -fno-builtin
            -fno-asynchronous-unwind-tables
            -fno-unwind-tables
            -mno-sse
            -mno-mmx
            -Wall
            -Wextra
            -c "${SOURCE}"
            -o "${OBJECT}"
        DEPENDS "${SOURCE}"
        VERBATIM
    )

    list(APPEND KERNEL_OBJECTS "${OBJECT}")
endforeach()

# C++ compilation
foreach(SOURCE IN LISTS KERNEL_CXX)
    get_filename_component(NAME "${SOURCE}" NAME_WE)
    set(OBJECT "${CMAKE_CURRENT_BINARY_DIR}/${NAME}_cxx.o")

    add_custom_command(
        OUTPUT "${OBJECT}"
        COMMAND "${CMAKE_CXX_COMPILER}"
            -m32 -march=i386
            -ffreestanding
            -fno-pic -fno-pie
            -fno-stack-protector
            -fno-builtin
            -fno-asynchronous-unwind-tables
            -fno-unwind-tables
            -fno-exceptions -fno-rtti
            -mno-sse -mno-mmx
            -Wall -Wextra -Wpedantic
            -c "${SOURCE}"
            -o "${OBJECT}"
        DEPENDS "${SOURCE}"
        VERBATIM
    )

    list(APPEND KERNEL_OBJECTS "${OBJECT}")
endforeach()

set(KERNEL_ELF "${CMAKE_CURRENT_BINARY_DIR}/kernel.elf")
set(KERNEL_BIN "${CMAKE_CURRENT_BINARY_DIR}/kernel.bin")

# link w/ linker.ld
add_custom_command(
    OUTPUT "${KERNEL_ELF}"
    COMMAND "${LD_EXECUTABLE}"
        -m elf_i386
        -T "${CMAKE_CURRENT_SOURCE_DIR}/linker.ld"
        -o "${KERNEL_ELF}"
        ${KERNEL_OBJECTS}
    DEPENDS
        ${KERNEL_OBJECTS}
        "${CMAKE_CURRENT_SOURCE_DIR}/linker.ld"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    VERBATIM
)

# ELF to flat binary
add_custom_command(
    OUTPUT "${KERNEL_BIN}"
    COMMAND "${OBJCOPY_EXECUTABLE}"
        -O binary
        "${KERNEL_ELF}"
        "${KERNEL_BIN}"
    DEPENDS "${KERNEL_ELF}"
    VERBATIM
)

add_custom_target(kernel ALL
    DEPENDS "${KERNEL_BIN}"
)

# Export kernel binary path to the parent directory
set(KERNEL_OUTPUT "${KERNEL_BIN}" PARENT_SCOPE)

