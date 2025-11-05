# Define source files
set(SOURCES
    main.cpp
    Animation.cpp
    Animator.cpp
    Character.cpp
    Counter.cpp
    Displayable.cpp
    Entity.cpp
    FloatingText.cpp
    Game.cpp
    Mover.cpp
    Pointer.cpp
    Projectile.cpp
    TextureManager.cpp
    utility.cpp
    Weapon.cpp
)

# Define header files
set(HEADERS
    Animation.h
    Animator.h
    Character.h
    Counter.h
    Displayable.h
    Entity.h
    FloatingText.h
    Game.h
    Mover.h
    Pointer.h
    Projectile.h
    TextureManager.h
    utility.h
    Weapon.h
)

# Create executable
add_executable(Game ${SOURCES} ${HEADERS})

# Link SFML libraries
target_link_libraries(Game PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
    sfml-network
)

# Set working directory for Visual Studio
set_target_properties(Game PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)

# Copy resources to build directory
if(WIN32)
    # Copy DLLs to executable directory on Windows
    add_custom_command(TARGET Game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-graphics-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-graphics-d-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-window-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-window-d-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-system-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-system-d-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-audio-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-audio-d-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-network-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/sfml-network-d-2.dll"
            "${CMAKE_CURRENT_SOURCE_DIR}/openal32.dll"
            $<TARGET_FILE_DIR:Game>
        COMMENT "Copying SFML DLLs to executable directory"
    )

    # Copy resource files
    add_custom_command(TARGET Game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/arial.ttf"
            "${CMAKE_CURRENT_SOURCE_DIR}/BAUHS93.TTF"
            "${CMAKE_CURRENT_SOURCE_DIR}/bullet.png"
            "${CMAKE_CURRENT_SOURCE_DIR}/bumbum.png"
            "${CMAKE_CURRENT_SOURCE_DIR}/coinSpritesheet.png"
            "${CMAKE_CURRENT_SOURCE_DIR}/fat.png"
            "${CMAKE_CURRENT_SOURCE_DIR}/grass.png"
            "${CMAKE_CURRENT_SOURCE_DIR}/zombies.png"
            $<TARGET_FILE_DIR:Game>
        COMMENT "Copying resource files to executable directory"
    )
endif()
