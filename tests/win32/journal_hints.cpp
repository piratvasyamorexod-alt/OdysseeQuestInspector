#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "chapter_three.hpp"
#include "jharkendar.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <iterator>
#include <string>
#include <string_view>
#include <utility>
#include <unordered_map>
#include <vector>

using namespace OQIKondehra;
namespace J = OQIJharkendar;

static void Check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "%s\n", message);
        std::exit(1);
    }
}

// The renderer records the bytes passed to ZenGin. A one-pixel width per byte
// forces deterministic wrapping without requiring the game's font or renderer.
struct zSTRING {
    std::string bytes;
    explicit zSTRING(const char* data) : bytes(data) {}
};
struct zCOLOR { unsigned long dword; };
struct Font {
    int GetFontX(const zSTRING& text) const { return static_cast<int>(text.bytes.size()); }
};
struct JournalRect { int x, y, width, height; };
struct JournalLayout {
    int details = 50, rows = 32, line = 1, footer = 40;
    int width = 140;
    int Y(int row) const { return row; }
    int Right() const { return width; }
};
struct JournalMouse {
    bool pressed = false;
    int wheel = 0;
    bool Over(const JournalRect&) const { return false; }
};
struct JournalInput {
    int mouseWheel = 0;
    bool mouseClick = false, close = false, hint = false;
    int hintLines = 0, selection = 0, hintPages = 0, pages = 0, locations = 0;
};

enum {
    MOUSE_WHEELUP = 1, MOUSE_WHEELDOWN, MOUSE_BUTTONLEFT, KEY_ESCAPE,
    KEY_UP, KEY_DOWN, KEY_PGUP, KEY_PGDN, KEY_LEFT, KEY_RIGHT, KEY_RETURN, KEY_NUMPADENTER
};
struct ViewInput { virtual int HandleEvent(int key) = 0; };
static bool returnDown = false;
static bool WindowsKey(int key) { return key == VK_RETURN && returnDown; }
static void* ForegroundGameWindow() { return &returnDown; }
static bool ShiftDown() { return false; }

struct JournalView : ViewInput {
    JournalInput pending;
    std::array<bool, 8> windowsKeys{};
    std::optional<int> hintScrollBar, hintGrabOffset;
    Font font;
    std::vector<std::string> labels;
    Font* GetFont() { return &font; }
    int anx(int px) const { return px; }
    int any(int px) const { return px; }
    void CreateText(int, int, const zSTRING& text, float, zCOLOR&, int, int) {
        labels.push_back(text.bytes);
    }
#include "journal_input.inc"
};

static JournalView view;
static auto* journal = &view;
static std::optional<std::size_t> revealedQuest;
static int hintOffset = 0;
static constexpr int wheelLines = 3;
enum class Ink : unsigned long { Paper, Bright, Gold, Muted };
struct QuestItem {
    std::string title;
    Result result;
    const wchar_t* nextStep = nullptr;
};
static std::vector<QuestItem> questItems;
struct Catalog { const Quest* entries; };
static Catalog catalog{J::quests.data()};
static const Catalog& SelectedCatalog() { return catalog; }
static std::string QuestTitle(const QuestItem& item) { return item.title; }
static Ink QuestInk(const QuestItem&) { return Ink::Paper; }
static const wchar_t* ClosedNotice(std::size_t id) { return catalog.entries[id].caution; }
static const wchar_t* StatusText(Status status);
static const wchar_t* QuestStatus(const QuestItem& item) { return StatusText(item.result.status); }
static void HideHint() { revealedQuest.reset(); hintOffset = 0; }
static std::optional<int> UpdateScrollBar(const JournalRect&, int count, int capacity,
    int& offset, std::optional<int>&, const JournalMouse&) {
    offset = std::clamp(offset, 0, (std::max)(0, count - capacity));
    return {};
}
#include "journal_details.inc"

