add_subdirectory(internal)
add_subdirectory(shapes)

target_sources(${PROJECT_NAME} PRIVATE
        Window.cpp
        Shader.cpp
        Key.cpp
        Camera3D.cpp
        Renderer.cpp
        Image.cpp
        Matrix.cpp
        Model.cpp
        Texture.cpp
        Font.cpp
)
