#!/bin/sh

dwm_backlight () {
    printf "%s" "$SEP1"

    BL_DIR="/sys/class/backlight"
    DEV=$(ls "$BL_DIR" 2>/dev/null | head -n 1)

    # No backlight device (desktop / VM)
    if [ -z "$DEV" ]; then
        printf "☀ N/A"
        printf "%s\n" "$SEP2"
        return
    fi

    BRIGHTNESS=$(cat "$BL_DIR/$DEV/brightness" 2>/dev/null)
    MAX=$(cat "$BL_DIR/$DEV/max_brightness" 2>/dev/null)

    # Prevent division errors
    if [ -z "$BRIGHTNESS" ] || [ -z "$MAX" ] || [ "$MAX" -eq 0 ]; then
        printf "☀ ?"
        printf "%s\n" "$SEP2"
        return
    fi

    PERCENT=$((BRIGHTNESS * 100 / MAX))

    printf "☀ %s%%" "$PERCENT"
    printf "%s\n" "$SEP2"
}

dwm_backlight
