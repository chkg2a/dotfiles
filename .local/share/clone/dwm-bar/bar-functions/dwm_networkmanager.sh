#!/bin/sh

dwm_networkmanager () {
    printf "%s" "$SEP1"

    STATUS=$(nmcli -t -f STATE g)

    if [ "$STATUS" != "connected" ]; then
        printf "❌ OFFLINE%s\n" "$SEP2"
        return
    fi

    # Active connection name
    CONNAME=$(nmcli -t -f NAME,DEVICE connection show --active | head -n1 | cut -d: -f1)

    # Private IP
    PRIVATE=$(nmcli -t -f IP4.ADDRESS dev show | grep -m1 'IP4.ADDRESS' | cut -d: -f2 | cut -d/ -f1)

    # Check if WiFi
    WIFI=$(nmcli -t -f TYPE,STATE dev | grep '^wifi:connected')

    if [ -n "$WIFI" ]; then
        # SIGNAL=$(nmcli -t -f IN-USE,SIGNAL dev wifi | grep '^*' | cut -d: -f2)
        printf "%s %s "$CONNAME" "$PRIVATE""
    else
        # Ethernet
        printf "🔌 %s %s" "$PRIVATE" "$CONNAME"
    fi

    printf "%s\n" "$SEP2"
}

dwm_networkmanager
