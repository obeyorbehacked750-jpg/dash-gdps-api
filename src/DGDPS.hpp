#pragma once
#include <algorithm>
#include <cctype>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

namespace dgdps {

inline constexpr std::string_view kTargetBase = "https://dashblockgd.ps.fhgdps.com";

struct DebugEntry {
    std::string original;
    std::string rewritten;
    std::string method;
    bool changed = false;
};

inline std::mutex& debugMutex() {
    static std::mutex m;
    return m;
}

inline std::vector<DebugEntry>& debugLog() {
    static std::vector<DebugEntry> log;
    return log;
}

inline void recordRequest(std::string original, std::string rewritten, std::string method = "UNKNOWN") {
    std::lock_guard<std::mutex> lock(debugMutex());
    auto& log = debugLog();
    if (log.size() >= 60) {
        log.erase(log.begin());
    }
    const bool changed = (original != rewritten);
    log.push_back(DebugEntry{std::move(original), std::move(rewritten), std::move(method), changed});
}

inline std::vector<DebugEntry> getDebugLogCopy() {
    std::lock_guard<std::mutex> lock(debugMutex());
    return debugLog();
}

inline std::string toLower(std::string_view s) {
    std::string out(s);
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return out;
}

inline std::string_view trimTrailingSlashes(std::string_view s) {
    while (!s.empty() && s.back() == '/') {
        s.remove_suffix(1);
    }
    return s;
}

inline std::string collapseSlashesAfterScheme(std::string url) {
    auto schemeEnd = url.find("://");
    if (schemeEnd == std::string::npos) return url;
    size_t i = schemeEnd + 3;
    std::string out = url.substr(0, i);
    bool prevSlash = false;
    for (; i < url.size(); ++i) {
        char c = url[i];
        if (c == '/') {
            if (!prevSlash) out.push_back(c);
            prevSlash = true;
        } else {
            out.push_back(c);
            prevSlash = false;
        }
    }
    return out;
}

inline std::string rewriteUrl(std::string_view rawUrl) {
    std::string_view target = trimTrailingSlashes(kTargetBase);
    std::string lower = toLower(rawUrl);

    // Normalize GetGJSongInfo.php / getGJSongInfo.php -> /getGJSongInfo.php
    constexpr std::string_view kSongNeedle = "gjsonginfo.php";
    if (auto pos = lower.find(kSongNeedle); pos != std::string_view::npos) {
        auto slashPos = rawUrl.rfind('/', pos);
        std::string_view filePart = (slashPos == std::string_view::npos)
            ? rawUrl.substr(pos)
            : rawUrl.substr(slashPos + 1);
        std::string lowerFile = toLower(filePart);

        if (lowerFile.starts_with("getgjsonginfo.php")) {
            std::string suffix = "getGJSongInfo.php";
            suffix += rawUrl.substr(pos + kSongNeedle.size());
            return collapseSlashesAfterScheme(std::string(target) + "/" + suffix);
        }
    }

    const std::string_view prefixes[] = {
        "https://www.boomlings.com/database/",
        "http://www.boomlings.com/database/",
        "https://boomlings.com/database/",
        "http://boomlings.com/database/",
        "https://www.boomlings.com/database",
        "http://www.boomlings.com/database",
    };

    for (auto prefix : prefixes) {
        std::string lowerPrefix = toLower(prefix);
        if (lower.starts_with(lowerPrefix)) {
            std::string_view rest = rawUrl.substr(prefix.size());
            while (!rest.empty() && rest.front() == '/') {
                rest.remove_prefix(1);
            }
            std::string out = std::string(target);
            if (!rest.empty()) {
                out += "/";
                out += rest;
            }
            return collapseSlashesAfterScheme(std::move(out));
        }
    }

    return std::string(rawUrl);
}

} // namespace dgdps
