"""Constants for the CFS RFID integration."""

from datetime import timedelta

DOMAIN = "cfs_rfid"
PLATFORMS = ["sensor"]

CONF_HOST = "host"

UPDATE_INTERVAL = timedelta(seconds=5)
TN_DATA_PATH = "/mnt/UDISK/creality/userdata/box/tn_data.json"

# HUFI: The printer reports this firmware root password to the user.
# Keep it out of the config entry; do not try obsolete CFSync fallback passwords.
SSH_PASSWORDS = ("creality_2024",)
