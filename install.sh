
#!/usr/bin/env bash
set -Eeuo pipefail

REPO="https://raw.githubusercontent.com/HyperStudiosX/hfxsystem/gh-pages"
KEYRING="/usr/share/keyrings/hfxsystem-archive-keyring.gpg"
SOURCE="/etc/apt/sources.list.d/hfxsystem.sources"

if [[ "$EUID" -ne 0 ]]; then
    echo "Run using: sudo bash install.sh"
    exit 1
fi

echo "Installing HFXSystem APT repository..."

apt-get update
apt-get install -y ca-certificates curl

TMP_KEY="$(mktemp)"
trap 'rm -f "$TMP_KEY"' EXIT

curl -fsSL "$REPO/hfxsystem-archive-keyring.gpg" -o "$TMP_KEY"

install -m 0644 "$TMP_KEY" "$KEYRING"

cat > "$SOURCE" <<EOF
Types: deb
URIs: $REPO
Suites: ./
Components: main
Architectures: amd64
Signed-By: $KEYRING
EOF

apt-get update

echo "Installing HFXSystem..."
apt-get install -y hfxsystem

echo "HFXSystem installed successfully!"
echo "Run: hfxsystem"
