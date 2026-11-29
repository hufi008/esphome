"""Text sensors exposing the raw Creality CFS RFID strings."""

from __future__ import annotations

from homeassistant.components.sensor import SensorEntity
from homeassistant.config_entries import ConfigEntry
from homeassistant.core import HomeAssistant
from homeassistant.helpers.device_registry import DeviceInfo
from homeassistant.helpers.entity_platform import AddEntitiesCallback
from homeassistant.helpers.update_coordinator import CoordinatorEntity

from .const import DOMAIN
from .coordinator import CFSRFIDCoordinator

SLOTS = ("A", "B", "C", "D")


async def async_setup_entry(
    hass: HomeAssistant,
    entry: ConfigEntry,
    async_add_entities: AddEntitiesCallback,
) -> None:
    """Create one text sensor for each of the 16 CFS slots."""
    coordinator: CFSRFIDCoordinator = hass.data[DOMAIN][entry.entry_id]
    async_add_entities(
        CFSRFIDSensor(coordinator, entry, box_number, slot)
        for box_number in range(1, 5)
        for slot in SLOTS
    )


class CFSRFIDSensor(CoordinatorEntity[CFSRFIDCoordinator], SensorEntity):
    """Expose one unmodified RFID string."""

    _attr_has_entity_name = False
    _attr_icon = "mdi:nfc"

    def __init__(
        self,
        coordinator: CFSRFIDCoordinator,
        entry: ConfigEntry,
        box_number: int,
        slot: str,
    ) -> None:
        super().__init__(coordinator)
        self._key = f"T{box_number}_{slot}"
        self._attr_unique_id = f"{entry.entry_id}_{self._key.lower()}_rfid"
        self._attr_name = f"K2Plus CFS Box {box_number} Slot {SLOTS.index(slot) + 1} RFID"
        self._attr_device_info = DeviceInfo(
            identifiers={(DOMAIN, entry.entry_id)},
            name="Spoolman Waage – Creality CFS",
            manufacturer="Creality",
            model="CFS RFID data",
        )

    @property
    def native_value(self) -> str:
        """Return the raw firmware string without decoding or modifying it."""
        return self.coordinator.data[self._key]
