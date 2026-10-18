#include "Settings.h"

#include <fstream>
#include <iomanip>

namespace Gotobed {
    namespace {
        std::filesystem::path GetSettingsPath() {
            std::vector<wchar_t> buf(4096);
            auto size = REX::W32::GetModuleFileNameW(nullptr, buf.data(), static_cast<std::uint32_t>(buf.size()));

            if (size == 0 || size == buf.size()) {
                return {};
            }

            return std::filesystem::path(buf.data()).replace_filename(L"Data\\SKSE\\Plugins\\gotobed.json");
        }
    }

    Settings& Settings::Get() {
        static Settings settings;
        return settings;
    }

    void Settings::Read() {
        auto path = GetSettingsPath();

        if (path.empty() || !std::filesystem::exists(path)) {
            return;
        }

        try {
            std::ifstream f(path);
            *this = json::parse(f).get<Settings>();
        } catch (json::exception& e) {
            logger::error("error reading settings: {}", e.what());
        }
    }

    void Settings::Write() {
        std::ofstream f(GetSettingsPath());
        f << std::setw(4) << json(*this);
    }

    void to_json(json& a_json, Settings::Fixes const& a_fixes) {
        a_json["multipleMarkersReservation"] = a_fixes.multipleMarkersReservation;
    }

    void from_json(json const& a_json, Settings::Fixes& a_fixes) {
        a_fixes.multipleMarkersReservation = a_json.value("multipleMarkersReservation", a_fixes.multipleMarkersReservation);
    }

    void to_json(json& a_json, Settings::Features const& a_features) {
        a_json["autoSleepMenu"] = a_features.autoSleepMenu;
    }

    void from_json(json const& a_json, Settings::Features& a_features) {
        a_features.autoSleepMenu = a_json.value("autoSleepMenu", a_features.autoSleepMenu);
    }

    void to_json(json& a_json, Settings::Keys const& a_keys) {
        a_json["sleep"] = a_keys.sleep;
        a_json["sleepMod"] = a_keys.sleepMod;
        a_json["serveTime"] = a_keys.serveTime;
        a_json["serveTimeMod"] = a_keys.serveTimeMod;
    }

    void from_json(json const& a_json, Settings::Keys& a_keys) {
        a_keys.sleep = a_json.value("sleep", a_keys.sleep);
        a_keys.sleepMod = a_json.value("sleepMod", a_keys.sleepMod);
        a_keys.serveTime = a_json.value("serveTime", a_keys.serveTime);
        a_keys.serveTimeMod = a_json.value("serveTimeMod", a_keys.serveTimeMod);
    }

    void to_json(json& a_json, Settings const& a_settings) {
        a_json["fixes"] = a_settings.fixes;
        a_json["features"] = a_settings.features;
        a_json["keys"] = a_settings.keys;
    }

    void from_json(json const& a_json, Settings& a_settings) {
        a_settings.fixes = a_json.value("fixes", a_settings.fixes);
        a_settings.features = a_json.value("features", a_settings.features);
        a_settings.keys = a_json.value("keys", a_settings.keys);
    }
}
