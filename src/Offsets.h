#pragma once

namespace Gotobed::Offsets {
    constexpr REL::RelocationID Activate{17034, 17420};                // TESFurniture::Activate
    constexpr REL::RelocationID SetMarkerReserved{19765, 20160};       // TESObjectREFR::SetMarkerReserved
    constexpr REL::RelocationID FinishLoadGame{36644, 37652};          // Actor::FinishLoadGame
    constexpr REL::RelocationID CanSleepWait{39371, 40443};            // PlayerCharacter::CanSleepWait
    constexpr REL::RelocationID Update{39375, 40447};                  // PlayerCharacter::Update
    constexpr REL::RelocationID OnSitSleepStateChange{38871, 39912};   // AIProcess::OnSitSleepStateChange
    constexpr REL::RelocationID sub_674B60{38317, 39292};              // AIProcess::sub_674B60
    constexpr REL::RelocationID ActivateTarget{28400, 29150};          // BGSProcedureSitSleepExecState::ActivateTarget
}
