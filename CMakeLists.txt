cmake_minimum_required(VERSION 3.16)
project(cpp_data_structures VERSION 1.0.0 LANGUAGES CXX)

add_library(cppds INTERFACE)
add_library(cppds::cppds ALIAS cppds)
target_include_directories(cppds INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
target_compile_features(cppds INTERFACE cxx_std_17)

option(CPPDS_BUILD_EXAMPLES "Build runnable learning examples" ON)
option(CPPDS_BUILD_TESTS "Build tests" ON)
option(CPPDS_BUILD_BENCHMARKS "Build illustrative benchmark" OFF)
option(CPPDS_SANITIZE "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

function(cppds_executable target source)
    add_executable(${target} ${source})
    target_link_libraries(${target} PRIVATE cppds::cppds)
    set_target_properties(${target} PROPERTIES CXX_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        if(CPPDS_SANITIZE)
            target_compile_options(${target} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
            target_link_options(${target} PRIVATE -fsanitize=address,undefined)
        endif()
    endif()
endfunction()

if(CPPDS_BUILD_TESTS)
    enable_testing()
    cppds_executable(cppds_tests tests/test_main.cpp)
    add_test(NAME cppds_tests COMMAND cppds_tests)
endif()

if(CPPDS_BUILD_EXAMPLES)
    file(GLOB example_sources CONFIGURE_DEPENDS examples/*.cpp)
    foreach(source IN LISTS example_sources)
        get_filename_component(name ${source} NAME_WE)
        cppds_executable(${name} ${source})
        if(CPPDS_BUILD_TESTS)
            add_test(NAME example_${name} COMMAND ${name})
        endif()
    endforeach()
endif()

if(CPPDS_BUILD_BENCHMARKS)
    cppds_executable(benchmark_lookup benchmarks/lookup.cpp)
endif()

include(GNUInstallDirs)
install(TARGETS cppds EXPORT cppdsTargets)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT cppdsTargets NAMESPACE cppds:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cppds)
include(CMakePackageConfigHelpers)
configure_package_config_file(cmake/cppdsConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/cppdsConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cppds)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/cppdsConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/cppdsConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/cppdsConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cppds)