// Record the same read-only inputs the game adapter supplies to the rules.
static std::unordered_map<std::string, int> values, told, inventory;
static bool fixture = false, npcPresent = true;
static std::optional<int> Lookup(const std::unordered_map<std::string, int>& map, const char* name) {
    const auto item = map.find(name);
    return item == map.end() ? std::nullopt : std::optional<int>{item->second};
}
static std::optional<int> Value(const char* name) {
    if (fixture) return Lookup(values, name);
    return std::string_view(name) == "MIS_GOBLINDORF" ? 2 : 1;
}
static std::optional<int> Told(const char* name) { return fixture ? Lookup(told, name) : std::optional<int>{1}; }
static Start Require(std::initializer_list<std::pair<std::optional<int>, int>> checks) {
    bool incomplete = false;
    for (const auto& check : checks) {
        if (check.first && *check.first != check.second) return Start::Later;
        if (!check.first) incomplete = true;
    }
    return incomplete ? Start::Unknown : Start::Yes;
}
static Start WithNpc(Start ready, const char*) { return ready == Start::Yes && !npcPresent ? Start::Unknown : ready; }
static int InventoryAmount(const char* name) { return fixture ? Lookup(inventory, name).value_or(0) : 1; }
#include "jharkendar_rules.hpp"

static bool IsRepresentable(std::wstring_view text) {
    BOOL usedReplacement = FALSE;
    const int length = static_cast<int>(text.size());
    std::string out(text.size(), '\0');
    const int bytes = WideCharToMultiByte(1251, WC_NO_BEST_FIT_CHARS, text.data(), length,
                                         out.data(), length, nullptr, &usedReplacement);
    return bytes == length && !usedReplacement;
}

static std::vector<std::string> Paint(std::size_t id, const JournalLayout& layout) {
    view.labels.clear();
    PaintDetails(layout, id, view.TakeInput(), {});
    std::vector<std::string> labels;
    for (std::size_t i = 0; i < view.labels.size(); i += 2) {
        Check(i + 1 < view.labels.size() && view.labels[i] == view.labels[i + 1],
              "The text and its shadow must use the same engine bytes");
        labels.push_back(view.labels[i]);
    }
    return labels;
}

static std::vector<std::string> ReadNumberedParagraphs(const std::vector<std::string>& labels) {
    std::vector<std::string> out;
    for (const auto& line : labels) {
        if (line.rfind("1. ", 0) == 0 || line.rfind("2. ", 0) == 0) out.push_back(line);
        else if (!out.empty()) out.back() += ' ' + line;
    }
    return out;
}

