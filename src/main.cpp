#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(DGDPSMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        static bool s_shownAlert = false;
        if (!s_shownAlert) {
            s_shownAlert = true;

            FLAlertLayer::create(
                "Dash GDPS Mode",
                "You turned on <cg>Dash GDPS Mode</c> (<cy>dashblockgd.ps.fhgdps.com</c>).\n"
                "To turn it off, disable this mod in Geode.\n\n"
                "<cr>Beta:</c> Some features may not work properly.",
                "Okey?"
            )->show();
        }

        return true;
    }
};
