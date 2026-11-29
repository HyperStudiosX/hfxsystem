
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <sstream>
#include <string>
#include <sys/statvfs.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <vector>
#include <cmath>

namespace fs = std::filesystem;

struct Colors {
    bool enabled = true;

    const char* reset   = "\033[0m";
    const char* cyan    = "\033[38;5;99m";
    const char* magenta = "\033[38;5;141m";
    const char* blue    = "\033[38;5;75m";
    const char* purple  = "\033[38;5;135m";
    const char* green   = "\033[38;5;82m";
    const char* yellow  = "\033[38;5;220m";
    const char* red     = "\033[38;5;203m";
    const char* white   = "\033[38;5;255m";
    const char* muted   = "\033[38;5;245m";
    const char* bold    = "\033[1m";

    std::string paint(const char* color,
                      const std::string& value) const {
        if (!enabled) return value;
        return std::string(color) + value + reset;
    }
};

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) return "";

    std::ostringstream out;
    out << file.rdbuf();
    return out.str();
}

std::string trim(std::string s) {
    size_t a = s.find_first_not_of(" \t\r\n\"");
    if (a == std::string::npos) return "";

    size_t b = s.find_last_not_of(" \t\r\n\"");
    return s.substr(a, b - a + 1);
}

std::string osName() {
    std::istringstream in(readFile("/etc/os-release"));
    std::string line;

    while (std::getline(in, line)) {
        if (line.rfind("PRETTY_NAME=", 0) == 0)
            return trim(line.substr(12));
    }

    return "Linux";
}

std::string uptime() {
    std::istringstream in(readFile("/proc/uptime"));
    double seconds = 0;
    in >> seconds;

    long long s = static_cast<long long>(seconds);
    long long days = s / 86400;
    long long hours = (s % 86400) / 3600;
    long long minutes = (s % 3600) / 60;

    std::ostringstream out;

    if (days) out << days << "d ";
    if (hours || days) out << hours << "h ";
    out << minutes << "m";

    return out.str();
}

std::string cpuModel() {
    std::istringstream in(readFile("/proc/cpuinfo"));
    std::string line;

    while (std::getline(in, line)) {
        auto p = line.find(':');

        if (p != std::string::npos &&
            (line.substr(0, p).find("model name") != std::string::npos ||
             line.substr(0, p).find("Hardware") != std::string::npos)) {
            return trim(line.substr(p + 1));
        }
    }

    return "Unknown CPU";
}

int cpuThreads() {
    std::istringstream in(readFile("/proc/cpuinfo"));
    std::string line;
    int count = 0;

    while (std::getline(in, line)) {
        if (line.rfind("processor", 0) == 0)
            ++count;
    }

    return count;
}

std::pair<unsigned long long, unsigned long long> memory() {
    std::istringstream in(readFile("/proc/meminfo"));

    std::string key, unit;
    unsigned long long value;
    unsigned long long total = 0;
    unsigned long long available = 0;

    while (in >> key >> value >> unit) {
        if (key == "MemTotal:")
            total = value * 1024ULL;

        if (key == "MemAvailable:")
            available = value * 1024ULL;
    }

    return {
        total >= available ? total - available : 0,
        total
    };
}

std::pair<unsigned long long, unsigned long long> disk() {
    struct statvfs info{};

    if (statvfs("/", &info) != 0)
        return {0, 0};

    unsigned long long total =
        static_cast<unsigned long long>(info.f_blocks) *
        info.f_frsize;

    unsigned long long free =
        static_cast<unsigned long long>(info.f_bavail) *
        info.f_frsize;

    return {
        total >= free ? total - free : 0,
        total
    };
}

std::string bytes(unsigned long long value) {
    const char* units[] = {
        "B", "KiB", "MiB", "GiB", "TiB"
    };

    double size = static_cast<double>(value);
    int index = 0;

    while (size >= 1024 && index < 4) {
        size /= 1024;
        ++index;
    }

    std::ostringstream out;
    out << std::fixed << std::setprecision(1)
        << size << " " << units[index];

    return out.str();
}