static void CheckJharkendarStatuses() {
    fixture = true;
    // Opening state verified in the archived Jharkendar visit: no mission progress,
    // no collection turn-in, no deal with Francis, and no first Seer letter read.
    values = {{"MIS_KUNSTSAMMLER", 0}, {"MIS_SUCHENACHSKIP", 0}, {"MIS_ZOFFPIRATENLAGER", 0},
              {"FRANCISDEAL", 0}, {"ERSTERBRIEFSEHERGELESEN", 0}, {"MIS_DERSEHER", 0}};
    told = {{"DIA_PIR_8017_TOM_GEFALLEN", 0}, {"DIA_PIR_8019_GARVELL_HELLO", 0},
            {"DIA_PIR_8001_FRANCIS_LANGEWEILE", 0}, {"DIA_SEHER_ERSTEFRAGEN", 0},
            {"DIA_SEHER_SEHERGEFUNDEN", 0}, {"DIA_KDW_14091_SEHER_ARTEFAKTKLAUE", 0},
            {"DIA_KDW_14091_SEHER_ARTEFAKTHIMMELSSCHEIBE", 0}};
    const auto check = [](J::QuestId id, Facts facts, Status expected, bool current = true) {
        auto& item = questItems[id];
        item.result = InspectJharkendar(id, facts, current);
        Check(item.result.status == expected, J::quests[id].topic);
        const auto labels = Paint(id, {50, 32, 1, 40, 350});
        Check(labels.size() >= 3 && labels[2] == Russian(StatusText(expected)), "Status shown on the quest card");
    };
    constexpr auto visit = std::array{J::Temple, J::Purse, J::Dice, J::Seer, J::Gods, J::Disc};
    for (const auto id : visit) {
        check(id, {0, Journal::Absent}, id == J::Purse ? Status::Available : Status::Later);
        check(id, {1, Journal::Absent}, Status::Running);
        check(id, {0, Journal::Running}, Status::Running);
        check(id, {2, Journal::Absent}, Status::Done);
        check(id, {0, Journal::Success}, Status::Done);
        check(id, {2, Journal::Failure}, Status::Unknown);
        check(id, {std::nullopt, Journal::Absent}, Status::Unknown);
        check(id, {0, Journal::Absent}, Status::Unknown, false);
    }
    values["MIS_KUNSTSAMMLER"] = 1;
    values["MIS_SUCHENACHSKIP"] = 2;
    for (int stone = 1; stone <= 4; ++stone) inventory["ITMI_ADDON_STONE_0" + std::to_string(stone)] = 1;
    check(J::Temple, {0, Journal::Absent}, Status::Later);
    inventory["ITMI_ADDON_STONE_05"] = 1;
    check(J::Temple, {0, Journal::Absent}, Status::Available);
    npcPresent = false;
    check(J::Purse, {0, Journal::Absent}, Status::Unknown);
    npcPresent = true;
    told["DIA_PIR_8019_GARVELL_HELLO"] = 1;
    check(J::Purse, {0, Journal::Absent}, Status::Unknown);
    values["MIS_ZOFFPIRATENLAGER"] = 2;
    check(J::Dice, {0, Journal::Absent}, Status::Later);
    values["FRANCISDEAL"] = 1;
    check(J::Dice, {0, Journal::Absent}, Status::Available);
    inventory["ITWR_SEHERERSTERBRIEF"] = 1;
    check(J::Seer, {0, Journal::Absent}, Status::Available);
    values["ERSTERBRIEFSEHERGELESEN"] = 1;
    check(J::Seer, {0, Journal::Absent}, Status::Unknown);
    check(J::Seer, {3, Journal::Running}, Status::Missed);
    values["MIS_DERSEHER"] = 1;
    check(J::Gods, {0, Journal::Absent}, Status::Later);
    check(J::Disc, {0, Journal::Absent}, Status::Later);
    told["DIA_SEHER_SEHERGEFUNDEN"] = 1;
    told["DIA_KDW_14091_SEHER_ARTEFAKTKLAUE"] = 1;
    check(J::Gods, {0, Journal::Absent}, Status::Available);
    check(J::Disc, {0, Journal::Absent}, Status::Available);
    fixture = false;
}

