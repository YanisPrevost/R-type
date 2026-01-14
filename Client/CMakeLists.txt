##
## EPITECH PROJECT, 2024
## R-Type Client
## File description:
## CMakeLists.txt
##

set(CLIENT_SOURCES
    src/main.cpp
    src/Controller/GameController.cpp
    src/Controller/InitController.cpp
    src/Controller/MenusEvents.cpp
    src/Controller/GameEvents.cpp
    src/Controller/HandleInput.cpp
    src/Network/ManageClient.cpp
    src/Network/ManageData.cpp
    src/Network/CallBacks.cpp
    src/Network/ProcessData.cpp
    src/Gameplay/Menus/BaseMenu.cpp
    src/Gameplay/Menus/ServerListMenu.cpp
    src/Gameplay/Menus/Home/HomeMenu.cpp
    src/Gameplay/Menus/Home/SettingsMenu.cpp
    src/Gameplay/Menus/Connect/ConnectMenu.cpp
    src/Gameplay/Menus/Lobby/LobbyMenu.cpp
    src/Gameplay/InGame/BaseGame.cpp
    src/Gameplay/InGame/InfiniteLevel.cpp
    src/Gameplay/InGame/BackgroundParallax.cpp
    src/Elements/Button.cpp
    src/Elements/TextInputField.cpp
    src/ECS/Systems.cpp
    src/ECS/EntityFactory.cpp
    src/ECS/ECSManager.cpp
    src/Utils/DebugHUD.cpp
    src/Utils/VisualEffects.cpp
    src/Elements/ShopUI.cpp
    src/Utils/MusicManager.cpp
    src/Utils/SoundManager.cpp
    src/Utils/ConfigParser.cpp
    src/Utils/CooldownDisplay.cpp
    ${CMAKE_SOURCE_DIR}/External/NetworkSocket.cpp
    ${CMAKE_SOURCE_DIR}/Common/Serialize.cpp
    ${CMAKE_SOURCE_DIR}/Common/Deserialize.cpp
    ${CMAKE_SOURCE_DIR}/Common/UdpNetworkManager.cpp
)

# Add stub for MinGW compatibility
if(WIN32 AND MINGW)
    list(APPEND CLIENT_SOURCES src/setjmp_stub.cpp)
    list(APPEND CLIENT_SOURCES src/iob_func_stub.cpp)
endif()

add_executable(r-type_client ${CLIENT_SOURCES})

target_include_directories(r-type_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/Network
    ${CMAKE_CURRENT_SOURCE_DIR}/include/Gameplay/Menus
    ${CMAKE_SOURCE_DIR}/External/
    ${CMAKE_SOURCE_DIR}/Common
)

target_link_libraries(r-type_client PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)

if(WIN32)
    # Windows: link with Winsock
    target_link_libraries(r-type_client PRIVATE ws2_32)
    
    # Workaround for FLAC library compatibility issues with newer MinGW
    # The __imp___iob_func symbol is missing in MinGW 15+
    if(MINGW)
        target_link_options(r-type_client PRIVATE 
            -Wl,--allow-multiple-definition
            -Wl,--defsym,__imp___iob_func=__iob_func
        )
    endif()

    # Copy OpenAL DLL for audio support
    add_custom_command(TARGET r-type_client POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_BINARY_DIR}/_deps/sfml-src/extlibs/bin/x64/openal32.dll"
        $<TARGET_FILE_DIR:r-type_client>
        COMMENT "Copying OpenAL32.dll for audio support..."
    )
    
    # Copy SFML DLLs if building shared libraries
    if(BUILD_SHARED_LIBS)
        add_custom_command(TARGET r-type_client POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:sfml-graphics>
            $<TARGET_FILE:sfml-window>
            $<TARGET_FILE:sfml-system>
            $<TARGET_FILE_DIR:r-type_client>
        )
    endif()
elseif(UNIX AND NOT APPLE)
    # Linux: link with pthread
    target_link_libraries(r-type_client PRIVATE pthread)
elseif(APPLE)
    # macOS: link with pthread
    target_link_libraries(r-type_client PRIVATE pthread)
    
    # Set RPATH so the executable can find SFML's bundled frameworks
    set_target_properties(r-type_client PROPERTIES
        BUILD_RPATH "${CMAKE_BINARY_DIR}/_deps/sfml-src/extlibs/libs-osx/Frameworks"
        INSTALL_RPATH "@executable_path/../Frameworks;@executable_path/../_deps/sfml-src/extlibs/libs-osx/Frameworks"
    )
endif()

set_target_properties(r-type_client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Copy assets directory to build/bin for Windows (so the executable can find assets)
if(WIN32)
    add_custom_command(TARGET r-type_client POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "${CMAKE_BINARY_DIR}/bin/assets"
        COMMENT "Copying assets directory to build/bin..."
    )
endif()

# Copy executable to project root after build (Linux/macOS only)
if(UNIX)
    add_custom_command(TARGET r-type_client POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:r-type_client>
        ${CMAKE_SOURCE_DIR}/r-type_client
        COMMENT "Copying client executable to project root..."
    )
endif()

# On macOS, fix the rpath in the copied executable
# if(APPLE)
#     add_custom_command(TARGET r-type_client POST_BUILD
#         COMMAND install_name_tool -add_rpath "${CMAKE_BINARY_DIR}/_deps/sfml-src/extlibs/libs-osx/Frameworks" "${CMAKE_SOURCE_DIR}/r-type_client" || true
#         COMMENT "Fixing RPATH for copied executable..."
#     )
# endif()

message(STATUS "Client target configured: r-type_client")
