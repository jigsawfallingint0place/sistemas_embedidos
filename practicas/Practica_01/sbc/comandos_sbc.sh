#!/usr/bin/env bash
set -eu
if [ -r /proc/device-tree/model ]; then tr -d '\000' </proc/device-tree/model; echo; fi
uname -m; nproc; free -h; df -h /; hostname -I
if command -v vcgencmd >/dev/null; then vcgencmd measure_temp; fi
python3 -m venv ~/venv7bm1
source ~/venv7bm1/bin/activate
python -m pip install numpy
python "$(dirname "$0")/p01_benchmark_sbc.py"
