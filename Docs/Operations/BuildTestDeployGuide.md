# Build, Test, and Deployment Guide (Increment 01)

## 1) Unreal Build Instructions

### Generate Project Files

```bash
UnrealEditor-Cmd FractureProtocol.uproject -projectfiles
```

### Client Build (Shipping)

```bash
RunUAT BuildCookRun ^
  -project=FractureProtocol.uproject ^
  -platform=Win64 ^
  -clientconfig=Shipping ^
  -build -cook -stage -pak -archive
```

### Dedicated Server Build (Linux)

```bash
RunUAT BuildCookRun ^
  -project=FractureProtocol.uproject ^
  -platform=Linux ^
  -server -serverconfig=Shipping ^
  -build -cook -stage -pak -archive
```

## 2) Backend Build Instructions

```bash
cd Backend
python -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
uvicorn src.app:app --host 0.0.0.0 --port 8080
```

## 3) Testing Plan (Foundation Scope)

### Unit Tests
- Economy calculations (credits clamping, reward dispatch)
- Damage application and headshot multiplier
- Lag-comp timestamp selection accuracy

### Integration Tests
- 10 clients connect to dedicated server, complete one round cycle
- Verify replicated round phase transitions
- Validate server-authoritative damage under 100ms and 200ms artificial latency

### Soak and Performance
- 60-minute bot soak on dedicated server
- budget checks for replication bandwidth and actor channels
- frame-time captures on competitive settings (target 120 FPS+)

### Security Validation
- malformed fire RPC payload rejection
- excessive RPC rate limiting behavior
- replay output availability for post-match review

## 4) Deployment Guide

### Environments
- **dev:** rapid iteration with verbose logs
- **staging:** production-like dedicated server + backend + observability
- **prod:** autoscaled region clusters, signed build artifacts

### Recommended Production Topology
- UE dedicated servers in regional pools
- backend API pods (REST + WebSocket gateway)
- PostgreSQL primary + read replicas
- Redis cluster for queue and session data
- Object storage for replay artifacts

### Operational Telemetry
- server tick rate / packet loss / RTT distribution
- queue wait times by region and party size
- match completion and reconnect rates
- anti-cheat signal rates and replay review throughput
