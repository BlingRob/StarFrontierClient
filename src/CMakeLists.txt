project("StarFrontierClient")

set(CMAKE_CXX_STANDARD 23)
set(CXX_STANDARD_REQUIRED TRUE)

set(CMAKE_BUILD_TYPE "Debug")

find_package(SFML REQUIRED system window graphics network audio CONFIG)
find_package(ImGui-SFML REQUIRED CONFIG)
find_package(tomlplusplus REQUIRED CONFIG)
find_package(quill REQUIRED CONFIG)

set(CPP_FILES application.cpp enter_window.cpp logger/logger.cpp main.cpp)

if(WIN32)
    add_executable(${PROJECT_NAME} WIN32 ${CPP_FILES})
else()
    add_executable (${PROJECT_NAME} ${CPP_FILES})
endif()

target_link_libraries (${PROJECT_NAME} PRIVATE ImGui-SFML::ImGui-SFML sfml-system sfml-window sfml-graphics sfml-audio sfml-network tomlplusplus::tomlplusplus quill::quill)
