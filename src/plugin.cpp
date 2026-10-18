#include "AutoSleepMenu.h"
#include "SneakFix.h"
#include "init.h"

namespace {
    void OnMessage(SKSE::MessagingInterface::Message* a_message) {
        if (a_message->type == SKSE::MessagingInterface::kDataLoaded) {
            SneakFix::Install();
            Gotobed::AutoSleepMenu::Install();
        }
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse) {
    SKSE::Init(a_skse, {.trampoline = true, .trampolineSize = 14});
    Gotobed::Init();
    SKSE::GetMessagingInterface()->RegisterListener(OnMessage);
    return true;
}
