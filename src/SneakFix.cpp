#include "SneakFix.h"

namespace {
    void ResyncSneakState(RE::PlayerCharacter* a_player) {
        bool graphSneaking = false;
        if (!a_player->GetGraphVariableBool("IsSneaking", graphSneaking)) {
            return;
        }

        const bool stateSneaking = a_player->AsActorState()->IsSneaking();
        if (graphSneaking == stateSneaking) {
            return;
        }

        a_player->NotifyAnimationGraph(stateSneaking ? "SneakStart" : "SneakStop");
    }
}

namespace SneakFix {
    FurnitureHandler* FurnitureHandler::GetSingleton() {
        static FurnitureHandler singleton;
        return &singleton;
    }

    RE::BSEventNotifyControl FurnitureHandler::ProcessEvent(const RE::TESFurnitureEvent* a_event, RE::BSTEventSource<RE::TESFurnitureEvent>*) {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (a_event && player && a_event->actor.get() == player) {
            ResyncSneakState(player);
        }
        return RE::BSEventNotifyControl::kContinue;
    }

    void Install() {
        RE::ScriptEventSourceHolder::GetSingleton()->AddEventSink<RE::TESFurnitureEvent>(FurnitureHandler::GetSingleton());
    }
}
