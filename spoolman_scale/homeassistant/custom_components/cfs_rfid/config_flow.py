"""Config flow for Creality CFS."""

from __future__ import annotations

import voluptuous as vol

from homeassistant import config_entries
from homeassistant.const import CONF_HOST
from homeassistant.data_entry_flow import FlowResult

from .const import DOMAIN


class CFSRFIDConfigFlow(config_entries.ConfigFlow, domain=DOMAIN):
    """Configure the printer host without contacting the printer."""

    VERSION = 1

    async def async_step_user(
        self, user_input: dict[str, str] | None = None
    ) -> FlowResult:
        """Store the printer IP address; SSH is used only by the refresh service."""
        if user_input is not None:
            host = user_input[CONF_HOST].strip()
            await self.async_set_unique_id(host.lower())
            self._abort_if_unique_id_configured()
            return self.async_create_entry(
                title=f"Creality CFS ({host})",
                data={CONF_HOST: host},
            )

        schema = vol.Schema({vol.Required(CONF_HOST): str})
        return self.async_show_form(
            step_id="user",
            data_schema=schema,
        )
