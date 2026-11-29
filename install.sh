
#!/usr/bin/env bash
set -Eeuo pipefail

REPO="https://hyperstudiosx.github.io/hfxsystem"
KEYRING="/usr/share/keyrings/hfxsystem-archive-keyring.gpg"
SOURCE="/etc/apt/sources.list.d/hfxsystem.sources"

if [[ "$EUID" -ne 0 ]]; then
    echo "Please run: sudo bash install.sh"
    exit 1
fi

echo "================================"
echo "     HFXSystem APT Installer"
echo "================================"

apt-get update
apt-get install -y ca-certificates curl

TMP_KEY="$(mktemp)"
trap 'rm -f "$TMP_KEY"' EXIT

echo "[1/3] Downloading repository signing key..."

curl -fsSL \
    "$REPO/hfxsystem-archive-keyring.gpg" \
    -o "$TMP_KEY"

install -D -m 0644 "$TMP_KEY" "$KEYRING"

echo "[2/3] Configuring APT repository..."

cat > "$SOURCE" <<EOF
Types: deb
URIs: $REPO
Suites: stable
Components: main
Architectures: amd64
Signed-By: $KEYRING
EOF

echo "[3/3] Installing HFXSystem..."

apt-get update
apt-get install -y hfxsystem

echo
echo "HFXSystem installation completed!"
echo "Run: hfxsystem"
