# DomoESP32

Sistema integral de domótica (**Casa Inteligente**) basado en **ESP32-S3** con portal cautivo WiFi (`AP + STA` con NAT), control de puerta por servomotor, iluminación regulable PWM, dispositivos digitales, sensor de palmadas configurable, pantalla LCD 16x2, control por voz en español y autenticación por reconocimiento facial integrada en un único backend en **Python (FastAPI + SQLite + OpenCV YuNet/SFace)**.

---

## Arquitectura del Sistema

![Arquitectura de DomoESP32](docs/architecture.jpg)

### Flujo de funcionamiento

1. **Acceso local (`ESP32-S3`):** El microcontrolador levanta su propio punto de acceso WiFi (`ESP32-Setup`) con servidor web embebido (`/` para configurar WiFi y `/home` para el panel domótico). Al conectarse a un router con internet, guarda las credenciales en memoria no volátil (`Preferences`) y activa **NAT**, permitiendo que los dispositivos conectados al AP del ESP32 naveguen hacia el backend HTTPS.
2. **Backend unificado (`PUBLIC_URL`, por defecto `https://esp.rebepi.com`):** Un solo servicio **FastAPI** gestiona el estado persistente de todos los dispositivos en SQLite, sirve la página de control por voz (`/voice.html`) y ejecuta el reconocimiento facial en CPU usando modelos ONNX locales (**YuNet** para detección + **SFace** para embeddings de 128D y similitud coseno). La URL `https://esp.rebepi.com` es solo un valor de ejemplo y debe reemplazarse manualmente por la dirección real donde ejecutes el backend.
3. **Sincronización en tiempo real:** El ESP32-S3 ejecuta tres tareas **FreeRTOS** en paralelo: `pollTask` (sincronización HTTPS cada 1 segundo y actualización del LCD), `clapTask` (lectura del sensor de sonido cada 5 ms con ventana de 1 a 3 palmadas) y `buzzerTask` (patrones sonoros mediante cola `buzzerQueue`).

---

## Estructura del Proyecto

```text
DomoESP32/
├── .github/
│   └── workflows/
│       └── ci.yml
├── docs/
│   ├── architecture.jpg
│   └── wiring.jpg
├── firmware/
│   ├── firmware.ino
│   ├── config.h
│   ├── hardware.ino
│   ├── backend.ino
│   ├── wifi_manager.ino
│   ├── server_handlers.ino
│   ├── clap.ino
│   ├── buzzer.ino
│   ├── lcd.ino
│   ├── html_page.h
│   ├── html_home.h
│   ├── html_home_css.h
│   ├── html_home_body.h
│   └── html_home_js.h
├── backend/
│   ├── app/
│   │   ├── main.py
│   │   ├── config.py
│   │   ├── database.py
│   │   ├── devices.py
│   │   ├── schemas.py
│   │   └── face_engine.py
│   ├── static/
│   │   └── voice.html
│   ├── tests/
│   │   └── test_api.py
│   ├── models/
│   ├── Dockerfile
│   ├── docker-compose.yml
│   ├── pyproject.toml
│   ├── requirements.txt
│   └── .env.example
├── .gitignore
└── README.md
```

---

## Requisitos de Hardware

### Microcontrolador requerido

- **Placa obligatoria:** **ESP32-S3** (recomendado `ESP32-S3-DevKitC-1` N16R8 o N8R2).
- **Por qué ESP32-S3 y no ESP32 clásico:** El proyecto utiliza **23 pines GPIO simultáneos**, incluyendo los pines `38, 39, 40, 41, 42 y 45` para la pantalla LCD 16x2 y los pines `1, 2, 4–18` para PWM, salidas digitales y sensores. Un ESP32-WROOM clásico no dispone de esos GPIOs.

### Componentes necesarios

