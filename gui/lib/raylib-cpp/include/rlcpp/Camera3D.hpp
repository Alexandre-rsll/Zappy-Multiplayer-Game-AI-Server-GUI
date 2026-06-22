/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Camera3D
*/

#ifndef RAYLIB_CPP_CAMERA3D_HPP
    #define RAYLIB_CPP_CAMERA3D_HPP

    #include <memory>

    #include "rlcpp/Vec3X.hpp"

namespace rlcpp {
    enum class CameraMode {
        Custom = 0,              // Camera custom, controlled by user (UpdateCamera() does nothing)
        Free,                    // Camera free mode
        Orbital,                 // Camera orbital, around target, zoom supported
        FirstPerson,             // Camera first person
        ThirdPerson              // Camera third person
    };

    enum class CameraProjection {
        Perspective = 0,         // Perspective projection
        Orthographic             // Orthographic projection
    };

    class Camera3D {
        struct Impl;
    public:
        explicit Camera3D(std::unique_ptr<Impl> impl);
        explicit Camera3D();
        explicit Camera3D(Vec3F position, Vec3F target, Vec3F up, float fovy, CameraProjection projection);
        ~Camera3D();

        [[nodiscard]]
        Vec3F getPosition() const;
        void setPosition(const Vec3F &position);
        [[nodiscard]]
        Vec3F getTarget() const;
        void setTarget(const Vec3F &target);
        [[nodiscard]]
        Vec3F getUp() const;
        void setUp(const Vec3F &up);
        [[nodiscard]]
        float getFovY() const;
        void setFovY(float fovy);
        [[nodiscard]]
        CameraProjection getProjection() const;
        void setProjection(CameraProjection projection);

        void updateMode(CameraMode mode);
        void update(const Vec3F &movement, const Vec3F &rotation, float zoom);

    private:
        std::unique_ptr<Impl> _impl;

    public:
        [[nodiscard]]
        const Impl &getImpl() const;
    };

}

#endif //RAYLIB_CPP_CAMERA3D_HPP
