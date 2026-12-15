DIMMABLE_DEVICES: tuple[str, ...] = (
    "sala_techo",
    "dorm_techo",
    "cocina_techo",
    "bano_techo",
    "ext_entrada",
    "ext_jardin",
)

DIGITAL_DEVICES: tuple[str, ...] = (
    "sala_lampara",
    "sala_tv",
    "sala_ventilador",
    "dorm_lampara",
    "dorm_ac",
    "dorm_ventilador",
    "cocina_extractor",
    "bano_extractor",
)

ALL_DEVICES: tuple[str, ...] = DIMMABLE_DEVICES + DIGITAL_DEVICES
DIMMABLE_SET: frozenset[str] = frozenset(DIMMABLE_DEVICES)
ALL_DEVICES_SET: frozenset[str] = frozenset(ALL_DEVICES)