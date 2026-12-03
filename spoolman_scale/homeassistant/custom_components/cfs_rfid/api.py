"""SSH access to the Creality printer's tn_data.json."""

from __future__ import annotations

import asyncio
import json
import logging

import asyncssh

from .const import SSH_PASSWORDS, TN_DATA_PATH

_LOGGER = logging.getLogger(__name__)


class InvalidAuthError(Exception):
    """Raised when none of the known printer passwords is accepted."""


class InvalidDataError(Exception):
    """Raised when tn_data.json does not have the expected structure."""


def parse_tn_data(raw: str) -> dict[str, str]:
    """Return the four RFID strings for CFS Box 1 (T1, slots A-D)."""
    try:
        payload = json.loads(raw)
    except json.JSONDecodeError as err:
        raise InvalidDataError("tn_data.json is not valid JSON") from err

    base_data = payload.get("base_data") if isinstance(payload, dict) else None
    if not isinstance(base_data, dict):
        raise InvalidDataError("tn_data.json has no base_data object")

    # T1 represents CFS Box 1. Other boxes (T2-T4) are intentionally ignored.
    box_data = base_data.get("T1")
    if not isinstance(box_data, dict):
        raise InvalidDataError("Missing T1 data")

    # HUFI: The firmware field is spelled 'vender'; keep the complete value.
    values = box_data.get("vender")
    if not isinstance(values, list) or len(values) < 4:
        raise InvalidDataError("T1.vender must contain four slots")

    result: dict[str, str] = {}
    for slot_index, slot_name in enumerate(("A", "B", "C", "D")):
        value = values[slot_index]
        if not isinstance(value, str) or not value:
            raise InvalidDataError(f"T1 slot {slot_name} has an invalid RFID value")
        result[f"T1_{slot_name}"] = value

    return result


async def async_read_tn_data(host: str) -> dict[str, str]:
    """Read and parse tn_data.json over SSH, trying the CFSync password list."""
    last_auth_error: Exception | None = None

    for password in SSH_PASSWORDS:
        try:
            # HUFI: known_hosts=None matches CFSync's SSH behavior for the printer.
            async with asyncssh.connect(
                host,
                username="root",
                password=password,
                known_hosts=None,
                connect_timeout=5,
            ) as connection:
                result = await connection.run(f"cat {TN_DATA_PATH}", check=True)
                return parse_tn_data(result.stdout)

        except asyncssh.PermissionDenied as err:
            last_auth_error = err
            continue
        except (asyncssh.Error, OSError, asyncio.TimeoutError, InvalidDataError):
            raise

    _LOGGER.error("All known root passwords were rejected by printer %s", host)
    raise InvalidAuthError("None of the known root passwords was accepted") from last_auth_error
