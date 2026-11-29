#pragma once

static std::optional<bool> KhorusFleetIntel() {
    const auto lookout = Value("MIS_AUSGUCK");
    if (lookout == 1 || lookout == 2) return true;
    const auto dialogue = Told("KH_5004_VLK_HARALD_ORKFLOTTE");
    return dialogue ? std::optional<bool>{*dialogue == 1} : std::nullopt;
}

static Start KhorusStartRule(OQIKhorus::QuestId id, bool onIsland) {
    namespace K = OQIKhorus;
    const auto chapter = Value("KAPITEL");
    if (!chapter) return Start::Unknown;
    if (*chapter < 2) return Start::Later;
    if (*chapter != 2 || id == K::Fleet || id == K::Goblins) return Start::Unknown;
    if (!onIsland) return Value("CURRENTLEVEL") ? Start::Later : Start::Unknown;

    switch (id) {
    case K::Provisions: return KhorusDialogOffer("DIA_DANDOLO_KH_HALLO");
    case K::Orcs: return Start::Yes; // The visit starts with a beach trigger rather than a dialogue.
    case K::Vikas: return KhorusDialogOffer("KH_5004_VLK_HARALD_HALLO");
    case K::Liberation: return KhorusDialogOffer("KH_5002_VLK_MARTIS_HALLO");
    case K::Patrols: return KhorusDialogOffer("KH_5003_NONE_TOM_ORKKUNDSCHAFTER");
    case K::Lighthouse: return KhorusDialogOffer("KH_5001_NONE_TADEUS_RAUSSPRINGEN");
    case K::StoneCircle: return KhorusDialogOffer("KH_5009_NONE_VALANDRAE_HELLO_IMPORTANT");
    case K::HolyBook: return KhorusDialogOffer("KH_5007_VLK_PETRA_PROBLEM");
    case K::Medicine: return KhorusDialogOffer("KH_5005_NONE_VALINE_MEDIZIN");
    case K::Wine: return KhorusDialogOffer("VLK_2243_KOLWIN_CANIHELP");
    case K::WargSkins: return KhorusDialogOffer("NONE_2240_HENRY_AUFTRAG");
    case K::Meat: return KhorusDialogOffer("NONE_2238_LOGA_JAGD");
    case K::Ferell: return KhorusDialogOffer("KH_5002_VLK_MARTIS_KOHLENMINESUCHE");
    default: return Start::Unknown;
    }
}

static Result InspectKhorus(OQIKhorus::QuestId id, Facts& facts, bool onIsland) {
    facts.windowClosed = facts.journal == Journal::Failure || facts.journal == Journal::Obsolete;
    if (facts.flag == 0) facts.start = KhorusStartRule(id, onIsland);
    return Evaluate(facts);
}

static Result InspectKhorusReturn(Facts& facts) {
    facts.windowClosed = facts.journal == Journal::Failure || facts.journal == Journal::Obsolete;
    const auto chapter = Value("KAPITEL");
    if (facts.flag == 0 && chapter && *chapter < 4) facts.start = Start::Later;
    return Evaluate(facts);
}
