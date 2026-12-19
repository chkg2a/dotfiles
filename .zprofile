export ANDROID_HOME="$HOME/Android/Sdk"
export PATH="$HOME/.local/bin:$PATH:$ANDROID_HOME/emulator:$ANDROID_HOME/platform-tools"
if [[ -z $DISPLAY && $(tty) == /dev/tty1 ]]; then
    exec startx "${XINITRC:-$HOME/.xinitrc}"
fi
