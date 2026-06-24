/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Shader
*/

#include <ranges>
#include <iterator>

#include "raylib.h"

#include "internal/ShaderImpl.hpp"
#include "internal/RaylibMappingUtil.hpp"

namespace rlcpp {

    Shader::Shader(const ShaderCode &shaderCode)
    {
        const Impl impl = {
            .shader = LoadShaderFromMemory(shaderCode.getVsCode().c_str(),
                                           shaderCode.getFsCode().c_str())};
        _assertValidImpl(impl);
        _impl = std::make_unique<Impl>(impl);
    }

    Shader::Shader(const std::string &vsFileName, const std::string &fsFileName)
    {
        const Impl impl = {
            .shader = LoadShader(vsFileName.c_str(), fsFileName.c_str())};
        _assertValidImpl(impl);
        _impl = std::make_unique<Impl>(impl);
    }

    Shader::~Shader()
    {
        if (_impl && _isValidImpl(*_impl)) {
            UnloadShader(_impl->shader);
        }
    }

    bool Shader::_isValidImpl(const Impl &impl)
    {
        return IsShaderValid(impl.shader);
    }

    void Shader::_assertValidImpl(const Impl &impl)
    {
        if (!_isValidImpl(impl)) {
            throw ShaderRLCPPException("Invalid shader implementation.");
        }
    }

    void Shader::assertValid() const
    {
        if (!_impl) {
            throw ShaderRLCPPException("Shader not initialized.");
        }
        _assertValidImpl(*_impl);
    }

    bool Shader::isValid() const
    {
        return _impl && _isValidImpl(*_impl);
    }

    int Shader::_getUniformLocation(const std::string &uniformName) const
    {
        const int value = GetShaderLocation(_impl->shader, uniformName.c_str());

        if (value < 0) {
            throw ShaderRLCPPException("Uniform Location is invalid for '" +
                                       uniformName + "'.");
        }
        return value;
    }

    void Shader::_internalSetValue(const std::string &name, const void *value,
                                   int uniformType)
    {
        SetShaderValue(_impl->shader, _getUniformLocation(name), value,
                       uniformType);
    }

    template <typename T>
    void Shader::_internalSetValueVector(const std::string &name,
                                         const std::vector<T> &vector,
                                         const int uniformType)
    {
        static_assert(std::is_trivially_copyable_v<T>);
        SetShaderValueV(_impl->shader, _getUniformLocation(name), vector.data(),
                        uniformType, static_cast<int>(vector.size()));
    }

    void Shader::setValue(const std::string &name, const float value)
    {
        _internalSetValue(name, &value, SHADER_UNIFORM_FLOAT);
    }

    void Shader::setValue(const std::string &name,
                          const std::vector<float> &values)
    {
        _internalSetValueVector(name, values, SHADER_UNIFORM_FLOAT);
    }

    void Shader::setValue(const std::string &name, const Vec2F &value)
    {
        const auto rl = RaylibMappingUtil::mapToRaylib(value);
        _internalSetValue(name, &rl, SHADER_UNIFORM_VEC2);
    }

    void Shader::setValue(const std::string &name,
                          const std::vector<Vec2F> &values)
    {
        _internalSetValueVector(name,
                                values | std::views::transform([](auto x) {
                                    return RaylibMappingUtil::mapToRaylib(x);
                                }) | std::ranges::to<std::vector>(),
                                SHADER_UNIFORM_VEC2);
    }

    void Shader::setValue(const std::string &name, const Vec3F &value)
    {
        const auto rl = RaylibMappingUtil::mapToRaylib(value);
        _internalSetValue(name, &rl, SHADER_UNIFORM_VEC3);
    }

    void Shader::setValue(const std::string &name,
                          const std::vector<Vec3F> &values)
    {
        _internalSetValueVector(name,
                                values | std::views::transform([](auto x) {
                                    return RaylibMappingUtil::mapToRaylib(x);
                                }) | std::ranges::to<std::vector>(),
                                SHADER_UNIFORM_VEC3);
    }

    void Shader::setValue(const std::string &name, const int value)
    {
        _internalSetValue(name, &value, SHADER_UNIFORM_VEC3);
    }

    void Shader::setValue(const std::string &name,
                          const std::vector<int> &values)
    {
        _internalSetValueVector(name, values, SHADER_UNIFORM_VEC3);
    }

} // namespace rlcpp
