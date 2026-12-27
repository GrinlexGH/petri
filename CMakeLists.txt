cmake_minimum_required(VERSION 4.5)

project(Petri LANGUAGES CXX C)
include("${PROJECT_SOURCE_DIR}/cmake/ColorDiagnosticsFix.cmake")

# Project build defaults
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_C_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

include(CheckIPOSupported)
check_ipo_supported(RESULT LTO_AVAILABLE)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION "${LTO_AVAILABLE}")
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_DEBUG OFF)

# Output layout
get_property(IS_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(IS_MULTI_CONFIG)
    set(PETRI_BUILD_DIR "${CMAKE_BINARY_DIR}/built/$<CONFIG>")
else()
    set(PETRI_BUILD_DIR "${CMAKE_BINARY_DIR}/built")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PETRI_BUILD_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PETRI_BUILD_DIR}/lib")
set(CMAKE_PDB_OUTPUT_DIRECTORY "${PETRI_BUILD_DIR}/bin")
set(CMAKE_COMPILE_PDB_OUTPUT_DIRECTORY "${PETRI_BUILD_DIR}/lib")

if(WIN32)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PETRI_BUILD_DIR}/bin")
else()
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PETRI_BUILD_DIR}/lib")
endif()

set(CMAKE_DEBUGGER_WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")

# Project compiler & linker options
add_library(petri_options INTERFACE)
add_library(petri::options ALIAS petri_options)

target_compile_features(petri_options INTERFACE cxx_std_23 c_std_17)

set(_is_msvc_like "$<OR:$<AND:$<COMPILE_LANGUAGE:C>,$<C_COMPILER_FRONTEND_VARIANT:MSVC>>,$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>>>")
set(_is_gnu_like "$<OR:$<AND:$<COMPILE_LANGUAGE:C>,$<C_COMPILER_FRONTEND_VARIANT:GNU>>,$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_FRONTEND_VARIANT:GNU>>>")
set(_is_msvc_link "$<OR:$<AND:$<LINK_LANGUAGE:C>,$<C_COMPILER_LINKER_ID:MSVC>>,$<AND:$<LINK_LANGUAGE:CXX>,$<CXX_COMPILER_LINKER_ID:MSVC>>>")
set(_is_cxx_msvc "$<COMPILE_LANG_AND_ID:CXX,MSVC>")
set(_is_not_debug "$<NOT:$<CONFIG:Debug>>")

# Disable C4251 because this project is using one runtime
# Disable C4324 because I know what alignas is doing
# Disable C4702 because of https://developercommunity.visualstudio.com/t/error:-C4702-with-external:w0/1696694
target_compile_options(petri_options INTERFACE
    "$<${_is_gnu_like}:-Wall;-Wextra;-Wpedantic>"
    "$<${_is_msvc_like}:/utf-8;/W4;/wd4251;/wd4324;/wd4702>"
    "$<${_is_cxx_msvc}:/Zc:__cplusplus;/Zc:inline>"
    "$<$<AND:${_is_not_debug},${_is_msvc_like}>:/Gy;/Gw>"
    "$<$<AND:${_is_not_debug},${_is_cxx_msvc}>:/Zc:checkGwOdr>"
)

# Disable missing .pdb file warning
target_link_options(petri_options INTERFACE
    "$<${_is_msvc_link}:LINKER:/ignore:4099>"
)

unset(_is_msvc_like)
unset(_is_gnu_like)
unset(_is_msvc_link)
unset(_is_cxx_msvc)
unset(_is_not_debug)

target_compile_definitions(petri_options INTERFACE
    "$<$<CONFIG:Debug>:DEBUG>"

    "$<$<OR:$<COMPILE_LANG_AND_ID:C,MSVC>,$<COMPILE_LANG_AND_ID:CXX,MSVC>>:COMPILER_MSVC>"
    "$<$<OR:$<COMPILE_LANG_AND_ID:C,GNU>,$<COMPILE_LANG_AND_ID:CXX,GNU>>:COMPILER_GCC>"
    "$<$<OR:$<COMPILE_LANG_AND_ID:C,Clang,AppleClang>,$<COMPILE_LANG_AND_ID:CXX,Clang,AppleClang>>:COMPILER_CLANG>"
)

if(WIN32)
    target_compile_definitions(petri_options INTERFACE PLATFORM_WINDOWS UNICODE _UNICODE NOMINMAX)
elseif(ANDROID)
    target_compile_definitions(petri_options INTERFACE PLATFORM_ANDROID)
elseif(APPLE)
    target_compile_definitions(petri_options INTERFACE PLATFORM_APPLE)
elseif(LINUX)
    target_compile_definitions(petri_options INTERFACE
        PLATFORM_LINUX
        "$<$<COMPILE_LANGUAGE:C>:_XOPEN_SOURCE=700>"
    )
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    target_compile_definitions(petri_options INTERFACE ARCH_64)
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
    target_compile_definitions(petri_options INTERFACE ARCH_32)
endif()

# Helpers
function(petri_copy_runtime_dlls target_name)
    if(WIN32)
        add_custom_command(TARGET ${target_name} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                -t "$<TARGET_FILE_DIR:${target_name}>" $<TARGET_RUNTIME_DLLS:${target_name}>
            COMMAND_EXPAND_LISTS
        )
    endif()
endfunction()

# Third-party dependencies
find_package(fmt CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(vk-bootstrap CONFIG REQUIRED)
find_package(VulkanHeaders CONFIG REQUIRED)
find_package(VulkanMemoryAllocator CONFIG REQUIRED)
find_package(VulkanMemoryAllocator-Hpp CONFIG REQUIRED)

# Forces the use of angle brackets for SDL includes
# https://github.com/libsdl-org/SDL/issues/16907
set_property(TARGET SDL3::Headers PROPERTY SYSTEM TRUE)

# Sources
add_subdirectory(src)
