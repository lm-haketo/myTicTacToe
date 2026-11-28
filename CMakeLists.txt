cmake_minimum_required(VERSION 3.21)

project(co_caro
    VERSION 1.0.0
    DESCRIPTION "Caro (Gomoku 12x12) desktop game built with C++17 and SFML"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Core logic library (no SFML dependency — testable in isolation)
add_library(co_caro_core STATIC
    co_caro/src/core/ai.cpp
    co_caro/src/core/board.cpp
    co_caro/src/core/match_manager.cpp
)

target_include_directories(co_caro_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/co_caro/include
)

if(MSVC)
    target_compile_options(co_caro_core PRIVATE /W3 /permissive-)
else()
    target_compile_options(co_caro_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Locate SFML 2.6 (local bundled SDK first, then system, then FetchContent fallback)
set(_local_sfml_dir "${CMAKE_CURRENT_SOURCE_DIR}/lib/SFML-2.6.1/lib/cmake/SFML")
if(NOT DEFINED SFML_DIR AND EXISTS "${_local_sfml_dir}/SFMLConfig.cmake")
    set(SFML_DIR "${_local_sfml_dir}" CACHE PATH "Path to SFML CMake config" FORCE)
endif()

if(WIN32)
    set(_sfml_components graphics window audio system main)
else()
    set(_sfml_components graphics window audio system)
endif()

find_package(SFML 2.6 COMPONENTS ${_sfml_components} QUIET)

if(NOT SFML_FOUND)
    message(STATUS "Local/system SFML 2.6 not found — fetching SFML 2.6.1 via FetchContent...")
    include(FetchContent)
    set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
    if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.28")
        FetchContent_Declare(
            SFML
            GIT_REPOSITORY https://github.com/SFML/SFML.git
            GIT_TAG 2.6.1
            GIT_SHALLOW ON
            EXCLUDE_FROM_ALL
        )
    else()
        FetchContent_Declare(
            SFML
            GIT_REPOSITORY https://github.com/SFML/SFML.git
            GIT_TAG 2.6.1
            GIT_SHALLOW ON
        )
    endif()
    FetchContent_MakeAvailable(SFML)
endif()

# Game executable
set(CO_CARO_SOURCES
    co_caro/src/game/game.cpp
    co_caro/src/game/game_init.cpp
    co_caro/src/game/game_render.cpp
    co_caro/src/ui/button.cpp
    co_caro/src/ui/help_screen.cpp
    co_caro/src/utils/path_utils.cpp
    co_caro/src/main.cpp
)

if(WIN32)
    list(APPEND CO_CARO_SOURCES co_caro/resources/icon.rc)
    add_executable(co_caro WIN32 ${CO_CARO_SOURCES})
else()
    add_executable(co_caro ${CO_CARO_SOURCES})
endif()

target_include_directories(co_caro
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/co_caro/include
        ${CMAKE_CURRENT_SOURCE_DIR}/co_caro/resources
)

target_link_libraries(co_caro
    PRIVATE
        co_caro_core
        sfml-graphics
        sfml-window
        sfml-audio
        sfml-system
        $<$<BOOL:${WIN32}>:sfml-main>
)

if(MSVC)
    target_compile_options(co_caro PRIVATE /W3 /permissive-)
else()
    target_compile_options(co_caro PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(WIN32)
    add_custom_command(TARGET co_caro POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:co_caro>
            $<TARGET_FILE_DIR:co_caro>
        COMMAND_EXPAND_LISTS
        COMMENT "Copying SFML runtime DLLs to output directory"
    )

    add_custom_command(TARGET co_caro POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/co_caro/assets"
            "$<TARGET_FILE_DIR:co_caro>/assets"
        COMMENT "Copying game assets to output directory"
    )

    set(_local_openal "${CMAKE_CURRENT_SOURCE_DIR}/lib/SFML-2.6.1/bin/openal32.dll")
    if(EXISTS "${_local_openal}")
        add_custom_command(TARGET co_caro POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_local_openal}"
                $<TARGET_FILE_DIR:co_caro>
            COMMENT "Copying openal32.dll from local SFML SDK"
        )
    elseif(DEFINED sfml_SOURCE_DIR)
        set(_fetched_openal "${sfml_SOURCE_DIR}/extlibs/bin/$<IF:$<EQUAL:${CMAKE_SIZEOF_VOID_P},8>,x64,x86>/openal32.dll")
        add_custom_command(TARGET co_caro POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_fetched_openal}"
                $<TARGET_FILE_DIR:co_caro>
            COMMENT "Copying openal32.dll from fetched SFML extlibs"
        )
    elseif(DEFINED SFML_SOURCE_DIR)
        set(_fetched_openal "${SFML_SOURCE_DIR}/extlibs/bin/$<IF:$<EQUAL:${CMAKE_SIZEOF_VOID_P},8>,x64,x86>/openal32.dll")
        add_custom_command(TARGET co_caro POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_fetched_openal}"
                $<TARGET_FILE_DIR:co_caro>
            COMMENT "Copying openal32.dll from fetched SFML extlibs"
        )
    endif()
endif()

# Unit tests
include(CTest)
if(BUILD_TESTING)
    add_executable(co_caro_tests co_caro/tests/unit/test_core.cpp)
    target_link_libraries(co_caro_tests PRIVATE co_caro_core)
    if(MSVC)
        target_compile_options(co_caro_tests PRIVATE /W3 /permissive-)
    else()
        target_compile_options(co_caro_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME CoreLogicTests COMMAND co_caro_tests)
endif()

# Installation & Packaging (CPack)
set(CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS_SKIP TRUE)
include(InstallRequiredSystemLibraries)
if(CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS)
    install(PROGRAMS ${CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS}
        DESTINATION .
        COMPONENT CoCaroRuntime
    )
endif()

install(TARGETS co_caro
    RUNTIME DESTINATION .
    COMPONENT CoCaroRuntime
)

if(WIN32)
    install(FILES $<TARGET_RUNTIME_DLLS:co_caro>
        DESTINATION .
        COMPONENT CoCaroRuntime
    )
    if(EXISTS "${_local_openal}")
        install(FILES "${_local_openal}"
            DESTINATION .
            COMPONENT CoCaroRuntime
        )
    elseif(DEFINED sfml_SOURCE_DIR)
        install(FILES "${sfml_SOURCE_DIR}/extlibs/bin/$<IF:$<EQUAL:${CMAKE_SIZEOF_VOID_P},8>,x64,x86>/openal32.dll"
            DESTINATION .
            COMPONENT CoCaroRuntime
        )
    elseif(DEFINED SFML_SOURCE_DIR)
        install(FILES "${SFML_SOURCE_DIR}/extlibs/bin/$<IF:$<EQUAL:${CMAKE_SIZEOF_VOID_P},8>,x64,x86>/openal32.dll"
            DESTINATION .
            COMPONENT CoCaroRuntime
        )
    endif()
endif()

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/co_caro/assets/"
    DESTINATION assets
    COMPONENT CoCaroRuntime
)

install(FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE"
    "${CMAKE_CURRENT_SOURCE_DIR}/README.md"
    DESTINATION .
    COMPONENT CoCaroRuntime
)

set(CPACK_PACKAGE_NAME "CoCaro")
set(CPACK_PACKAGE_VENDOR "haketo")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
if(WIN32)
    set(CPACK_PACKAGE_FILE_NAME "CoCaro-v${PROJECT_VERSION}-win64-portable")
else()
    set(CPACK_PACKAGE_FILE_NAME "CoCaro-v${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-portable")
endif()
set(CPACK_GENERATOR "ZIP")
include(CPack)
