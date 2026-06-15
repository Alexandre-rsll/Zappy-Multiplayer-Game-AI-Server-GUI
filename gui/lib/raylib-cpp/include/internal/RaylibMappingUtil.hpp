/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** RaylibMappingUtil
*/

#ifndef RAYLIB_CPP_RAYLIBMAPPINGUTIL_HPP
    #define RAYLIB_CPP_RAYLIBMAPPINGUTIL_HPP

    #include "raylib.h"
    #include "rlcpp/Camera2D.hpp"
    #include "rlcpp/Camera3D.hpp"
    #include "rlcpp/Vec3X.hpp"
    #include "rlcpp/Key.hpp"
    #include "rlcpp/Color.hpp"
    #include "rlcpp/MouseButton.hpp"
    #include "rlcpp/MouseCursor.hpp"

namespace rlcpp {
    class RaylibMappingUtil {
    public:
        explicit RaylibMappingUtil() = delete;
        ~RaylibMappingUtil() = default;

        [[nodiscard]]
        static ::Camera2D mapToRaylib(const Camera2D &camera2D);
        [[nodiscard]]
        static Camera2D mapFromRaylib(const ::Camera2D &camera2D);

        [[nodiscard]]
        static ::Camera3D mapToRaylib(const Camera3D &camera3D);
        [[nodiscard]]
        static Camera3D mapFromRaylib(const ::Camera3D &camera3D);

        [[nodiscard]]
        static ::Color mapToRaylib(const Color &color);
        [[nodiscard]]
        static Color mapFromRaylib(const ::Color &color);

        [[nodiscard]]
        static ::Vector2 mapToRaylib(const Vec2F &vec2f);
        [[nodiscard]]
        static Vec2F mapFromRaylib(const Vector2 &vector2);

        [[nodiscard]]
        static ::Vector3 mapToRaylib(const Vec3F &vec3f);
        [[nodiscard]]
        static Vec3F mapFromRaylib(const Vector3 &vector3);

        [[nodiscard]]
        static KeyboardKey mapToRaylib(const Key &key);
        [[nodiscard]]
        static Key mapFromRaylib(const KeyboardKey &keyboardKey);

        [[nodiscard]]
        static ::MouseButton mapToRaylib(const MouseButton &button);
        [[nodiscard]]
        static MouseButton mapFromRaylib(const ::MouseButton &button);

        [[nodiscard]]
        static ::MouseCursor mapToRaylib(const MouseCursor &cursor);
        [[nodiscard]]
        static MouseCursor mapFromRaylib(const ::MouseCursor &cursor);

        [[nodiscard]]
        static ::CameraMode mapToRaylib(const CameraMode &cameraMode);
        [[nodiscard]]
        static CameraMode mapFromRaylib(const ::CameraMode &cameraMode);
    };
}

#endif //RAYLIB_CPP_RAYLIBMAPPINGUTIL_HPP
