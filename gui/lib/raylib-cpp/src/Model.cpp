/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** Model3D
*/

#include "internal/ModelImpl.hpp"

namespace {
    bool isModelActuallyValid(const ::Model &m)
    {
        if (m.meshCount <= 0)
            return false;
        if (!m.meshes)
            return false;
        if (!m.materials)
            return false;

        for (int i = 0; i < m.meshCount; i++) {
            if (m.meshes[i].vertexCount <= 0)
                return false;
            if (!m.meshes[i].vertices)
                return false;
        }

        return true;
    }
} // namespace

namespace rlcpp {
    Model::Model(const std::string &fileName)
    {
        const ::Model model = LoadModel(fileName.c_str());

        if (!isModelActuallyValid(model)) {
            throw ModelRLCPPException("Invalid Model at path '" + fileName +
                                      "'.");
        }
        _impl = std::make_unique<Impl>(model);
    }

    Model::~Model()
    {
        if (_impl) {
            UnloadModel(_impl->model);
        }
    }
} // namespace rlcpp
