from __future__ import annotations

from dataclasses import dataclass

_DIRECTIONS = {
    1: (1, 0),
    2: (1, -1),
    3: (0, -1),
    4: (-1, -1),
    5: (-1, 0),
    6: (-1, 1),
    7: (0, 1),
    8: (1, 1),
}


@dataclass
class _Heard:
    level: int
    target: tuple[int, int]
    heard_at_tick: int


class TeamKnowledge:
    def __init__(self) -> None:
        self._recruit_call: _Heard | None = None

    def note_recruit_call(self, bot, level: int, direction: int) -> None:
        if direction == 0:
            return
        assumed_distance = min(bot.mental_map.width, bot.mental_map.height) // 2
        forward, lateral = _DIRECTIONS[direction]
        dx, dy = bot.mental_map.absolute_offset(
            forward * assumed_distance, lateral * assumed_distance
        )
        target = (
            (bot.mental_map.x + dx) % bot.mental_map.width,
            (bot.mental_map.y + dy) % bot.mental_map.height,
        )
        self._recruit_call = _Heard(
            level=level, target=target, heard_at_tick=bot.tick_count
        )

    def fresh_recruit_target(
        self, level: int, current_tick: int, max_age_ticks: int
    ) -> tuple[int, int] | None:
        call = self._recruit_call
        if call is None or call.level != level:
            return None
        if current_tick - call.heard_at_tick > max_age_ticks:
            return None
        return call.target

    def consume_recruit_call(self) -> None:
        self._recruit_call = None
