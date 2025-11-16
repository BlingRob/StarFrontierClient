project("StarFrontierClient")

set(CMAKE_CXX_STANDARD 23)
set(CXX_STANDARD_REQUIRED TRUE)

set(CMAKE_BUILD_TYPE "Debug")

find_package(SFML REQUIRED system window graphics network audio CONFIG)
find_package(ImGui-SFML REQUIRED CONFIG)
find_package(tomlplusplus REQUIRED CONFIG)

set(CPP_FILES application.cpp enter_window.cpp main.cpp)

add_executable (${PROJECT_NAME} ${CPP_FILES})

target_link_libraries (${PROJECT_NAME} PRIVATE ImGui-SFML::ImGui-SFML sfml-system sfml-window sfml-graphics sfml-audio sfml-network tomlplusplus::tomlplusplus)


