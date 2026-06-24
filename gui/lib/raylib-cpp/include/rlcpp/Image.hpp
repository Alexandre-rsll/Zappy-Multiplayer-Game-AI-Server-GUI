/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Image
*/

#ifndef ZAPPY_IMAGE_HPP
#define ZAPPY_IMAGE_HPP

#include <memory>

#include "rlcpp/Color.hpp"
#include "rlcpp/RLCPPException.hpp"
#include "rlcpp/Vec2X.hpp"

namespace rlcpp {

    class ImageRLCPPException : public RLCPPException {
    public:
        explicit ImageRLCPPException(const std::string &msg)
            : RLCPPException(msg)
        {}
        explicit ImageRLCPPException(const std::string &msg,
                                     const std::exception &reason)
            : RLCPPException(msg, reason)
        {}
    };

    class Image {
    public:
        Image(const std::string &path);
        Image(int width, int height, Color color);

        Image(Image &&other) = delete;
        Image &operator=(Image &&other) = delete;
        Image(const Image &) = delete;
        Image &operator=(const Image &) = delete;

        ~Image();

        void resize(Vec2I size);
        void flipVertical();
        void flipHorizontal();
        void exportTo(const std::string &path) const;

    private:
        struct Impl;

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

    private:
        std::unique_ptr<Impl> _impl;
    };

} // namespace rlcpp

#endif // ZAPPY_IMAGE_HPP
