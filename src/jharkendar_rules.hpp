#pragma once

// Included inside OQI to use the same read-only game queries as the other catalogs.
static OQIKondehra::Start JharkendarOffer(
    const char* info, const char* npc,
    std::initializer_list<std::pair<std::optional<int>, int>> prerequisites) {
    if (Told(info) != 0) return Start::Unknown;
    return WithNpc(Require(prerequisites), npc);
}

static OQIKondehra::Start JharkendarStart(OQIJharkendar::QuestId id) {
    namespace J = OQIJharkendar;
    switch (id) {
    case J::Ogres:
        return JharkendarOffer("DIA_KILLIAN_OGER", "KDW_14094_KILLIAN",
                               {{Told("DIA_KILLIAN_GOBLINDORF"), 1}});
    case J::PirateCamp:
        return JharkendarOffer("DIA_KILLIAN_PIRATEN", "KDW_14094_KILLIAN",
                               {{Told("DIA_KILLIAN_GOBLINDORF"), 1}, {Told("DIA_PIR_8000_GREG_WANTTOSIGNUP"), 0}});
    case J::Ship:
        return JharkendarOffer("DIA_PIR_8000_GREG_VISITSHIP", "PIR_8000_GREG",
                               {{Told("DIA_PIR_8000_GREG_WANTTOSIGNUP"), 1}});
    case J::Skip:
        return JharkendarOffer("DIA_PIR_8000_GREG_AUFTRAG", "PIR_8000_GREG",
                               {{Told("DIA_PIR_8000_GREG_VISITSHIP"), 1}});
    case J::Focus:
        return JharkendarOffer("DIA_PIR_8000_GREG_SUCHESKIP", "PIR_8000_GREG",
                               {{Told("DIA_PIR_8000_GREG_AUFTRAG"), 1}});
    case J::Weapon:
        return JharkendarOffer("DIA_MOD_RHEN_SCHIFF", "PIR_8018_RHEN",
                               {{Told("DIA_MOD_RHEN_AUSKUNFT"), 1}});
    case J::Brandon:
        return JharkendarOffer("DIA_8015_BRANDON_WANNALEARN", "PIR_8015_BRANDON", {});
    case J::Hunt:
        return JharkendarOffer("DIA_PIR_8003_ALLIGATORJACK_JAGD", "PIR_8003_ALLIGATORJACK",
                               {{Told("DIA_PIR_8003_ALLIGATORJACK_PERM"), 1}});
    case J::Loot:
        return JharkendarOffer("DIA_PIR_8009_JENKINS_PIRATENBEUTE", "PIR_8009_JENKINS",
                               {{Told("DIA_PIR_8009_JENKINS_NACHDENKLICH"), 1}});
    case J::Collector:
        return JharkendarOffer("DIA_PIR_8017_TOM_HELLO", "PIR_8017_TOM",
                               {{Told("DIA_KDW_14091_SEHER_SUCHEADANOSTEMPEL"), 1}});
    case J::Mine:
        return JharkendarOffer("DIA_PIR_8024_KENDRICK_SUCHESCATTY", "PIR_8024_KENDRICK",
                               {{Value("MIS_ZOFFPIRATENLAGER"), 1}, {Told("DIA_PIR_8024_KENDRICK_HINWEIS"), 1}});
    case J::Temple:
        // Tom starts the temple quest in the same callback that closes Collector.
        return JharkendarOffer("DIA_PIR_8017_TOM_GEFALLEN", "PIR_8017_TOM",
                               {{Value("MIS_KUNSTSAMMLER"), 1}, {Value("MIS_SUCHENACHSKIP"), 2},
                                {InventoryAmount("ITMI_ADDON_STONE_01") > 0, 1},
                                {InventoryAmount("ITMI_ADDON_STONE_02") > 0, 1},
                                {InventoryAmount("ITMI_ADDON_STONE_03") > 0, 1},
                                {InventoryAmount("ITMI_ADDON_STONE_04") > 0, 1},
                                {InventoryAmount("ITMI_ADDON_STONE_05") > 0, 1}});
    case J::Purse:
        // Garvell's once-only greeting requires ZS_TALK, reached by talking to him.
        return JharkendarOffer("DIA_PIR_8019_GARVELL_HELLO", "PIR_8019_GARVELL", {});
    case J::Dice:
        return JharkendarOffer("DIA_PIR_8001_FRANCIS_LANGEWEILE", "PIR_8001_FRANCIS",
                               {{Value("FRANCISDEAL"), 1}, {Value("MIS_ZOFFPIRATENLAGER"), 2}});
    case J::Seer:
        // An already-read first letter with no mission state is contradictory.
        if (Value("ERSTERBRIEFSEHERGELESEN") != 0) return Start::Unknown;
        return InventoryAmount("ITWR_SEHERERSTERBRIEF") > 0 ? Start::Yes : Start::Later;
    case J::Gods:
        return JharkendarOffer("DIA_SEHER_ERSTEFRAGEN", "KDW_14091_SEHER",
                               {{Value("MIS_DERSEHER"), 1}, {Told("DIA_SEHER_SEHERGEFUNDEN"), 1}});
    case J::Disc:
        return JharkendarOffer("DIA_KDW_14091_SEHER_ARTEFAKTHIMMELSSCHEIBE", "KDW_14091_SEHER",
                               {{Value("MIS_DERSEHER"), 1}, {Told("DIA_KDW_14091_SEHER_ARTEFAKTKLAUE"), 1}});
    case J::Claw:
        return JharkendarOffer("DIA_KDW_14091_SEHER_ARTEFAKTKLAUE", "KDW_14091_SEHER",
                               {{Value("MIS_DERSEHER"), 1}, {Told("DIA_KDW_14091_SEHER_WARUMHIER"), 1}});
    case J::SearchTemple:
        return JharkendarOffer("DIA_KDW_14091_SEHER_SUCHEADANOSTEMPEL", "KDW_14091_SEHER",
                               {{Value("MIS_DERSEHER"), 1}, {Told("DIA_KDW_14091_SEHER_ARTEFAKTHIMMELSSCHEIBE"), 1}});
    case J::Library:
        return JharkendarOffer("DIA_KDW_14091_SEHER_SUCHEBIBLIOTHEK", "KDW_14091_SEHER",
                               {{Value("MIS_SUCHEADANOSTEMPEL"), 2}, {Told("DIA_KDW_14091_SEHER_STEINTAFELADANOSTEMPEL"), 1}});
    default:
        return Start::Unknown;
    }
}

