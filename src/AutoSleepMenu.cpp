#include "AutoSleepMenu.h"

#include "MenuOpenHandler.h"
#include "Settings.h"

namespace Gotobed::AutoSleepMenu {
    namespace {
        constexpr std::uint32_t TIMEOUT_MS = 20000;

        bool watching = false;
        std::uint32_t startTime = 0;

        void Poll() {
            auto sitSleepState = RE::PlayerCharacter::GetSingleton()->AsActorState()->GetSitSleepState();

            if (RE::GetDurationOfApplicationRunTime() - startTime > TIMEOUT_MS || sitSleepState == RE::SIT_SLEEP_STATE::kIsSitting) {
                watching = false;
                return;
            }

            if (sitSleepState == RE::SIT_SLEEP_STATE::kIsSleeping && (MenuOpenHandler::TryOpenServeTimeQuestion() || MenuOpenHandler::TryOpenSleepMenu())) {
                watching = false;
                return;
            }

            SKSE::GetTaskInterface()->AddTask(Poll);
        }

        struct FurnitureHandler : public RE::BSTEventSink<RE::TESFurnitureEvent> {
            RE::BSEventNotifyControl ProcessEvent(const RE::TESFurnitureEvent* a_event, RE::BSTEventSource<RE::TESFurnitureEvent>*) override {
                if (a_event && !watching && Settings::Get().features.autoSleepMenu && a_event->actor.get() == RE::PlayerCharacter::GetSingleton() && a_event->type.get() == RE::TESFurnitureEvent::FurnitureEventType::kEnter) {
                    watching = true;
                    startTime = RE::GetDurationOfApplicationRunTime();
                    SKSE::GetTaskInterface()->AddTask(Poll);
                }

                return RE::BSEventNotifyControl::kContinue;
            }
        };

        FurnitureHandler furnitureHandler;
    }

    void Install() {
        RE::ScriptEventSourceHolder::GetSingleton()->AddEventSink<RE::TESFurnitureEvent>(&furnitureHandler);
    }
}
