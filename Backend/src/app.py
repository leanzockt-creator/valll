from datetime import datetime
from uuid import uuid4

from fastapi import FastAPI, WebSocket
from pydantic import BaseModel, EmailStr


app = FastAPI(title="Fracture Protocol Service API", version="0.1.0")


class RegisterRequest(BaseModel):
    handle: str
    email: EmailStr
    password: str
    region: str


class QueueRequest(BaseModel):
    queue_type: str
    region: str


@app.get("/v1/health")
def health() -> dict:
    return {"status": "ok", "timestamp": datetime.utcnow().isoformat()}


@app.post("/v1/auth/register")
def register(payload: RegisterRequest) -> dict:
    # DB persistence layer is wired in the next increment.
    return {"player_id": str(uuid4()), "handle": payload.handle}


@app.post("/v1/matchmaking/enqueue")
def enqueue(payload: QueueRequest) -> dict:
    ticket_id = uuid4()
    return {
        "ticket_id": str(ticket_id),
        "queue_type": payload.queue_type,
        "region": payload.region,
        "accepted": True,
    }


@app.websocket("/ws/matchmaking")
async def matchmaking_socket(websocket: WebSocket) -> None:
    await websocket.accept()
    await websocket.send_json({"event": "connected", "channel": "matchmaking"})

    while True:
        incoming = await websocket.receive_json()
        await websocket.send_json(
            {
                "event": "queue_status",
                "state": "searching",
                "echo": incoming,
            }
        )
