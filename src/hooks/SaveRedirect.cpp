#include <Geode/Geode.hpp>
#include <Geode/modify/CCFileUtils.hpp>
#include <string>
#include <string_view>

using namespace geode::prelude;

namespace dgdps {
    inline asp::fs::Path getIsolatedSaveDir() {
        auto dir = Mod::get()->getSaveDir() / "dgdps_save";
        (void)geode::utils::file::createDirectoryAll(dir);
        return dir;
    }

    inline bool isSaveFile(std::string_view name) {
        return name == "CCGameManager.dat"
            || name == "CCGameManager2.dat"
            || name == "CCLocalLevels.dat"
            || name == "CCLocalLevels2.dat";
    }
}

class $modify(DGDPSSaveRedirect, CCFileUtils) {
    std::string fullPathForFilename(char const* filename, bool skipSuffix) {
        if (filename) {
            std::string_view name(filename);
            if (dgdps::isSaveFile(name)) {
                return (dgdps::getIsolatedSaveDir() / name).string();
            }
        }
        return CCFileUtils::fullPathForFilename(filename, skipSuffix);
    }
};
