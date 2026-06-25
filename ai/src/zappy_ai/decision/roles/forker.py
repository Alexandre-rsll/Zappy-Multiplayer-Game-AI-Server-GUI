from __future__ import annotations

from zappy_ai.config.roles_config import ForkerConfig
from zappy_ai.decision import actions
from zappy_ai.decision.behaviour_tree import Node


def is_triggered(bot, config: ForkerConfig) -> bool:
    return bot.free_slots < config.target_free_slots


def build_tree(_config: ForkerConfig) -> Node:
    return actions.fork
