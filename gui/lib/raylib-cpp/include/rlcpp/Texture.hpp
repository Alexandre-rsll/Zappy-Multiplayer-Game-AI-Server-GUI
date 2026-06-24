/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Texture
*/

#ifndef ZAPPY_TEXTURE_HPP
#define ZAPPY_TEXTURE_HPP

#include <memory>
#include <string>

#include "rlcpp/RLCPPException.hpp"
#include "rlcpp/Vec2X.hpp"

namespace rlcpp {

    class TextureRLCPPException : public RLCPPException {
    public:
        explicit TextureRLCPPException(const std::string &msg)
            : RLCPPException(msg)
        {}
        explicit TextureRLCPPException(const std::string &msg,
                                       const std::exception &reason)
            : RLCPPException(msg, reason)
        {}
    };

    class Texture {
    public:
        explicit Texture(const std::string &path);
        ~Texture();

        Texture(const Texture &) = delete;
        Texture &operator=(const Texture &) = delete;

        Texture(Texture &&other) noexcept;
        Texture &operator=(Texture &&other) noexcept;

        [[nodiscard]]
        Vec2I getSize() const
        {
            return _size;
        }

        [[nodiscard]]
        unsigned int getId() const
        {
            return _id;
        }

        [[nodiscard]]
        bool isValid() const
        {
            return _id != 0;
        }

    private:
        struct Impl;

    public:
        [[nodiscard]]
        const Impl &getImpl() const
        {
            return *_impl;
        };
        [[nodiscard]]
        Impl &getImpl()
        {
            return *_impl;
        };

    private:
        unsigned int _id;
        Vec2I _size;
        std::unique_ptr<Impl> _impl;

        void release();
    };

} // namespace rlcpp

#endif // ZAPPY_TEXTURE_HPP