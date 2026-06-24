/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Camera3D
*/

#include <memory>

#include "raylib.h"
#include "internal/RaylibMappingUtil.hpp"
#include "internal/Camera3DImpl.hpp"

namespace rlcpp {

    Camera3D::Camera3D() : _impl(std::make_unique<Impl>())
    {}

    Camera3D::Camera3D(std::unique_ptr<Impl> impl) : _impl(std::move(impl))
    {}

    Camera3D::Camera3D(const Vec3F position, const Vec3F target, const Vec3F up,
                       const float fovy, const CameraProjection projection)
        : _impl(std::make_unique<Impl>(Camera{
              .position = RaylibMappingUtil::mapToRaylib(position),
              .target = RaylibMappingUtil::mapToRaylib(target),
              .up = RaylibMappingUtil::mapToRaylib(up),
              .fovy = fovy,
              .projection = static_cast<int>(projection),
          }))
    {}

    float Camera3D::getFovY() const
    {
        return _impl->camera.fovy;
    }

    const Camera3D::Impl &Camera3D::getImpl() const
    {
        return *_impl;
    }

    Vec3F Camera3D::getPosition() const
    {
        return RaylibMappingUtil::mapFromRaylib(_impl->camera.position);
    }

    CameraProjection Camera3D::getProjection() const
    {
        return static_cast<CameraProjection>(_impl->camera.projection);
    }

    Vec3F Camera3D::getTarget() const
    {
        return RaylibMappingUtil::mapFromRaylib(_impl->camera.target);
    }

    Vec3F Camera3D::getUp() const
    {
        return RaylibMappingUtil::mapFromRaylib(_impl->camera.up);
    }

    void Camera3D::setFovY(const float fovy)
    {
        _impl->camera.fovy = fovy;
    }

    void Camera3D::setPosition(const Vec3F &position)
    {
        _impl->camera.position = RaylibMappingUtil::mapToRaylib(position);
    }

    void Camera3D::setProjection(CameraProjection projection)
    {
        _impl->camera.projection = static_cast<int>(projection);
    }

    void Camera3D::setTarget(const Vec3F &target)
    {
        _impl->camera.target = RaylibMappingUtil::mapToRaylib(target);
    }

    void Camera3D::setUp(const Vec3F &up)
    {
        _impl->camera.up = RaylibMappingUtil::mapToRaylib(up);
    }

    void Camera3D::update(const Vec3F &movement, const Vec3F &rotation,
                          const float zoom)
    {
        UpdateCameraPro(&_impl->camera,
                        RaylibMappingUtil::mapToRaylib(movement),
                        RaylibMappingUtil::mapToRaylib(rotation), zoom);
    }

    void Camera3D::updateMode(const CameraMode mode)
    {
        UpdateCamera(&_impl->camera, RaylibMappingUtil::mapToRaylib(mode));
    }

    Camera3D::~Camera3D() = default;
} // namespace rlcpp
