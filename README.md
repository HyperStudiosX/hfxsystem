
# HFXSystem

**HFXSystem** is a neon-themed Linux system information utility inspired by Neofetch.

It displays useful system information directly inside your terminal with a custom HFX ASCII logo.

## Features

- Custom HFX ASCII logo
- Operating system information
- Hostname and kernel
- System uptime
- CPU information
- GPU detection
- RAM usage and percentage
- Disk usage and percentage
- Network IP information
- Shell information
- Installed package count
- Terminal color palette
- Neon terminal colors
- No-color mode

## Preview

Run:

```bash
hfxsystem
```

## Requirements

- Ubuntu or Debian-based Linux
- C++17 compiler
- CMake 3.16+
- dpkg and dpkg-deb

## Build from source

Clone the repository:

```bash
git clone https://github.com/YOUR_USERNAME/HFXSystem.git
cd HFXSystem
```

Install build dependencies:

```bash
sudo apt update
sudo apt install build-essential cmake dpkg-dev git -y
```

Make the build script executable:

```bash
chmod +x build-deb.sh
```

Build the Debian package:

```bash
./build-deb.sh
```

The generated `.deb` package will appear in the project root.

## Install

Install the generated package:

```bash
sudo apt install ./hfxsystem_1.0.0_amd64.deb
```

Run HFXSystem:

```bash
hfxsystem
```

## Commands

| Command | Description |
|---|---|
| `hfxsystem` | Display system information |
| `hfxsystem --help` | Show help |
| `hfxsystem --version` | Show version |
| `hfxsystem --no-color` | Disable colors |
| `hfxsystem --logo` | Display only the logo |

## Project Structure

```text
HFXSystem/
├── src/
│   └── main.cpp
├── packaging/
│   ├── control
│   └── hfxsystem.1
├── .github/
│   └── workflows/
│       └── release.yml
├── CMakeLists.txt
├── build-deb.sh
└── README.md
```

## Releases

GitHub Actions automatically builds an AMD64 Debian package when a version tag is pushed.

Example:

```bash
git tag v1.0.0
git push origin v1.0.0
```

The generated `.deb` package will be attached to the GitHub Release.

## APT Installation

A GitHub Release containing `.deb` files does not automatically create an APT repository.

A signed APT repository and repository configuration must be published separately before users can install HFXSystem using:

```bash
sudo apt update
sudo apt install hfxsystem
```

## License

MIT License.

## Author

**HyperForgeX**
