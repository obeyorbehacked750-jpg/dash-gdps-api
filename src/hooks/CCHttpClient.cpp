#include <Geode/modify/CCHttpClient.hpp>
#include "../DGDPS.hpp"

using namespace geode::prelude;

namespace {
    const char* methodName(CCHttpRequest::RequestType type) {
        switch (type) {
            case CCHttpRequest::RequestType::kHttpGet: return "GET";
            case CCHttpRequest::RequestType::kHttpPost: return "POST";
            case CCHttpRequest::RequestType::kHttpPut: return "PUT";
            case CCHttpRequest::RequestType::kHttpDelete: return "DELETE";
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
