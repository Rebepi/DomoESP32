from pathlib import Path
from pydantic_settings import BaseSettings, SettingsConfigDict


BASE_DIR = Path(__file__).resolve().parent.parent


class Settings(BaseSettings):
    app_name: str = "DomoESP32 Backend"
    app_host: str = "0.0.0.0"
    app_port: int = 8000
    public_url: str = "https://esp.rebepi.com"
    database_path: str = str(BASE_DIR / "data" / "domoesp32.db")
    models_dir: str = str(BASE_DIR / "models")
    face_cosine_threshold: float = 0.363
    face_score_threshold: float = 0.75
    max_image_bytes: int = 10 * 1024 * 1024
    cors_origins: str = "*"

    model_config = SettingsConfigDict(
        env_file=str(BASE_DIR / ".env"),
        env_file_encoding="utf-8",
        extra="ignore",
    )


settings = Settings()