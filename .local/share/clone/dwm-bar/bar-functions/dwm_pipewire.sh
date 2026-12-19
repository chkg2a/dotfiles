#!/bin/sh

# Dependencies: pipewire, wireplumber (wpctl)

dwm_pipewire () {
    printf "%s" "$SEP1"

    # Get volume + mute from default sink
    INFO=$(wpctl get-volume @DEFAULT_AUDIO_SINK@)

    # Extract values
    VOL=$(printf "%s" "$INFO" | awk '{print int($2 * 100)}')
    MUTE=$(printf "%s" "$INFO" | grep -o '\[MUTED\]')

    if [ "$IDENTIFIER" = "unicode" ]; then
        if [ -n "$MUTE" ] || [ "$VOL" -eq 0 ]; then
            printf "🔇"
        elif [ "$VOL" -le 33 ]; then
            printf "🔈 %s%%" "$VOL"
        elif [ "$VOL" -le 66 ]; then
            printf "🔉 %s%%" "$VOL"
        else
            printf "🔊 %s%%" "$VOL"
        fi
    else
        if [ -n "$MUTE" ] || [ "$VOL" -eq 0 ]; then
            printf "MUTE"
        else
            printf "VOL %s%%" "$VOL"
        fi
    fi

    printf "%s\n" "$SEP2"
}

dwm_pipewire
