#include <Geode/modify/CCHttpClient.hpp>
#include "../ServerAPI.hpp"
#include "../DGDPS.hpp"

using namespace geode::prelude;

class $modify(DGDPSHttpClient, CCHttpClient) {
    void send(CCHttpRequest* req) {
        if (!req) {
            CCHttpClient::send(req);
            return;
        }

        std::string rawUrl = req->getUrl() ? req->getUrl() : "";
        const auto& baseUrl = ServerAPI::get()->getBaseUrl();
        const auto& secondaryUrl = ServerAPI::get()->getSecondaryUrl();

        std::string rewritten = dgdps::rewriteUrl(rawUrl, baseUrl, secondaryUrl);
        if (rewritten == rawUrl && rawUrl.starts_with("https://www.newgrounds.com/audio/download/")
            && !Mod::get()->getSettingValue<bool>("audio-fix")) {
            std::string target = std::string(dgdps::trimTrailingSlashes(dgdps::kTargetBase));
            rewritten = fmt::format("{}/music/{}", target, rawUrl.substr(41));
        }

        if (rewritten != rawUrl) {
            log::debug("[DGDPS] {} -> {}", rawUrl, rewritten);
            req->setUrl(rewritten.c_str());
        }

        CCHttpClient::send(req);
    }
};