from __future__ import annotations

from zappy_ai.config.roles_config import RolesConfig
from zappy_ai.decision.behaviour_tree import Node
from zappy_ai.decision.roles import collector, forker, leader, survivor

_TREES: dict[str, Node] = {}


def compute_role_name(bot, config: RolesConfig) -> str:
    if survivor.is_triggered(bot, config.survivor):
        return "SURVIVOR"
    if forker.is_triggered(bot, config.forker):
        return "FORKER"
    if leader.is_triggered(bot, config.leader):
        return "LEADER"
    return "COLLECTOR"


def get_tree(role_name: str, config: RolesConfig) -> Node:
    if role_name not in _TREES:
        if role_name == "SURVIVOR":
            _TREES[role_name] = survivor.build_tree(config.survivor)
        elif role_name == "FORKER":
            _TREES[role_name] = forker.build_tree(config.forker)
        elif role_name == "LEADER":
            _TREES[role_name] = leader.build_tree(config.leader)
        else:
            _TREES[role_name] = collector.build_tree(config.collector)
    return _TREES[role_name]
