add_executable(Game
    src/ShooterGame.cpp
)

target_link_libraries(Game PRIVATE Engine::Engine)

if(MSVC)
    target_compile_options(Game PRIVATE /W4)
else()
    target_compile_options(Game PRIVATE -Wall -Wextra)
endif()

# Run from the source tree so relative paths (shaders/, assets/) just work
set_target_properties(Game PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY   "$<TARGET_FILE_DIR:Game>"
    XCODE_SCHEME_WORKING_DIRECTORY  "$<TARGET_FILE_DIR:Game>"
)

add_custom_command(TARGET Game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/json"
        "$<TARGET_FILE_DIR:Game>/json"

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Engine/src/graphics/shaders"
        "$<TARGET_FILE_DIR:Game>/shaders"

   COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:Game>/assets"
)

