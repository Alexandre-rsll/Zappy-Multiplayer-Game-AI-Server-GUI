/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** WorldRenderer
*/

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <numbers>
#include <stdexcept>
#include <string_view>

#include "gui_client/rendering/WorldRenderer.hpp"
#include "raymath.h"
#include "rlgl.h"

#ifndef ZAPPY_ASSETS_DIR
#    define ZAPPY_ASSETS_DIR "gui/assets"
#endif

namespace gui {
    namespace {
        constexpr float pi = std::numbers::pi_v<float>;
        constexpr float fullTurn = 2.0F * pi;
        constexpr int fallbackMapWidth = 20;
        constexpr int fallbackMapHeight = 15;
        constexpr int firstGrassTextureIndex = 1;
        constexpr int lastGrassTextureIndex = 7;
        constexpr int targetFrameRate = 60;
        constexpr float cameraFovy = 45.0F;
        constexpr float cameraTargetYOffset = 0.35F;
        constexpr float mouseOrbitSensitivity = 0.006F;
        constexpr float keyboardOrbitSpeed = 1.7F;
        constexpr float zoomStepFactor = 0.08F;
        constexpr float initialDistanceFactor = 1.45F;
        constexpr float flatMinDistanceFactor = 0.35F;
        constexpr float donutMinDistanceFactor = 0.78F;
        constexpr float maxDistanceFactor = 2.4F;
        constexpr float minCameraDistance = 3.0F;
        constexpr float minMaxCameraDistance = 18.0F;
        constexpr float minOrbitPitch = -1.45F;
        constexpr float maxOrbitPitch = 1.45F;
        constexpr float torusMinimumClearance = 1.2F;
        constexpr float torusWindingThreshold = 0.5F;
        constexpr float tileWorldSize = 1.0F;
        constexpr float tileGap = 0.0F;
        constexpr float resourceBaseScale = 1.0F;
        constexpr float resourceRingRadius = 0.28F;
        constexpr float resourceStackHeight = 0.10F;
        constexpr int maxVisibleStackPerResource = 3;
        constexpr float skyboxScaleFactor = 5.0F;
        constexpr float minSkyboxScale = 80.0F;
        constexpr float skyboxRotationDegrees = 90.0F;
        constexpr int skyboxRingCount = 32;
        constexpr int skyboxSliceCount = 64;
        constexpr float rimLightStrength = 0.22F;
        constexpr Vector3 initialCameraPosition = {
            .x = 10.0F, .y = 13.0F, .z = 18.0F};
        constexpr Vector3 worldCenter = {.x = 0.0F, .y = 0.0F, .z = 0.0F};
        constexpr Vector3 cameraUp = {.x = 0.0F, .y = 1.0F, .z = 0.0F};
        constexpr Vector3 flatWorldNormal = {.x = 0.0F, .y = 1.0F, .z = 0.0F};
        constexpr Vector3 sunDirection = {
            .x = -0.35F, .y = -0.85F, .z = -0.38F};
        constexpr Color sunColor = {.r = 255, .g = 244, .b = 211, .a = 255};
        constexpr Color ambientLightColor = {
            .r = 96, .g = 116, .b = 110, .a = 255};
        constexpr Color backgroundColor = {.r = 21, .g = 27, .b = 31, .a = 255};
        constexpr Color hudBackgroundColor = {
            .r = 10, .g = 14, .b = 18, .a = 190};
        constexpr Color hudSecondaryColor = {
            .r = 202, .g = 214, .b = 205, .a = 255};
        constexpr Color hudModeColor = {.r = 166, .g = 210, .b = 139, .a = 255};
        constexpr Color hudMessageColor = {
            .r = 230, .g = 220, .b = 172, .a = 255};
        constexpr Rectangle hudBounds = {
            .x = 18.0F, .y = 16.0F, .width = 290.0F, .height = 104.0F};
        constexpr int hudLeft = 32;
        constexpr int hudTitleY = 28;
        constexpr int hudMapY = 56;
        constexpr int hudModeY = 78;
        constexpr int hudTeamsY = 100;
        constexpr int hudMessageX = 330;
        constexpr int hudTitleSize = 22;
        constexpr int hudTextSize = 16;
        constexpr std::array<std::string_view, resourceCount>
            resourceModelNames = {"food",     "linemate", "deraumere", "sibur",
                                  "mendiane", "phiras",   "thystame"};

