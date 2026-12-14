#!/usr/bin/env bash
set -euo pipefail
sudo apt install -y mosquitto mosquitto-clients
if [ -e /etc/mosquitto/passwd ]; then sudo mosquitto_passwd /etc/mosquitto/passwd eq7; else sudo mosquitto_passwd -c /etc/mosquitto/passwd eq7; fi
sudo chown mosquitto:mosquitto /etc/mosquitto/passwd
sudo chmod 0700 /etc/mosquitto/passwd
sudo install -m 644 "$(dirname "$0")/7bm1.conf" /etc/mosquitto/conf.d/7bm1.conf
sudo systemctl restart mosquitto
sudo systemctl status mosquitto --no-pager
hostname -I
