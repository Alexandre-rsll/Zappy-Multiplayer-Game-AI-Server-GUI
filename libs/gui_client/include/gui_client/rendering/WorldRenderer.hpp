/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** WorldRenderer
*/

#ifndef WORLDRENDERER_HPP
#define WORLDRENDERER_HPP

#include <array>
#include <cstddef>
#include <optional>
#include <random>
#include <string>
#include <vector>

#include "gui_protocol/GameState.hpp"
#include "raylib-cpp.hpp"

namespace gui {

    class WorldRenderer {
    public:
        WorldRenderer();
        ~WorldRenderer() = default;

        WorldRenderer(const WorldRenderer &) = delete;
        WorldRenderer &operator=(const WorldRenderer &) = delete;

        [[nodiscard]] bool shouldClose() const;

        void render(const GameState &state);

    private:
        static constexpr int windowWidth = 1280;
        static constexpr int windowHeight = 720;
        static constexpr float transitionSpeed = 3.0F;
        static constexpr float baseOrbitYaw = 0.25F;
        static constexpr float baseOrbitPitch = 0.52F;

        raylib::Window _window;
        raylib::Camera3D _camera;
        raylib::Shader _worldShader;
        raylib::Texture2D _skyboxTexture;
        std::optional<raylib::Model> _skyboxSphere;
        std::array<std::optional<raylib::Model>, resourceCount> _resourceModels;
        std::vector<raylib::Texture2D> _grassTextures;
        std::vector<std::size_t> _tileTextureIndices;
        std::mt19937 _randomGenerator;

        int _knownWidth = 0;
        int _knownHeight = 0;
        bool _donutMode = false;
        float _donutFactor = 0.0F;
        float _orbitYaw = baseOrbitYaw;
        float _orbitPitch = baseOrbitPitch;
        float _orbitDistance = 0.0F;

        void _loadGrassTextures();
        void _loadResourceModels();
        void _loadSkybox();
        void _loadWorldShader();
        void _refreshTileTextures(int width, int height);
        void _updateCamera(int width, int height, float deltaTime);
        void _updateWorldShader();
        void _updateTransition(float deltaTime);

        void _drawWorld(const GameState &state, int width, int height) const;
        void _drawResources(const GameState &state, int width,
                            int height) const;
        void _drawSkybox(float worldSpan) const;
        void _drawTile(int x, int y, int width, int height,
                       const raylib::Texture2D &texture) const;
        void _drawHud(const GameState &state, int width, int height) const;
    };

} // namespace gui

#endif /* WORLDRENDERER_HPP */
