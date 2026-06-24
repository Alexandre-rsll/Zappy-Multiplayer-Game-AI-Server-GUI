/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** RLCPPException
*/

#ifndef RAYLIB_CPP_RLCPPEXCEPTION_HPP
#define RAYLIB_CPP_RLCPPEXCEPTION_HPP

#include <exception>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>

namespace rlcpp {
    class RLCPPException : public std::exception {
    public:
        explicit RLCPPException(std::string msg) : _message(std::move(msg))
        {}
        explicit RLCPPException(std::string msg, const std::exception &reason)
            : _message(std::move(msg))
        {
            std::stringstream buf;

            buf << _message << std::endl
                << "Because:" << std::endl
                << reason.what();
            _message = buf.str();
        }

        [[nodiscard]] const char *what() const noexcept override
        {
            return _message.c_str();
        }

    private:
        std::string _message;
    };
} // namespace rlcpp

#endif // RAYLIB_CPP_RLCPPEXCEPTION_HPP
