cmake_minimum_required(VERSION 3.20)

project(OSBuild LANGUAGES C CXX ASM)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
# Dependencies
set(KSTL_FREESTANDING ON)
FetchContent_Declare(
    LIB_kSTL
    GIT_REPOSITORY https://github.com/xNoerPlaysCodes/kSTL.git
    GIT_TAG main
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(LIB_kSTL)
target_compile_options(kstl PRIVATE
    -ffreestanding
    -fno-rtti
    -fno-exceptions
    -nostdlib
    -nodefaultlibs
    -mno-red-zone
    -fno-stack-protector
    -fno-pic
    -fno-pie
    -fno-builtin
    -fno-asynchronous-unwind-tables
    -fno-unwind-tables
    -nostdinc++
    -mno-sse
    -mno-mmx
    -Wall
    -Wextra
    -Wpedantic
    --target=i386-elf
)

file(GLOB SUBDIRECTORIES
    CONFIGURE_DEPENDS
    LIST_DIRECTORIES TRUE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*"
)

foreach(DIR ${SUBDIRECTORIES})
    if(IS_DIRECTORY "${DIR}" AND EXISTS "${DIR}/CMakeLists.txt")
        add_subdirectory("${DIR}")
    endif()
endforeach()

# if(NOT DEFINED KERNEL_OUTPUT)
#     message(FATAL_ERROR "Kernel output was not exported!")
# endif()
#
# add_custom_target(finalizeISO ALL
#     COMMAND "${CMAKE_COMMAND}" -E env
#         "KERNEL_IMG=${KERNEL_OUTPUT}"
#         bash "${CMAKE_CURRENT_SOURCE_DIR}/tools/finalizeISO"
#     DEPENDS kernel
#     WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
#     VERBATIM
# )
#
# if(NOT SCRIPT_RESULT EQUAL 0)
#     message(FATAL_ERROR "Script execution failed!")
# endif()
