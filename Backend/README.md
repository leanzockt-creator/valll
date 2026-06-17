# Backend Foundation

## Services

- PostgreSQL for accounts, progression, inventory, and match history
- Redis for queue state, session caching, and live party signals
- FastAPI service for REST + WebSocket endpoints

## Local Run

```bash
python -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
uvicorn src.app:app --reload --port 8080
```

## Next Increment

- JWT authentication and refresh token flow
- PostgreSQL repository layer
- Redis-backed queue worker
- Matchmaker server allocator and ticket signing