        [[nodiscard]] float smoothStep(float value)
        {
            const float clamped = std::clamp(value, 0.0F, 1.0F);

            return clamped * clamped * (3.0F - (2.0F * clamped));
        }

        [[nodiscard]] Vector3 lerp(const Vector3 from, const Vector3 to,
                                   const float amount)
        {
            return {.x = from.x + ((to.x - from.x) * amount),
                    .y = from.y + ((to.y - from.y) * amount),
                    .z = from.z + ((to.z - from.z) * amount)};
        }

        [[nodiscard]] float lerpFloat(const float from, const float to,
                                      const float amount)
        {
            return from + ((to - from) * amount);
        }

        [[nodiscard]] std::array<float, 4> colorToShaderValue(const Color color)
        {
            constexpr float colorChannelScale = 255.0F;

            return {static_cast<float>(color.r) / colorChannelScale,
                    static_cast<float>(color.g) / colorChannelScale,
                    static_cast<float>(color.b) / colorChannelScale,
                    static_cast<float>(color.a) / colorChannelScale};
        }

        [[nodiscard]] Vector3 torusPoint(const float u, const float v,
                                         const float majorRadius,
                                         const float minorRadius)
        {
            const float ring = majorRadius + (minorRadius * std::cos(v));

            return {.x = ring * std::cos(u),
                    .y = minorRadius * std::sin(v),
                    .z = ring * std::sin(u)};
        }

        [[nodiscard]] Vector3 torusNormal(const float u, const float v)
        {
            return Vector3Normalize({.x = std::cos(v) * std::cos(u),
                                     .y = std::sin(v),
                                     .z = std::cos(v) * std::sin(u)});
        }

        [[nodiscard]] Vector3 morphedVertex(const Vector3 flat,
                                            const Vector3 torus,
                                            const float amount)
        {
            return lerp(flat, torus, smoothStep(amount));
        }

        [[nodiscard]] Vector3 morphedNormal(const Vector3 flat,
                                            const Vector3 torus,
                                            const float amount)
        {
            return Vector3Normalize(lerp(flat, torus, smoothStep(amount)));
        }

        struct TorusLayout {
            bool yIsMajorAxis = false;
            float majorRadius = 1.0F;
            float minorRadius = 1.0F;
        };

        struct TileSurface {
            Vector3 center{};
            Vector3 normal{};
            Vector3 right{};
            Vector3 forward{};
        };

        [[nodiscard]] TorusLayout buildTorusLayout(const int width,
                                                   const int height)
        {
            const int majorTiles = std::max(width, height);
            const int minorTiles = std::min(width, height);
            TorusLayout layout{};

            layout.yIsMajorAxis = height > width;
            layout.minorRadius =
                static_cast<float>(minorTiles) * tileWorldSize / fullTurn;
            layout.majorRadius =
                static_cast<float>(majorTiles) * tileWorldSize / fullTurn;
            layout.majorRadius = std::max(
                layout.majorRadius, layout.minorRadius + torusMinimumClearance);
            return layout;
        }

        [[nodiscard]] float getFlatWorldSpan(const int width, const int height)
        {
            return std::sqrt(
                static_cast<float>((width * width) + (height * height)));
        }

        [[nodiscard]] float getDonutWorldSpan(const int width, const int height)
        {
            const TorusLayout layout = buildTorusLayout(width, height);

            return (layout.majorRadius + layout.minorRadius) * 2.0F;
        }

        [[nodiscard]] std::array<float, 2>
        getTorusAngles(const TorusLayout &layout, const int width,
                       const int height, const float tileX, const float tileY)
        {
            if (layout.yIsMajorAxis) {
                return {tileY / static_cast<float>(height) * fullTurn,
                        tileX / static_cast<float>(width) * fullTurn};
            }
            return {tileX / static_cast<float>(width) * fullTurn,
                    tileY / static_cast<float>(height) * fullTurn};
        }

