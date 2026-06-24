/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Font
*/

#ifndef ZAPPY_FONT_HPP
#define ZAPPY_FONT_HPP

#include "rlcpp/Image.hpp"
#include "rlcpp/RLCPPException.hpp"

namespace rlcpp {

    class FontRLCPPException : public RLCPPException {
    public:
        explicit FontRLCPPException(const std::string &msg)
            : RLCPPException(msg)
        {}
        explicit FontRLCPPException(const std::string &msg,
                                    const std::exception &reason)
            : RLCPPException(msg, reason)
        {}
    };

    class Font {
    public:
        explicit Font();
        explicit Font(const std::string &fileName);
        explicit Font(const std::string &fileName, int fontSize,
                      const std::vector<int> &codepoints);

        ~Font();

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

        void _assertValid() const;
    };
} // namespace rlcpp

#endif // ZAPPY_FONT_HPP
