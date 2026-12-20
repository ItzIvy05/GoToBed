#include "AutoSleepMenu.h"

#include "MenuOpenHandler.h"
#include "Settings.h"

namespace Gotobed::AutoSleepMenu {
    namespace {
        std::atomic<bool> pending = false;

        void OpenMenu() {
            if (RE::PlayerCharacter::GetSingleton()->AsActorState()->GetSitSleepState() != RE::SIT_SLEEP_STATE::kIsSleeping) {
                return;
            }

            if (!MenuOpenHandler::TryOpenServeTimeQuestion()) {
                MenuOpenHandler::TryOpenSleepMenu();
            }
        }

        bool SetSitSleepState(RE::ActorState* a_this, RE::SIT_SLEEP_STATE a_state);
        REL::Relocation<decltype(&SetSitSleepState)> setSitSleepState;

        bool SetSitSleepState(RE::ActorState* a_this, RE::SIT_SLEEP_STATE a_state) {
            auto result = setSitSleepState(a_this, a_state);

            if (pending.exchange(false) && a_state == RE::SIT_SLEEP_STATE::kIsSleeping) {
                SKSE::GetTaskInterface()->AddTask(OpenMenu);
            }

            return result;
        }

        struct FurnitureHandler : public RE::BSTEventSink<RE::TESFurnitureEvent> {
            RE::BSEventNotifyControl ProcessEvent(const RE::TESFurnitureEvent* a_event, RE::BSTEventSource<RE::TESFurnitureEvent>*) override {
                if (a_event && Settings::Get().features.autoSleepMenu && a_event->actor.get() == RE::PlayerCharacter::GetSingleton() && a_event->type.get() == RE::TESFurnitureEvent::FurnitureEventType::kEnter) {
                    pending = true;
                }

                return RE::BSEventNotifyControl::kContinue;
            }
        };

        FurnitureHandler furnitureHandler;
    }

    void Install() {
        REL::Relocation<std::uintptr_t> vtbl{RE::VTABLE_PlayerCharacter[6]};
        setSitSleepState = vtbl.write_vfunc(0x14, SetSitSleepState);  // ActorState::SetSitSleepState
        RE::ScriptEventSourceHolder::GetSingleton()->AddEventSink<RE::TESFurnitureEvent>(&furnitureHandler);
    }
}