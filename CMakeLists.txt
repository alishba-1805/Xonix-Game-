cmake_minimum_required(VERSION 3.10)
project(Xonix)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 COMPONENTS Graphics Window System Audio)

if(NOT SFML_FOUND)
    find_package(SFML 2 REQUIRED COMPONENTS graphics window system audio)
endif()

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/images" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/")
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/sounds" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/")

add_executable(xonix 
    main.cpp
    Board.cpp
    Enemy.cpp
    Player.cpp
    Auth.cpp
    GameEngine.cpp
    MatchQueue.cpp
    MenuManager.cpp
    GameState.cpp
)

if(SFML_VERSION VERSION_GREATER_EQUAL 3)
    target_link_libraries(xonix PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)
else()
    target_link_libraries(xonix PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)
endif()