        [[nodiscard]] TileSurface getTileSurface(const int x, const int y,
                                                 const int width,
                                                 const int height,
                                                 const float morph)
        {
            const TorusLayout layout = buildTorusLayout(width, height);
            const auto angles = getTorusAngles(layout, width, height,
                                               static_cast<float>(x) + 0.5F,
                                               static_cast<float>(y) + 0.5F);
            const Vector3 flatCenter = {
                .x = (static_cast<float>(x) + 0.5F -
                      (static_cast<float>(width) / 2.0F)) *
                     tileWorldSize,
                .y = 0.02F,
                .z = (static_cast<float>(y) + 0.5F -
                      (static_cast<float>(height) / 2.0F)) *
                     tileWorldSize};
            const Vector3 torusCenter = torusPoint(
                angles[0], angles[1], layout.majorRadius, layout.minorRadius);
            const Vector3 torusNormalValue = torusNormal(angles[0], angles[1]);
            const Vector3 torusRight =
                Vector3Normalize({.x = -std::sin(angles[0]),
                                  .y = 0.0F,
                                  .z = std::cos(angles[0])});
            const Vector3 torusForward = Vector3Normalize(
                Vector3CrossProduct(torusNormalValue, torusRight));
            TileSurface surface{};

            surface.center = morphedVertex(flatCenter, torusCenter, morph);
            surface.normal =
                morphedNormal(flatWorldNormal, torusNormalValue, morph);
            surface.right =
                Vector3Normalize(lerp(Vector3{.x = 1.0F, .y = 0.0F, .z = 0.0F},
                                      torusRight, smoothStep(morph)));
            surface.forward =
                Vector3Normalize(lerp(Vector3{.x = 0.0F, .y = 0.0F, .z = 1.0F},
                                      torusForward, smoothStep(morph)));
            return surface;
        }

        [[nodiscard]] Vector3 offsetOnSurface(const TileSurface &surface,
                                              const float right,
                                              const float forward,
                                              const float height)
        {
            return Vector3Add(
                Vector3Add(surface.center, Vector3Scale(surface.right, right)),
                Vector3Add(Vector3Scale(surface.forward, forward),
                           Vector3Scale(surface.normal, height)));
        }

        [[nodiscard]] Vector3 rotationAxisForNormal(const Vector3 normal)
        {
            const Vector3 axis = Vector3CrossProduct(cameraUp, normal);

            if (Vector3Length(axis) < 0.001F) {
                return cameraUp;
            }
            return Vector3Normalize(axis);
        }

        [[nodiscard]] float rotationAngleForNormal(const Vector3 normal)
        {
            return Vector3Angle(cameraUp, normal) * RAD2DEG;
        }

