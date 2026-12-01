"""Coordinator for on-demand Creality CFS RFID data."""

from __future__ import annotations

import logging

from homeassistant.core import HomeAssistant
from homeassistant.helpers.update_coordinator import (
    DataUpdateCoordinator,
    UpdateFailed,
)

from .api import InvalidAuthError, InvalidDataError, async_read_tn_data
from .const import DOMAIN

_LOGGER = logging.getLogger(__name__)


class CFSRFIDCoordinator(DataUpdateCoordinator[dict[str, str]]):
    """Fetch the four RFID strings for CFS Box 1 only when requested."""

    def __init__(self, hass: HomeAssistant, host: str) -> None:
        self.host = host
        super().__init__(
            hass,
            _LOGGER,
            name=f"{DOMAIN}_{host}",
            update_interval=None,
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
