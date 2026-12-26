#pragma once
#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>

namespace dgdps {

inline constexpr std::string_view kTargetBase = "https://dashblockgd.ps.fhgdps.com";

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

// Rewrites Boomlings / database / *GJSongInfo.php URLs to:
// https://dashblockgd.ps.fhgdps.com/<endpoint>
inline std::string rewriteUrl(
    std::string_view rawUrl,
    std::string_view baseUrl = {},
    std::string_view secondaryUrl = {}
) {
    std::string_view target = trimTrailingSlashes(kTargetBase);
    std::string lower = toLower(rawUrl);

    // 1. Direct match for GetGJSongInfo.php / getGJSongInfo.php
    constexpr std::string_view kSongNeedle = "gjsonginfo.php";
    if (auto pos = lower.find(kSongNeedle); pos != std::string_view::npos) {
        auto slashPos = rawUrl.rfind('/', pos);
        std::string_view filePart = (slashPos == std::string_view::npos)
            ? rawUrl.substr(pos)
            : rawUrl.substr(slashPos + 1);
        std::string lowerFile = toLower(filePart);

        if (lowerFile.starts_with("getgjsonginfo.php")) {
            std::string suffix = "getGJSongInfo.php";
            suffix += rawUrl.substr(pos + kSongNeedle.size()); // preserves ?query if any
            return std::string(target) + "/" + suffix;
        }
    }

    // 2. Match known Boomlings / database prefixes or ServerAPI base/secondary URLs
    const std::string_view prefixes[] = {
        "https://www.boomlings.com/database/",
        "http://www.boomlings.com/database/",
        baseUrl,
        secondaryUrl,
    };

    for (auto prefix : prefixes) {
        if (prefix.empty()) continue;
        std::string lowerPrefix = toLower(prefix);
        if (lower.starts_with(lowerPrefix)) {
            std::string_view rest = rawUrl.substr(prefix.size());
            while (!rest.empty() && rest.front() == '/') {
                rest.remove_prefix(1);
            }
            return std::string(target) + "/" + std::string(rest);
        }
    }

    return std::string(rawUrl);
}

}