        [[nodiscard]] Mesh buildSkyboxMesh()
        {
            const int vertexCount =
                (skyboxRingCount + 1) * (skyboxSliceCount + 1);
            constexpr int indexCount = skyboxRingCount * skyboxSliceCount * 6;
            Mesh mesh{};

            mesh.vertexCount = vertexCount;
            mesh.triangleCount = indexCount / 3;
            mesh.vertices = static_cast<float *>(MemAlloc(
                static_cast<unsigned int>(vertexCount * 3 * sizeof(float))));
            mesh.texcoords = static_cast<float *>(MemAlloc(
                static_cast<unsigned int>(vertexCount * 2 * sizeof(float))));
            mesh.normals = static_cast<float *>(MemAlloc(
                static_cast<unsigned int>(vertexCount * 3 * sizeof(float))));
            mesh.indices = static_cast<unsigned short *>(
                MemAlloc(static_cast<unsigned int>(indexCount *
                                                   sizeof(unsigned short))));

            for (int ring = 0; ring <= skyboxRingCount; ++ring) {
                const float v = static_cast<float>(ring) /
                                static_cast<float>(skyboxRingCount);
                const float phi = v * pi;
                const float sinPhi = std::sin(phi);

                for (int slice = 0; slice <= skyboxSliceCount; ++slice) {
                    const float u = static_cast<float>(slice) /
                                    static_cast<float>(skyboxSliceCount);
                    const float theta = u * fullTurn;
                    const int vertexIndex =
                        (ring * (skyboxSliceCount + 1)) + slice;
                    const int vertexOffset = vertexIndex * 3;
                    const int textureOffset = vertexIndex * 2;
                    const Vector3 position = {.x = sinPhi * std::cos(theta),
                                              .y = std::cos(phi),
                                              .z = sinPhi * std::sin(theta)};

                    mesh.vertices[vertexOffset] = position.x;
                    mesh.vertices[vertexOffset + 1] = position.y;
                    mesh.vertices[vertexOffset + 2] = position.z;
                    mesh.normals[vertexOffset] = -position.x;
                    mesh.normals[vertexOffset + 1] = -position.y;
                    mesh.normals[vertexOffset + 2] = -position.z;
                    mesh.texcoords[textureOffset] = 1.0F - u;
                    mesh.texcoords[textureOffset + 1] = v;
                }
            }

            int indexOffset = 0;
            for (int ring = 0; ring < skyboxRingCount; ++ring) {
                for (int slice = 0; slice < skyboxSliceCount; ++slice) {
                    const auto topLeft = static_cast<unsigned short>(
                        (ring * (skyboxSliceCount + 1)) + slice);
                    const auto topRight =
                        static_cast<unsigned short>(topLeft + 1);
                    const auto bottomLeft = static_cast<unsigned short>(
                        ((ring + 1) * (skyboxSliceCount + 1)) + slice);
                    const auto bottomRight =
                        static_cast<unsigned short>(bottomLeft + 1);

                    mesh.indices[indexOffset++] = topLeft;
                    mesh.indices[indexOffset++] = bottomRight;
                    mesh.indices[indexOffset++] = bottomLeft;
                    mesh.indices[indexOffset++] = topLeft;
                    mesh.indices[indexOffset++] = topRight;
                    mesh.indices[indexOffset++] = bottomRight;
                }
            }
            UploadMesh(&mesh, false);
            return mesh;
        }

        void beginQuad(const Color tint)
        {
            rlBegin(RL_QUADS);
            rlColor4ub(tint.r, tint.g, tint.b, tint.a);
        }

        void emitTexturedVertex(const Vector3 &vertex, const Vector3 &normal,
                                const Vector2 textureCoord)
        {
            rlNormal3f(normal.x, normal.y, normal.z);
            rlTexCoord2f(textureCoord.x, textureCoord.y);
            rlVertex3f(vertex.x, vertex.y, vertex.z);
        }

        void drawTexturedFace(const Texture2D &texture,
                              const std::array<Vector3, 4> &vertices,
                              const std::array<Vector3, 4> &normals,
                              const Color tint, const bool reversed)
        {
            constexpr std::array textureCoords = {
                Vector2{.x = 0.0F, .y = 1.0F},
                Vector2{.x = 1.0F, .y = 1.0F},
                Vector2{.x = 1.0F, .y = 0.0F},
                Vector2{.x = 0.0F, .y = 0.0F},
            };
            constexpr std::array<std::size_t, 4> normalOrder = {0, 1, 2, 3};
            constexpr std::array<std::size_t, 4> reversedOrder = {0, 3, 2, 1};
            const auto &drawOrder = reversed ? reversedOrder : normalOrder;

            rlSetTexture(texture.id);
            beginQuad(tint);
            for (std::size_t index : drawOrder) {
                emitTexturedVertex(vertices[index], normals[index],
                                   textureCoords[index]);
            }
            rlEnd();
            rlSetTexture(0);
        }

        [[nodiscard]] std::filesystem::path assetsPath()
        {
            return std::filesystem::path(ZAPPY_ASSETS_DIR);
        }
    } // namespace

