windows := "x86_64-windows-gnu"

# list the recipes
default:
    @just --list

# WSLENV hands the path of zane's optimized build on to the windows program

# build for windows and run it from wsl
windows:
    WSLENV="ZANE_TIER_UP/p:${WSLENV:-}" zane run app --target {{windows}}

# build the optimized windows program, to share
release-windows:
    zane build app --target {{windows}}
