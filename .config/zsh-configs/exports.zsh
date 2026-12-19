#!/bin/sh
export EDITOR="nvim"
export TERMINAL="wezterm"
export BROWSER="brave"
export PATH="$HOME/.local/bin":$PATH
export ANDROID_HOME=$HOME/Android/Sdk
export PATH=$PATH:$ANDROID_HOME/emulator
export PATH=$PATH:$ANDROID_HOME/platform-tools
export PATH="$HOME/.local/bin":$PATH
export PATH="$HOME/.local/share/gem/ruby/3.3.0/bin:$PATH"
export VCPKG_ROOT=~/vcpkg

export BEMOJI_PICKER_CMD="dmenu"
export BEMOJI_CLIP_CMD="xclip -selection clipboard"
export BEMOJI_TYPE_CMD="xdotool key --delay 50 ctrl+shift+v"

export LS_COLORS="di=34:ow=34:tw=34"
#
# export GTK_IM_MODULE=fcitx
# export QT_IM_MODULE=fcitx
# export XMODIFIERS=@im=fcitx
export GTK_IM_MODULE=ibus
export QT_IM_MODULE=ibus
export XMODIFIERS=@im=ibus

export PYENV_ROOT="$HOME/.pyenv"
[[ -d $PYENV_ROOT/bin ]] && export PATH="$PYENV_ROOT/bin:$PATH"
eval "$(pyenv init -)"
