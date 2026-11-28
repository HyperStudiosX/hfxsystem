
#!/usr/bin/env bash
set -Eeuo pipefail

REPO_URL="https://hyperstudiosx.github.io/hfxsystem"
KEYRING="/usr/share/keyrings/hfxsystem-archive-keyring.gpg"
SOURCE_FILE="/etc/apt/sources.list.d/hfxsystem.list"

if [[ "$EUID" -ne 0 ]]; then
    echo "Please run this script with sudo:"
    echo "sudo bash install.sh"
    exit 1
fi

echo "Installing HFXSystem APT repository..."

apt-get update
apt-get install -y ca-certificates curl

TEMP_KEY="$(mktemp)"
trap 'rm -f "$TEMP_KEY"' EXIT

curl -fsSL \
    "$REPO_URL/hfxsystem-archive-keyring.gpg" \
    -o "$TEMP_KEY"

install -D -m 0644 "$TEMP_KEY" "$KEYRING"

echo "deb [arch=amd64 signed-by=$KEYRING] $REPO_URL stable main" \
    > "$SOURCE_FILE"

apt-get update

echo "Installing HFXSystem..."
apt-get install -y hfxsystem

echo
echo "HFXSystem installation completed!"
echo "Run: hfxsystem"
