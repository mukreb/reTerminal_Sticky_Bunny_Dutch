#include "pet_dialogue.h"

#include <array>
#include <cstring>

namespace {

constexpr PetLifeStage kFirstStage = PetLifeStage::Hatchling;
constexpr PetLifeStage kLastStage = PetLifeStage::Elder;

constexpr PetDialogueEntry kEntries[] = {
    {1000U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "MIJN NEUSJE TRILT."},
    {1001U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "LEKKER CHILLEN."},
    {1002U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "ZEI IEMAND WORTEL?"},
    {1003U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "IK BEN 90% OREN."},
    {1004U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "IK BEDENK IETS. WAARSCHIJNLIJK."},
    {1005U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "DE TUIN WAS EEN VERGISSING."},
    {1006U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "HUPPELEN IS CONTROLEREND VALLEN."},
    {1007U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "IK ZIE ER MET OPZET SCHATTIG UIT."},
    {1008U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "IK BEN EEN ECHTE HUPPELAAR."},
    {1010U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "HUP HUP HUP."},
    {1011U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "IK GA NAAR IETS BELANGRIJKS."},
    {1012U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "IK DOE ALSOF IK EEN DOEL HEB."},
    {1013U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "KONIJN OP PAD!"},
    {1014U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "EERST RENNEN, DAN DENKEN."},
    {1015U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "GEHEIME VERKENNINGSMISSIE."},
    {1020U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "ZZZ... WORTELS... ZZZ..."},
    {1021U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "*OORTJE TRILT IN DROOM*"},
    {1022U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "IK DROOM VAN EEN OPEN KOELKAST."},
    {1023U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "IK SLAAP MET 1 OOG OPEN."},
    {1030U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "WORTEL. NU. ALSTUBLIEFT."},
    {1031U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "IK HEB GROENTE NODIG."},
    {1032U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "MIJN BUIK HEEFT EEN MENING."},
    {1033U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "LEEG KONIJN, DROEF KONIJN."},
    {1040U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "IK MIS DE TUIN."},
    {1041U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "MIJN OREN ZIJN ZWAAR VANDAAG."},
    {1042U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "EEN KNUFFEL ZOU FIJN ZIJN."},
    {1050U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "HEB... HOL... NODIG..."},
    {1051U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "HUPPELEN IS VERMOEIEND."},
    {1052U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "NOG VIJF MINUUTJES."},
    {1060U, PetDialogueContext::Feed, kFirstStage, kLastStage, 0U, 100U,
     "LEKKER LEKKER!"},
    {1061U, PetDialogueContext::Pet, kFirstStage, kLastStage, 0U, 100U,
     "DAT VOELT ZO FIJN!"},
    {1080U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "IK LEER JE NOG KENNEN."},
    {1081U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "JE MAG WAT DICHTERBIJ ZITTEN."},
    {1082U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "MIJN OREN HOREN ALLES."},
    {1083U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "HEB JE EEN WORTEL MEE?"},
    {1084U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "LAAT ONS HET RUSTIG DOEN."},
    {1085U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "IK LUISTER."},
    {1090U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "FIJN DAT JE TERUGKWAM."},
    {1091U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "VERTEL OVER JE DAG."},
    {1092U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "ZULLEN WE ERGENS HEEN HUPPELEN?"},
    {1093U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "MET JOU VOELT DEZE KAMER WARM."},
    {1094U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "DEZE PLEK HOUD IK VOOR JOU VRIJ."},
    {1095U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "LAAT ONS MEER TIJD SAMEN DOEN."},
    {1100U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "JIJ BENT MIJN LIEFSTE MENS."},
    {1101U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "JOU VERTROUW IK MIJN WORTELS TOE."},
    {1102U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "MET JOU IS ELKE DAG BETER."},
    {1103U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "IK WIST DAT JE TERUGKWAM."},
    {1104U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "LAAT ONS EVEN SAMEN BLIJVEN."},
    {1105U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "THUIS IS WAAR JIJ BENT."},
    {1062U, PetDialogueContext::Play, kFirstStage, kLastStage, 0U, 100U,
     "NOG EEN KLEIN HUPJE!"},
    {1063U, PetDialogueContext::Clean, kFirstStage, kLastStage, 0U, 100U,
     "FRIS EN PLUISJE!"},
    {1070U, PetDialogueContext::EvolutionReady, kFirstStage,
     PetLifeStage::Youth, 0U, 100U, "IK BEN KLAAR OM TE GROEIEN!"},
    {1071U, PetDialogueContext::EvolutionComplete, PetLifeStage::Child,
     PetLifeStage::Adult, 0U, 100U, "KIJK! IK BEN GEGROEID!"},
    {1200U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U, "IK BEN KLAAR VOOR AVONTUUR."},
    {1201U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U, "MIJN POTEN VEREN ZO LEKKER!"},
    {1202U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U, "IK KAN NU HOGER KOMEN."},
    {1203U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U, "WAAR ZULLEN WE HEEN?"},
    {1210U, PetDialogueContext::Feed, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U, "ENERGIE VOOR AVONTUREN!"},
    {1211U, PetDialogueContext::Pet, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U, "MIJN VACHT IS EXTRA ZACHT!"},
    {1212U, PetDialogueContext::Play, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U, "VANG ME ALS JE KAN!"},
    {1220U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U, "IK LEER NIEUWE DINGEN."},
    {1221U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U, "LAAT JE MIJ ALLES ZIEN?"},
    {1222U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U, "MIJN POTEN ZIJN NOG WANKEL."},
    {1230U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U, "LAAT ONS SAMEN ERGENS HEEN GAAN."},
    {1231U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U, "MIJN BESTE HUP BEWAAR IK VOOR JOU."},
    {1232U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U, "MET JOU VOEL IK ME DAPPER."},
    {1240U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U, "WIJ ZIJN HET BESTE TEAM."},
    {1241U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U, "IK HUPPEL ALTIJD TERUG NAAR JOU."},
    {1242U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U, "JIJ MAAKTE MIJ ZO STERK."},
};

bool stage_in_range(PetLifeStage value,
                    PetLifeStage minimum,
                    PetLifeStage maximum)
{
    return static_cast<uint8_t>(value) >= static_cast<uint8_t>(minimum) &&
           static_cast<uint8_t>(value) <= static_cast<uint8_t>(maximum);
}

bool was_recent(const PetCoreState &state, uint16_t id)
{
    for (uint16_t recent : state.recent_dialogue_ids) {
        if (recent == id) {
            return true;
        }
    }
    return false;
}

void remember(PetCoreState &state, uint16_t id)
{
    for (size_t index = kPetRecentDialogueCount - 1U; index > 0U; --index) {
        state.recent_dialogue_ids[index] =
            state.recent_dialogue_ids[index - 1U];
    }
    state.recent_dialogue_ids[0] = id;
}

bool eligible(const PetDialogueEntry &entry,
              const PetCoreState &state,
              PetDialogueContext context,
              bool allow_recent)
{
    return entry.context == context &&
           stage_in_range(state.stage,
                          entry.minimum_stage,
                          entry.maximum_stage) &&
           state.bond >= entry.minimum_bond &&
           state.bond <= entry.maximum_bond &&
           (allow_recent || !was_recent(state, entry.id));
}

}  // namespace