int percentage(unsigned long long used,
               unsigned long long total) {
    if (!total) return 0;

    return static_cast<int>(
        std::round(100.0 * used / total)
    );
}

const char* usageColor(const Colors& c, int p) {
    if (p < 60) return c.green;
    if (p < 85) return c.yellow;
    return c.red;
}

std::string ipAddresses() {
    struct ifaddrs* addresses = nullptr;

    if (getifaddrs(&addresses) != 0)
        return "Unavailable";

    std::vector<std::string> ips;

    for (auto* item = addresses; item; item = item->ifa_next) {
        if (!item->ifa_addr ||
            !(item->ifa_flags & IFF_UP) ||
            (item->ifa_flags & IFF_LOOPBACK))
            continue;

        int family = item->ifa_addr->sa_family;

        if (family != AF_INET && family != AF_INET6)
            continue;

        char buffer[INET6_ADDRSTRLEN]{};
        void* address = nullptr;

        if (family == AF_INET) {
            address = &reinterpret_cast<sockaddr_in*>(
                item->ifa_addr)->sin_addr;
        } else {
            address = &reinterpret_cast<sockaddr_in6*>(
                item->ifa_addr)->sin6_addr;
        }

        if (inet_ntop(family, address, buffer, sizeof(buffer))) {
            std::string ip(buffer);

            if (std::find(ips.begin(), ips.end(), ip) == ips.end())
                ips.push_back(ip);
        }
    }

    freeifaddrs(addresses);

    if (ips.empty()) return "Not connected";

    std::string result;

    for (const auto& ip : ips) {
        if (!result.empty()) result += ", ";
        result += ip;
    }

    return result;
}

std::string gpuInfo() {
    std::error_code ec;

    fs::directory_iterator it(
        "/sys/bus/pci/devices",
        fs::directory_options::skip_permission_denied,
        ec
    );

    if (!ec) {
        for (const auto& entry : it) {
            std::string cls =
                trim(readFile((entry.path() / "class").string()));

            if (cls.rfind("0x03", 0) == 0) {
                std::string vendor =
                    trim(readFile((entry.path() / "vendor").string()));

                std::string device =
                    trim(readFile((entry.path() / "device").string()));

                return "PCI adapter " + vendor + ":" + device;
            }
        }
    }

    if (fs::exists("/dev/dri"))
        return "DRM graphics device";

    return "Not detected";
}

std::string hostModel() {
    std::string model =
        trim(readFile("/sys/devices/virtual/dmi/id/product_name"));

    if (model.empty())
        model = "Linux host";

    return model;
}

std::string shellName() {
    const char* shell = std::getenv("SHELL");

    if (!shell) return "Unknown";

    std::string name(shell);
    size_t p = name.find_last_of('/');

    return p == std::string::npos ? name : name.substr(p + 1);
}

std::string packageCount() {
    FILE* pipe = popen(
        "dpkg-query -f='${binary:Package}\\n' -W 2>/dev/null | wc -l",
        "r"
    );

    if (!pipe) return "N/A";

    char buffer[64]{};
    std::string result;

    if (fgets(buffer, sizeof(buffer), pipe))
        result = trim(buffer);

    pclose(pipe);

    return result.empty() ? "N/A" : result;
}

void printUsage(const Colors& c,
                const std::string& name,
                unsigned long long used,
                unsigned long long total) {
    int p = percentage(used, total);
    const char* color = usageColor(c, p);

    std::cout << "   "
              << c.paint(c.cyan, name + ": ")
              << c.paint(color, bytes(used) + " / " + bytes(total))
              << " "
              << c.paint(color, "(" + std::to_string(p) + "%)")
              << "\n";

    std::cout << "   [";

    int filled = std::clamp(p / 5, 0, 20);

    for (int i = 0; i < 20; ++i) {
        std::cout << c.paint(
            i < filled ? color : c.muted,
            i < filled ? "#" : "-"
        );
    }

    std::cout << "]\n";
}

