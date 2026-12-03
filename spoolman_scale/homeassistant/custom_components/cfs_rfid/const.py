"""Constants for the Creality CFS integration."""

DOMAIN = "cfs_rfid"
SERVICE_DOMAIN = "creality_cfs"
SERVICE_REFRESH_RFID = "refresh_rfid"
PLATFORMS = ["sensor"]

CONF_HOST = "host"

TN_DATA_PATH = "/mnt/UDISK/creality/userdata/box/tn_data.json"

# HUFI: The printer reports this firmware root password to the user.
# Keep it out of the config entry; do not try obsolete CFSync fallback passwords.
SSH_PASSWORDS = ("creality_2024",)
