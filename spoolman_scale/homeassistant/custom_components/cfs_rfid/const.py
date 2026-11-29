"""Constants for the CFS RFID integration."""

from datetime import timedelta

DOMAIN = "cfs_rfid"
PLATFORMS = ["sensor"]

CONF_HOST = "host"

UPDATE_INTERVAL = timedelta(seconds=5)
TN_DATA_PATH = "/mnt/UDISK/creality/userdata/box/tn_data.json"

# HUFI: Reuse the firmware default password candidates already used by CFSync.
# They are tried at runtime and are deliberately not stored in the config entry.
SSH_PASSWORDS = ("creality_2023", "creality_2024", "creality")
