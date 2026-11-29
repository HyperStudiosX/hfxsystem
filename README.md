
# HFXSystem

**HFXSystem** is a neon-themed Linux system information utility inspired by Neofetch.

It displays useful system information directly in your terminal with a custom HFX ASCII logo.

## Features

- Custom HFX ASCII logo
- Operating system, hostname and kernel information
- System uptime
- CPU and GPU detection
- RAM and disk usage
- Network information
- Shell information
- Installed package count
- Neon terminal colors
- No-color mode

## Build from source

### Requirements

- Ubuntu or Debian-based Linux
- C++17 compiler
- CMake 3.16+
- Git

### Install dependencies

```bash
sudo apt update
sudo apt install -y build-essential cmake git
```

### Clone the repository

```bash
git clone https://github.com/HyperStudiosX/hfxsystem.git
cd hfxsystem
```

### Compile

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
```

### Install

```bash
sudo cmake --install build
```

### Run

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
| `hfxsystem --logo` | Logo option |

## Debian packaging

HFXSystem includes Debian packaging metadata in the `debian/` directory.

The source package is configured to use the `3.0 (quilt)` format.

## Official APT availability

The long-term goal is to make HFXSystem available through official Debian and Ubuntu repositories, so users can install it with:

```bash
sudo apt update
sudo apt install hfxsystem
```

This requires package review and acceptance into the distribution repositories. A GitHub release or custom APT repository does not automatically make it available in official repositories.

## Repository

https://github.com/HyperStudiosX/hfxsystem

## License

MIT License.

## Author

HyperForgeX
