#!/bin/sh

dwm_battery () {
    # Auto-detect battery
    BAT=$(ls /sys/class/power_supply/ | grep '^BAT' | head -n 1)

    printf "%s" "$SEP1"

    # If no battery (desktop, VM, etc.)
    if [ -z "$BAT" ] || [ ! -d "/sys/class/power_supply/$BAT" ]; then
        printf "🔋 N/A"
        printf "%s\n" "$SEP2"
        return
    fi

    CAPACITY_FILE="/sys/class/power_supply/$BAT/capacity"
    STATUS_FILE="/sys/class/power_supply/$BAT/status"

    # Safe reads
    CHARGE=$(cat "$CAPACITY_FILE" 2>/dev/null)
    STATUS=$(cat "$STATUS_FILE" 2>/dev/null)

    # Fallback if something fails
    [ -z "$CHARGE" ] && CHARGE="?"
    [ -z "$STATUS" ] && STATUS="Unknown"

    if [ "$IDENTIFIER" = "unicode" ]; then
        if [ "$STATUS" = "Charging" ]; then
            printf "🔌 %s%%" "$CHARGE"
        else
            printf "🔋 %s%%" "$CHARGE"
        fi
    else
        printf "BAT %s%%" "$CHARGE"
    fi

    printf "%s\n" "$SEP2"
}

dwm_battery