static OQIKondehra::Result InspectJharkendar(OQIJharkendar::QuestId id, Facts facts, bool currentVisit) {
    namespace J = OQIJharkendar;
    if (facts.flag == 0 && facts.journal == Journal::Absent) {
        facts.windowClosed = id == J::PirateCamp && Told("DIA_KILLIAN_PIRATEN") == 1
            && Told("DIA_PIR_8000_GREG_WANTTOSIGNUP") == 1;
        if (currentVisit && !facts.windowClosed) facts.start = JharkendarStart(id);
    }
    const auto focusesActivated = id == J::Stones ? Value("SC_ADW_ACTIVATEDALLTELEPORTSTONES") : std::nullopt;
    return J::Inspect(id, facts, focusesActivated);
}

static const wchar_t* JharkendarNext(OQIJharkendar::QuestId id, Status status, bool staffFound) {
    namespace J = OQIJharkendar;
    if (status != Status::Running) return nullptr;
    switch (id) {
    case J::Ogres:
        if (Value("HOEHLEKHORINISOGERBESIEGT") == 1 && Told("DIA_KILLIAN_OGER") == 1)
            return L"Пещера очищена. Доложите Киллиану.";
        break;
    case J::Spirit:
        if (Value("MIS_GOBLINDORF") == 2 && Value("PIR_29520_SPENCER_ISDEAD") == 1
            && Told("DIA_KILLIAN_GOBLINDORF") == 1) return L"Расскажите Киллиану о Спенсере.";
        break;
    case J::Focus:
        if (InventoryAmount("ITMI_FOCUS") > 0 && Told("DIA_PIR_8000_GREG_SUCHESKIP") == 1)
            return L"Фокус уже у вас. Покажите его Грегу.";
        break;
    case J::Brandon:
        if (InventoryAmount("ITFO_ADDON_SCHNELLERHERING") > 0 && Told("DIA_8015_BRANDON_WANNALEARN") == 1)
            return L"Напиток уже у вас. Отдайте его Брэндону.";
        break;
    case J::Purse:
        if (InventoryAmount("ITMI_GARVELLBEUTEL") > 0 && Told("DIA_PIR_8019_GARVELL_HELLO") == 1)
            return L"Кошелёк уже у вас. Верните его Гарвеллу.";
        break;
    case J::Staff:
        if (staffFound && Told("DIA_SPENCER_29520_FRAGERITUAL") == 1)
            return L"Посох уже у вас. Отнесите его Спенсеру в Хоринис.";
        break;
    case J::Hideout:
        if (Value("ALLIGATORENVERSTECKGEFUNDEN") == 1) return L"Укрытие найдено. Сообщите Аллигатору Джеку.";
        break;
    default:
        break;
    }
    return nullptr;
}
