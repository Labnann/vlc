#!/bin/bash

# Paths
THIS_SCRIPT_DIR="$(realpath "$(dirname "$0")")"
VLC_SRCPATH="$(realpath "$THIS_SCRIPT_DIR/../../../")"
FLATPAK_BUILD_DIR="$VLC_SRCPATH/flatpak-build"

# Private utility functions
apply_patches() {
  echo "Applying patches from $THIS_SCRIPT_DIR"
  for patch in "$THIS_SCRIPT_DIR"/*.patch; do
    patch -p1 < "$patch"
  done
}

unapply_patches() {
  echo "Cleaning up applied patches"
  cd "$VLC_SRCPATH" || exit 1
  for patch in "$THIS_SCRIPT_DIR"/*.patch; do
    patch -R -p1 < "$patch"
  done
}

# Sandbox runner
run_command() {
  apply_patches
  flatpak-builder --run \
    --socket=pulseaudio \
    --device=all \
    "$FLATPAK_BUILD_DIR/flatpak-build-dir" \
    "$THIS_SCRIPT_DIR/vlc-flatpak.yaml" \
    "$@"
  unapply_patches
}

# Help text
print_help() {
  echo "Usage: $0 <subcommand> [options]"
  echo
  echo "Subcommands:"
  echo "  shell [-c <command>]   Run a shell or command inside Flatpak sandbox"
  echo "  build                  Build the Flatpak app"
  echo "  clean                  Remove build directory"
  echo "  help                   Show this help message"
}


check_built() {
  if [[ ! -d "$FLATPAK_BUILD_DIR" ]]; then
    echo "Error: Build directory does not exist."
    echo "You need to run '$0 install-build' first."
    exit 1
  fi
}

# Subcommand dispatcher
subcommand="$1"
shift || true

case "$subcommand" in
  shell)
    if [[ "$1" == "-c" ]]; then
      shift
      run_command sh -c "$*"
    else
      run_command sh -c 'PS1="[\[\e[38;5;208m\]🛠️ vlc \[\e[32m\]\W\[\e[0m\]] \$ " exec bash --noprofile --norc'
    fi
    ;;
  install-build)
    $THIS_SCRIPT_DIR/build.sh
    ;;
  clean)
    if [[ "$1" != "-f" ]]; then
      echo "Error: 'clean' must be followed by -f to confirm deletion."
      echo "Usage: $0 clean -f"
      exit 1
    fi
    echo "Removing build directory: $FLATPAK_BUILD_DIR"
    rm -rf "$FLATPAK_BUILD_DIR"
    ;;
  make)
    check_built
    run_command sh -c "cd '$FLATPAK_BUILD_DIR/build' && make $*"
    ;;
  contrib-make)
    check_built
    run_command sh -c "cd '$FLATPAK_BUILD_DIR/contrib/contr' && make $*"
    ;;
  help|"")
    print_help
    ;;
  *)
    echo "Unknown subcommand: $subcommand"
    print_help
    exit 1
    ;;
esac

