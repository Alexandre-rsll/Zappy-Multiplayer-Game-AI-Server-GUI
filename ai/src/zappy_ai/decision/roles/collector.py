from __future__ import annotations

from zappy_ai.config.roles_config import CollectorConfig
from zappy_ai.decision import actions
from zappy_ai.decision.behaviour_tree import Node, Status, condition, selector, sequence
from zappy_ai.decision.navigation import navigate_towards, navigate_towards_position
from zappy_ai.protocol.constants import ELEVATION_REQUIREMENTS

_TRACKED_RESOURCES = (
    "linemate",
    "deraumere",
    "sibur",
    "mendiane",
    "phiras",
    "thystame",
)


def tile_count(bot, token: str) -> int:
    if bot.last_look is None:
        return 0
    return bot.last_look[0].objects.count(token)


def stones_ready(bot) -> bool:
    requirement = ELEVATION_REQUIREMENTS.get(bot.level)
    if requirement is None or bot.last_look is None:
        return False
    return all(
        tile_count(bot, resource) >= getattr(requirement, resource)
        for resource in _TRACKED_RESOURCES
    )


def missing_resource(bot) -> str | None:
    requirement = ELEVATION_REQUIREMENTS.get(bot.level)
    if requirement is None:
        return None
    for resource in _TRACKED_RESOURCES:
        if bot.inventory.count(resource) < getattr(requirement, resource):
            return resource
    return None


def _has_target_here(bot) -> bool:
    target = missing_resource(bot)
    return (
        target is not None
        and bot.last_look is not None
        and target in bot.last_look[0].objects
    )


def _take_target(bot):
    return actions.take(missing_resource(bot))(bot)


def _seek_target(bot):
    target = missing_resource(bot)
    return navigate_towards(bot, lambda tile: target in tile.objects)


def _resource_to_deposit(bot) -> str | None:
    requirement = ELEVATION_REQUIREMENTS.get(bot.level)
    if requirement is None or bot.last_look is None:
        return None
    for resource in _TRACKED_RESOURCES:
        needed = getattr(requirement, resource)
        if (
            needed > 0
            and tile_count(bot, resource) < needed
            and bot.inventory.count(resource) > 0
        ):
            return resource
    return None


def _enter_or_continue_depositing(bot) -> bool:
    if bot.depositing:
        if bot.mental_map.position() == bot.deposit_position:
            return True
        bot.depositing = False
    if missing_resource(bot) is None:
        bot.depositing = True
        bot.deposit_position = bot.mental_map.position()
        return True
    return False


def _deposit_step(bot):
    resource = _resource_to_deposit(bot)
    if resource is not None:
        return actions.set_down(resource)(bot)
    return actions.look(bot)


def _has_fresh_recruit_call(bot, config: CollectorConfig) -> bool:
    target = bot.team_knowledge.fresh_recruit_target(
        bot.level, bot.tick_count, config.recruit_call_max_age_ticks
    )
    return target is not None


def _respond_to_recruit_call(bot, config: CollectorConfig):
    target = bot.team_knowledge.fresh_recruit_target(
        bot.level, bot.tick_count, config.recruit_call_max_age_ticks
    )
    status = navigate_towards_position(bot, target)
    if status is Status.FAILURE:
        bot.team_knowledge.consume_recruit_call()
    return status


def build_tree(config: CollectorConfig) -> Node:
    return selector(
        sequence(condition(_enter_or_continue_depositing), _deposit_step),
        sequence(condition(_has_target_here), _take_target),
        sequence(
            condition(lambda bot: _has_fresh_recruit_call(bot, config)),
            lambda bot: _respond_to_recruit_call(bot, config),
        ),
        _seek_target,
    )
