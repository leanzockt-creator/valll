# Fracture Protocol

Fracture Protocol is an original 5v5 tactical hero shooter built for Unreal Engine 5.5 with dedicated-server multiplayer and a service-backed progression ecosystem.

This repository currently contains **Increment 01**:

- Production-ready project architecture skeleton
- Server-authoritative multiplayer core scaffolding
- Dedicated server target configuration
- Backend service contract foundation (PostgreSQL + Redis + REST + WebSockets)
- Design/production documentation package (agents, weapons, maps, UI, QA, deployment, roadmap)

## Tech Stack

- Unreal Engine 5.5 (C++ with Blueprint integration points)
- Dedicated server + client targets
- PostgreSQL + Redis
- FastAPI (REST/WebSocket reference implementation)

## Repository Layout

```text
Config/
Source/
Docs/
Backend/
FractureProtocol.uproject
```

Detailed architecture and implementation notes:

- `Docs/Architecture/ProjectArchitecture.md`
- `Docs/Architecture/BlueprintAndSystemsSpec.md`
- `Docs/Networking/MultiplayerFoundation.md`
