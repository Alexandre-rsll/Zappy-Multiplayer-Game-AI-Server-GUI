from __future__ import annotations

from typing import Callable

from zappy_ai.decision import actions
from zappy_ai.decision.behaviour_tree import Status
from zappy_ai.world.vision import Tile

Predicate = Callable[[Tile], bool]


def nearest_tile(tiles: list[Tile], predicate: Predicate) -> Tile | None:
    matches = [tile for tile in tiles if predicate(tile)]
    if not matches:
        return None
    return min(matches, key=lambda tile: (tile.forward, abs(tile.lateral)))


def _step_towards(bot, forward: int, lateral: int) -> Status:
    if forward == 0 and lateral == 0:
        return Status.FAILURE
    if abs(lateral) < forward:
        return actions.move_forward(bot)
    bot.nav_force_forward = True
    if lateral < 0:
        return actions.turn_left(bot)
    return actions.turn_right(bot)


def navigate_towards(bot, predicate: Predicate) -> Status:
    if bot.nav_force_forward:
        bot.nav_force_forward = False
        return actions.move_forward(bot)

    if bot.last_look is None:
        return actions.look(bot)

    target = nearest_tile(bot.last_look, predicate)
    bot.last_look = None
    if target is None:
        return actions.move_forward(bot)
    return _step_towards(bot, target.forward, target.lateral)


def navigate_towards_position(bot, target: tuple[int, int]) -> Status:
    if bot.nav_force_forward:
        bot.nav_force_forward = False
        return actions.move_forward(bot)

    forward, lateral = bot.mental_map.heading_to(target)
    return _step_towards(bot, forward, lateral)