int main() {
    const std::string shipTitle = "\xCA\xEE\xF0\xE0\xE1\xEB\xFC\x20\xEF\xE8\xF0\xE0\xF2\xEE\xE2";
    const std::string running = "\xC2\xFB\xEF\xEE\xEB\xED\xFF\xE5\xF2\xF1\xFF";
    const std::string hideButton = "\xD1\xEA\xF0\xFB\xF2\xFC\x20\xEF\xEE\xE4\xF1\xEA\xE0\xE7\xEA\xF3\x20\x20\x20\x45\x6E\x74\x65\x72";
    const std::vector<std::string> expectedShip{
        "\x31\x2E\x20\xD1\xEF\xF0\xEE\xF1\xE8\xF2\xE5\x20\xC3\xF0\xE5\xE3\xE0\x2C\x20\xEC\xEE\xE6\xED\xEE"
        "\x20\xEB\xE8\x20\xEF\xEE\xEF\xE0\xF1\xF2\xFC\x20\xED\xE0\x20\xEA\xEE\xF0\xE0\xE1\xEB\xFC\x2E\x20"
        "\xC2\xFB\xEF\xEE\xEB\xED\xE8\xF2\xE5\x20\xEF\xEE\xF0\xF3\xF7\xE5\xED\xE8\xE5\x20\xEE\x20\xD1\xEA"
        "\xE8\xEF\xE5\x20\xE8\x20\xEF\xEE\xEB\xF3\xF7\xE8\xF2\xE5\x20\xF0\xE0\xE7\xF0\xE5\xF8\xE5\xED\xE8"
        "\xE5\x20\xC3\xF0\xE5\xE3\xE0\x2E",
        "\x32\x2E\x20\xCF\xEE\xF1\xEB\xE5\x20\xFD\xF2\xEE\xE3\xEE\x20\xEF\xEE\xEF\xF0\xEE\xF1\xE8\xF2\xE5"
        "\x20\xD1\xEA\xE8\xEF\xE0\x20\xEE\xF2\xE2\xE5\xE7\xF2\xE8\x20\xE2\xE0\xF1\x20\xED\xE0\x20\xEA\xEE"
        "\xF0\xE0\xE1\xEB\xFC\x2E\x20\xC8\xEC\xE5\xED\xED\xEE\x20\xE5\xE3\xEE\x20\xE4\xE8\xE0\xEB\xEE\xE3"
        "\x20\xE7\xE0\xE2\xE5\xF0\xF8\xE0\xE5\xF2\x20\xEF\xEE\xF0\xF3\xF7\xE5\xED\xE8\xE5\x2E"
    };
    questItems.resize(J::QuestCount, {shipTitle, {Status::Running, Evidence::Script}});
    const JournalLayout narrow;
    auto labels = Paint(J::Ship, narrow);
    Check(labels.size() == 4 && labels[1] == shipTitle && labels[2] == running,
          "The untranslated DAT title and rendered status must be intact while the hint is hidden");

    view.HandleEvent(KEY_RETURN);
    labels = Paint(J::Ship, narrow);
    Check(labels.size() > 6 && labels[3] == hideButton,
          "Enter opens both paragraphs and forces visual wrapping");
    Check(ReadNumberedParagraphs(labels) == expectedShip,
          "The two shipped paragraphs must reach zSTRING in exact Windows-1251 after wrapping");
    Check(ReadNumberedParagraphs(Paint(J::Ship, narrow)) == expectedShip,
          "An ordinary redraw must preserve the opened hint");
    returnDown = true;
    Check(Paint(J::Ship, narrow).size() == 4, "The Win32 Enter path closes the same hint");
    returnDown = false;

    const auto detail = InspectJharkendar(J::Ogres, {1, Journal::Running}, true);
    questItems[J::Ogres].result = detail;
    questItems[J::Ogres].nextStep = JharkendarNext(J::Ogres, detail.status, false);
    view.HandleEvent(KEY_RETURN);
    labels = Paint(J::Ogres, {50, 32, 1, 40, 350});
    Check(labels.size() > 4 && labels[4] == "\xCF\xE5\xF9\xE5\xF0\xE0\x20\xEE\xF7\xE8\xF9\xE5\xED\xE0\x2E\x20\xC4\xEE\xEB\xEE\xE6\xE8\xF2\xE5"
        "\x20\xCA\xE8\xEB\xEB\xE8\xE0\xED\xF3\x2E",
          "The current-step hint in the rules header must reach the engine in Windows-1251");
    HideHint();

    for (const auto& quest : J::quests) {
        for (const auto* value : {quest.fallbackTitle, quest.walkthrough, quest.caution}) {
            if (value) Check(IsRepresentable(value), quest.topic);
        }
    }
    for (const auto id : {J::Ogres, J::Spirit, J::Focus, J::Brandon, J::Purse, J::Staff, J::Hideout}) {
        const auto* text = JharkendarNext(id, Status::Running, true);
        Check(text && IsRepresentable(text), "Each current-step note must be representable in Windows-1251");
    }

    CheckJharkendarStatuses();

    catalog.entries = quests.data();
    questItems[Island].nextStep = nullptr;
    view.HandleEvent(KEY_RETURN);
    labels = Paint(Island, {50, 32, 1, 40, 700});
    Check(labels.size() > 4 && labels[4].rfind("\x31\x2E\x20\xCD\xE0\x20\xAB\xC0\xEB\xFC\xE1\xE0\xF2\xF0\xEE\xF1\xE5\xBB\x20\xE7\xE0\xEA\xF0\xEE"
        "\xE9\xF2\xE5", 0) == 0,
          "The older Kondehra walkthrough must follow the same byte contract");
}