const PetDialogueEntry *pet_dialogue_pick(PetCoreState &state,
                                          PetDialogueContext context,
                                          uint32_t random_value)
{
    constexpr size_t count = sizeof(kEntries) / sizeof(kEntries[0]);
    for (bool allow_recent : {false, true}) {
        for (bool stage_specific : {true, false}) {
            std::array<size_t, count> matches = {};
            size_t match_count = 0U;
            for (size_t index = 0U; index < count; ++index) {
                const bool exact_stage =
                    kEntries[index].minimum_stage == state.stage &&
                    kEntries[index].maximum_stage == state.stage;
                if (exact_stage != stage_specific) {
                    continue;
                }
                if (eligible(kEntries[index], state, context, allow_recent)) {
                    matches[match_count++] = index;
                }
            }
            if (match_count > 0U) {
                const size_t selected = matches[random_value % match_count];
                remember(state, kEntries[selected].id);
                return &kEntries[selected];
            }
        }
    }
    if (context != PetDialogueContext::Idle) {
        return pet_dialogue_pick(state, PetDialogueContext::Idle, random_value);
    }
    return nullptr;
}

PetDialogueContext pet_dialogue_context_for_state(const PetCoreState &state)
{
    if (state.activity == PetActivity::Sleeping) {
        return PetDialogueContext::Sleep;
    }
    switch (pet_core_mood(state)) {
    case PetMood::Hungry:
        return PetDialogueContext::Hungry;
    case PetMood::Tired:
        return PetDialogueContext::Tired;
    case PetMood::Sad:
    case PetMood::Upset:
    case PetMood::Miserable:
        return PetDialogueContext::Sad;
    case PetMood::Ecstatic:
    case PetMood::Happy:
    case PetMood::Content:
    case PetMood::Neutral:
    default:
        return PetDialogueContext::Idle;
    }
}

const PetDialogueEntry *pet_dialogue_entries(size_t &count)
{
    count = sizeof(kEntries) / sizeof(kEntries[0]);
    return kEntries;
}

size_t pet_dialogue_text_bytes()
{
    size_t bytes = 0U;
    for (const PetDialogueEntry &entry : kEntries) {
        bytes += std::strlen(entry.text) + 1U;
    }
    return bytes;
}
