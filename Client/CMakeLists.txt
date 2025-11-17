##
## EPITECH PROJECT, 2024
## R-Type Client
## File description:
## CMakeLists.txt
##

set(CLIENT_SOURCES
    src/rtype_client.cpp
    src/rtype_game.cpp
    src/main.cpp
)

add_executable(r-type_client ${CLIENT_SOURCES})

target_include_directories(r-type_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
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

    # Copy DLLs on Windows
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
endif()

set_target_properties(r-type_client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Copy executable to project root after build
add_custom_command(TARGET r-type_client POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
    $<TARGET_FILE:r-type_client>
    ${CMAKE_SOURCE_DIR}/r-type_client
    COMMENT "Copying client executable to project root..."
)

message(STATUS "Client target configured: r-type_client")
