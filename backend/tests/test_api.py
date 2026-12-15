import io
from pathlib import Path

from fastapi.testclient import TestClient
from PIL import Image

from app.database import Database
from app.face_engine import FaceDetectionError, FaceEngine
from app.main import create_app


class FakeFaceEngine(FaceEngine):
    def __init__(self, models_dir: str) -> None:
        super().__init__(models_dir=models_dir, cosine_threshold=0.8)

    def load(self) -> None:
        return None

    def extract_embedding(self, image_bytes: bytes) -> list[float]:
        if image_bytes == b"no-face":
            raise FaceDetectionError("No se detecto ningun rostro valido en la imagen.")
        if image_bytes == b"face-alice":
            return [1.0, 0.0, 0.0, 0.0]
        if image_bytes == b"face-alice-2":
            return [0.99, 0.1, 0.0, 0.0]
        if image_bytes == b"face-bob":
            return [0.0, 1.0, 0.0, 0.0]
        raise FaceDetectionError("Imagen desconocida.")


def build_client(tmp_path: Path) -> TestClient:
    db = Database(str(tmp_path / "test.db"))
    engine = FakeFaceEngine(str(tmp_path / "models"))
    app = create_app(db=db, face_engine=engine, preload_models=False)
    return TestClient(app)


def test_health_and_voice_page(tmp_path: Path) -> None:
    client = build_client(tmp_path)
    res = client.get("/api/health")
    assert res.status_code == 200
    assert res.json()["status"] == "ok"

    voice = client.get("/voice.html")
    assert voice.status_code == 200
    assert "Control por Voz" in voice.text


def test_status_and_device_control(tmp_path: Path) -> None:
    client = build_client(tmp_path)

    initial = client.get("/api/status")
    assert initial.status_code == 200
    data = initial.json()
    assert data["door"] is False
    assert len(data["devices"]) == 14
    assert len(data["brightness"]) == 6

    res_door = client.post("/api/control", json={"device": "door", "state": True})
    assert res_door.status_code == 200
    assert res_door.json()["door"] is True

    res_dim = client.post("/api/control", json={"device": "sala_techo", "brightness": 65})
    assert res_dim.status_code == 200
    assert res_dim.json()["devices"]["sala_techo"] is True
    assert res_dim.json()["brightness"]["sala_techo"] == 65

    res_dim_off = client.post("/api/control", json={"device": "sala_techo", "brightness": 0})
    assert res_dim_off.status_code == 200
    assert res_dim_off.json()["devices"]["sala_techo"] is False
    assert res_dim_off.json()["brightness"]["sala_techo"] == 0

    res_dim_on_zero = client.post("/api/control", json={"device": "sala_techo", "state": True, "brightness": 0})
    assert res_dim_on_zero.status_code == 200
    assert res_dim_on_zero.json()["devices"]["sala_techo"] is True
    assert res_dim_on_zero.json()["brightness"]["sala_techo"] == 100

    res_tv = client.post("/api/control", json={"device": "sala_tv", "state": True, "brightness": 0})
    assert res_tv.status_code == 200
    assert res_tv.json()["devices"]["sala_tv"] is True

    res_all_off = client.post("/api/control", json={"device": "all", "state": False})
    assert res_all_off.status_code == 200
    assert res_all_off.json()["devices"]["sala_tv"] is False
    assert res_all_off.json()["door"] is True

    res_invalid = client.post("/api/control", json={"device": "inexistente", "state": True})
    assert res_invalid.status_code == 400
    assert "message" in res_invalid.json()


def test_face_register_and_login_flow(tmp_path: Path) -> None:
    client = build_client(tmp_path)

    empty_login = client.post(
        "/api/auth/login-face",
        files={"photo": ("a.jpg", b"face-alice", "image/jpeg")},
    )
    assert empty_login.status_code == 400

    no_face = client.post(
        "/api/auth/register-face",
        data={"name": "Alice", "role": "ADMIN"},
        files={"photo": ("bad.jpg", b"no-face", "image/jpeg")},
    )
    assert no_face.status_code == 400
    assert "message" in no_face.json()

    long_name = client.post(
        "/api/auth/register-face",
        data={"name": "A" * 81, "role": "USER"},
        files={"photo": ("alice.jpg", b"face-alice", "image/jpeg")},
    )
    assert long_name.status_code == 400

    reg = client.post(
        "/api/auth/register-face",
        data={"name": "Alice", "role": "ADMIN"},
        files={"photo": ("alice.jpg", b"face-alice", "image/jpeg")},
    )
    assert reg.status_code == 201
    reg_body = reg.json()
    assert reg_body["name"] == "Alice"
    assert reg_body["role"] == "ADMIN"

    dup = client.post(
        "/api/auth/register-face",
        data={"name": "AliceClone", "role": "USER"},
        files={"photo": ("alice2.jpg", b"face-alice-2", "image/jpeg")},
    )
    assert dup.status_code == 400

    ok_login = client.post(
        "/api/auth/login-face",
        files={"photo": ("alice2.jpg", b"face-alice-2", "image/jpeg")},
    )
    assert ok_login.status_code == 200
    assert ok_login.json()["name"] == "Alice"
    assert ok_login.json()["confidence"] > 90.0

    bad_login = client.post(
        "/api/auth/login-face",
        files={"photo": ("bob.jpg", b"face-bob", "image/jpeg")},
    )
    assert bad_login.status_code == 400

    users = client.get("/api/auth/users")
    assert users.status_code == 200
    assert len(users.json()) == 1

    deleted = client.delete(f"/api/auth/users/{reg_body['id']}")
    assert deleted.status_code == 200
    assert client.get("/api/auth/users").json() == []


def test_real_face_engine_loads_and_rejects_blank_image() -> None:
    models_dir = Path(__file__).resolve().parent.parent / "models"
    engine = FaceEngine(models_dir=str(models_dir))
    engine.load()

    buf = io.BytesIO()
    Image.new("RGB", (320, 320), color=(30, 40, 50)).save(buf, format="JPEG")
    try:
        engine.extract_embedding(buf.getvalue())
        assert False
    except FaceDetectionError:
        assert True