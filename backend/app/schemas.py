from enum import Enum
from pydantic import BaseModel, Field


class Role(str, Enum):
    ADMIN = "ADMIN"
    USER = "USER"
    GUEST = "GUEST"


class UserResponse(BaseModel):
    id: int
    name: str
    role: Role
    createdAt: str
    confidence: float | None = None


class ControlRequest(BaseModel):
    device: str = Field(min_length=1, max_length=64)
    state: bool | None = None
    brightness: int | None = Field(default=None, ge=0, le=100)


class StatusResponse(BaseModel):
    door: bool
    devices: dict[str, bool]
    brightness: dict[str, int]


class ControlResponse(BaseModel):
    ok: bool
    door: bool
    devices: dict[str, bool]
    brightness: dict[str, int]