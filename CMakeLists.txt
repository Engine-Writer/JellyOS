cmake_minimum_required(VERSION 4.00)

project(OSBuild LANGUAGES C CXX ASM)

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

execute_process(
    COMMAND python3 "${CMAKE_CURRENT_SOURCE_DIR}/tools/finalizeISO"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    RESULT_VARIABLE SCRIPT_RESULT
)

if(NOT SCRIPT_RESULT EQUAL 0)
    message(FATAL_ERROR "Script execution failed!")
endif()
