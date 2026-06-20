add_subdirectory(internal)

target_sources(${PROJECT_NAME} PRIVATE
        Window.cpp
        Shader.cpp
        Key.cpp
        Camera3D.cpp
        Renderer.cpp
        Image.cpp
        Matrix.cpp
)
