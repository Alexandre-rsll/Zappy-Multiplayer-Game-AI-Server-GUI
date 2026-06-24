/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Context
*/

#ifndef ZAPPY_CONTEXT_HPP
#define ZAPPY_CONTEXT_HPP

namespace rlcpp {

    template <typename T> using method = void (*)(T &);

    template <typename T, method<T> S, method<T> E> class Context {
    public:
        explicit Context(T &obj) : _obj(obj)
        {
            S(_obj);
        }
        ~Context()
        {
            E(_obj);
        }

        Context(const Context &) = delete;
        Context &operator=(const Context &) = delete;
        Context(Context &&other) = delete;
        Context &operator=(Context &&other) = delete;

    private:
        T &_obj;
    };
} // namespace rlcpp

#endif // ZAPPY_CONTEXT_HPP
