#include "../src/adarmos.hpp"
#include "../src/albatros.hpp"
#include "../src/chapter_three.hpp"
#include "../src/departure.hpp"
#include "../src/jharkendar.hpp"
#include "../src/khorus.hpp"
#include "../src/tamora.hpp"

#include <algorithm>
#include <cstdlib>
#include <initializer_list>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>

namespace {

using namespace OQIKondehra;

static std::map<std::string, int> flags{{"KAPITEL", 2}, {"CURRENTLEVEL", 14}};
static std::map<std::pair<std::string, unsigned int>, int> arrayValues;
static std::map<std::string, int> dialogs;
static std::map<std::string, int> npcAiVars;
static std::map<std::string, int> nearbyNpcs;
static std::set<std::string> actors;
static std::set<std::string> items;
static std::map<std::string, int> quantities;
static std::map<std::string, int> packedQuantities;

static std::optional<int> Read(const std::map<std::string, int>& values, const char* name) {
    const auto it = values.find(name);
    if (it == values.end()) return std::nullopt;
    return it->second;
}

static std::optional<int> Value(const char* name) { return Read(flags, name); }
static std::optional<int> ArrayValue(const char* name, unsigned int index) {
    const auto it = arrayValues.find({name, index});
    return it == arrayValues.end() ? std::nullopt : std::optional<int>{it->second};
}
static std::optional<int> Told(const char* name) { return Read(dialogs, name); }
static bool OnAlbatros() { return Value("CURRENTLEVEL") == 16 || Value("CURRENTLEVEL") == 29; }
static bool OnTamora() { return Value("CURRENTLEVEL") == 14; }
static bool OnAdarmos() { return Value("ADARMOS_ZEN") == 7 && Value("CURRENTLEVEL") == 7; }
static int UnpackedAmount(const char* name) {
    return Read(quantities, name).value_or(static_cast<int>(items.count(name)));
}
static bool HasUnpackedItem(const char* name) { return UnpackedAmount(name) > 0; }
static int InventoryAmount(const char* name) {
    return UnpackedAmount(name) + Read(packedQuantities, name).value_or(0);
}
static bool FindLivingNpc(const char* name) { return actors.count(name) != 0; }
static std::optional<int> NpcFirstAiVar(const char* name) { return Read(npcAiVars, name); }
static std::optional<int> NpcNearWaypoint(const char* name, const char*, float) { return Read(nearbyNpcs, name); }
static Start StartRule(QuestId) { return Start::Unknown; }
static Start KhorusDialogOffer(const char* name) {
    return Told(name) == 0 && FindLivingNpc(name) ? Start::Yes : Start::Unknown;
}

static Start Require(std::initializer_list<std::pair<std::optional<int>, int>> checks) {
    bool missing = false;
    for (const auto& [value, expected] : checks) {
        if (value && *value != expected) return Start::Later;
        if (!value) missing = true;
    }
    return missing ? Start::Unknown : Start::Yes;
}

static Start WithNpc(Start ready, const char* name) {
    if (ready != Start::Yes) return ready;
    return FindLivingNpc(name) ? Start::Yes : Start::Unknown;
}

#include "../src/tamora_rules.hpp"
#include "../src/khorus_rules.hpp"
#include "../src/albatros_rules.hpp"
#include "../src/adarmos_rules.hpp"

enum class Location { Albatros, Kondehra, Tamora, Adarmos, Khorus, KhorusReturn, AlbatrosThree, Khorinis };
static Location chosenLocation = Location::Kondehra;
static Location SelectedLocation() { return chosenLocation; }
#include "../src/departure_rules.hpp"
#include "../src/jharkendar_rules.hpp"

static void Check(bool condition) {
    if (!condition) std::abort();
}

static Result Inspect(OQITamora::QuestId id, Facts facts) {
    facts.windowClosed = TamoraClosedRule(id, facts);
    if (facts.flag == 0) facts.start = TamoraStartRule(id);
    return Evaluate(facts);
}

static void TestTamora() {
    namespace T = OQITamora;
    Check(T::quests.size() == 40);

    Check(Inspect(T::Thief, {}).status == Status::Unknown);
    Check(Inspect(T::Thief, {0}).status == Status::Unknown);
    dialogs["DIA_KLAUSTAMORA_HALLO"] = 0;
    dialogs["DIA_KLAUS_FINDE_DEN_DIEB"] = 0;
    actors.insert("MIL_31_KLAUS");
    Check(Inspect(T::Thief, {0}).status == Status::Later);
    dialogs["DIA_KLAUSTAMORA_HALLO"] = 1;
    Check(Inspect(T::Thief, {0}).status == Status::Available);
    Check(Inspect(T::Thief, {1}).status == Status::Running);
    Check(Inspect(T::Thief, {2}).status == Status::Done);

    flags["MIS_TAMORAMISSION"] = 1;
    flags["BRIEFVERSUNKENERTURMGELESEN"] = 0;
    items.insert("ITWR_BRIEFVERSUNKENERTURM");
    Check(Inspect(T::Tower, {0}).status == Status::Available);
    flags["MIS_TAMORAMISSION"] = 2;
    Check(Inspect(T::Tower, {0}).status == Status::Missed);
    Check(Inspect(T::Tower, {0, Journal::Running}).status == Status::Running);
    Check(Inspect(T::Tower, {2}).status == Status::Done);

    Check(Inspect(T::Dice, {3}).status == Status::Missed);
    Check(Inspect(T::Bribe, {3}).status == Status::Unknown);
    Check(Inspect(T::Bribe, {2, Journal::Success}).status == Status::Done);

    actors.insert("VLK_7701_BUERGERIN");
    dialogs["DIA_7701_BUERGERIN_FULKO"] = 1;
    dialogs["DIA_7701_BUERGERIN_BEWOHNER"] = 1;
    dialogs["DIA_7701_BUERGERIN_STATTHALTER"] = 1;
    dialogs["DIA_7701_BUERGERIN_HILFE"] = 0;
    flags["MIS_TAMORAMISSION"] = 1;
    Check(Inspect(T::Honey, {0}).status == Status::Available);
    flags["CURRENTLEVEL"] = 16;
    Check(Inspect(T::Honey, {0}).status == Status::Later);
    Check(Inspect(T::Honey, {1}).status == Status::Running);
}

static Result Inspect(OQIAlbatros::QuestId id, Facts facts) {
    return InspectAlbatros(id, facts);
}

static void TestAlbatros() {
    namespace A = OQIAlbatros;
    flags = {{"KAPITEL", 2}, {"CURRENTLEVEL", 29}};
    dialogs.clear();
    actors.clear();
    items.clear();

    Check(A::quests.size() == 25);
    Check(std::string_view(A::quests[A::Fleet].flag) == "MIS_ORKFLOTTE");
    Check(Inspect(A::Boatswain, {0}).status == Status::Unknown);
    actors.insert("MIL_9000_HARALD");
    dialogs["DIA_HARALD_JOBBOOTSMANN"] = 0;
    dialogs["DIA_HARALD_HALLO"] = 0;
    dialogs["DIA_HARALD_BOOTSMANN"] = 0;
    Check(Inspect(A::Boatswain, {0}).status == Status::Later);
    dialogs["DIA_HARALD_HALLO"] = 1;
    Check(Inspect(A::Boatswain, {0}).status == Status::Available);
    Check(Inspect(A::Boatswain, {1}).status == Status::Running);
    Check(Inspect(A::Boatswain, {2}).status == Status::Done);

    actors.insert("MIL_9008_HAWK");
    flags["SEAWORLDFIGHT_ZEN"] = 8;
    flags["SCHMIED_TEACHSMITH"] = 0;
    flags["HAWK_9308_HALLO"] = 1;
    arrayValues[{"PLAYER_TALENT_SMITH", 0}] = 0;
    arrayValues[{"PLAYER_TALENT_SMITH", 1}] = 1;
    Check(Inspect(A::OreWeapon, {0}).status == Status::Later);
    arrayValues[{"PLAYER_TALENT_SMITH", 0}] = 1;
    Check(Inspect(A::OreWeapon, {0}).status == Status::Available);
    flags["CURRENTLEVEL"] = 8;
    Check(Inspect(A::OreWeapon, {0}).status == Status::Later);
    flags["CURRENTLEVEL"] = 29;
    Check(Inspect(A::OreWeapon, {1}).status == Status::Running);
    Check(Inspect(A::OreWeapon, {2}).status == Status::Done);

    Check(Inspect(A::Bully, {0, Journal::Running}).status == Status::Running);
    Check(Inspect(A::Bully, {3}).status == Status::Unknown);
    dialogs["DIA_KNUT_DUELL"] = 1;
    dialogs["DIA_KNUT_AFTERFIGHT"] = 1;
    Check(Inspect(A::Bully, {3}).status == Status::Missed);

    actors.insert("PAL_99002_GERNOT");
    dialogs["DIA_GERNOT_AUSGUCK"] = 0;
    flags["MIS_KHORUSPROVIANT"] = 1;
    Check(Inspect(A::Lookout, {0}).status == Status::Later);
    Check(Inspect(A::Fleet, {1, Journal::Running}).status == Status::Later);
    dialogs["KH_5004_VLK_HARALD_ORKFLOTTE"] = 1;
    Check(Inspect(A::Fleet, {1, Journal::Running}).status == Status::Running);
    dialogs.clear();
    dialogs["DIA_GERNOT_AUSGUCK"] = 0;
    flags["MIS_KHORUSPROVIANT"] = 2;
    Check(Inspect(A::Fleet, {1, Journal::Running}).status == Status::Running);
    Check(Inspect(A::Fleet, {2, Journal::Success}).status == Status::Done);
    Check(Inspect(A::Lookout, {0}).status == Status::Available);
    flags["CURRENTLEVEL"] = 57;
    Check(Inspect(A::Lookout, {0}).status == Status::Later);
    Check(Inspect(A::Lookout, {2}).status == Status::Done);

    items.insert("ITWR_SEAMAP_RAUHBEINSSCHATZKARTE");
    flags["JONESSCHATZKARTEGEFUNDEN"] = 0;
    Check(Inspect(A::PirateGold, {0}).status == Status::Available);
}

static void TestAdarmos() {
    namespace A = OQIAdarmos;
    using namespace OQIDeparture;
    chosenLocation = Location::Adarmos;
    flags = {{"KAPITEL", 2}, {"CURRENTLEVEL", 7}, {"ADARMOS_ZEN", 7},
             {"EMILIOSZETTELGELESEN", 0}, {"FIGHT_LOST", 1}};
    actors = {A::elder, A::officer, A::bantor, A::dale, A::kosta, A::rosh, A::alvares, A::emilio};
    dialogs = {{"DIA_OFFIZIER_HI", 0}, {"DIA_DAD_FIN", 0}, {"DIA_DAD_WHATHAPPENSNOW", 0},
        {"DIA_DALE_PISSEINS", 0}, {"DIA_KOSTA_MELDETWOOFTWO", 0}, {"DIA_EMILIO_LETTERA", 0},
        {"DIA_DAD_ERSTERABSCHIED", 0}, {"DIA_ADDON_AL_MAUL", 0}, {"DIA_ADDON_AL_MAUL_GAVE", 0}};
    items.clear();
    const auto inspect = [](A::QuestId id, Facts facts) { return InspectAdarmos(id, facts).status; };
    Check(A::quests.size() == 17);
    Check(inspect(A::Corsairs, {0}) == Status::Available);
    Check(inspect(A::Mission, {1}) == Status::Running);
    Check(inspect(A::Rosh, {0}) == Status::Later);
    dialogs["DIA_DAD_FIN"] = 1;
    Check(inspect(A::Rosh, {0}) == Status::Available);
    dialogs["DIA_KOSTA_MELDETWOOFTWO"] = 1;
    Check(inspect(A::Rosh, {0}) == Status::Done);
    Check(inspect(A::Amulet, {1, Journal::Success}) == Status::Done);
    Check(inspect(A::Herbs, {3, Journal::Failure}) == Status::Missed);
    nearbyNpcs[A::dale] = 0;
    Check(inspect(A::Dice, {0}) == Status::Later);
    nearbyNpcs[A::dale] = 1;
    Check(inspect(A::Dice, {0}) == Status::Available);
    Check(inspect(A::RoshIntel, {0}) == Status::Later);
    dialogs["DIA_ADDON_AL_MAUL"] = 1;
    npcAiVars[A::alvares] = 1;
    Check(inspect(A::RoshIntel, {0}) == Status::Available);
    items.insert("ITWR_LETTERTOEMILIOFOUND");
    Check(inspect(A::Note, {0}) == Status::Available);
    dialogs["DIA_EMILIO_LETTERA"] = 1;
    Check(inspect(A::Emilio, {0}) == Status::Missed);
    Check(inspect(A::Emilio, {1}) == Status::Running);
    Check(inspect(A::Emilio, {2}) == Status::Done);
    flags["MIS_ADARMOSMISSION"] = 1;
    Check(DepartureStep(A::Fleet, {1}, Status::Running) == Step::Open);
    flags["MIS_ADARMOSMISSION"] = 2;
    Check(DepartureStep(A::Fleet, {1}, Status::Running) == Step::Done);
    Check(DepartureStep(A::LostSon, {1}, Status::Running) == Step::Open);
    dialogs["DIA_DAD_ERSTERABSCHIED"] = 1;
    Check(DepartureStep(A::LostSon, {1}, Status::Running) == Step::Done);
}

static void TestKhorus() {
    using namespace OQIDeparture;
    namespace K = OQIKhorus;
    Check(K::quests.size() == 15 && K::returnQuests.size() == 1);
    std::set<std::string_view> topics, missions;
    for (const auto& quest : K::quests) {
        Check(topics.insert(quest.topic).second);
        Check(missions.insert(quest.flag).second);
    }

    Check(K::MatchesWorldName("KhorusWorld"));
    Check(K::MatchesWorldName("KhorusIsland.ZEN"));
    Check(K::MatchesWorldName("WORLDS\\Khorus\\KhorusIsland.sav"));
    Check(K::MatchesWorldName("WORLDS/HORUS.ZEN"));
    Check(!K::MatchesWorldName("WORLDS/Khorinis.ZEN"));
    Check(!K::MatchesWorldName("Khorus/SEAWORLD2.ZEN"));
    Check(!K::MatchesWorldName(""));

    // Simulate an island match from the loaded world with the script's level still pointing at the ship.
    flags = {{"KAPITEL", 2}, {"CURRENTLEVEL", 29}};
    dialogs.clear();
    actors.clear();
    bool onIsland = false;
    const auto inspect = [&onIsland](K::QuestId id, Facts facts) { return InspectKhorus(id, facts, onIsland).status; };
    Check(inspect(K::WargSkins, {0}) == Status::Later);
    onIsland = K::MatchesWorldName("KhorusIsland.ZEN");
    Check(inspect(K::Orcs, {0}) == Status::Available);
    Check(inspect(K::WargSkins, {0}) == Status::Unknown);
    dialogs["NONE_2240_HENRY_AUFTRAG"] = 0;
    actors.insert("NONE_2240_HENRY_AUFTRAG");
    Check(inspect(K::WargSkins, {0}) == Status::Available);
    Check(inspect(K::WargSkins, {1, Journal::Running}) == Status::Running);
    Check(inspect(K::WargSkins, {2, Journal::Success}) == Status::Done);
    Check(inspect(K::WargSkins, {3, Journal::Failure}) == Status::Missed);
    Check(inspect(K::WargSkins, {2, Journal::Failure}) == Status::Unknown);
    Check(inspect(K::Ferell, {std::nullopt, Journal::Success}) == Status::Done);

    chosenLocation = Location::Khorus;
    Check(DepartureStep(K::Provisions, {1, Journal::Running}, Status::Running) == Step::Open);
    Check(DepartureStep(K::HolyBook, {0}, Status::Unknown) == Step::Open);
    Check(DepartureStep(K::HolyBook, {}, Status::Unknown) == Step::Unknown);
    Check(DepartureStep(K::Fleet, {1}, Status::Running) == Step::Unknown);
    Check(DepartureStep(K::Goblins, {1}, Status::Running) == Step::Unknown);
    dialogs["KH_5004_VLK_HARALD_ORKFLOTTE"] = 0;
    flags["PIRATENFLOSS_KHORUS_ENTDECKT"] = 0;
    Check(DepartureStep(K::Fleet, {1}, Status::Running) == Step::Open);
    Check(DepartureStep(K::Goblins, {1}, Status::Running) == Step::Open);
    dialogs["KH_5004_VLK_HARALD_ORKFLOTTE"] = 1;
    flags["PIRATENFLOSS_KHORUS_ENTDECKT"] = 1;
    Check(DepartureStep(K::Fleet, {1}, Status::Running) == Step::Done);
    Check(DepartureStep(K::Goblins, {1}, Status::Running) == Step::Done);
    dialogs.erase("KH_5004_VLK_HARALD_ORKFLOTTE");
    flags["MIS_AUSGUCK"] = 1;
    Check(DepartureStep(K::Fleet, {1}, Status::Running) == Step::Done);
    Check(inspect(K::Fleet, {1, Journal::Running}) == Status::Running);
    Check(inspect(K::Goblins, {1, Journal::Running}) == Status::Running);

    Progress island;
    for (int i = 0; i < 12; ++i) island.Add(Step::Open);
    island.Add(Step::Unknown);
    island.Add(Step::Unknown);
    auto newArrival = island;
    newArrival.Add(Step::Open);
    Check(newArrival.Percent(true) == 0 && newArrival.Total(true) == 15);
    island.Add(Step::Done);
    Check(island.Percent(true) == 6 && island.Total(true) == 15);
    Check(island.Percent() == 7 && island.Total() == 13);

    Facts fourthChapter{0};
    Check(InspectKhorusReturn(fourthChapter).status == Status::Later);
    flags["KAPITEL"] = 4;
    fourthChapter = {1, Journal::Running};
    chosenLocation = Location::KhorusReturn;
    Check(InspectKhorusReturn(fourthChapter).status == Status::Running);
    Check(DepartureStep(0, fourthChapter, Status::Running) == Step::Open);
}

static void TestDeparture() {
    using namespace OQIDeparture;
    namespace A = OQIAlbatros;
    namespace T = OQITamora;
    Progress progress;
    progress.Add(Step::Deferred);
    progress.Add(Step::Missed);
    progress.Add(Step::Unknown);
    Check(!progress.Percent());
    Check(progress.missed == 1 && progress.unknown == 1 && progress.deferred == 1);
    progress.Add(Step::Done);
    progress.Add(Step::Done);
    progress.Add(Step::Open);
    Check(progress.Percent() == 66 && progress.Total() == 3);
    Check(NeedsReview(Step::Open) && NeedsReview(Step::Missed) && NeedsReview(Step::Unknown));
    Check(!NeedsReview(Step::Deferred) && !NeedsReview(Step::Done));

    flags.clear();
    dialogs.clear();
    actors.clear();
    items.clear();
    quantities.clear();

    chosenLocation = Location::Kondehra;
    Check(DepartureStep(Ring, {1}, Status::Running) == Step::Unknown);
    flags["READ_OLDSTORY1"] = 0;
    Check(DepartureStep(Ring, {1}, Status::Running) == Step::Open);
    flags["READ_OLDSTORY1"] = 1;
    Check(DepartureStep(Ring, {1}, Status::Running) == Step::Done);
    actors.insert("MIL_8101_SANDROCK");
    Check(DepartureStep(Rats, {0}, Status::Later) == Step::Open);
    Check(DepartureStep(Rats, {3}, Status::Missed) == Step::Missed);
    Check(DepartureStep(Provisions, {1}, Status::Running) == Step::Unknown);
    quantities = {{"ITFO_BACON", 10}, {"ITFO_CHEESE", 10}, {"ITFO_TOMATE", 10},
                  {"ITMI_MEHLSACK", 5}, {"ITMI_WEINFASS", 1}};
    Check(DepartureStep(Provisions, {1}, Status::Running) == Step::Open);
    flags["MIS_GESUNKENESSCHIFF"] = 2;
    Check(DepartureStep(Island, {1}, Status::Running) == Step::Done);

    chosenLocation = Location::Tamora;
    Check(DepartureStep(T::Blade, {1}, Status::Running) == Step::Deferred);
    Check(DepartureStep(T::Miners, {1}, Status::Running) == Step::Deferred);
    flags["KAPITEL"] = 2;
    flags["CURRENTLEVEL"] = 14;
    actors.insert("VLK_7710_BUERGERIN");
    dialogs["DIA_7710_BUERGERIN_STATTHALTER"] = 0;
    dialogs["DIA_7710_BUERGERIN_HILFE"] = 0;
    Check(Inspect(T::Dress, {0}).status == Status::Later);
    Check(DepartureStep(T::Dress, {0}, Status::Later) == Step::Open);
    dialogs["DIA_7710_BUERGERIN_STATTHALTER"] = 1;
    Check(Inspect(T::Dress, {0}).status == Status::Available);
    const auto dressOfferStep = DepartureStep(T::Dress, {0}, Status::Available);
    Check(dressOfferStep == Step::Open && NeedsReview(dressOfferStep));
    dialogs["DIA_7710_BUERGERIN_HILFE"] = 1;
    const Facts dressTaken{1, Journal::Running};
    const auto dressStep = DepartureStep(T::Dress, dressTaken, Inspect(T::Dress, dressTaken).status);
    Check(dressStep == Step::Deferred && !NeedsReview(dressStep));
    Progress tamoraProgress;
    for (int i = 0; i < 35; ++i) tamoraProgress.Add(Step::Done);
    auto progressBeforeOffer = tamoraProgress;
    progressBeforeOffer.Add(dressOfferStep);
    Check(progressBeforeOffer.Percent() == 97 && progressBeforeOffer.remaining == 1);
    tamoraProgress.Add(dressStep);
    Check(tamoraProgress.Percent() == 100 && tamoraProgress.remaining == 0);
    items.insert("ITAR_QUEEN");
    Check(DepartureStep(T::Dress, dressTaken, Status::Running) == Step::Open);
    actors.erase("VLK_7710_BUERGERIN");
    Check(DepartureStep(T::Dress, dressTaken, Status::Running) == Step::Deferred);
    items.erase("ITAR_QUEEN");
    Check(DepartureStep(T::Dress, {2}, Status::Done) == Step::Done);
    flags["PIRATENFLOSS_TAMORA_ENTDECKT"] = 0;
    Check(DepartureStep(T::Goblins, {1}, Status::Running) == Step::Open);
    flags["PIRATENFLOSS_TAMORA_ENTDECKT"] = 1;
    Check(DepartureStep(T::Goblins, {1}, Status::Running) == Step::Done);
    flags = {{"MIS_WEGZUBRUNO", 2}, {"MIS_FULKO", 2}, {"MIS_ORKSOELDNERTAMORA", 2},
             {"MIS_TAMORAMINEN", 2}, {"MIS_FLUCHFRIEDHOF", 2}};
    Check(DepartureStep(T::Mission, {1}, Status::Running) == Step::Done);

    chosenLocation = Location::Albatros;
    flags = {{"CURRENTLEVEL", 29}, {"SEAWORLD_ZEN", 16}, {"SEAWORLD2_ZEN", 29},
             {"SEAWORLD3_ZEN", 64}, {"SEAWORLDFIGHT_ZEN", 8}, {"MIS_KHORUSPROVIANT", 0}};
    Check(DepartureStep(A::Merchant, {1}, Status::Running) == Step::Deferred);
    Check(DepartureStep(A::Lookout, {0}, Status::Later) == Step::Deferred);
    flags["MIS_KHORUSPROVIANT"] = 2;
    Check(DepartureStep(A::Lookout, {0}, Status::Available) == Step::Open);
    flags["SCHMIED_TEACHSMITH"] = 0;
    actors.insert("MIL_9008_HAWK");
    Check(DepartureStep(A::OreWeapon, {0}, Status::Later) == Step::Open);
    Check(DepartureStep(A::OreWeapon, {0}, Status::Available) == Step::Open);
    quantities["ITMI_NUGGET"] = 2;
    packedQuantities["ITMI_NUGGET"] = 2;
    Check(DepartureStep(A::OreWeapon, {1}, Status::Running) == Step::Deferred);
    packedQuantities["ITMI_NUGGET"] = 3;
    Check(DepartureStep(A::OreWeapon, {1}, Status::Running) == Step::Open);
    actors.erase("MIL_9008_HAWK");
    flags["CURRENTLEVEL"] = 8;
    Check(DepartureStep(A::OreWeapon, {0}, Status::Later) == Step::Deferred);
    actors.insert("MIL_900801_HAWK");
    Check(DepartureStep(A::OreWeapon, {1}, Status::Running) == Step::Open);
    Check(DepartureStep(A::OreWeapon, {2}, Status::Done) == Step::Done);
    actors.insert("PAL_99002_GERNOT");
    Check(DepartureStep(A::Lookout, {1}, Status::Running) == Step::Open);
    Check(DepartureStep(A::Lookout, {2}, Status::Done) == Step::Done);
}

static void TestChapterThree() {
    namespace C = OQIChapterThree;
    using OQIDeparture::Step;

    Check(C::LoadedWorld("NEWWORLD\\NEWWORLD.ZEN") == C::World::Khorinis);
    Check(C::LoadedWorld("worlds/khorinis.zen") == C::World::Khorinis);
    Check(C::LoadedWorld("Seaworld2") == C::World::Ship);
    Check(C::LoadedWorld("SEAWORLDFIGHT\\SEAWORLDFIGHT.ZEN") == C::World::Ship);
    Check(C::LoadedWorld("KHORUS.ZEN") == C::World::Unknown);
    Check(C::LoadedWorld("ADDONWORLD.ZEN") == C::World::Jharkendar);
    Check(C::LoadedWorld("Worlds\\ModAddonWorld.zen") == C::World::Jharkendar);
    Check(C::LoadedWorld("MODADDONWORLD") == C::World::Jharkendar);
    Check(C::LoadedWorld("MODNEWWORLD") == C::World::Khorinis);
    Check(C::LoadedWorld("MODADDONWORLD_OLD.ZEN") == C::World::Unknown);
    Check(C::LoadedWorld("NEWWORLD/OTHER.ZEN") == C::World::Unknown);
    Check(C::LoadedWorld("NEWWORLD.SAV") == C::World::Unknown);
    Check(C::LoadedWorld("") == C::World::Unknown);

    Check(C::InspectShip(C::Prisoner, {2}, true, true).status == Status::Done);
    Check(C::InspectShip(C::Letter, {0}, true, true).status == Status::Available);
    Check(C::InspectShip(C::Letter, {0}, true, false).status == Status::Later);
    Check(C::InspectShip(C::Letter, {1}, false, false).status == Status::Running);
    Check(C::InspectShip(C::Letter, {2}, false, false).status == Status::Done);
    Check(C::ShipStep(C::Letter, Status::Running) == Step::Open);
    Check(C::ShipStep(C::Ore, Status::Running) == Step::Deferred);
    Check(C::ShipStep(C::BaldwinMessage, Status::Running) == Step::Open);

    Check(C::chapterTwoShipQuests.size() == OQIAlbatros::quests.size() + 2);
    Check(std::string_view(C::chapterTwoShipQuests[OQIAlbatros::quests.size()].flag) == C::prisoner.flag);
    Check(std::string_view(C::chapterTwoShipQuests.back().flag) == C::letter.flag);

    const auto khorinisQuest = [](std::string_view flag) -> const Quest& {
        const auto& entries = C::khorinisQuests;
        const auto it = std::find_if(entries.begin(), entries.end(), [flag](const Quest& quest) {
            return quest.flag && flag == quest.flag;
        });
        Check(it != entries.end());
        return *it;
    };
    const auto& miners = khorinisQuest("MIS_BUDDLERTAMORA");
    Check(C::KhorinisStep(miners, {1}, Status::Running) == Step::Open);
    Check(C::KhorinisStep(miners, {1}, Status::Running, true) == Step::Done);
    Check(C::KhorinisStep(C::baldwinMessage, {1}, Status::Running) == Step::Done);
    Check(C::KhorinisStep(khorinisQuest("MIS_SCHWARZERTURM"), {1}, Status::Running) == Step::Deferred);
    const auto& boneWarriors = khorinisQuest("MIS_KNOCHENKRIEGER");
    Check(std::string_view(boneWarriors.topic) == "TOPIC_KNOCHENKRIEGER");
    Check(C::KhorinisStep(boneWarriors, {1}, Status::Running) == Step::Deferred);
    const auto bengarHint = std::wstring_view(khorinisQuest("MIS_BEFREIUNGFARMBENGAR").walkthrough);
    Check(bengarHint.find(L"на ферме Онара") != std::wstring_view::npos);
    Check(std::wstring_view(khorinisQuest("MIS_NACHRICHTSCOTT").fallbackTitle) == L"Оперативная сводка");
    Check(std::string_view(khorinisQuest("MIS_FINDELORDANDRE").topic) == "TOPIC_FINDELORDANDRE");
    Check(std::string_view(khorinisQuest("MIS_LORDANDRE").topic) == "TOPIC_LORDANDRE");
    Check(C::Inspect({0, Journal::Absent}).status == Status::Unknown);
    Check(C::Inspect({std::nullopt, Journal::Success}).status == Status::Done);
    Check(C::Inspect({1, Journal::Failure}).status == Status::Missed);
    Check(C::Inspect({2, Journal::Failure}).status == Status::Unknown);
    Check(C::Inspect({std::nullopt, Journal::Absent}).status == Status::Unknown);

    std::set<std::string_view> symbols;
    std::set<std::wstring_view> titles;
    OQIDeparture::Progress visit;
    for (const auto& quest : C::khorinisQuests) {
        Check(quest.walkthrough && *quest.walkthrough);
        Check(quest.fallbackTitle && *quest.fallbackTitle);
        Check(titles.emplace(quest.fallbackTitle).second);
        if (quest.flag) Check(symbols.emplace(quest.flag).second);
        const Facts facts{quest.flag ? std::optional<int>{0} : std::nullopt, Journal::Absent};
        visit.Add(C::KhorinisStep(quest, facts, C::Inspect(facts).status));
    }
    Check(visit.Total(true) == static_cast<int>(C::khorinisQuests.size()));
    Check(visit.Percent(true) == 0);
}

static void TestJharkendar() {
    namespace J = OQIJharkendar;
    using OQIDeparture::Step;

    Check(!J::HasCatalog(2) && J::HasCatalog(3) && J::HasCatalog(4) && J::HasCatalog(5));
    Check(!J::HasCatalog(6));
    Check(J::quests.size() == 27);
    std::set<std::string_view> topics, missionFlags;
    for (const auto& quest : J::quests) {
        Check(quest.topic && topics.emplace(quest.topic).second);
        Check(quest.fallbackTitle && *quest.fallbackTitle && quest.walkthrough && *quest.walkthrough);
        if (quest.flag) Check(missionFlags.emplace(quest.flag).second);
    }
    Check(J::quests[J::Stones].flag == nullptr);
    Check(J::Inspect(J::Stones, {std::nullopt, Journal::Running}, 0).status == Status::Running);
    Check(J::Inspect(J::Stones, {std::nullopt, Journal::Running}, 1).status == Status::Done);
    Check(J::Inspect(J::Stones, {std::nullopt, Journal::Absent}).status == Status::Unknown);
    Check(J::Inspect(J::Hunt, {3}).status == Status::Missed);
    Check(J::Inspect(J::Skip, {3}).status == Status::Missed);
    Check(J::Inspect(J::Seer, {3}).status == Status::Missed);
    Check(J::Inspect(J::Hunt, {3, Journal::Success}).status == Status::Unknown);
    Check(J::Inspect(J::Ogres, {2, Journal::Failure}).status == Status::Unknown);
    Check(J::Inspect(J::Ogres, {4}).status == Status::Unknown);
    Check(J::VisitStep(J::Staff, Status::Running) == Step::Deferred);
    Check(J::VisitStep(J::Staff, Status::Running, true) == Step::Done);

    dialogs["DIA_PIR_8000_GREG_SUCHESKIP"] = 0;
    dialogs["DIA_PIR_8000_GREG_AUFTRAG"] = 0;
    actors.insert("PIR_8000_GREG");
    Check(InspectJharkendar(J::Focus, {0}, true).status == Status::Later);
    dialogs["DIA_PIR_8000_GREG_AUFTRAG"] = 1;
    Check(InspectJharkendar(J::Focus, {0}, true).status == Status::Available);
    Check(InspectJharkendar(J::Focus, {0}, false).status == Status::Unknown);
    actors.erase("PIR_8000_GREG");
    Check(InspectJharkendar(J::Focus, {0}, true).status == Status::Unknown);
    Check(!JharkendarNext(J::Focus, Status::Running, false));
    packedQuantities["ITMI_FOCUS"] = 1;
    dialogs["DIA_PIR_8000_GREG_SUCHESKIP"] = 1;
    Check(JharkendarNext(J::Focus, Status::Running, false) != nullptr);
    Check(!JharkendarNext(J::Focus, Status::Done, false));
    packedQuantities.erase("ITMI_FOCUS");
    dialogs["DIA_KILLIAN_PIRATEN"] = 1;
    dialogs["DIA_PIR_8000_GREG_WANTTOSIGNUP"] = 1;
    Check(InspectJharkendar(J::PirateCamp, {0}, true).status == Status::Missed);
    Check(InspectJharkendar(J::PirateCamp, {1, Journal::Running}, true).status == Status::Running);
    Check(InspectJharkendar(J::PirateCamp, {2, Journal::Success}, true).status == Status::Done);
}

static void TestPirateGoldStages() {
    namespace A = OQIAlbatros;
    namespace C = OQIChapterThree;
    using OQIDeparture::Step;

    flags["KAPITEL"] = 2;
    flags["CURRENTLEVEL"] = flags["SEAWORLD_ZEN"] = 16;
    flags["JONESSCHATZKARTEGEFUNDEN"] = 1;
    dialogs["DIA_HALVAR_RAUHBEINSSCHATZKARTE"] = 0;
    Check(AlbatrosDeparture(A::PirateGold, {1}, Status::Running) == Step::Open);

    flags["KAPITEL"] = 3;
    flags["CURRENTLEVEL"] = 9;
    Check(AlbatrosPirateGoldStep(Status::Running, false) == Step::Unknown);
    dialogs["DIA_HALVAR_RAUHBEINSSCHATZKARTE"] = 1;
    Check(AlbatrosPirateGoldStep(Status::Running, false) == Step::Done);
    Check(AlbatrosDeparture(A::PirateGold, {1}, Status::Running) == Step::Done);
    Check(AlbatrosPirateGoldStep(Status::Done, false) == Step::Done);

    Check(std::string_view(C::pirateGold.flag) == A::quests[A::PirateGold].flag);
    Check(C::KhorinisPirateGoldStep(Status::Running, true, false) == Step::Open);
    Check(C::KhorinisPirateGoldStep(Status::Running, true, true) == Step::Done);
    Check(C::KhorinisPirateGoldStep(Status::Running, false, true) == Step::Done);
    Check(C::KhorinisPirateGoldStep(Status::Unknown, true, false) == Step::Unknown);
}

static void TestWalkthroughCoverage() {
    const auto check = [](const auto& entries) {
        for (const auto& quest : entries) {
            Check(quest.walkthrough != nullptr);
            const std::wstring_view steps = quest.walkthrough;
            const auto split = steps.find(L'\n');
            Check(split != std::wstring_view::npos && split > 0 && split + 1 < steps.size());
            Check(steps.find(L"\n\n") == std::wstring_view::npos);
        }
    };
    check(OQIKondehra::quests);
    check(OQIAlbatros::quests);
    check(OQITamora::quests);
    check(OQIAdarmos::quests);
    check(OQIKhorus::quests);
    check(OQIKhorus::returnQuests);

    const std::wstring_view chronicles = OQITamora::quests[OQITamora::Chronicles].walkthrough;
    for (const auto* volume : {L"Том I.", L"Том II.", L"Том III.", L"Том IV.", L"Том V."}) {
        Check(chronicles.find(volume) != std::wstring_view::npos);
    }
}

}  // namespace

int main() {
    TestTamora();
    TestAlbatros();
    TestAdarmos();
    TestKhorus();
    TestDeparture();
    TestWalkthroughCoverage();
    TestChapterThree();
    TestPirateGoldStages();
    TestJharkendar();
}
