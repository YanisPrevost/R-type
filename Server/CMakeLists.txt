##
## EPITECH PROJECT, 2024
## R-Type Server
## File description:
## CMakeLists.txt
##

# Server sources
set(SERVER_SOURCES
    src/main.cpp
    src/MasterServer.cpp
    src/LobbyManager.cpp
    src/ServerCore.cpp
    src/Network/UdpSocket.cpp
    src/Network/ClientManager.cpp
    src/Network/MessageHandler.cpp
    src/Network/Broadcaster.cpp
    src/Gameplay/Mouvement.cpp
    src/Gameplay/Collisions.cpp
    src/Gameplay/LevelManager.cpp
    src/Gameplay/PowerUpSystem.cpp
    src/Gameplay/PowerUpEffects.cpp
    src/Gameplay/Levels/InfiniteLevel.cpp
    src/ECS/EntityFactory.cpp
    ${CMAKE_SOURCE_DIR}/External/NetworkSocket.cpp
    ${CMAKE_SOURCE_DIR}/Common/Serialize.cpp
    ${CMAKE_SOURCE_DIR}/Common/Deserialize.cpp
    ${CMAKE_SOURCE_DIR}/Common/UdpNetworkManager.cpp
)

add_executable(r-type_server ${SERVER_SOURCES})

target_include_directories(r-type_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/Network
    ${CMAKE_SOURCE_DIR}/External
    ${CMAKE_SOURCE_DIR}/Common
)

# Platform-specific linking
if(WIN32)
    # Windows: link with Winsock
    target_link_libraries(r-type_server PRIVATE ws2_32)
elseif(UNIX AND NOT APPLE)
    # Linux: link with pthread
    target_link_libraries(r-type_server PRIVATE pthread)
elseif(APPLE)
    # macOS: link with pthread
    target_link_libraries(r-type_server PRIVATE pthread)
endif()

set_target_properties(r-type_server PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Copy executable to project root after build (Linux/macOS only)
if(UNIX)
    add_custom_command(TARGET r-type_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:r-type_server>
        ${CMAKE_SOURCE_DIR}/r-type_server
        COMMENT "Copying server executable to project root..."
    )
endif()

message(STATUS "Server target configured: r-type_server")
