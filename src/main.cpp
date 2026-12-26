#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "DGDPS.hpp"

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
                "OK"
            )->show();
        }

        if (auto menu = this->getChildByID("bottom-menu")) {
            auto spr = ButtonSprite::create("DGDPS", "goldFont.fnt", "GJ_button_04.png", 0.8f);
            spr->setScale(0.65f);

            auto btn = CCMenuItemSpriteExtra::create(
                spr,
                this,
                menu_selector(DGDPSMenuLayer::onDGDPSDebug)
            );
            btn->setID("dgdps-debug-btn"_spr);
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }

    void onDGDPSDebug(CCObject*) {
        auto entries = dgdps::getDebugLogCopy();
        std::string text = fmt::format(
            "Target: {}\nRecorded requests: {}\n\n",
            dgdps::kTargetBase,
            entries.size()
        );

        if (entries.empty()) {
            text += "No HTTP requests captured yet. Open Recent / Search first.";
        } else {
            for (auto it = entries.rbegin(); it != entries.rend(); ++it) {
                text += fmt::format(
                    "{} {}\n  -> {}\n\n",
                    it->changed ? "[REWROTE]" : "[PASS]",
                    it->original,
                    it->rewritten
                );
            }
        }

        clipboard::write(text);
        MDPopup::create("DGDPS Debug (Copied)", text, "OK")->show();
    }
};
