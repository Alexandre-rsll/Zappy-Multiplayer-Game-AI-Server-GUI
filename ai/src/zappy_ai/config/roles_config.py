from __future__ import annotations

from dataclasses import dataclass


@dataclass(frozen=True)
class SurvivorConfig:
    critical_threshold: int = 300


@dataclass(frozen=True)
class ForkerConfig:
    target_free_slots: int = 1


@dataclass(frozen=True)
class LeaderConfig:
    patience_ticks: int = 20
    broadcast_interval_ticks: int = 3
    cooldown_ticks: int = 15


@dataclass(frozen=True)
class CollectorConfig:
    recruit_call_max_age_ticks: int = 5


@dataclass(frozen=True)
class RolesConfig:
    survivor: SurvivorConfig = SurvivorConfig()
    forker: ForkerConfig = ForkerConfig()
    leader: LeaderConfig = LeaderConfig()
    collector: CollectorConfig = CollectorConfig()
