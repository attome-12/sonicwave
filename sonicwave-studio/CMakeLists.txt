cmake_minimum_required(VERSION 3.16)
project(EspSerialProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

#==================================================== SERIAL
FetchContent_Declare(
    serial_cpp
    GIT_REPOSITORY https://github.com/ami-iit/serial_cpp.git
    GIT_TAG        v1.3.4
)
FetchContent_MakeAvailable(serial_cpp)

#==================================================== MINIAUDIO
FetchContent_Declare(
    miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG        0.11.21   # Vérifiez le tag sur la page Releases
    GIT_SHALLOW    TRUE
)
FetchContent_GetProperties(miniaudio)
if(NOT miniaudio_POPULATED)
    FetchContent_Populate(miniaudio)
endif()

add_library(miniaudio_lib STATIC src/drivers/miniaudio_impl.cpp)
target_include_directories(miniaudio_lib PUBLIC ${miniaudio_SOURCE_DIR})

find_package(Threads REQUIRED)
target_link_libraries(miniaudio_lib PUBLIC Threads::Threads ${CMAKE_DL_LIBS})
if(UNIX AND NOT APPLE)
    target_link_libraries(miniaudio_lib PUBLIC m)
endif()

#==================================================== APPLICATION
add_executable(sw-studio
    src/main.cpp
    src/app/app.cpp
    src/drivers/link_esp.cpp
    src/services/audio_engine.cpp
    src/services/drum_kit.cpp
    src/services/sample.cpp
    src/services/sequencer.cpp
    src/drivers/miniaudio_impl.cpp
)

# Racine des headers du projet : les includes sont relatifs à include/
target_include_directories(sw-studio PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(sw-studio PRIVATE ${CMAKE_SOURCE_DIR}/include/core)
target_include_directories(sw-studio PRIVATE ${CMAKE_SOURCE_DIR}/include/drivers)

# serial_cpp include path (FetchContent doesn't always propagate includes transitively)
target_include_directories(sw-studio PRIVATE ${serial_cpp_SOURCE_DIR}/include)

target_link_libraries(sw-studio PRIVATE serial_cpp::serial_cpp miniaudio_lib)
