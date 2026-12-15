from contextlib import asynccontextmanager
from pathlib import Path
from typing import Any

from fastapi import Depends, FastAPI, File, Form, HTTPException, Request, UploadFile, status
from fastapi.exceptions import RequestValidationError
from fastapi.middleware.cors import CORSMiddleware
from fastapi.responses import FileResponse, JSONResponse

from app.config import BASE_DIR, settings
from app.database import Database
from app.devices import ALL_DEVICES_SET
from app.face_engine import FaceDetectionError, FaceEngine
from app.schemas import ControlRequest, ControlResponse, Role, StatusResponse, UserResponse


def create_app(
    db: Database | None = None,
    face_engine: FaceEngine | None = None,
    preload_models: bool = True,
) -> FastAPI:
    database = db or Database(settings.database_path)
    engine = face_engine or FaceEngine(
        models_dir=settings.models_dir,
        score_threshold=settings.face_score_threshold,
        cosine_threshold=settings.face_cosine_threshold,
    )

    @asynccontextmanager
    async def lifespan(_: FastAPI):
        if preload_models:
            engine.load()
        yield

    app = FastAPI(title=settings.app_name, lifespan=lifespan)

    origins = (
        ["*"]
        if settings.cors_origins.strip() == "*"
        else [o.strip() for o in settings.cors_origins.split(",") if o.strip()]
    )
    app.add_middleware(
        CORSMiddleware,
        allow_origins=origins,
        allow_credentials=False,
        allow_methods=["*"],
        allow_headers=["*"],
    )

    def get_db() -> Database:
        return database

    def get_engine() -> FaceEngine:
        return engine

    @app.exception_handler(HTTPException)
    async def http_exception_handler(_: Request, exc: HTTPException) -> JSONResponse:
        msg = exc.detail if isinstance(exc.detail, str) else "Error en la solicitud."
        return JSONResponse(
            status_code=exc.status_code,
            content={"status": exc.status_code, "message": msg, "detail": exc.detail},
        )

    @app.exception_handler(RequestValidationError)
    async def validation_exception_handler(_: Request, exc: RequestValidationError) -> JSONResponse:
        return JSONResponse(
            status_code=status.HTTP_400_BAD_REQUEST,
            content={
                "status": status.HTTP_400_BAD_REQUEST,
                "message": "Datos de solicitud invalidos.",
                "detail": exc.errors(),
            },
        )

    @app.get("/api/health")
    def health() -> dict[str, str]:
        return {"status": "ok", "service": settings.app_name}

    @app.get("/api/status", response_model=StatusResponse)
    def get_status(store: Database = Depends(get_db)) -> dict[str, Any]:
        return store.get_status()

    @app.post("/api/control", response_model=ControlResponse)
    def control_device(
        payload: ControlRequest,
        store: Database = Depends(get_db),
    ) -> dict[str, Any]:
        target = payload.device.strip()
        if target not in ("door", "all") and target not in ALL_DEVICES_SET:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail=f"Dispositivo no reconocido: {target}",
            )
        updated = store.update_control(target, payload.state, payload.brightness)
        return {"ok": True, **updated}

    def read_and_extract_embedding(photo: UploadFile, recognizer: FaceEngine) -> list[float]:
        raw = photo.file.read(settings.max_image_bytes + 1)
        if len(raw) > settings.max_image_bytes:
            raise HTTPException(
                status_code=status.HTTP_413_REQUEST_ENTITY_TOO_LARGE,
                detail="La imagen supera el tamano maximo permitido.",
            )
        try:
            return recognizer.extract_embedding(raw)
        except FaceDetectionError as exc:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail=str(exc),
            ) from exc

    @app.post(
        "/api/auth/register-face",
        response_model=UserResponse,
        status_code=status.HTTP_201_CREATED,
    )
    def register_face(
        photo: UploadFile = File(...),
        name: str = Form(...),
        role: Role = Form(Role.USER),
        store: Database = Depends(get_db),
        recognizer: FaceEngine = Depends(get_engine),
    ) -> dict[str, Any]:
        clean_name = name.strip()
        if not clean_name or len(clean_name) > 80:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="El nombre es obligatorio y debe tener maximo 80 caracteres.",
            )
        embedding = read_and_extract_embedding(photo, recognizer)

        candidates = store.list_users_with_embeddings()
        matched, score = recognizer.find_best_match(embedding, candidates)
        if matched is not None:
            pct = round(max(0.0, min(1.0, score)) * 100, 1)
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail=f"Ya existe un usuario registrado con este rostro ({matched['name']}, similitud {pct}%).",
            )

        return store.create_user(clean_name, role.value, embedding)

    @app.post("/api/auth/login-face", response_model=UserResponse)
    def login_face(
        photo: UploadFile = File(...),
        store: Database = Depends(get_db),
        recognizer: FaceEngine = Depends(get_engine),
    ) -> dict[str, Any]:
        candidates = store.list_users_with_embeddings()
        if not candidates:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="No hay usuarios registrados en el sistema.",
            )
        embedding = read_and_extract_embedding(photo, recognizer)

        matched, score = recognizer.find_best_match(embedding, candidates)
        if matched is None:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Rostro no reconocido o no supera el umbral de confianza.",
            )

        return {
            "id": matched["id"],
            "name": matched["name"],
            "role": matched["role"],
            "createdAt": matched["createdAt"],
            "confidence": round(max(0.0, min(1.0, score)) * 100, 2),
        }

    @app.get("/api/auth/users", response_model=list[UserResponse])
    def list_users(store: Database = Depends(get_db)) -> list[dict[str, Any]]:
        return store.list_users()

    @app.delete("/api/auth/users/{user_id}")
    def delete_user(user_id: int, store: Database = Depends(get_db)) -> dict[str, bool]:
        deleted = store.delete_user(user_id)
        if not deleted:
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail="Usuario no encontrado.",
            )
        return {"ok": True}

    static_dir = Path(BASE_DIR) / "static"

    @app.get("/voice.html")
    def voice_page() -> FileResponse:
        return FileResponse(static_dir / "voice.html")

    @app.get("/")
    def root() -> dict[str, str]:
        return {
            "service": settings.app_name,
            "domain": settings.public_url,
            "voice": f"{settings.public_url}/voice.html",
            "docs": f"{settings.public_url}/docs",
        }

    return app


app = create_app()