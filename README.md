# Arch X11 desktop

Install with the [companion installer](https://github.com/chkg2a/dot-install) on a bootable Arch system.

```bash
git clone --depth 1 https://github.com/chkg2a/dot-install.git ~/dot-install
bash ~/dot-install/installer.sh
```

X starts on tty1. The startdwm launcher restarts dwm on failure and respects normal logout. The active sources are dwm-small and dwm-bar. The editable [flexipatch configuration](https://github.com/chkg2a/dwm-flexipatch) and [Neovim configuration](https://github.com/chkg2a/nvim-scratch) are maintained separately. This checkout includes the finalized sources and editor snapshot.

Only commands listed in bin.list are installed. Screenshots default to ~/Pictures/Screenshots. Use SCREENSHOT_DIR to change the destination. Run cleanup and compression tools manually after reviewing their options.

Keep local settings out of Git. Use ~/.config/xsession-local for WALLPAPER, REDSHIFT_LOCATION and optional exported NOTES_DIR. Shell-only settings go in ~/.config/zsh-private.zsh. Keep both files private. Editor activity sharing is disabled by default.
