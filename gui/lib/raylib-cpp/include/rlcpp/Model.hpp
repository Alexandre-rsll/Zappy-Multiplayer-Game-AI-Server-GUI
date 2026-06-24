/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Model
*/

#ifndef ZAPPY_MODEL_HPP
#define ZAPPY_MODEL_HPP

#include <memory>
#include <string>

#include "shapes/IShape.hpp"
#include "rlcpp/RLCPPException.hpp"

namespace rlcpp {

    class ModelRLCPPException : public RLCPPException {
    public:
        explicit ModelRLCPPException(const std::string &msg)
            : RLCPPException(msg)
        {}
        explicit ModelRLCPPException(const std::string &msg,
                                     const std::exception &reason)
            : RLCPPException(msg, reason)
        {}
    };

    class Model {
    public:
        explicit Model(const std::string &fileName);
        ~Model();

        // BoudingBox getModelBoundingBox();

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

#endif // ZAPPY_MODEL_HPP
