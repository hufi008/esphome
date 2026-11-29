"""Coordinator for Creality CFS RFID data."""

from __future__ import annotations

import logging

from homeassistant.core import HomeAssistant
from homeassistant.helpers.update_coordinator import (
    DataUpdateCoordinator,
    UpdateFailed,
)

from .api import InvalidAuthError, InvalidDataError, async_read_tn_data
from .const import DOMAIN, UPDATE_INTERVAL

_LOGGER = logging.getLogger(__name__)


class CFSRFIDCoordinator(DataUpdateCoordinator[dict[str, str]]):
    """Fetch the complete RFID string for every CFS slot."""

    def __init__(self, hass: HomeAssistant, host: str) -> None:
        self.host = host
        super().__init__(
            hass,
            _LOGGER,
            name=f"{DOMAIN}_{host}",
            update_interval=UPDATE_INTERVAL,
        )

    async def _async_update_data(self) -> dict[str, str]:
        try:
            return await async_read_tn_data(self.host)
        except InvalidAuthError as err:
            raise UpdateFailed("Root SSH authentication failed") from err
        except InvalidDataError as err:
            raise UpdateFailed(f"Invalid tn_data.json: {err}") from err
        except Exception as err:
            raise UpdateFailed(f"Unable to read tn_data.json: {err}") from err
