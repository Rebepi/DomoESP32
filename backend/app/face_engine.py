import io
import threading
import urllib.request
from pathlib import Path
from typing import Any

import cv2
import numpy as np
from PIL import Image, ImageOps


YUNET_FILENAME = "face_detection_yunet_2023mar.onnx"
SFACE_FILENAME = "face_recognition_sface_2021dec.onnx"

YUNET_URL = (
    "https://github.com/opencv/opencv_zoo/raw/main/models/"
    "face_detection_yunet/face_detection_yunet_2023mar.onnx"
)
SFACE_URL = (
    "https://github.com/opencv/opencv_zoo/raw/main/models/"
    "face_recognition_sface/face_recognition_sface_2021dec.onnx"
)


class FaceDetectionError(ValueError):
    pass


class FaceEngine:
    def __init__(
        self,
        models_dir: str,
        score_threshold: float = 0.75,
        cosine_threshold: float = 0.363,
    ) -> None:
        self.models_dir = Path(models_dir)
        self.models_dir.mkdir(parents=True, exist_ok=True)
        self.score_threshold = score_threshold
        self.cosine_threshold = cosine_threshold
        self._lock = threading.Lock()
        self._detector: Any = None
        self._recognizer: Any = None

    def ensure_models(self) -> tuple[Path, Path]:
        yunet_path = self.models_dir / YUNET_FILENAME
        sface_path = self.models_dir / SFACE_FILENAME
        if not yunet_path.exists():
            self._download_file(YUNET_URL, yunet_path)
        if not sface_path.exists():
            self._download_file(SFACE_URL, sface_path)
        return yunet_path, sface_path

    def _download_file(self, url: str, target: Path) -> None:
        tmp_path = target.with_suffix(".tmp")
        urllib.request.urlretrieve(url, tmp_path)
        tmp_path.replace(target)

    def load(self) -> None:
        with self._lock:
            if self._detector is not None and self._recognizer is not None:
                return
            yunet_path, sface_path = self.ensure_models()
            self._detector = cv2.FaceDetectorYN.create(
                str(yunet_path),
                "",
                (320, 320),
                self.score_threshold,
                0.3,
                5000,
            )
            self._recognizer = cv2.FaceRecognizerSF.create(str(sface_path), "")

    def _decode_image(self, image_bytes: bytes) -> np.ndarray:
        if not image_bytes:
            raise FaceDetectionError("La imagen proporcionada esta vacia.")
        try:
            with Image.open(io.BytesIO(image_bytes)) as img:
                img = ImageOps.exif_transpose(img).convert("RGB")
                max_side = 1280
                if max(img.width, img.height) > max_side:
                    img.thumbnail((max_side, max_side), Image.Resampling.LANCZOS)
                rgb = np.asarray(img, dtype=np.uint8)
        except Exception as exc:
            raise FaceDetectionError("No se pudo decodificar la imagen.") from exc
        return cv2.cvtColor(rgb, cv2.COLOR_RGB2BGR)

    def extract_embedding(self, image_bytes: bytes) -> list[float]:
        bgr = self._decode_image(image_bytes)
        self.load()
        height, width = bgr.shape[:2]
        with self._lock:
            self._detector.setInputSize((width, height))
            _, faces = self._detector.detect(bgr)
            if faces is None or len(faces) == 0:
                raise FaceDetectionError("No se detecto ningun rostro valido en la imagen.")
            best_face = max(faces, key=lambda row: float(row[2]) * float(row[3]))
            aligned = self._recognizer.alignCrop(bgr, best_face)
            feature = self._recognizer.feature(aligned)
        vec = np.asarray(feature, dtype=np.float32).reshape(-1)
        norm = float(np.linalg.norm(vec))
        if norm > 0.0:
            vec = vec / norm
        return [float(x) for x in vec.tolist()]

    def cosine_similarity(self, emb_a: list[float], emb_b: list[float]) -> float:
        vec_a = np.asarray(emb_a, dtype=np.float32).reshape(-1)
        vec_b = np.asarray(emb_b, dtype=np.float32).reshape(-1)
        denom = float(np.linalg.norm(vec_a) * np.linalg.norm(vec_b))
        if denom == 0.0:
            return 0.0
        return float(np.dot(vec_a, vec_b) / denom)

    def find_best_match(
        self,
        embedding: list[float],
        candidates: list[dict[str, Any]],
    ) -> tuple[dict[str, Any] | None, float]:
        best_user: dict[str, Any] | None = None
        best_score = -1.0
        for user in candidates:
            score = self.cosine_similarity(embedding, user["embedding"])
            if score > best_score:
                best_score = score
                best_user = user
        if best_user is not None and best_score >= self.cosine_threshold:
            return best_user, best_score
        return None, best_score