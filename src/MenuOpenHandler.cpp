#include "MenuOpenHandler.h"

#include "Settings.h"

namespace Gotobed {
    namespace {
        std::uintptr_t canProcessOrig = 0;
        std::uintptr_t processButtonOrig = 0;

        bool IsKey(RE::ButtonEvent& a_event, std::int32_t a_key) {
            if (a_key == -1) {
                return a_event.userEvent == RE::UserEvents::GetSingleton()->wait;
            }

            if (a_event.device == RE::INPUT_DEVICE::kKeyboard) {
                return static_cast<std::int32_t>(a_event.idCode) == a_key;
            }

            if (a_event.device == RE::INPUT_DEVICE::kGamepad) {
                return static_cast<std::int32_t>(SKSE::InputMap::GamepadMaskToKeycode(a_event.idCode)) == a_key;
            }

            return false;
        }

        bool IsModifierHeld(std::int32_t a_key) {
            if (a_key == -1) {
                return true;
            }

            auto keyboard = RE::BSInputDeviceManager::GetSingleton()->GetKeyboard();
            return keyboard->RE::BSInputDevice::IsPressed(static_cast<std::uint32_t>(a_key));
        }

        bool CanOpenMenu(RE::PlayerCharacter* a_player) {
            auto ui = RE::UI::GetSingleton();

            if (ui->GameIsPaused() || ui->IsMenuOpen(RE::FaderMenu::MENU_NAME)) {
                return false;
            }

            auto lifeState = a_player->AsActorState()->GetLifeState();
            return lifeState != RE::ACTOR_LIFE_STATE::kDying && lifeState != RE::ACTOR_LIFE_STATE::kDead;
        }

        void ServeSentenceCallback(std::uint8_t a_idx) {
            if (a_idx == 1) {
                RE::PlayerCharacter::GetSingleton()->ServePrisonTime();
            }
        }

        void ShowServeSentenceQuestion() {
            auto settings = RE::GameSettingCollection::GetSingleton();
            auto sServeSentenceQuestion = settings->GetSetting("sServeSentenceQuestion")->GetString();
            auto sYes = settings->GetSetting("sYes")->GetString();
            auto sNo = settings->GetSetting("sNo")->GetString();

            RE::MessageBoxMenu::Create(sServeSentenceQuestion, ServeSentenceCallback, 1, RE::WARNING_TYPES::kInGameMessage, RE::UI_DEPTH_PRIORITY::kGameMessage, sYes, sNo);
        }
    }

    bool MenuOpenHandler::CanProcess_Orig(RE::InputEvent* a_event) {
        using func_t = decltype(&MenuOpenHandler::CanProcess_Orig);
        REL::Relocation<func_t> func{canProcessOrig};
        return func(this, a_event);
    }

    bool MenuOpenHandler::CanProcess_Hook(RE::InputEvent* a_event) {
        if (a_event && a_event->eventType == RE::INPUT_EVENT_TYPE::kButton) {
            auto& keys = Settings::Get().keys;
            auto button = a_event->AsButtonEvent();

            if (IsKey(*button, keys.sleep) || IsKey(*button, keys.serveTime)) {
                return true;
            }
        }

        return CanProcess_Orig(a_event);
    }

    bool MenuOpenHandler::ProcessButton_Orig(RE::ButtonEvent* a_event) {
        using func_t = decltype(&MenuOpenHandler::ProcessButton_Orig);
        REL::Relocation<func_t> func{processButtonOrig};
        return func(this, a_event);
    }

    bool MenuOpenHandler::ProcessButton_Hook(RE::ButtonEvent* a_event) {
        if (a_event && a_event->IsDown()) {
            auto& keys = Settings::Get().keys;

            if (IsKey(*a_event, keys.serveTime) && IsModifierHeld(keys.serveTimeMod) && TryOpenServeTimeQuestion()) {
                return true;
            }

            if (IsKey(*a_event, keys.sleep) && IsModifierHeld(keys.sleepMod) && TryOpenSleepMenu()) {
                return true;
            }
        }

        return ProcessButton_Orig(a_event);
    }

    bool MenuOpenHandler::TryOpenSleepMenu() {
        auto player = RE::PlayerCharacter::GetSingleton();

        if (!CanOpenMenu(player) || player->AsActorState()->GetSitSleepState() != RE::SIT_SLEEP_STATE::kIsSleeping) {
            return false;
        }

        RE::SleepWaitMenu::ToggleOpenMenu(true);

        return true;
    }

    bool MenuOpenHandler::TryOpenServeTimeQuestion() {
        auto player = RE::PlayerCharacter::GetSingleton();
        auto& runtimeData = player->GetPlayerRuntimeData();

        if (!CanOpenMenu(player) || runtimeData.jailSentence <= 0 || runtimeData.playerFlags.escaping) {
            return false;
        }

        ShowServeSentenceQuestion();

        return true;
    }

    void MenuOpenHandler::InstallHooks() {
        REL::Relocation<std::uintptr_t> vtbl{RE::VTABLE_MenuOpenHandler[0]};
        canProcessOrig = vtbl.write_vfunc(0x01, &MenuOpenHandler::CanProcess_Hook);  // MenuOpenHandler::CanProcess
        processButtonOrig = vtbl.write_vfunc(REL::VersionShift(0x05, RE::MenuEventHandler::kAE1799AddedVFuncCount, SKSE::RUNTIME_SSE_1_7_99), &MenuOpenHandler::ProcessButton_Hook);  // MenuOpenHandler::ProcessButton
    }
}
