/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Model3D
*/

#include "internal/ModelImpl.hpp"

namespace rlcpp {
    Model::Model(const std::string &fileName)
    {
        const ::Model model = LoadModel(fileName.c_str());

        if (!IsModelValid(model)) {
            throw ModelRLCPPException("Invalid Model at path '" + fileName + "'.");
        }
        _impl = std::make_unique<Impl>(model);
    }

    Model::~Model()
    {
        if (_impl) {
            UnloadModel(_impl->model);
        }
    }
}
