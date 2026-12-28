cmake_minimum_required(VERSION 3.21)
project(cmdeck_sdk VERSION 0.1.0 LANGUAGES CXX)

option(CMDECK_SDK_BUILD_TESTS "Build cmdeck_sdk host unit tests" ${PROJECT_IS_TOP_LEVEL})

set(CMDECK_SDK_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}" CACHE INTERNAL "Root directory of cmdeck/sdk")
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/CmdeckApp.cmake")

add_library(cmdeck_sdk INTERFACE)
add_library(cmdeck::sdk ALIAS cmdeck_sdk)
target_include_directories(cmdeck_sdk INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(cmdeck_sdk INTERFACE keel::keel)
if(TARGET cmdeck::kernel)
    # Only public ABI headers under include/cmdeck/abi are consumed by cmdeck/sdk.
    get_target_property(_CMDECK_KERNEL_INCS cmdeck_kernel INTERFACE_INCLUDE_DIRECTORIES)
    if(_CMDECK_KERNEL_INCS)
        target_include_directories(cmdeck_sdk INTERFACE ${_CMDECK_KERNEL_INCS})
    elseif(DEFINED CMDECK_KERNEL_SOURCE_DIR)
        target_include_directories(cmdeck_sdk INTERFACE "${CMDECK_KERNEL_SOURCE_DIR}/include")
    endif()
endif()

if(CMDECK_SDK_BUILD_TESTS AND NOT (CMAKE_SYSTEM_NAME STREQUAL "Generic" OR CMDECK_KERNEL_FREESTANDING))
    enable_testing()
    add_executable(test_sdk_host tests/test_sdk_host.cpp)
    target_link_libraries(test_sdk_host PRIVATE cmdeck::sdk)
    add_test(NAME test_sdk_host COMMAND test_sdk_host)
    if(COMMAND keel_enforce_guidelines)
        keel_enforce_guidelines(test_sdk_host
            SCOPE ALL
            BAN_STL ON
            BAN_RAW_INTS ALL
            BAN_RAW_FLOATS ALL
            BAN_ARITHMETIC_STATIC_CAST ALL
            BAN_VOID_CAST ALL
            ALLOW_STDEXCEPT OFF
            HEADERS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include"
            SCAN_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/tests"
            STANDALONE_HEADERS ON
            TEST_NAME test_sdk_guidelines_headers
            WARNINGS ON
            WARNINGS_AS_ERRORS OFF
        )
    endif()
endif()