    WorldRenderer::WorldRenderer()
        : _window(windowWidth, windowHeight, "Zappy GUI",
                  FLAG_WINDOW_RESIZABLE),
          _camera(initialCameraPosition, worldCenter, cameraUp, cameraFovy,
                  CAMERA_PERSPECTIVE),
          _randomGenerator(std::random_device{}())
    {
        SetTraceLogLevel(LOG_WARNING);
        SetTargetFPS(targetFrameRate);
        rlEnableBackfaceCulling();
        _loadWorldShader();
        _loadSkybox();
        _loadGrassTextures();
        _loadResourceModels();
    }

    bool WorldRenderer::shouldClose() const
    {
        return _window.ShouldClose();
    }

    void WorldRenderer::render(const GameState &state)
    {
        const int width = state.width > 0 ? state.width : fallbackMapWidth;
        const int height = state.height > 0 ? state.height : fallbackMapHeight;
        const float deltaTime = GetFrameTime();
        const float morph = smoothStep(_donutFactor);
        const float worldSpan =
            lerpFloat(getFlatWorldSpan(width, height),
                      getDonutWorldSpan(width, height), morph);

        _refreshTileTextures(width, height);
        _updateTransition(deltaTime);
        _updateCamera(width, height, deltaTime);
        _updateWorldShader();

        BeginDrawing();
        ClearBackground(backgroundColor);
        _camera.BeginMode();
        _drawSkybox(worldSpan);
        _worldShader.BeginMode();
        _drawWorld(state, width, height);
        _worldShader.EndMode();
        _camera.EndMode();
        _drawHud(state, width, height);
        EndDrawing();
    }

    void WorldRenderer::_loadWorldShader()
    {
        const std::filesystem::path shaderRoot = assetsPath() / "shaders";
        const std::filesystem::path vertexPath =
            shaderRoot / "world_lighting.vs";
        const std::filesystem::path fragmentPath =
            shaderRoot / "world_lighting.fs";

        _worldShader =
            raylib::Shader(vertexPath.string(), fragmentPath.string());
    }

    void WorldRenderer::_loadSkybox()
    {
        const std::filesystem::path skyboxTexturePath =
            assetsPath() / "textures" / "skybox.jpeg";

        _skyboxTexture = raylib::Texture2D(skyboxTexturePath.string());
        SetTextureFilter(_skyboxTexture, TEXTURE_FILTER_BILINEAR);
        SetTextureWrap(_skyboxTexture, TEXTURE_WRAP_REPEAT);
        _skyboxSphere.emplace(buildSkyboxMesh());
        SetMaterialTexture(&_skyboxSphere->materials[0], MATERIAL_MAP_DIFFUSE,
                           _skyboxTexture);
    }

    void WorldRenderer::_updateWorldShader()
    {
        const Vector3 normalizedSunDirection = Vector3Normalize(sunDirection);
        const auto sun = colorToShaderValue(sunColor);
        const auto ambient = colorToShaderValue(ambientLightColor);
        constexpr std::array diffuse = {1.0F, 1.0F, 1.0F, 1.0F};

        _worldShader.SetValue(_worldShader.GetLocation("lightDirection"),
                              &normalizedSunDirection, SHADER_UNIFORM_VEC3);
        _worldShader.SetValue(_worldShader.GetLocation("lightColor"),
                              sun.data(), SHADER_UNIFORM_VEC4);
        _worldShader.SetValue(_worldShader.GetLocation("ambientColor"),
                              ambient.data(), SHADER_UNIFORM_VEC4);
        _worldShader.SetValue(_worldShader.GetLocation("viewPosition"),
                              &_camera.position, SHADER_UNIFORM_VEC3);
        _worldShader.SetValue(_worldShader.GetLocation("rimStrength"),
                              &rimLightStrength, SHADER_UNIFORM_FLOAT);
        _worldShader.SetValue(_worldShader.GetLocation("colDiffuse"),
                              diffuse.data(), SHADER_UNIFORM_VEC4);
    }

