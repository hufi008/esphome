"""Creality CFS RFID integration for the Spoolman Scale project."""

from __future__ import annotations

from homeassistant.config_entries import ConfigEntry
from homeassistant.core import HomeAssistant

from .const import CONF_HOST, DOMAIN, PLATFORMS
from .coordinator import CFSRFIDCoordinator

type CFSRFIDConfigEntry = ConfigEntry[CFSRFIDCoordinator]


async def async_setup_entry(hass: HomeAssistant, entry: CFSRFIDConfigEntry) -> bool:
    """Set up CFS RFID from a config entry."""
    coordinator = CFSRFIDCoordinator(hass, entry.data[CONF_HOST])
    await coordinator.async_config_entry_first_refresh()

    hass.data.setdefault(DOMAIN, {})[entry.entry_id] = coordinator
    await hass.config_entries.async_forward_entry_setups(entry, PLATFORMS)
    return True


async def async_unload_entry(hass: HomeAssistant, entry: CFSRFIDConfigEntry) -> bool:
    """Unload the CFS RFID config entry."""
    if not await hass.config_entries.async_unload_platforms(entry, PLATFORMS):
        return False

    hass.data[DOMAIN].pop(entry.entry_id)
    if not hass.data[DOMAIN]:
        hass.data.pop(DOMAIN)
    return True
