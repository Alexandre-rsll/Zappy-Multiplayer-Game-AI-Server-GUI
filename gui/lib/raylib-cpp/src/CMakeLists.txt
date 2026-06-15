add_subdirectory(internal)

target_sources(${PROJECT_NAME} PRIVATE
        Window.cpp
        Shader.cpp
        Key.cpp
)