| Componente | Cantidad | Notas |
| --- | :---: | --- |
| Placa **ESP32-S3** | 1 | Con cable USB-C de datos |
| LEDs o drivers MOSFET/dimmer para luces PWM | 6 | Control de brillo 0–100% a 5 kHz (8 bits) |
| Módulos relé o LEDs indicadores para salidas digitales | 8 | Lámparas, TV, ventiladores, AC y extractores |
| Servomotor (SG90 o MG996R) | 1 | Puerta principal (0° cerrada, 90° abierta) |
| Sensor de sonido con salida digital (KY-037 / KY-038 / MAX9814 + comparador) | 1 | Detección de 1, 2 o 3 palmadas |
| Buzzer activo (3.3V / 5V) | 1 | Alertas sonoras por eventos |
| Pantalla LCD 16x2 paralela (HD44780) + potenciómetro 10 kΩ | 1 | Modo 4 bits para estado local |
| Fuente de alimentación externa 5V (2A–3A) | 1 | Recomendado alimentar servo y relés con tierra común (`GND`) |

---

## Mapa de Pines y Conexiones (ESP32-S3)

![Diagrama de Conexiones DomoESP32](docs/wiring.jpg)

### Alimentación del servomotor de la puerta (muy importante)

El `GPIO 13` solo entrega la señal PWM de control, **no proporciona corriente para mover el motor**. Si alimentas el servo desde los pines del ESP32, el motor perderá fuerza o el ESP32 se reiniciará por caída de voltaje.

| Cable del servomotor | Conexión correcta |
| --- | --- |
| **VCC** (rojo) | **`+5V`** de una **fuente externa de 5V (2A–3A)** *(no al ESP32)* |
| **Señal** (naranja / amarillo) | **`GPIO 13`** del ESP32-S3 (`SERVO_PIN`) |
| **GND** (marrón / negro) | **`GND`** de la fuente externa **unido al `GND`** del ESP32-S3 (tierra común) |

> **Reglas clave:** Conecta el `GND` del servo directo al `GND` de la fuente externa y saca desde ahí un puente al `GND` del ESP32-S3 para que la corriente del motor no pase por la placa. **Nunca conectes el `+5V` de la fuente externa al pin `3V3` del ESP32-S3.** Si la puerta de la maqueta es pesada, utiliza un **MG90S** o **MG996R** (engranajes metálicos) en lugar de un SG90 plástico.

### Luces regulables (PWM — 5 kHz, 8 bits)

| ID Dispositivo | Ubicación | GPIO | Canal LEDC |
| --- | --- | :---: | :---: |
| `sala_techo` | Techo de Sala | `1` | `0` |
| `dorm_techo` | Techo de Dormitorio | `6` | `1` |
| `cocina_techo` | Techo de Cocina | `10` | `2` |
| `bano_techo` | Luz de Baño | `12` | `3` |
| `ext_entrada` | Luz de Entrada | `15` | `4` |
| `ext_jardin` | Luz de Jardín | `16` | `5` |

### Dispositivos digitales (ON / OFF)

| ID Dispositivo | Descripción | GPIO |
| --- | --- | :---: |
| `sala_lampara` | Lámpara de Sala | `2` |
| `sala_tv` | Televisor de Sala | `4` |
| `sala_ventilador` | Ventilador de Sala | `5` |
| `dorm_lampara` | Lámpara de Dormitorio | `7` |
| `dorm_ac` | Aire Acondicionado | `8` |
| `dorm_ventilador` | Ventilador de Dormitorio | `9` |
| `cocina_extractor` | Extractor de Cocina | `11` |
| `bano_extractor` | Extractor de Baño | `17` |

### Actuadores, sensores y pantalla LCD 16x2

