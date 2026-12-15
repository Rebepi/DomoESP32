# DomoESP32 Backend (FastAPI + Reconocimiento Facial)

Backend unificado en Python (`FastAPI` + `SQLite` + `OpenCV YuNet/SFace`) para el sistema de casa inteligente con ESP32-S3.

URL de ejemplo configurada: `https://esp.rebepi.com` (reemplazar manualmente en `.env` y en el firmware por la URL real donde publiques o ejecutes el backend).

## Endpoints

- `GET /api/health`: estado del servicio.
- `GET /api/status`: estado actual de puerta, 14 dispositivos y 6 brillos PWM (consumido por el ESP32).
- `POST /api/control`: controla `door`, `all` o cualquier dispositivo (`{ "device": "sala_techo", "state": true, "brightness": 80 }`).
- `POST /api/auth/register-face`: registra usuario (`multipart/form-data`: `photo`, `name`, `role`).
- `POST /api/auth/login-face`: autentica rostro (`multipart/form-data`: `photo`).
- `GET /api/auth/users` y `DELETE /api/auth/users/{id}`: gestion de usuarios registrados.
- `GET /voice.html`: interfaz de control por voz en espanol.

## Ejecucion local

```bash
python -m venv .venv
.venv\Scripts\activate
pip install -r requirements.txt
uvicorn app.main:app --host 0.0.0.0 --port 8000
```

## Ejecucion opcional con Docker

```bash
docker compose up -d --build
```

## Pruebas

```bash
pytest -v
```