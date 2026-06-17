# Fracture Protocol - Project Architecture (Increment 01)

## 1) Product Identity

- **Game Name:** Fracture Protocol
- **Genre:** 5v5 round-based tactical hero shooter
- **Core Loop:** Buy -> Execute -> Resolve -> Economy update -> Repeat
- **Target Runtime:** 120+ FPS gameplay on competitive presets

## 2) Unreal Engine Repository Hierarchy

```text
FractureProtocol.uproject
Config/
  DefaultEngine.ini
  DefaultGame.ini
Source/
  FractureProtocol.Target.cs
  FractureProtocolServer.Target.cs
  FractureProtocol/
    FractureProtocol.Build.cs
    FractureProtocol.cpp
    FractureProtocol.h
    Gameplay/
      FPGameMode.h/.cpp
      FPGameState.h/.cpp
      FPPlayerState.h/.cpp
    Characters/
      FPCharacter.h/.cpp
    Components/
      FPCombatComponent.h/.cpp
      FPHealthComponent.h/.cpp
    Networking/
      FPLagCompensationComponent.h/.cpp
Content/                               (UE assets authored in-editor)
  Blueprints/
  Characters/
  Weapons/
  Maps/
  VFX/
  Audio/
Backend/
Docs/
```

## 3) High-Level Runtime Architecture

### 3.1 Dedicated Server Domain (Authority)

Server owns:

- Round phase transitions and timers
- Economy ledger updates
- Hit validation and damage application
- Lag compensation history and rewind checks
- Match result finalization and replay recording

### 3.2 Client Domain (Prediction + Presentation)

Client owns:

- Input capture and movement intent
- Cosmetic fire feedback and HUD updates
- Interpolation/extrapolation for remote pawns
- Local-only UX signals (hit markers, directional indicators)

### 3.3 Backend Services Domain

- Auth/profile/party/matchmaking APIs
- Queue orchestration and match ticketing
- MMR and rank state
- Inventory, cosmetics, store, battle pass progression
- Replay metadata and anti-cheat review evidence

## 4) Cross-Platform and Scalability Strategy

- C++ gameplay core with Blueprint extension points
- Content scalability tiers (Low/Competitive/High/Cinematic)
- Dedicated server target separated from client package
- Server tick profile optimized for 120Hz simulation
- Aggressive occlusion and streamable level partitions

## 5) Performance Guardrails

- Maintain <= 8.3 ms game thread target for 120 FPS
- Asset LOD, texture streaming pools, Nanite where suitable
- Spawn budget per frame for VFX/audio cues
- Server traces and lag-comp snapshots capped by history window

## 6) Security and Integrity Foundation

- All damage and economy transactions verified server-side
- Replay-backed forensic path for suspicious behavior
- Packet sanity checks and RPC rate limiting
- Session-level anti-tamper hooks integrated through backend signals
