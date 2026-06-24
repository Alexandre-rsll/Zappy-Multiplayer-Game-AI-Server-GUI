/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Shader
*/

#ifndef ZAPPY_SHADER_HPP
#define ZAPPY_SHADER_HPP

#include <string>
#include <vector>

#include "rlcpp/RLCPPException.hpp"
#include "rlcpp/Vec2X.hpp"
#include "rlcpp/Vec3X.hpp"

namespace rlcpp {

    class ShaderRLCPPException : public RLCPPException {
    public:
        explicit ShaderRLCPPException(const std::string &msg)
            : RLCPPException(msg)
        {}
        explicit ShaderRLCPPException(const std::string &msg,
                                      const std::exception &reason)
            : RLCPPException(msg, reason)
        {}
    };

    class ShaderCode {
    public:
        explicit ShaderCode(std::string vsCode, std::string fsCode)
            : _vsCode(std::move(vsCode)), _fsCode(std::move(fsCode))
        {}

        [[nodiscard]]
        const std::string &getVsCode() const
        {
            return _vsCode;
        }

        [[nodiscard]]
        const std::string &getFsCode() const
        {
            return _fsCode;
        }

    private:
        const std::string _vsCode;
        const std::string _fsCode;
    };

    class Shader {
    public:
        explicit Shader(const std::string &vsFileName,
                        const std::string &fsFileName);
        explicit Shader(const ShaderCode &shaderCode);
        ~Shader();

        Shader(const Shader &) = delete;
        Shader &operator=(const Shader &) = delete;
        Shader(Shader &&other) = delete;
        Shader &operator=(Shader &&other) = delete;

        [[nodiscard]]
        bool isValid() const;
        void assertValid() const;

        void setValue(const std::string &name, float value);
        void setValue(const std::string &name,
                      const std::vector<float> &values);

        void setValue(const std::string &name, const Vec2F &value);
        void setValue(const std::string &name,
                      const std::vector<Vec2F> &values);

        void setValue(const std::string &name, const Vec3F &value);
        void setValue(const std::string &name,
                      const std::vector<Vec3F> &values);

        void setValue(const std::string &name, int value);
        void setValue(const std::string &name, const std::vector<int> &values);

    private:
        struct Impl;
        std::unique_ptr<Impl> _impl;

        [[nodiscard]]
        int _getUniformLocation(const std::string &uniformName) const;

        void _internalSetValue(const std::string &name, const void *value,
                               int uniformType);

        template <typename T>
        void _internalSetValueVector(const std::string &name,
                                     const std::vector<T> &vector,
                                     int uniformType);
        // void SetShaderValueMatrix(Shader shader, int locIndex, Matrix mat);
        // void SetShaderValueTexture(Shader shader, int locIndex, Texture2D
        // texture);

        static bool _isValidImpl(const Impl &impl);
        static void _assertValidImpl(const Impl &impl);

    public:
        [[nodiscard]]
        const Impl &getImpl() const
        {
            return *_impl;
        }
        [[nodiscard]]
        Impl &getImpl()
        {
            return *_impl;
        }
    };
} // namespace rlcpp

#endif // ZAPPY_SHADER_HPP
