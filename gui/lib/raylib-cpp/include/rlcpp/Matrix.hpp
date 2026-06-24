/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Matrix
*/

#ifndef ZAPPY_MATRIX_HPP
#define ZAPPY_MATRIX_HPP
#include <memory>

namespace rlcpp {

    class Matrix {
    public:
        explicit Matrix();
        ~Matrix();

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

#endif // ZAPPY_MATRIX_HPP