void show(const Colors& c) {
    struct utsname system{};
    uname(&system);

    auto mem = memory();
    auto storage = disk();

    std::string user =
        std::getenv("USER") ? std::getenv("USER") : "user";

    char hostname[256]{};
    gethostname(hostname, sizeof(hostname) - 1);

    // HFXSystem original circular spiral logo
    const std::vector<std::string> logo = {
        "          .-+*####*+-.          ",
        "       .:+##*+=--=+*##+:.       ",
        "     .+##*-.          -*##+.     ",
        "    +##+.    .-====-.   .+##+    ",
        "   *##=    .+##*++*##+.   =##*   ",
        "  +##=    :##+.    .+##:   =##+  ",
        "  *##:    +##:      :##+   :##*  ",
        "  *##:    +##:  .---+##+   :##*  ",
        "  +##=    :##+.  :+*##*-.  =##+  ",
        "   *##=    .+##*+=-:.    =##*    ",
        "    +##+.    '-.       .+##+     ",
        "     .+##*-.          -*##+.     ",
        "       .:+##*+=--=+*##+:.       ",
        "          '-+*####*+-'          "
    };

    std::vector<std::pair<std::string, std::string>> info = {
        {user + "@" + hostname, ""},
        {"----------------", ""},
        {"OS", osName()},
        {"Host", hostModel()},
        {"Kernel", std::string(system.release) + " " + system.machine},
        {"Uptime", uptime()},
        {"Packages", packageCount()},
        {"Shell", shellName()},
        {"CPU", cpuModel() + " (" +
            std::to_string(cpuThreads()) + " threads)"},
        {"GPU", gpuInfo()},
        {"IP", ipAddresses()},
        {"Architecture", system.machine},
        {"Terminal", std::getenv("TERM") ?
            std::getenv("TERM") : "Unknown"}
    };

    std::cout << "\n";

    size_t rows = std::max(logo.size(), info.size());

    for (size_t i = 0; i < rows; ++i) {
        if (i < logo.size()) {
            const char* logoColor =
                i < logo.size() / 2 ? c.blue : c.purple;

            std::cout << c.paint(logoColor, logo[i]);
        } else {
            std::cout << std::string(34, ' ');
        }

        if (i < info.size()) {
            const auto& [key, value] = info[i];

            std::cout << "   ";

            if (i == 0) {
                std::cout << c.paint(c.purple, key);
            } else if (key == "----------------") {
                std::cout << c.paint(c.muted,
                                     "------------------------------");
            } else {
                std::cout << c.paint(c.cyan,
                    std::string(c.bold) + key + ":")
                    << " " << c.paint(c.white, value);
            }
        }

        std::cout << "\n";
    }

    std::cout << "\n";

    printUsage(c, "Memory", mem.first, mem.second);
    printUsage(c, "Disk /", storage.first, storage.second);

    std::cout << "\n   ";

    // Purple and blue terminal palette
    const std::array<const char*, 8> palette = {
        "48;5;17", "48;5;18", "48;5;19", "48;5;20",
        "48;5;54", "48;5;55", "48;5;99", "48;5;141"
    };

    for (const char* color : palette) {
        if (c.enabled)
            std::cout << "\033[" << color << "m   \033[0m";
        else
            std::cout << "[ ]";
    }

    std::cout << "\n\n";
}

int main(int argc, char** argv) {
    Colors colors;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--no-color") {
            colors.enabled = false;
        } else if (arg == "--version" || arg == "-v") {
            std::cout << "HFXSystem 1.0.0\n";
            return 0;
        } else if (arg == "--help" || arg == "-h") {
            std::cout
                << "HFXSystem - HyperForgeX System Information\n\n"
                << "Usage: hfxsystem [options]\n\n"
                << "  --help       Show help\n"
                << "  --version    Show version\n"
                << "  --no-color   Disable terminal colors\n"
                << "  --logo       Show system logo\n";
            return 0;
        } else if (arg != "--logo") {
            std::cerr << "Unknown option: " << arg << "\n";
            return 2;
        }
    }

    if (!isatty(STDOUT_FILENO) || std::getenv("NO_COLOR"))
        colors.enabled = false;

    show(colors);
    return 0;
}
