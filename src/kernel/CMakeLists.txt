cmake_minimum_required(VERSION 3.20)

# ----------------------------
# Toolchain
# ----------------------------

find_program(NASM_EXECUTABLE nasm REQUIRED)
find_program(LD_EXECUTABLE NAMES ld.lld ld REQUIRED)
find_program(OBJCOPY_EXECUTABLE NAMES objcopy llvm-objcopy REQUIRED)
# mine
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

find_program(OBJCOPY_EXECUTABLE
    NAMES llvm-objcopy objcopy
    REQUIRED
)

# ----------------------------
# kSTL dependency  (@noerlol why didnt you add this last time…)
# ----------------------------

set(KSTL_FREESTANDING ON CACHE BOOL "" FORCE)
set(KSTL_FREESTANDING_X86 ON CACHE BOOL "" FORCE)
set(KSTL_TESTS OFF CACHE BOOL "" FORCE)
include(FetchContent)

FetchContent_Declare(
    kstl
    GIT_REPOSITORY https://github.com/xNoerPlaysCodes/kSTL.git
    GIT_TAG main
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(kstl)

# why tf would you need this in an OS
if(TARGET kstl_crt)
    set_target_properties(kstl_crt PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()

# ----------------------------
# Sources
# ----------------------------

file(GLOB_RECURSE KERNEL_ASM CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.asm"
)

file(GLOB_RECURSE KERNEL_C CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
)

file(GLOB_RECURSE KERNEL_CXX CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c++"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

set(KERNEL_OBJECTS)

# ----------------------------
# NASM assembly
# ----------------------------

# NOTE: ASM-NASM, CMAKE_ASM_NASM_COMPILER, etc, dont work well with this project…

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

# ----------------------------
# Kernel ELF
# ----------------------------

add_executable(kernel_elf
    ${KERNEL_OBJECTS}
    ${KERNEL_C}
    ${KERNEL_CXX}
)

set_target_properties(kernel_elf PROPERTIES
    OUTPUT_NAME kernel
    SUFFIX ".elf"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
)

target_include_directories(kernel_elf PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/includes"
    "${kstl_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../header"
)

# ----------------------------
# Compilation
# ----------------------------

target_compile_options(kernel_elf PRIVATE
    $<$<COMPILE_LANGUAGE:C,CXX>:
        --target=i386-elf
        -m32 -march=i386
        -ffreestanding
        -fno-builtin
        -fno-stack-protector
        -fno-pic -fno-pie
        -fno-asynchronous-unwind-tables
        -fno-unwind-tables
        -mno-sse -mno-mmx
        -mno-red-zone
        -Wall -Wextra -Wpedantic
    >

    $<$<COMPILE_LANGUAGE:CXX>:
        -fno-exceptions -fno-rtti
        -fno-threadsafe-statics
        -fno-use-cxa-atexit
        -nostdinc++
    >
)

# ----------------------------
# kSTL architecture flags
# ----------------------------

foreach(TARGET kstl kstl_crt)
    if(TARGET ${TARGET})
        target_compile_options(${TARGET} PRIVATE
            --target=i386-unknown-none-elf
            -march=i386
            -mno-sse
            -mno-mmx
            -fno-builtin
            -fno-asynchronous-unwind-tables
            -fno-unwind-tables
        )
    endif()
endforeach()

# ----------------------------
# Link kernel ELF
# ----------------------------

target_link_libraries(kernel_elf PRIVATE kstl)

target_link_options(kernel_elf PRIVATE
    --target=i386-unknown-none-elf
    -m32 -fuse-ld=lld
    -nostdlib -static
    -nodefaultlibs
    "LINKER:-m,elf_i386"
    "LINKER:--build-id=none"
    "LINKER:-T,${CMAKE_CURRENT_SOURCE_DIR}/linker.ld"
)

set_target_properties(kernel_elf PROPERTIES
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/linker.ld"
)

# ----------------------------
# ELF to flat binary
# ----------------------------

set(KERNEL_BIN
    "${CMAKE_CURRENT_BINARY_DIR}/kernel.bin"
)

add_custom_command(
    OUTPUT "${KERNEL_BIN}"

    COMMAND "${OBJCOPY_EXECUTABLE}"
        -O binary
        "$<TARGET_FILE:kernel_elf>"
        "${KERNEL_BIN}"

    DEPENDS kernel_elf
    VERBATIM
)

add_custom_target(kernel ALL
    DEPENDS "${KERNEL_BIN}"
)

# ----------------------------
# Export
# ----------------------------

set(KERNEL_OUTPUT "${KERNEL_BIN}" PARENT_SCOPE)

