"""Config flow for Creality CFS RFID."""

from __future__ import annotations

import logging

import asyncssh
import voluptuous as vol

from homeassistant import config_entries
from homeassistant.const import CONF_HOST
from homeassistant.data_entry_flow import FlowResult

from .api import InvalidAuthError, InvalidDataError, async_read_tn_data
from .const import DOMAIN

_LOGGER = logging.getLogger(__name__)


class CFSRFIDConfigFlow(config_entries.ConfigFlow, domain=DOMAIN):
    """Configure the printer host used for the CFS RFID reader."""

    VERSION = 1

    async def async_step_user(
        self, user_input: dict[str, str] | None = None
    ) -> FlowResult:
        """Ask for the printer IP address and verify SSH access."""
        errors: dict[str, str] = {}

        if user_input is not None:
            host = user_input[CONF_HOST].strip()
            try:
                await async_read_tn_data(host)
            except InvalidAuthError:
                errors["base"] = "invalid_auth"
            except (InvalidDataError, asyncssh.Error, OSError, TimeoutError) as err:
                _LOGGER.debug("CFS RFID setup failed for %s: %s", host, err)
                errors["base"] = "cannot_connect"
            except Exception:
                _LOGGER.exception("Unexpected error while setting up CFS RFID")
                errors["base"] = "unknown"
            else:
                await self.async_set_unique_id(host.lower())
                self._abort_if_unique_id_configured()
                return self.async_create_entry(
                    title=f"Creality CFS RFID ({host})",
                    data={CONF_HOST: host},
                )

        schema = vol.Schema({vol.Required(CONF_HOST): str})
        return self.async_show_form(
            step_id="user",
            data_schema=schema,
            errors=errors,
        )
