from __future__ import annotations

from dataclasses import dataclass

_RECRUIT_PREFIX = "INCANT"


@dataclass(frozen=True)
class RecruitCall:
    level: int


def encode_recruit(level: int) -> str:
    return f"{_RECRUIT_PREFIX}:{level}"


def decode(text: str) -> RecruitCall | None:
    prefix, _, payload = text.partition(":")
    if prefix != _RECRUIT_PREFIX:
        return None
    try:
        return RecruitCall(level=int(payload))
    except ValueError:
        return None
