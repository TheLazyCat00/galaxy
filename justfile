windows := "x86_64-windows-gnu"

# list the recipes
default:
    @just --list

# build for windows and run it from wsl
windows:
    zane run galaxy --target {{windows}}

# build the optimized windows program, to share
release-windows:
    zane build galaxy --target {{windows}}
