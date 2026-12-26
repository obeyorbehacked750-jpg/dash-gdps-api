#include <Geode/modify/CCHttpClient.hpp>
#include "../DGDPS.hpp"

using namespace geode::prelude;
using HttpRequestType = CCHttpRequest::HttpRequestType;

namespace {
    const char* methodName(HttpRequestType type) {
        switch (type) {
            case HttpRequestType::kHttpGet: return "GET";
            case HttpRequestType::kHttpPost: return "POST";
            case HttpRequestType::kHttpPut: return "PUT";
            case HttpRequestType::kHttpDelete: return "DELETE";
            default: return "OTHER";
        }
    }
}

class $modify(DGDPSHttpClient, CCHttpClient) {
    void send(CCHttpRequest* req) {
        if (!req) {
            CCHttpClient::send(req);
            return;
        }

        std::string rawUrl = req->getUrl() ? req->getUrl() : "";
        std::string rewritten = dgdps::rewriteUrl(rawUrl);

        if (rewritten == rawUrl
            && rawUrl.starts_with("https://www.newgrounds.com/audio/download/")
            && !Mod::get()->getSettingValue<bool>("audio-fix")) {
            std::string target = std::string(dgdps::trimTrailingSlashes(dgdps::kTargetBase));
            rewritten = fmt::format("{}/music/{}", target, rawUrl.substr(41));
        }

        if (rawUrl.find("google.com") == std::string::npos) {
            dgdps::recordRequest(rawUrl, rewritten, methodName(req->getRequestType()));
        }

        if (rewritten != rawUrl) {
            log::debug("[DGDPS] {} -> {}", rawUrl, rewritten);
            req->setUrl(rewritten.c_str());
        }

        CCHttpClient::send(req);
    }
};
