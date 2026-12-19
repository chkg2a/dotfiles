#!/bin/sh
exec flock -n "${XDG_RUNTIME_DIR:-$HOME}/dwm-bar.lock" "$HOME/.local/share/clone/dwm-bar/dwm_bar.sh"
