import json
import sqlite3
import threading
from datetime import datetime, timezone
from pathlib import Path
from typing import Any

from app.devices import ALL_DEVICES, DIMMABLE_DEVICES, DIMMABLE_SET


class Database:
    def __init__(self, db_path: str) -> None:
        self.db_path = Path(db_path)
        self._lock = threading.Lock()
        self._initialized = False

    def _connect(self) -> sqlite3.Connection:
        self.db_path.parent.mkdir(parents=True, exist_ok=True)
        conn = sqlite3.connect(self.db_path, check_same_thread=False)
        conn.row_factory = sqlite3.Row
        conn.execute("PRAGMA journal_mode=WAL")
        conn.execute("PRAGMA foreign_keys=ON")
        return conn

    def _ensure_initialized(self, conn: sqlite3.Connection) -> None:
        if self._initialized:
            return
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS users (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                name TEXT NOT NULL,
                role TEXT NOT NULL,
                embedding TEXT NOT NULL,
                created_at TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS home_state (
                key TEXT PRIMARY KEY,
                state INTEGER NOT NULL DEFAULT 0,
                brightness INTEGER NOT NULL DEFAULT 0
            )
            """
        )
        conn.execute(
            "INSERT OR IGNORE INTO home_state (key, state, brightness) VALUES ('door', 0, 0)"
        )
        for dev in ALL_DEVICES:
            conn.execute(
                "INSERT OR IGNORE INTO home_state (key, state, brightness) VALUES (?, 0, 0)",
                (dev,),
            )
        conn.commit()
        self._initialized = True

    def get_status(self) -> dict[str, Any]:
        with self._lock, self._connect() as conn:
            self._ensure_initialized(conn)
            rows = conn.execute("SELECT key, state, brightness FROM home_state").fetchall()
        row_map = {row["key"]: (bool(row["state"]), int(row["brightness"])) for row in rows}
        door_state = row_map.get("door", (False, 0))[0]
        devices = {dev: row_map.get(dev, (False, 0))[0] for dev in ALL_DEVICES}
        brightness = {
            dev: row_map.get(dev, (False, 0))[1] if devices[dev] else 0
            for dev in DIMMABLE_DEVICES
        }
        return {
            "door": door_state,
            "devices": devices,
            "brightness": brightness,
        }

    def update_control(
        self,
        device: str,
        state: bool | None,
        brightness: int | None,
    ) -> dict[str, Any]:
        with self._lock, self._connect() as conn:
            self._ensure_initialized(conn)
            if device == "door":
                new_state = bool(state) if state is not None else False
                conn.execute(
                    "UPDATE home_state SET state = ?, brightness = 0 WHERE key = 'door'",
                    (1 if new_state else 0,),
                )
            elif device == "all":
                new_state = bool(state) if state is not None else False
                for dev in ALL_DEVICES:
                    bri = 100 if (new_state and dev in DIMMABLE_SET) else 0
                    conn.execute(
                        "UPDATE home_state SET state = ?, brightness = ? WHERE key = ?",
                        (1 if new_state else 0, bri, dev),
                    )
            else:
                row = conn.execute(
                    "SELECT state, brightness FROM home_state WHERE key = ?",
                    (device,),
                ).fetchone()
                current_state = bool(row["state"]) if row else False
                current_bri = int(row["brightness"]) if row else 0

                if device in DIMMABLE_SET:
                    if state is None and brightness is not None:
                        new_state = brightness > 0
                        new_bri = brightness
                    elif state is not None and brightness is not None:
                        new_state = state
                        if state:
                            new_bri = brightness if brightness > 0 else (current_bri if current_bri > 0 else 100)
                        else:
                            new_bri = 0
                    elif state is not None:
                        new_state = state
                        new_bri = (current_bri if current_bri > 0 else 100) if state else 0
                    else:
                        new_state = current_state
                        new_bri = current_bri
                else:
                    new_state = bool(state) if state is not None else current_state
                    new_bri = 0

                conn.execute(
                    "UPDATE home_state SET state = ?, brightness = ? WHERE key = ?",
                    (1 if new_state else 0, new_bri, device),
                )
            conn.commit()
        return self.get_status()

    def create_user(self, name: str, role: str, embedding: list[float]) -> dict[str, Any]:
        created_at = datetime.now(timezone.utc).replace(microsecond=0).isoformat()
        embedding_json = json.dumps(embedding)
        with self._lock, self._connect() as conn:
            self._ensure_initialized(conn)
            cursor = conn.execute(
                "INSERT INTO users (name, role, embedding, created_at) VALUES (?, ?, ?, ?)",
                (name, role, embedding_json, created_at),
            )
            conn.commit()
            user_id = int(cursor.lastrowid)
        return {
            "id": user_id,
            "name": name,
            "role": role,
            "createdAt": created_at,
        }

    def list_users_with_embeddings(self) -> list[dict[str, Any]]:
        with self._lock, self._connect() as conn:
            self._ensure_initialized(conn)
            rows = conn.execute(
                "SELECT id, name, role, embedding, created_at FROM users ORDER BY id ASC"
            ).fetchall()
        result: list[dict[str, Any]] = []
        for row in rows:
            result.append(
                {
                    "id": int(row["id"]),
                    "name": str(row["name"]),
                    "role": str(row["role"]),
                    "embedding": json.loads(row["embedding"]),
                    "createdAt": str(row["created_at"]),
                }
            )
        return result

    def list_users(self) -> list[dict[str, Any]]:
        with self._lock, self._connect() as conn:
            self._ensure_initialized(conn)
            rows = conn.execute(
                "SELECT id, name, role, created_at FROM users ORDER BY id ASC"
            ).fetchall()
        return [
            {
                "id": int(row["id"]),
                "name": str(row["name"]),
                "role": str(row["role"]),
                "createdAt": str(row["created_at"]),
            }
            for row in rows
        ]

    def delete_user(self, user_id: int) -> bool:
        with self._lock, self._connect() as conn:
            self._ensure_initialized(conn)
            cursor = conn.execute("DELETE FROM users WHERE id = ?", (user_id,))
            conn.commit()
            return cursor.rowcount > 0