| Módulo / Señal | GPIO | Detalle |
| --- | :---: | --- |
| Servo Puerta (`SERVO_PIN`) | `13` | Pulso 500–2400 µs (0° cerrada / 90° abierta) |
| Sensor de Palmadas (`MIC_PIN`) | `14` | Entrada digital (`INPUT`) |
| Buzzer Activo (`BUZZER_PIN`) | `18` | Salida digital (`OUTPUT`) |
| LCD `RS` (`LCD_RS`) | `40` | Selección de registro |
| LCD `E` (`LCD_E`) | `39` | Habilitación (Enable) |
| LCD `D4` (`LCD_D4`) | `38` | Dato 4 |
| LCD `D5` (`LCD_D5`) | `41` | Dato 5 |
| LCD `D6` (`LCD_D6`) | `42` | Dato 6 |
| LCD `D7` (`LCD_D7`) | `45` | Dato 7 |

---

## Instalación del Firmware (ESP32-S3)

### Software y librerías necesarias

1. **Arduino IDE 2.x**
2. **ESP32 Board Package (`esp32` by Espressif Systems):** versión **3.x** (requerido por `ledcAttachChannel`).
3. **Librerías desde el Library Manager:**
   - `ArduinoJson` (**v6.x**)
   - `ESP32Servo`
   - `LiquidCrystal` (incluida por defecto)

### Pasos de carga

1. Abre `firmware/firmware.ino` en Arduino IDE (todos los módulos `.ino` y `.h` se cargarán como pestañas automáticamente).
2. Reemplaza manualmente la URL de ejemplo (`https://esp.rebepi.com`) en **una sola línea** dentro de `firmware/config.h` (`#define BACKEND_STR`). El firmware la inyecta automáticamente en el panel web y el enlace de voz.
3. Selecciona en **Herramientas**:
   - **Placa:** `ESP32S3 Dev Module`
   - **USB CDC On Boot:** `Enabled` (si usas el puerto USB nativo para ver logs)
   - **Partition Scheme:** `Default 4MB with spiffs` (o superior)
4. Compila y sube el sketch. Abre el Monitor Serial a **`115200` baudios**.

### Primer encendido y configuración WiFi

1. Desde tu celular o PC conéctate a la red WiFi creada por el ESP32:
   - **SSID:** `ESP32-Setup`
   - **Contraseña:** `12345678`
2. Abre en el navegador:
   - `http://192.168.4.1/` para ingresar el SSID y contraseña de tu WiFi con internet (se guardan automáticamente en NVS al conectarse).
   - `http://192.168.4.1/home` para entrar al panel de **Casa Inteligente** (registro/login facial, puerta, luces, dispositivos y sensor de palmadas).

---

## Instalación y Ejecución del Backend

### Requisitos

- **Python 3.11+** (ejecución local) o **Docker + Docker Compose** (opcional).
- Los modelos ONNX de reconocimiento facial (**YuNet** y **SFace**) se descargan automáticamente en `backend/models/` si no existen.

### Ejecución en local (Python)

```bash
cd backend
python -m venv .venv
.venv\Scripts\activate
pip install -r requirements.txt
uvicorn app.main:app --host 0.0.0.0 --port 8000
```

### Ejecución opcional con Docker (local o en cualquier servidor)

```bash
cd backend
docker compose up -d --build
```

### Ejecutar pruebas automatizadas

```bash
cd backend
pytest -v
```

### Configuración manual del dominio / URL del backend

> La URL `https://esp.rebepi.com` configurada en el proyecto es **solo de referencia**. Antes de usar el sistema, cámbiala manualmente por la URL donde tengas corriendo tu backend (por ejemplo, un servidor propio, Cloudflare Tunnel, ngrok, Railway, Render o una IP accesible desde tu red) en solo dos lugares:
>
> - `firmware/config.h` → `#define BACKEND_STR` (se propaga automáticamente al firmware, al panel JS y a `voice.html`)
> - `backend/.env` (copiando desde `backend/.env.example`) → `PUBLIC_URL`
>
> Si usas una URL HTTP local (sin HTTPS), recuerda que en `firmware/backend.ino` y `firmware/hardware.ino` se utiliza `WiFiClientSecure` para HTTPS; para HTTP plano habría que cambiarlo a `WiFiClient`, y el navegador exige HTTPS para el micrófono en `/voice.html` (salvo en `localhost`).