    void WorldRenderer::_loadGrassTextures()
    {
        const std::filesystem::path textureRoot = assetsPath() / "textures";

        for (int index = firstGrassTextureIndex; index <= lastGrassTextureIndex;
             ++index) {
            const std::filesystem::path texturePath =
                textureRoot / ("grass" + std::to_string(index) + ".png");

            if (!std::filesystem::exists(texturePath)) {
                continue;
            }
            _grassTextures.emplace_back(texturePath.string());
            SetTextureFilter(_grassTextures.back(), TEXTURE_FILTER_POINT);
            SetTextureWrap(_grassTextures.back(), TEXTURE_WRAP_CLAMP);
        }
        if (_grassTextures.empty()) {
            throw std::runtime_error("No grass texture found in " +
                                     textureRoot.string());
        }
    }

    void WorldRenderer::_loadResourceModels()
    {
        const std::filesystem::path resourceRoot =
            assetsPath() / "objects" / "resources";

        for (std::size_t index = 0; index < resourceModelNames.size();
             ++index) {
            const std::filesystem::path modelPath =
                resourceRoot /
                (std::string(resourceModelNames.at(index)) + ".gltf");

            _resourceModels.at(index).emplace(modelPath.string());
            for (int materialIndex = 0;
                 materialIndex < _resourceModels.at(index)->materialCount;
                 ++materialIndex) {
                _resourceModels.at(index)->materials[materialIndex].shader =
                    _worldShader;
            }
        }
    }

    void WorldRenderer::_refreshTileTextures(const int width, const int height)
    {
        if (_knownWidth == width && _knownHeight == height) {
            return;
        }

        _knownWidth = width;
        _knownHeight = height;
        _tileTextureIndices.clear();
        _tileTextureIndices.resize(static_cast<std::size_t>(width) * height);

        std::uniform_int_distribution<std::size_t> distribution(
            0, _grassTextures.size() - 1);

        for (std::size_t &textureIndex : _tileTextureIndices) {
            textureIndex = distribution(_randomGenerator);
        }
    }

    void WorldRenderer::_updateCamera(const int width, const int height,
                                      const float deltaTime)
    {
        const float morph = smoothStep(_donutFactor);
        const float flatSpan = getFlatWorldSpan(width, height);
        const float donutSpan = getDonutWorldSpan(width, height);
        const float worldSpan = lerpFloat(flatSpan, donutSpan, morph);
        const float minDistance =
            std::max(minCameraDistance,
                     lerpFloat(worldSpan * flatMinDistanceFactor,
                               worldSpan * donutMinDistanceFactor, morph));
        const float maxDistance =
            std::max(minMaxCameraDistance, worldSpan * maxDistanceFactor);
        const float keyboardSpeed = keyboardOrbitSpeed * deltaTime;
        const float zoomStep = worldSpan * zoomStepFactor;

        if (_orbitDistance <= 0.0F) {
            _orbitDistance = worldSpan * initialDistanceFactor;
        }
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            const Vector2 delta = GetMouseDelta();

            _orbitYaw -= delta.x * mouseOrbitSensitivity;
            _orbitPitch += delta.y * mouseOrbitSensitivity;
        }
        if (IsKeyDown(KEY_LEFT)) {
            _orbitYaw += keyboardSpeed;
        }
        if (IsKeyDown(KEY_RIGHT)) {
            _orbitYaw -= keyboardSpeed;
        }
        if (IsKeyDown(KEY_UP)) {
            _orbitPitch += keyboardSpeed;
        }
        if (IsKeyDown(KEY_DOWN)) {
            _orbitPitch -= keyboardSpeed;
        }
        _orbitDistance -= GetMouseWheelMove() * zoomStep;
        _orbitPitch = std::clamp(_orbitPitch, minOrbitPitch, maxOrbitPitch);
        _orbitDistance = std::clamp(_orbitDistance, minDistance, maxDistance);

