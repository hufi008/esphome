"""Creality CFS integration."""

from __future__ import annotations

from homeassistant.config_entries import ConfigEntry
from homeassistant.core import HomeAssistant, HomeAssistantError, ServiceCall

from .const import (
    CONF_HOST,
    DOMAIN,
    PLATFORMS,
    SERVICE_DOMAIN,
    SERVICE_REFRESH_RFID,
)
from .coordinator import CFSRFIDCoordinator

type CFSRFIDConfigEntry = ConfigEntry[CFSRFIDCoordinator]


async def async_setup_entry(hass: HomeAssistant, entry: CFSRFIDConfigEntry) -> bool:
    """Set up CFS from a config entry without polling the printer."""
    coordinator = CFSRFIDCoordinator(hass, entry.data[CONF_HOST])

    hass.data.setdefault(DOMAIN, {})[entry.entry_id] = coordinator

    if not hass.services.has_service(SERVICE_DOMAIN, SERVICE_REFRESH_RFID):

        async def async_refresh_rfid(_: ServiceCall) -> None:
            """Refresh RFID data for every configured CFS integration."""
            coordinators = hass.data.get(DOMAIN, {})
            if not coordinators:
                raise HomeAssistantError("No Creality CFS printer is configured")

            for current_coordinator in coordinators.values():
                await current_coordinator.async_refresh()
                if not current_coordinator.last_update_success:
                    raise HomeAssistantError(
                        f"Could not refresh CFS RFID data from {current_coordinator.host}"
                    )

        hass.services.async_register(
            SERVICE_DOMAIN,
            SERVICE_REFRESH_RFID,
            async_refresh_rfid,
        )

    await hass.config_entries.async_forward_entry_setups(entry, PLATFORMS)
    return True


async def async_unload_entry(hass: HomeAssistant, entry: CFSRFIDConfigEntry) -> bool:
    """Unload the CFS integration."""
    if not await hass.config_entries.async_unload_platforms(entry, PLATFORMS):
        return False

    hass.data[DOMAIN].pop(entry.entry_id)
    if not hass.data[DOMAIN]:
        hass.data.pop(DOMAIN)
        hass.services.async_remove(SERVICE_DOMAIN, SERVICE_REFRESH_RFID)
    return True
