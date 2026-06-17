# Multiplayer Networking Foundation (Increment 01)

## Netcode Model

- **Authoritative Server:** all damage, economy, and round state are server-owned.
- **Predicted Client Fire:** client can display immediate local feedback while server validates hits.
- **Lag Compensation:** server keeps short historical snapshots and rewinds to nearest shot timestamp.
- **Replication Strategy:** compact replicated state in `GameState`, `PlayerState`, and character stance.

## Runtime Flow

1. Client sends weapon fire request with origin/direction/timestamp.
2. Server reconstructs shot trace and validates against lag-comp rewind window.
3. If valid hit, server applies health changes and replicated kill consequences.
4. Server replicates updated round/economy/player-state to all clients.

## Match Structure

- 5v5 attack/defense
- Buy, action, and post-round phases
- Halftime side swap at configured round boundary
- Overtime side swap blocks

## Matchmaking Architecture (Service-Level)

- Queue services maintain **ranked** and **unranked** pools per region/input/mode.
- Matchmaker produces signed match tickets with:
  - match id
  - lobby roster
  - server endpoint
  - anti-cheat seed
- Client validates ticket then joins dedicated server.

## Spectator + Replay

- Dedicated server records replay stream per match id.
- Spectator role uses read-only replicated channels.
- Replay index persisted in backend for moderation and player history.

## Anti-Cheat Foundation

- Server RPC validation envelope on all gameplay-relevant requests.
- Rate-limit and payload shape checks for combat/movement RPCs.
- Replay-export workflow for automated and manual review.
- Telemetry hooks for pattern analysis (headshot cadence, snap-angle frequency, impossible movement vectors).