        _camera.target = {0.0F, morph * cameraTargetYOffset, 0.0F};
        _camera.position = {
            _camera.target.x +
                _orbitDistance * std::cos(_orbitPitch) * std::sin(_orbitYaw),
            _camera.target.y + _orbitDistance * std::sin(_orbitPitch),
            _camera.target.z +
                _orbitDistance * std::cos(_orbitPitch) * std::cos(_orbitYaw),
        };
        _camera.fovy = cameraFovy;
    }

    void WorldRenderer::_updateTransition(const float deltaTime)
    {
        if (IsKeyPressed(KEY_T)) {
            _donutMode = !_donutMode;
        }

        const float target = _donutMode ? 1.0F : 0.0F;
        const float step = transitionSpeed * deltaTime;

        if (_donutFactor < target) {
            _donutFactor = std::min(_donutFactor + step, target);
        } else if (_donutFactor > target) {
            _donutFactor = std::max(_donutFactor - step, target);
        }
    }

    void WorldRenderer::_drawWorld(const GameState &state, const int width,
                                   const int height) const
    {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const std::size_t tileIndex =
                    static_cast<std::size_t>(y * width + x);
                const std::size_t textureIndex =
                    _tileTextureIndices.at(tileIndex);

                _drawTile(x, y, width, height, _grassTextures.at(textureIndex));
            }
        }
        _drawResources(state, width, height);
    }

    void WorldRenderer::_drawResources(const GameState &state, const int width,
                                       const int height) const
    {
        const float morph = smoothStep(_donutFactor);

        if (state.tiles.empty()) {
            return;
        }
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const std::size_t tileIndex =
                    static_cast<std::size_t>(y * width + x);

                if (tileIndex >= state.tiles.size()) {
                    continue;
                }
                const TileSurface surface =
                    getTileSurface(x, y, width, height, morph);
                const Tile &tile = state.tiles.at(tileIndex);
                int visibleResourceCount = 0;

                for (int quantity : tile.resources) {
                    if (quantity > 0) {
                        ++visibleResourceCount;
                    }
                }
                if (visibleResourceCount == 0) {
                    continue;
                }
                int visibleIndex = 0;
                for (std::size_t resourceIndex = 0;
                     resourceIndex < tile.resources.size(); ++resourceIndex) {
                    const int quantity = tile.resources.at(resourceIndex);

                    if (quantity <= 0 ||
                        !_resourceModels.at(resourceIndex).has_value()) {
                        continue;
                    }
                    const float angle =
                        (visibleResourceCount == 1)
                            ? 0.0F
                            : (static_cast<float>(visibleIndex) /
                               static_cast<float>(visibleResourceCount)) *
                                  fullTurn;
                    const float radialDistance =
                        (visibleResourceCount == 1) ? 0.0F : resourceRingRadius;
                    const int visibleStack =
                        std::min(quantity, maxVisibleStackPerResource);

                    for (int stackIndex = 0; stackIndex < visibleStack;
                         ++stackIndex) {
                        const Vector3 position = offsetOnSurface(
                            surface, std::cos(angle) * radialDistance,
                            std::sin(angle) * radialDistance,
                            resourceStackHeight *
                                static_cast<float>(stackIndex));

                        _resourceModels.at(resourceIndex)
                            ->Draw(position,
                                   rotationAxisForNormal(surface.normal),
                                   rotationAngleForNormal(surface.normal),
                                   Vector3{.x = resourceBaseScale,
                                           .y = resourceBaseScale,
                                           .z = resourceBaseScale},
                                   WHITE);
                    }
                    ++visibleIndex;
                }
            }
        }
    }

    void WorldRenderer::_drawSkybox(const float worldSpan) const
    {
        const float scale =
            std::max(minSkyboxScale, worldSpan * skyboxScaleFactor);
        const Vector3 center = _camera.position;

        if (!_skyboxSphere.has_value()) {
            return;
        }
        rlDisableBackfaceCulling();
        rlDisableDepthTest();
        rlDisableDepthMask();
        _skyboxSphere->Draw(center, cameraUp, skyboxRotationDegrees,
                            Vector3{.x = scale, .y = scale, .z = scale}, WHITE);
        rlEnableDepthMask();
        rlEnableDepthTest();
        rlEnableBackfaceCulling();
    }

    void WorldRenderer::_drawTile(const int x, const int y, int width,
                                  int height,
                                  const raylib::Texture2D &texture) const
    {
        const float x0 =
            ((static_cast<float>(x) - (static_cast<float>(width) / 2.0F)) *
             tileWorldSize) +
            tileGap;
        const float x1 = x0 + tileWorldSize - (tileGap * 2.0F);
        const float z0 =
            ((static_cast<float>(y) - (static_cast<float>(height) / 2.0F)) *
             tileWorldSize) +
            tileGap;
        const float z1 = z0 + tileWorldSize - (tileGap * 2.0F);
        const std::array<Vector3, 4> flatTop = {
            Vector3{.x = x0, .y = 0.0F, .z = z1},
            Vector3{.x = x1, .y = 0.0F, .z = z1},
            Vector3{.x = x1, .y = 0.0F, .z = z0},
            Vector3{.x = x0, .y = 0.0F, .z = z0},
        };
        const TorusLayout layout = buildTorusLayout(width, height);
        const auto angleFor = [width, height, &layout](const float tileX,
                                                       const float tileY) {
            if (layout.yIsMajorAxis) {
                return std::array{tileY / static_cast<float>(height) * fullTurn,
                                  tileX / static_cast<float>(width) * fullTurn};
            }
            return std::array{tileX / static_cast<float>(width) * fullTurn,
                              tileY / static_cast<float>(height) * fullTurn};
        };
        const std::array angles = {
            angleFor(static_cast<float>(x) + tileGap,
                     static_cast<float>(y + 1) - tileGap),
            angleFor(static_cast<float>(x + 1) - tileGap,
                     static_cast<float>(y + 1) - tileGap),
            angleFor(static_cast<float>(x + 1) - tileGap,
                     static_cast<float>(y) + tileGap),
            angleFor(static_cast<float>(x) + tileGap,
                     static_cast<float>(y) + tileGap),
        };
        const std::array<Vector3, 4> torusTop = {
            torusPoint(angles[0][0], angles[0][1], layout.majorRadius,
                       layout.minorRadius),
            torusPoint(angles[1][0], angles[1][1], layout.majorRadius,
                       layout.minorRadius),
            torusPoint(angles[2][0], angles[2][1], layout.majorRadius,
                       layout.minorRadius),
            torusPoint(angles[3][0], angles[3][1], layout.majorRadius,
                       layout.minorRadius),
        };
        const std::array<Vector3, 4> torusNormals = {
            torusNormal(angles[0][0], angles[0][1]),
            torusNormal(angles[1][0], angles[1][1]),
            torusNormal(angles[2][0], angles[2][1]),
            torusNormal(angles[3][0], angles[3][1]),
        };
        std::array<Vector3, 4> top{};
        std::array<Vector3, 4> normals{};

        for (std::size_t index = 0; index < top.size(); ++index) {
            top[index] =
                morphedVertex(flatTop[index], torusTop[index], _donutFactor);
            normals[index] = morphedNormal(flatWorldNormal, torusNormals[index],
                                           _donutFactor);
        }

        drawTexturedFace(texture, top, normals, WHITE,
                         _donutFactor > torusWindingThreshold);
    }

    void WorldRenderer::_drawHud(const GameState &state, const int width,
                                 const int height) const
    {
        const char *mode = _donutMode ? "Donut" : "Flat";
        constexpr std::string title = "Zappy GUI";
        const std::string mapText =
            "Map " + std::to_string(width) + "x" + std::to_string(height);
        const std::string modeText = std::string("Mode ") + mode;
        const std::string teamsText =
            "Teams " + std::to_string(state.teams.size()) + "  Players " +
            std::to_string(state.players.size());

        DrawRectangleRec(hudBounds, hudBackgroundColor);
        DrawText(title.c_str(), hudLeft, hudTitleY, hudTitleSize, RAYWHITE);
        DrawText(mapText.c_str(), hudLeft, hudMapY, hudTextSize,
                 hudSecondaryColor);
        DrawText(modeText.c_str(), hudLeft, hudModeY, hudTextSize,
                 hudModeColor);
        DrawText(teamsText.c_str(), hudLeft, hudTeamsY, hudTextSize,
                 hudSecondaryColor);

        if (!state.lastServerMessage.empty()) {
            DrawText(state.lastServerMessage.c_str(), hudMessageX, hudTitleY,
                     hudTextSize, hudMessageColor);
        }
    }
} // namespace gui
