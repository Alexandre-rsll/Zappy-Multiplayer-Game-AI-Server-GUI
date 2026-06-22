/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** RaylibMappingUtil
*/

#include "internal/RaylibMappingUtil.hpp"
#include "internal/Camera3DImpl.hpp"

namespace rlcpp {
    ::Camera2D RaylibMappingUtil::mapToRaylib(const Camera2D &camera2D)
    {
        return ::Camera2D {
            .offset = mapToRaylib(camera2D.offset),
            .target = mapToRaylib(camera2D.target),
            .rotation = camera2D.rotation,
            .zoom = camera2D.zoom
        };
    }

    Camera3D RaylibMappingUtil::mapFromRaylib(const ::Camera3D &camera3D)
    {
        return Camera3D(
            mapFromRaylib(camera3D.position),
            mapFromRaylib(camera3D.target),
            mapFromRaylib(camera3D.up),
            camera3D.fovy,
            static_cast<CameraProjection>(camera3D.projection)
        );
    }

    Camera2D RaylibMappingUtil::mapFromRaylib(const ::Camera2D &camera2D)
    {
        return Camera2D {
            .offset = mapFromRaylib(camera2D.offset),
            .target = mapFromRaylib(camera2D.target),
            .rotation = camera2D.rotation,
            .zoom = camera2D.zoom
        };
    }

    Vec2F RaylibMappingUtil::mapFromRaylib(const Vector2 &vector2)
    {
        return Vec2F {
            .x = vector2.x,
            .y = vector2.y
        };
    }

    Vec3F RaylibMappingUtil::mapFromRaylib(const Vector3 &vector3)
    {
        return Vec3F {
            .x = vector3.x,
            .y = vector3.y,
            .z = vector3.z
        };
    }

    ::Camera3D RaylibMappingUtil::mapToRaylib(const Camera3D &camera3D)
    {
        return camera3D.getImpl().camera;
    }

    ::Color RaylibMappingUtil::mapToRaylib(const Color &color)
    {
        return ::Color {
            .r = color.r,
            .g = color.g,
            .b = color.b,
            .a = color.a
        };
    }

    Color RaylibMappingUtil::mapFromRaylib(const ::Color &color)
    {
        return Color {
            .r = color.r,
            .g = color.g,
            .b = color.b,
            .a = color.a
        };
    }

    Vector2 RaylibMappingUtil::mapToRaylib(const Vec2F &vec2f)
    {
        return Vector2 {
            .x = vec2f.x,
            .y = vec2f.y
        };
    }

    Vector3 RaylibMappingUtil::mapToRaylib(const Vec3F &vec3f)
    {
        return Vector3 {
            .x = vec3f.x,
            .y = vec3f.y,
            .z = vec3f.z
        };
    }

    KeyboardKey RaylibMappingUtil::mapToRaylib(const Key &key)
    {
        return static_cast<KeyboardKey>(key);
    }

    Key RaylibMappingUtil::mapFromRaylib(const KeyboardKey &keyboardKey)
    {
        return static_cast<Key>(keyboardKey);
    }

    ::MouseButton RaylibMappingUtil::mapToRaylib(const MouseButton &button)
    {
        return static_cast<::MouseButton>(button);
    }

    MouseButton RaylibMappingUtil::mapFromRaylib(const ::MouseButton &button)
    {
        return static_cast<MouseButton>(button);
    }

    ::MouseCursor RaylibMappingUtil::mapToRaylib(const MouseCursor &cursor)
    {
        return static_cast<::MouseCursor>(cursor);
    }

    MouseCursor RaylibMappingUtil::mapFromRaylib(const ::MouseCursor &cursor)
    {
        return static_cast<MouseCursor>(cursor);
    }

    ::CameraMode RaylibMappingUtil::mapToRaylib(const CameraMode &cameraMode)
    {
        return static_cast<::CameraMode>(cameraMode);
    }

    CameraMode RaylibMappingUtil::mapFromRaylib(const ::CameraMode &cameraMode)
    {
        return static_cast<CameraMode>(cameraMode);
    }
}
