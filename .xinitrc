#!/bin/sh
export PATH="$HOME/.local/bin:$PATH"
[ ! -r "$HOME/.config/xsession-local" ] || . "$HOME/.config/xsession-local"
if [ -z "$DBUS_SESSION_BUS_ADDRESS" ]; then
    eval "$(dbus-launch --sh-syntax --exit-with-session)"
fi
dbus-update-activation-environment --systemd DISPLAY XAUTHORITY
xset s off -dpms
xset r rate 250 50
xset s noblank
setxkbmap -option ctrl:nocaps
xcape -e 'Control_L=Escape'
if [ -n "$REDSHIFT_LOCATION" ]; then redshift -l "$REDSHIFT_LOCATION" -t 6500:3000 & fi
wall="${WALLPAPER:-$HOME/.local/share/desktop.png}"
[ -f "$wall" ] || wall="$HOME/.local/share/wallpaper.jpg"
wal -i "$wall" || feh --bg-fill "$wall"
if command -v betterlockscreen >/dev/null; then
    [ -d "$HOME/.cache/betterlockscreen/current" ] || betterlockscreen -u "$wall"
    xss-lock -- betterlockscreen -l &
else
    xss-lock -- i3lock -n &
fi
exec startdwm
