"""Text sensors exposing the raw RFID strings for Creality CFS Box 1."""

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
    """Create one text sensor for each of the four slots in CFS Box 1."""
    coordinator: CFSRFIDCoordinator = hass.data[DOMAIN][entry.entry_id]
    async_add_entities(
        CFSRFIDSensor(coordinator, entry, slot)
        for slot in SLOTS
    )


class CFSRFIDSensor(CoordinatorEntity[CFSRFIDCoordinator], SensorEntity):
    """Expose one unmodified RFID string."""

    _attr_has_entity_name = True
    _attr_icon = "mdi:nfc"

    def __init__(
        self,
        coordinator: CFSRFIDCoordinator,
        entry: ConfigEntry,
        slot: str,
    ) -> None:
        super().__init__(coordinator)
        self._key = f"T1_{slot}"
        self._attr_unique_id = f"{entry.entry_id}_{self._key.lower()}_rfid"
        self._attr_name = f"CFS Box 1 Slot {SLOTS.index(slot) + 1} RFID"
        self._attr_device_info = DeviceInfo(
            identifiers={(DOMAIN, entry.entry_id)},
            name="k2plus_e3ba",
            manufacturer="Creality",
            model="CFS RFID data",
        )

    @property
    def native_value(self) -> str | None:
        """Return the raw firmware string, or None until the first manual refresh."""
        if self.coordinator.data is None:
            return None
        return self.coordinator.data[self._key]
