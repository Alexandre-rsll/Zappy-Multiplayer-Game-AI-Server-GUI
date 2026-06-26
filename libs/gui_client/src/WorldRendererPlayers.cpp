/*
** EPITECH PROJECT, 2026
** zappy
** File description:
** WorldRenderer
*/

#include "WorldRendererInternals.hpp"

namespace gui {

    void WorldRenderer::_drawPlayers(const GameState &state, const int width,
                                     const int height, const float deltaTime)
    {
        const float morph = smoothStep(_donutFactor);
        static int debugFrameCounter = 0;

        if (!_playerModel.has_value() || width <= 0 || height <= 0) {
            static bool loggedMissingPlayerModel = false;

            if (!loggedMissingPlayerModel) {
                std::cerr << "[GUI DEBUG] skip player draw: model="
                          << (_playerModel.has_value() ? "loaded" : "missing")
                          << " map=" << width << 'x' << height << '\n';
                loggedMissingPlayerModel = true;
            }
            return;
        }
        ++debugFrameCounter;
        const bool shouldLogPlayers =
            !state.players.empty() &&
            (debugFrameCounter % playerDrawDebugFrameInterval) == 0;

        if (shouldLogPlayers) {
            std::cerr << "[GUI DEBUG] drawing " << state.players.size()
                      << " player(s), map=" << width << 'x' << height
                      << ", donutFactor=" << _donutFactor << '\n';
        }
        for (auto iterator = _playerStates.begin();
             iterator != _playerStates.end();) {
            if (!state.players.contains(iterator->first)) {
                iterator = _playerStates.erase(iterator);
            } else {
                ++iterator;
            }
        }
        for (const auto &[id, player] : state.players) {
            const int x = wrapCoordinate(player.x, width);
            const int y = wrapCoordinate(player.y, height);
            const float targetYaw = playerYawForOrientation(player.orientation);
            auto [stateIterator, inserted] =
                _playerStates.emplace(id, PlayerRenderState{});
            PlayerRenderState &renderState = stateIterator->second;

            if (inserted) {
                renderState.yaw = targetYaw;
                renderState.visualX = static_cast<float>(x);
                renderState.visualY = static_cast<float>(y);
                renderState.startX = renderState.visualX;
                renderState.startY = renderState.visualY;
                renderState.targetX = renderState.visualX;
                renderState.targetY = renderState.visualY;
                renderState.targetTileX = x;
                renderState.targetTileY = y;
                renderState.level = player.level;
            } else {
                if (renderState.level != player.level) {
                    renderState.level = player.level;
                    renderState.turnAnimationTime = playerTurnAnimationDuration;
                }
                renderState.yaw = smoothAngleTowards(renderState.yaw,
                                                     targetYaw, deltaTime);
            }
            if (renderState.targetTileX != x || renderState.targetTileY != y) {
                const bool useWrappedMovement = morph > 0.5F;

                renderState.startX = renderState.visualX;
                renderState.startY = renderState.visualY;
                renderState.targetX =
                    useWrappedMovement
                        ? closestWrappedCoordinate(renderState.visualX, x,
                                                   width)
                        : static_cast<float>(x);
                renderState.targetY =
                    useWrappedMovement
                        ? closestWrappedCoordinate(renderState.visualY, y,
                                                   height)
                        : static_cast<float>(y);
                renderState.moveElapsed = 0.0F;
                renderState.targetTileX = x;
                renderState.targetTileY = y;
                renderState.moving = true;
            }
            if (renderState.moving) {
                renderState.moveElapsed =
                    std::min(renderState.moveElapsed + deltaTime,
                             playerMoveDuration);
                const float moveAmount =
                    smoothStep(renderState.moveElapsed / playerMoveDuration);

                renderState.visualX =
                    lerpFloat(renderState.startX, renderState.targetX,
                              moveAmount);
                renderState.visualY =
                    lerpFloat(renderState.startY, renderState.targetY,
                              moveAmount);
                if (renderState.moveElapsed >= playerMoveDuration) {
                    renderState.visualX =
                        static_cast<float>(renderState.targetTileX);
                    renderState.visualY =
                        static_cast<float>(renderState.targetTileY);
                    renderState.moving = false;
                }
            }
            renderState.turnAnimationTime =
                std::max(0.0F, renderState.turnAnimationTime - deltaTime);
            const bool isTurning =
                renderState.turnAnimationTime > 0.0F ||
                std::abs(shortestAngleDelta(renderState.yaw, targetYaw)) >
                    playerTurnAnimationThreshold;
            const PlayerAnimation nextAnimation =
                renderState.moving ? PlayerAnimation::Jump
                                   : (isTurning ? PlayerAnimation::Turn
                                                : PlayerAnimation::Idle);

            if (renderState.animation != nextAnimation) {
                renderState.animation = nextAnimation;
                renderState.animationFrame = 0.0F;
            } else {
                renderState.animationFrame +=
                    deltaTime * playerAnimationFrameRate;
            }
            const TileSurface surface = getTileSurfaceAt(
                renderState.visualX, renderState.visualY, width, height,
                morph);
            const Vector3 position =
                offsetOnSurface(surface, 0.0F, 0.0F, playerSurfaceOffset);

            if (shouldLogPlayers) {
                std::cerr << "[GUI DEBUG] draw player #" << id << " tile=("
                          << player.x << ',' << player.y << ") wrapped=(" << x
                          << ',' << y << ") world=(" << position.x << ','
                          << position.y << ',' << position.z
                          << ") visualTile=(" << renderState.visualX << ','
                          << renderState.visualY
                          << ") orientation=" << player.orientation
                          << " yaw=" << renderState.yaw
                          << " targetYaw=" << targetYaw
                          << " moving=" << renderState.moving
                          << " animation="
                          << static_cast<int>(renderState.animation)
                          << " level=" << player.level << '\n';
            }
            int animationIndex = _playerIdleAnimationIndex;

            switch (renderState.animation) {
                case PlayerAnimation::Jump:
                    animationIndex = _playerJumpAnimationIndex >= 0
                                         ? _playerJumpAnimationIndex
                                         : _playerIdleAnimationIndex;
                    break;
                case PlayerAnimation::Turn:
                    animationIndex = _playerTurnAnimationIndex >= 0
                                         ? _playerTurnAnimationIndex
                                         : _playerIdleAnimationIndex;
                    break;
                case PlayerAnimation::Idle:
                default:
                    break;
            }
            if (_playerAnimations != nullptr && animationIndex >= 0) {
                const ModelAnimation &animation =
                    _playerAnimations[animationIndex];
                const int frame =
                    static_cast<int>(renderState.animationFrame) %
                    std::max(animation.frameCount, 1);

                UpdateModelAnimation(*_playerModel, animation, frame);
            }
            drawModelWithTransform(
                *_playerModel,
                buildPlayerTransform(surface, position,
                                     renderState.yaw +
                                         playerModelYawOffset +
                                         (playerTorusYawOffset * morph)));
        }
    }

} // namespace gui
