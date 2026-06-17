# Blueprint + Systems Integration Spec (Increment 01)

## Blueprint Architecture

### Core Native to Blueprint Class Mapping

- `AFPGameMode` -> `BP_FPGameMode_Competitive`
- `AFPGameState` -> `BP_FPGameState_Competitive`
- `AFPPlayerState` -> `BP_FPPlayerState`
- `AFPCharacter` -> role/agent-specific blueprint children
- `UFPCombatComponent` -> weapon blueprint data assets and FX events
- `UFPHealthComponent` -> HUD + damage vignette + death state hooks

### Blueprint Event Surface Exposed in C++

- `BP_OnRoundStateUpdated` (GameState)
- `BP_OnCreditsChanged` (PlayerState)
- `BP_OnMovementStanceChanged` (Character)

These events are intentionally minimal so game logic remains deterministic in C++, while Blueprint drives animation/UI/VFX/audio.

## Gameplay System Ownership Model

### Native C++ (authoritative)

- Round rules
- Economy accounting
- Weapon fire validation
- Health and elimination pipeline
- Replication state containers

### Blueprint/Data Assets (designer-owned)

- Weapon tuning sets
- Ability visual scripting wrappers around native ability execution
- Character animation state machines
- UI widget assembly and transitions

## UI Wireframe Specification

## 1) Main Menu

```text
+-----------------------------------------------------------+
| FRACTURE PROTOCOL                                         |
| [PLAY] [COLLECTION] [STORE] [CAREER] [SETTINGS]          |
|                                                           |
| PARTY: [Invite] [Voice Status] [Region]                  |
| NEWS TILE            FEATURED SKIN BUNDLE                |
+-----------------------------------------------------------+
```

## 2) In-Match HUD

```text
+------------------Top Bar----------------------------------+
| Team A Alive/Ult | Round 8 | Timer | Team B Alive/Ult    |
+-----------------------------------------------------------+
| Ability1  Ability2  Signature  Ultimate      Ammo/Reserve |
| HP  ARMOR                           Credits               |
|                                                           |
|                 Reticle / Hit Feedback                    |
|                                                           |
| Minimap + Callouts          Killfeed                      |
+-----------------------------------------------------------+
```

## 3) Post-Match Screen

```text
+---------------------- Match Summary ----------------------+
| MVP | RR +/- | Scoreline | Timeline | Economy Graph       |
| Personal K/D/A | Utility Impact | Headshot %             |
| [Play Again] [Back to Lobby] [Report]                    |
+-----------------------------------------------------------+
```
