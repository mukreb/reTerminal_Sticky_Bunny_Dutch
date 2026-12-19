#include "pet_idle_scheduler.h"

#include <array>

namespace {

bool was_recent(PetIdleAction action,
                PetIdleAction previous,
                PetIdleAction second_previous)
{
    return action == previous || action == second_previous;
}

}  // namespace

PetIdleAction pet_idle_select(const PetCoreState &state,
                              PetIdleAction previous,
                              PetIdleAction second_previous,
                              uint32_t random_value)
{
    const PetMood mood = pet_core_mood(state);
    const PetIdleAction urgent = mood == PetMood::Hungry
                                     ? PetIdleAction::Hungry
                                 : mood == PetMood::Tired
                                     ? PetIdleAction::Tired
                                     : PetIdleAction::None;
    if (urgent != PetIdleAction::None &&
        !was_recent(urgent, previous, second_previous) &&
        random_value % 3U != 0U) {
        return urgent;
    }

    constexpr std::array<PetIdleAction, 4> common = {
        PetIdleAction::Blink,
        PetIdleAction::EarTwitch,
        PetIdleAction::LookAround,
        PetIdleAction::Stretch,
    };
    const size_t start = random_value % common.size();
    for (size_t offset = 0U; offset < common.size(); ++offset) {
        const PetIdleAction candidate =
            common[(start + offset) % common.size()];
        if (!was_recent(candidate, previous, second_previous)) {
            return candidate;
        }
    }
    return common[start];
}

const char *pet_idle_message(PetIdleAction action,
                             PetLifeStage stage)
{
    if (stage == PetLifeStage::Adult) {
        switch (action) {
        case PetIdleAction::Blink:
            return "IK BEN GROOT, MAAR NOG IK.";
        case PetIdleAction::EarTwitch:
            return "MIJN OREN KENNEN JOUW VOETSTAPPEN.";
        case PetIdleAction::LookAround:
            return "ONS HUIS HEEFT VEEL HERINNERINGEN.";
        case PetIdleAction::Stretch:
            return "GROOT EN KLAAR VOOR VANDAAG!";
        case PetIdleAction::Hungry:
            return "OOK GROTE KONIJNEN WILLEN SNOEPEN.";
        case PetIdleAction::Tired:
            return "RUSTIG NAAST JOU RUSTEN IS FIJN.";
        case PetIdleAction::None:
        default:
            return "WE GROEIDEN SAMEN OP.";
        }
    }
    if (stage == PetLifeStage::Child) {
        switch (action) {
        case PetIdleAction::Blink:
            return "NOG STEEDS SNEL OP MIJN POTEN.";
        case PetIdleAction::EarTwitch:
            return "MIJN OREN WORDEN LANGER!";
        case PetIdleAction::LookAround:
            return "IK ZIE NU VEEL VERDER.";
        case PetIdleAction::Stretch:
            return "KIJK HOE GROOT IK BEN!";
        case PetIdleAction::Hungry:
            return "EEN GROEIEND KONIJN WIL SNOEP.";
        case PetIdleAction::Tired:
            return "GROTE AVONTUREN VRAGEN SLAAPJES.";
        case PetIdleAction::None:
        default:
            return "IK BEN KLAAR VOOR AVONTUUR.";
        }
    }
    switch (action) {
    case PetIdleAction::Blink:
        return "EEN VROLIJK KNIPOOGJE.";
    case PetIdleAction::EarTwitch:
        return "HOORDE JE DAT?";
    case PetIdleAction::LookAround:
        return "WAT IS DAAR?";
    case PetIdleAction::Stretch:
        return "LEKKER REKKEN!";
    case PetIdleAction::Hungry:
        return "MIJN BUIKJE RUMOERT.";
    case PetIdleAction::Tired:
        return "EVEN MIJN OOGJES RUSTEN.";
    case PetIdleAction::None:
    default:
        return "LAAT ONS SAMEN DE DAG DOEN.";
    }
}

uint32_t pet_idle_next_delay_ms(uint32_t random_value,
                                bool accelerated)
{
    const uint32_t minimum = accelerated ? 4000U : 12000U;
    const uint32_t spread = accelerated ? 4001U : 16001U;
    return minimum + random_value % spread;
}

const char *pet_idle_action_name(PetIdleAction action)
{
    switch (action) {
    case PetIdleAction::Blink:
        return "blink";
    case PetIdleAction::EarTwitch:
        return "ear_twitch";
    case PetIdleAction::LookAround:
        return "look_around";
    case PetIdleAction::Stretch:
        return "stretch";
    case PetIdleAction::Hungry:
        return "hungry";
    case PetIdleAction::Tired:
        return "tired";
    case PetIdleAction::None:
    default:
        return "none";
    }
}