### Variables de entorno (`backend/.env`)

| Variable | Valor por defecto | Descripción |
| --- | --- | --- |
| `APP_HOST` | `0.0.0.0` | Interfaz de escucha |
| `APP_PORT` | `8000` | Puerto interno del servidor |
| `PUBLIC_URL` | `https://esp.rebepi.com` | URL pública de ejemplo (cambiar manualmente) |
| `DATABASE_PATH` | `./data/domoesp32.db` | Ruta de la base de datos SQLite |
| `MODELS_DIR` | `./models` | Carpeta de los modelos ONNX |
| `FACE_COSINE_THRESHOLD` | `0.363` | Umbral mínimo de similitud coseno SFace |
| `FACE_SCORE_THRESHOLD` | `0.75` | Umbral mínimo de detección de rostro YuNet |
| `CORS_ORIGINS` | `*` | Orígenes permitidos para CORS |

---

## Referencia de Endpoints API

### Backend (`<TU_URL_BACKEND>`, ejemplo: `https://esp.rebepi.com`)

| Método | Ruta | Tipo | Descripción |
| :---: | --- | --- | --- |
| `GET` | `/api/health` | JSON | Estado del servicio |
| `GET` | `/api/status` | JSON | Estado de `door`, 14 `devices` y 6 `brightness` |
| `POST` | `/api/control` | JSON | Controla `door`, `all` o cualquier ID de dispositivo |
| `POST` | `/api/auth/register-face` | `multipart/form-data` | Registra usuario (`photo`, `name`, `role`: `ADMIN`/`USER`/`GUEST`) |
| `POST` | `/api/auth/login-face` | `multipart/form-data` | Autentica rostro (`photo`) y devuelve usuario + `confidence` |
| `GET` | `/api/auth/users` | JSON | Lista usuarios registrados (sin embeddings) |
| `DELETE` | `/api/auth/users/{id}` | JSON | Elimina un usuario registrado |
| `GET` | `/voice.html` | HTML | Interfaz de control por voz en español |
| `GET` | `/docs` | HTML | Documentación interactiva Swagger/OpenAPI |

### Servidor local del ESP32 (`http://192.168.4.1` o IP STA)

| Método | Ruta | Descripción |
| :---: | --- | --- |
| `GET` | `/` | Portal de configuración WiFi |
| `POST` | `/connect` | Inicia conexión a una red WiFi |
| `GET` | `/check` | Estado de conexión (`wait` / `done`) |
| `GET` | `/disconnect` | Desconecta y borra credenciales WiFi de NVS |
| `GET` | `/home` | Panel web de Casa Inteligente |
| `GET` / `POST` | `/api/clap-config` | Lee o guarda la asignación de 1, 2 y 3 palmadas en NVS |
| `POST` | `/api/buzzer` | Dispara un patrón sonoro (`{ "pattern": 1..9 }`) |

---

## Funcionalidades Destacadas

- **Reconocimiento facial por foto:** Compatible con HTTP local (no requiere `getUserMedia` en vivo), corrige automáticamente la orientación EXIF de fotos móviles, rechaza imágenes sin rostro y bloquea registros duplicados.
- **Control por voz (`/voice.html`):** Soporta dictado en español (`es-PE`) y modo texto manual con comandos como *"Abrir puerta"*, *"Cerrar puerta"*, *"Encender techo de sala al 60%"*, *"Prender televisor"*, *"Apagar aire"* o *"Apagar todo"*.
- **Sensor de palmadas:** Detecta 1, 2 o 3 palmadas en una ventana de 700 ms (con antirrebote de 150 ms) para alternar la puerta o cualquiera de los 14 dispositivos, sincronizando el cambio hacia el backend y el LCD.
- **Patrones sonoros del buzzer:** `1` puerta abierta, `2` puerta cerrada, `3` acceso/registro exitoso, `4` error facial, `5` apagar todo, `7` acción por palmada ejecutada, `9` WiFi conectado con IP asignada.