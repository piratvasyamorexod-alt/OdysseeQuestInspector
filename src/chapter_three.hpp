#pragma once

#include "albatros.hpp"
#include "departure.hpp"

#include <string_view>

namespace OQIChapterThree {

using OQIKondehra::Quest;
using OQIDeparture::Step;

enum class World { Unknown, Ship, Khorinis };

inline World LoadedWorld(std::string_view name) {
    const auto directory = name.find_last_of("/\\");
    if (directory != name.npos) name.remove_prefix(directory + 1);
    const auto equals = [name](std::string_view expected) {
        if (name.size() != expected.size() && name.size() != expected.size() + 4) return false;
        for (std::size_t i = 0; i < name.size(); ++i) {
            char ch = name[i];
            if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
            const char wanted = i < expected.size() ? expected[i] : ".ZEN"[i - expected.size()];
            if (ch != wanted) return false;
        }
        return true;
    };
    if (equals("NEWWORLD") || equals("KHORINIS")) return World::Khorinis;
    if (equals("SEAWORLD") || equals("SEAWORLD2") || equals("SEAWORLD3")
        || equals("SEAWORLDFIGHT")) return World::Ship;
    return World::Unknown;
}

inline constexpr Quest prisoner{
    "TOPIC_MARTINGEFANGEN", "MIS_MARTIN_BEFREIUNG",
    L"После боя спуститесь под палубу орочьего корабля. Поговорите с Мартином у решётки, найдите его меч в сундуке и верните ему. В том же сундуке лежит письмо орков.\n"
    L"Вернитесь с Мартином на «Альбатрос» и поговорите с ним на борту.", false, nullptr, L"Пленник"
};

inline constexpr Quest letter{
    "TOPIC_ORKBRIEF", "MIS_ORKBRIEF",
    L"Откройте инвентарь и прочитайте письмо из сундука с мечом Мартина. Покажите его Герноту, затем отдайте Вульфиасу.\n"
    L"Дождитесь следующего дня, заберите перевод у Вульфиаса и прочитайте его в инвентаре. Отнесите прочитанный перевод Герноту.\n"
    L"Доложите Балдвину. Согласуйте отплытие и зайдите в капитанскую каюту, чтобы высадиться у Хориниса.", false, nullptr,
    L"Письмо на языке орков"
};

inline constexpr Quest ore{
    "TOPIC_KHORINISMISSION", "MIS_KHORINISMISSION",
    L"Расспросите Мартина и Балдвина о лорде Хагене. В Хоринисе получите доступ в город через картины Джакомо.\n"
    L"У Гранта возьмите поручение проверить лояльность наёмников. Через тюремщика Гамлета доберитесь до Седрика и покажите ему грамоту.\n"
    L"Достаньте ключ от старой шахты у Гранта или из его сундука в казарме. Заберите десять ящиков с рудой и сдайте Герноту.", true, nullptr,
    L"Руда для короля"
};

inline constexpr Quest darkMages{
    "TOPIC_MODSCHWARZMAGIER", "MIS_MODSCHWARZMAGIER",
    L"Расспросите Мартина и поговорите с Вульфиасом. В Хоринисе поговорите с Гекардом у озера, а в городе — с Зордианом.\n"
    L"Выполните задания Гранта, чтобы попасть к Доншаку. Добудьте и прочитайте письмо Доншака, затем расскажите о нём Седрику и Герноту.", true, nullptr,
    L"Темные маги в Хоринисе"
};

inline constexpr Quest important{
    "TOPIC_KHORINISHAUPTMISSIONEN", "MIS_KHORINISHAUPTMISSIONEN",
    L"Доставьте десять ящиков руды и письмо Доншака, разберитесь с наёмниками орков и освободите Седрика.\n"
    L"Помогите рудокопам добраться до рыбацкой деревни, зачистите орочий лагерь у фермы Онара и получите послание Андре для Балдвина.\n"
    L"Закройте цепочку обсерватории у Сейана и договоритесь о возвращении на корабль с Гернотом.", true, nullptr,
    L"Важные миссии в Хоринисе"
};

inline constexpr Quest hagen{
    "TOPIC_FINDELORDANDRE", "MIS_FINDELORDANDRE",
    L"После высадки поговорите с Гернотом. На ферме Онара спросите Гуннара, где искать ополчение.\n"
    L"Отправляйтесь в бывший лагерь Декстера. Спросите лорда Андре, куда ушёл Хаген.", true, nullptr, L"Где лорд Хаген?"
};

inline constexpr Quest baldwinMessage{
    "TOPIC_BOTSCHAFTANLORDBALDWIN", "MIS_BOTSCHAFTANLORDBALDWIN",
    L"После боя у фермы Онара получите у лорда Андре запечатанное послание. Когда Гернот разрешит вернуться на корабль, отдайте послание Балдвину.",
    true, nullptr, L"Сообщение лорду Балдвину"
};

inline constexpr Quest pirateGold{
    OQIAlbatros::quests[OQIAlbatros::PirateGold].topic,
    OQIAlbatros::quests[OQIAlbatros::PirateGold].flag,
    L"Идите на север за рыбацкую деревню. Найдите Спенсера в поселении гоблинов и обыщите затонувший корабль в болоте под деревней. В каюте лежит записка Раубейна и его оружие.\n"
    L"Помогите Спенсеру с ритуалом и расспросите дух Раубейна о кладе. Спенсер проведёт к пещере под домами гоблинов. Выкопайте клад и отдайте Спенсеру амулет.\n"
    L"Поиск продолжится в Варанте. Обыщите каюту Краснобородого на его корабле, заберите письмо и копию карты. От места высадки у Эрнста плывите вдоль берега к руинам с Пайком. За руинами в гроте ищите сундук с частью золота на площадке с грибами.\n"
    L"В Угаре получите у Клааса карту острова Мендосы и покажите её Балдвину. В шестой главе на острове найдите Сэма. Возьмите части дневника у двух главарей мятежников на островках с падальщиками и кротокрысами и отдайте Сэму.\n"
    L"Чтобы найти клад на острове, прочитайте карту Сэма и раскопайте 12 мест на обоих островках. Сложите буквы по номерам. Подсказка укажет место рядом с палаткой. Расскажите Балдвину о бегстве Мендосы на Дракону, когда узнаете об этом из письма или от Сэма.",
    true, nullptr, L"Пиратское золото"
};

enum ShipQuest : std::size_t { Prisoner, Letter, LordHagen, Ore, DarkMages, Important, BaldwinMessage, Fleet, ShipQuestCount };
inline constexpr std::array<Quest, ShipQuestCount> shipQuests{{
    prisoner, letter, hagen, ore, darkMages, important, baldwinMessage, OQIAlbatros::quests[OQIAlbatros::Fleet]
}};

inline constexpr auto chapterTwoShipQuests = [] {
    std::array<Quest, OQIAlbatros::quests.size() + 2> result{};
    std::size_t index = 0;
    for (const auto& quest : OQIAlbatros::quests) result[index++] = quest;
    result[index++] = prisoner;
    result[index] = letter;
    return result;
}();

inline OQIKondehra::Result Inspect(OQIKondehra::Facts facts) {
    using namespace OQIKondehra;
    if ((facts.journal == Journal::Failure || facts.journal == Journal::Obsolete) && facts.flag != 2) {
        return {Status::Missed, Evidence::Journal};
    }
    return Evaluate(facts);
}

inline OQIKondehra::Result InspectShip(ShipQuest id, OQIKondehra::Facts facts,
                                     bool atSeaBattle, bool hasLetter) {
    using namespace OQIKondehra;
    if (facts.flag == 0) {
        if (id == Letter) facts.start = hasLetter ? Start::Yes : Start::Later;
        if (id == Prisoner) facts.start = atSeaBattle ? Start::Yes : Start::Later;
    }
    return Inspect(facts);
}

inline Step ShipStep(ShipQuest id, OQIKondehra::Status status) {
    using OQIKondehra::Status;
    if (status == Status::Done) return Step::Done;
    if (status == Status::Missed) return Step::Missed;
    if (id == LordHagen || id == Ore || id == DarkMages || id == Important
        || status == Status::Later) return Step::Deferred;
    return OQIDeparture::Whole(status, true);
}

inline constexpr Quest KhorinisQuest(const char* topic, const char* flag,
                                    const wchar_t* title, const wchar_t* hint,
                                    bool continues = false) {
    return {topic, flag, hint, continues, nullptr, title};
}

inline constexpr auto khorinisQuests = std::array{
    hagen, important, darkMages, ore, pirateGold,
    KhorinisQuest("TOPIC_GEFAHRDURCHWARANE", "MIS_GEFAHRDURCHWARANE", L"Опасные вараны",
        L"После разговора с Гернотом отбейте нападение. Обойдите островок, избавьтесь от оставшихся варанов и доложите Герноту."),
    KhorinisQuest("TOPIC_BALTRAMFLUCHTHELFER", "MIS_BALTRAMFLUCHTHELFER", L"Помощь при побеге",
        L"Найдите Балтрама на пляже рядом с портом. Возьмите у Гернота грамоту и покажите её Балтраму. Поговорите с Фаримом и Алриком, затем выведите Гритту к маяку через восточные ворота."),
    KhorinisQuest("TOPIC_BIERDURST", "MIS_BIERDURST", L"Пиво для утоления жажды",
        L"Поговорите с беженцем в проходе канализации перед большим залом. Принесите ему пиво."),
    KhorinisQuest("TOPIC_LEUCHTTURMKHORINIS", "MIS_LEUCHTTURMKHORINIS", L"Маяк Хориниса",
        L"Расспросите Фарима, освободите маяк от орков и вернитесь к Фариму."),
    KhorinisQuest("TOPIC_ORKSOELDNERKHORINIS", "MIS_ORKSOELDNERKHORINIS", L"Наемники орков в Хоринисе",
        L"Расскажите Герноту о наёмниках. Проникните в город через продажу картин. Выполните поручения Гранта и Доншака, затем доложите Седрику и Герноту."),
    KhorinisQuest("TOPIC_ROLANDSELTERN", "MIS_ROLANDSELTERN", L"Отец и мать",
        L"Расспросите Балтрама и Эрола. Найдите мать в северном лагере беженцев, а Боспера — в подземном храме у раскопок. После спасения приведите его в лагерь."),
    KhorinisQuest("TOPIC_KHORINISMALER", "MIS_KHORINISMALER", L"Художник",
        L"Ищите Джакомо у водопада на плато возле фермы Бенгара. Принесите бумагу, помогите продать картины и найдите для него натурщика."),
    KhorinisQuest("TOPIC_PAPIERMALER", "MIS_PAPIERMALER", L"Бумага для рисования",
        L"Спросите Джакомо, у кого искать бумагу. Принесите её к его стоянке у водопада."),
    KhorinisQuest("TOPIC_BILDERVERKAUF", "MIS_BILDERVERKAUF", L"Сбыт картин",
        L"После поручений Андре вернитесь к Джакомо. Возьмите картины и работайте по его списку покупателей. Этот заказ даёт повод попасть в город."),
    KhorinisQuest("TOPIC_MODELLMALER", "MIS_MODELLMALER", L"Разыскивается орк",
        L"Оставьте Таррока в живых в пещере Дарона. Завершите путешествие с ним и предложите ему позировать Джакомо."),
    KhorinisQuest("TOPIC_FINDEHECKARD", "MIS_FINDEHECKARD", L"Поиск Гекарда",
        L"Разыщите бойца ополчения Гекарда у хижины Эрола на озере. Поговорите с ним и сообщите о находке заказчику."),
    KhorinisQuest("TOPIC_HECKARDSARMBRUST", "MIS_HECKARDSARMBRUST", L"Арбалет Гекарда",
        L"Расспросите Гекарда о месте нападения. Осмотрите плато, где на него напали луркеры, и верните ему арбалет."),
    KhorinisQuest("TOPIC_LURKERPLAGE", "MIS_LURKERPLAGE", L"Странные шныги",
        L"Узнайте у Гекарда о необычных луркерах на плато. Проверьте место нападения и сообщите о нём."),
    KhorinisQuest("TOPIC_BESONDERERHEILTRANK", "MIS_BESONDERERHEILTRANK", L"Особое зелье лечения",
        L"Узнайте у раненого Гекарда, чем ему помочь. Поговорите с Сагиттой и принесите Гекарду особое зелье."),
    KhorinisQuest("TOPIC_BROMORSGOLD", "MIS_BROMORSGOLD", L"Красный фонарь",
        L"Расспросите Бромора о «Красном фонаре» и поговорите с Бутчем. Проверьте поручение до штурма города."),
    KhorinisQuest("TOPIC_FEINDEINTAVERNE", "MIS_FEINDEINTAVERNE", L"Неприятные типы",
        L"Узнайте у Орлана, кто занял его таверну. Разберитесь с ними и вернитесь к Орлану."),
    KhorinisQuest("TOPIC_GREGORSBANDE", "MIS_GREGORSBANDE", L"Шайка Грегора",
        L"Расспросите лорда Андре о банде. Разыщите Грегора и отчитайтесь о результате."),
    KhorinisQuest("TOPIC_TILLINGEFAHR", "MIS_TILLINGEFAHR", L"Тилл в опасности",
        L"Поговорите с Рози на ферме Онара. Найдите Тилла и проводите его к матери."),
    KhorinisQuest("TOPIC_WERKZEUGSUCHE", "MIS_WERKZEUGSUCHE", L"Инструменты всегда пригодятся",
        L"Возьмите поручение в лесном лагере, соберите недостающие инструменты и принесите их заказчику."),
    KhorinisQuest("TOPIC_EROBERUNGSTADT", "MIS_EROBERUNGSTADT", L"Отвоевание Хориниса",
        L"Завершите нужные разговоры и поручения в занятом городе. Согласуйте штурм с лордом Андре и доложите ему после освобождения."),
    KhorinisQuest("TOPIC_BEFREIUNGDERFARMEN", "MIS_BEFREIUNGDERFARMEN", L"Орки на фермах",
        L"Поручение охватывает фермы Лобарта, Секоба, Бенгара и Акила. Освободите каждую и сообщите о результате."),
    KhorinisQuest("TOPIC_BEFREIUNGFARMLOBART", "MIS_BEFREIUNGFARMLOBART", L"Орки на ферме Лобарта",
        L"Зачистите ферму Лобарта и ближайшие подходы. Найдите Лобарта и сообщите ему, что можно возвращаться."),
    KhorinisQuest("TOPIC_BEFREIUNGFARMSEKOB", "MIS_BEFREIUNGFARMSEKOB", L"Орки на ферме Секоба",
        L"Зачистите ферму Секоба. Сообщите уцелевшим о том, что путь домой свободен."),
    KhorinisQuest("TOPIC_BEFREIUNGFARMBENGAR", "MIS_BEFREIUNGFARMBENGAR", L"Орки на ферме Бенгара",
        L"Поднимитесь на плато к ферме Бенгара, уберите орков и доложите об освобождении."),
    KhorinisQuest("TOPIC_BEFREIUNGFARMAKIL", "MIS_BEFREIUNGFARMAKIL", L"Орки на ферме Акила",
        L"Зачистите двор и подступы к ферме Акила. Ищите хозяина среди беженцев."),
    KhorinisQuest("TOPIC_ZWIELICHTERUMGANG", "MIS_ZWIELICHTERUMGANG", L"Сомнительная компания",
        L"Расспросите беженцев о подозрительных людях. Проверьте указанных в журнале участников и вернитесь к заказчику."),
    KhorinisQuest("TOPIC_ZUGANGKLOSTER", "MIS_ZUGANGKLOSTER", L"Свитки для лорда Андре",
        L"По поручению Андре найдите Дарона в северном лагере. Разберитесь с пещерой, получите ключ, заберите свитки в монастыре и отдайте Андре."),
    KhorinisQuest("TOPIC_ORKHOEHLE", "MIS_ORKHOEHLE", L"Опасная пещера",
        L"Дарон укажет пещеру, откуда слышны странные звуки. Поговорите с Тарроком. Если хотите открыть его задания, оставьте орка в живых."),
    KhorinisQuest("TOPIC_REISETARROK", "MIS_REISETARROK", L"Путешествие за рунами с Тарроком",
        L"Первый камень ищите в глубине пещеры Дарона. Следующие остановки согласуйте с Тарроком. Один из камней лежит на кладбище у таверны."),
    KhorinisQuest("TOPIC_DESERTEURE", "MIS_DESERTEURE", L"Дезертиры",
        L"Возьмите поручение у ополчения. Найдите дезертиров по указанию заказчика и доложите Андре."),
    KhorinisQuest("TOPIC_ORKSPASS", "MIS_ORKSPASS", L"Орки у Прохода",
        L"По поручению Андре зачистите орков у прохода в Долину рудников, включая подходы к нему. Вернитесь к Андре."),
    KhorinisQuest("TOPIC_WAFFENFUERANDRE", "MIS_WAFFENFUERANDRE", L"Оружие из города",
        L"Возьмите у Андре ключи. Проверьте башни города, включая верхний квартал, и принесите пять связок оружия и пять мешков пороха."),
    KhorinisQuest("TOPIC_NACHRICHTSCOTT", "MIS_NACHRICHTSCOTT", L"Оперативная сводка",
        L"Отдайте Зордиану последнюю картину Джакомо и возьмите поручение у Гранта. Поговорите со Скоттом в таверне «Мёртвая гарпия».\n"
        L"Идите на север мимо лагеря Драгомира. Заберите записку с тела Харро, прочитайте её и отнесите Скотту.\n"
        L"Передайте доклад Гранту. Зачистите таверну для Орлана после сдачи сводки."),
    KhorinisQuest("TOPIC_LOYALODERNICHT", "MIS_LOYALODERNICHT", L"Лояльность наемников орков",
        L"Опросите людей из поручения Гранта. Поговорите и с тюремщиком Гамлетом, чтобы выйти на Седрика. Отчитайтесь Гранту."),
    KhorinisQuest("TOPIC_NACHRICHTKAROSH", "MIS_NACHRICHTKAROSH", L"Сообщение для Кароша",
        L"Возьмите сообщение в орочьей цепочке. Найдите Кароша и после передачи вернитесь к тому, кто вас послал."),
    KhorinisQuest("TOPIC_ARENAKHORINIS", "MIS_ARENAKHORINIS", L"Арена Хориниса",
        L"Узнайте у Гранта, как попасть на арену. Пройдите бои, включая бой с Эвансом, и доложите о победе."),
    KhorinisQuest("TOPIC_DONSHAK", "MIS_DONSHAK", L"Доншак",
        L"Завершите задания Гранта и арену. Поговорите с Доншаком и выполните его поручения, пока можете входить в город."),
    KhorinisQuest("TOPIC_KHORINISSCHMIED", "MIS_KHORINISSCHMIED", L"Гримок",
        L"Возьмите у Доншака поручение для кузнеца Гримока. Передайте руду Гримоку, спросите об оружии для армии и доложите Доншаку."),
    KhorinisQuest("TOPIC_NACHRICHTORKHEER", "MIS_NACHRICHTORKHEER", L"Сообщение для орочьей армии",
        L"Получите послание и отнесите его в указанный орочий лагерь. Вернитесь с ответом."),
    KhorinisQuest("TOPIC_KHORINISALCHEMIST", "MIS_KHORINISALCHEMIST", L"Зелья от алхимика",
        L"По поручению орков найдите городского алхимика, заберите зелья и отнесите их заказчику."),
    KhorinisQuest("TOPIC_NACHRICHTONARSHOF", "MIS_NACHRICHTONARSHOF", L"Предложение союза",
        L"На ветке Гранта «За Белиара» получите предложение и передайте его Халеду на ферме Онара."),
    KhorinisQuest("TOPIC_VERTRAUENKHALED", "MIS_VERTRAUENKHALED", L"Доверие наемников",
        L"Поговорите с людьми Халеда и выполните поручения Дара, Рода, Корда, Торлофа и Кавалорна. Вернитесь к Халеду."),
    KhorinisQuest("TOPIC_SUMPFKRAUTDAR", "MIS_SUMPFKRAUTDAR", L"Дар хочет курить",
        L"Принесите Дару болотник, о котором он просит, и отчитайтесь о помощи Дару в цепочке Халеда."),
    KhorinisQuest("TOPIC_HEILMITTELSAGITTA", "MIS_HEILMITTELSAGITTA", L"Лекарство для Рода",
        L"Поговорите с Родом, расспросите Сагитту о лекарстве и отдайте его Роду."),
    KhorinisQuest("TOPIC_RINGKRYPTA", "MIS_RINGKRYPTA", L"Потерянное Кольцо воды",
        L"Расспросите Корда о кольце и проверьте склеп, который он укажет. Верните кольцо Корду."),
    KhorinisQuest("TOPIC_WOELFEONARSHOF", "MIS_WOELFEONARSHOF", L"Охота на волков",
        L"Узнайте у Торлофа, где волки мешают ферме Онара. Разберитесь со стаей и возвращайтесь к Торлофу."),
    KhorinisQuest("TOPIC_ORKWACHEFARM", "MIS_ORKWACHEFARM", L"Орочий караул",
        L"Поговорите с Кавалорном у заднего входа на ферму Онара. Вместе уберите орочью охрану у лагеря охотников."),
    KhorinisQuest("TOPIC_LORDANDRE", "MIS_LORDANDRE", L"Нападение на лорда Андре",
        L"После союза с Халедом поговорите с Вульфгаром. Идите за башню к ущелью троллей и войдите в шахту в конце пути. Освободите Андре."),
    KhorinisQuest("TOPIC_FINSTEREGESTALTEN", "MIS_FINSTEREGESTALTEN", L"Подозрительные типы",
        L"После спасения Андре расспросите его о похитителях. Продолжение цепочки откроется в Варанте.", true),
    KhorinisQuest("TOPIC_BELAGERUNGONARSFARM", "MIS_BELAGERUNGONARSFARM", L"Лагерь орков",
        L"Организуйте союз Халеда и Андре. Соберите отряды у ворот фермы Онара и уничтожьте орков в лагере, за фермой и на полях. Отчитайтесь обоим."),
    KhorinisQuest("TOPIC_ESSENGROM", "MIS_ESSENGROM", L"Еда для Грома",
        L"Найдите Грома, уточните, каких припасов он ждёт, и принесите ему еду."),
    KhorinisQuest("TOPIC_STREITRITTER", "MIS_STREITRITTER", L"Ссора рыцарей",
        L"Поговорите с Рангаром и выясните, как разрешить конфликт между рыцарями. Сообщите ему, чем закончилось дело."),
    KhorinisQuest("TOPIC_HOMER", "MIS_HOMER", L"Гомер",
        L"Расспросите людей, упоминающих Гомера, и проверьте место, куда они вас направят."),
    KhorinisQuest("TOPIC_ROAZ", "MIS_ROAZ", L"Темные маги у башни Ксардаса",
        L"Подойдите к башне Ксардаса и выясните, кто её занял. Проверьте окрестности и возвращайтесь с докладом."),
    KhorinisQuest("TOPIC_XARDASTURMNEWWORLD", "MIS_XARDASTURMNEWWORLD", L"Книга в башне Ксардаса",
        L"Обыщите башню Ксардаса на Хоринисе. Прочитайте найденную книгу и продолжите разговор с Сейаном."),
    KhorinisQuest("TOPIC_VERSTAERKUNGLEUCHTTURM", "MIS_VERSTAERKUNGLEUCHTTURM", L"Охрана для маяка",
        L"Возьмите у Зардока поручение и проводите орочье подкрепление до маяка. Доложите об их прибытии."),
    KhorinisQuest("TOPIC_KHORINISKERKER", "MIS_KHORINISKERKER", L"Доступ в тюрьму",
        L"Поговорите с тюремщиком Гамлетом во время проверки лояльности для Гранта. Получите доступ к Седрику, пока город не враждебен."),
    KhorinisQuest("TOPIC_GEFANGENERPALADIN", "MIS_GEFANGENERPALADIN", L"Схваченный паладин",
        L"Покажите Седрику грамоту Балдвина. Узнайте о руде, доложите о наёмниках и письме Доншака, затем освободите паладина."),
    KhorinisQuest("TOPIC_GILBERT", "MIS_GILBERT", L"Отшельник в горах",
        L"Спросите Гуннара на ферме Онара об отшельнике. Найдите Гилберта в горах и расспросите о шахте."),
    KhorinisQuest("TOPIC_GILBERTSGOBLINS", "MIS_GILBERTSGOBLINS", L"Проблемы с гоблинами у Гилберта",
        L"Узнайте у Гилберта, где ему досаждают гоблины. Зачистите указанное место и вернитесь."),
    KhorinisQuest("TOPIC_GILBERTSMINE", "MIS_GILBERTSMINE", L"Чудовище в шахте",
        L"После гоблинов расспросите Гилберта о шахте. Устраните чудовище и доложите ему."),
    KhorinisQuest("TOPIC_ERZKISTENTROLL", "MIS_ERZKISTENTROLL", L"Ящики с рудой Гилберта",
        L"После помощи Гилберту спросите, где он спрятал два дополнительных ящика руды. Найдите их и отнесите Герноту."),
    KhorinisQuest("TOPIC_BELAGERUNGKLOSTER", "MIS_BELAGERUNGKLOSTER", L"Осада монастыря",
        L"Выясните в монастыре, где стоят осаждающие. Уберите орков с подступов и доложите в монастыре."),
    KhorinisQuest("TOPIC_MARDUKBETENMOD", "MIS_MARDUKBETENMOD", L"Молитва за паладинов",
        L"Возьмите поручение у Мардука. Помолитесь за паладинов у алтаря Инноса в монастыре и вернитесь к Мардуку."),
    KhorinisQuest("TOPIC_SERGIOWAFFENGEFAEHRTE", "MIS_SERGIOWAFFENGEFAEHRTE", L"Товарищ по оружию в Хоринисе",
        L"Поговорите с Сергио в монастыре. Он согласится присоединиться в четвёртой главе, когда Роланд станет паладином.", true),
    KhorinisQuest("TOPIC_VERSCHOLLENENOVIZE", "MIS_VERSCHOLLENENOVIZE", L"Пропавший послушник",
        L"Расспросите в монастыре об исчезновении послушника. Проследите путь из записей журнала и доложите о находке."),
    KhorinisQuest("TOPIC_PARLANSKRAEUTERBUCH", "MIS_PARLANSKRAEUTERBUCH", L"Потерянная книга о травах",
        L"Расспросите Парлана, где он потерял книгу. Осмотрите указанное место и верните книгу в монастырь."),
    KhorinisQuest("TOPIC_ALTEMAGIEKLOSTER", "MIS_ALTEMAGIEKLOSTER", L"Древняя магия",
        L"Расспросите магов в монастыре о старых книгах, затем осмотрите библиотеку."),
    KhorinisQuest("TOPIC_MUTTERSOEHNCHEN", "MIS_MUTTERSOEHNCHEN", L"Маменькин сынок",
        L"Найдите мать Роланда в северном лагере. Поговорите с Мо и добейтесь, чтобы он оставил её в покое."),
    KhorinisQuest("TOPIC_RETTEBOSPER", "MIS_RETTEBOSPER", L"Спасение Боспера",
        L"Найдите Боспера в подземном храме на раскопках. Обезопасьте путь и проводите его к матери Роланда."),
    KhorinisQuest("TOPIC_FREISPRUCHVERBANNTE", "MIS_FREISPRUCHVERBANNTE", L"Изгнанник",
        L"Выясните, за что изгнан человек из задания. Соберите нужные сведения и поговорите о помиловании."),
    KhorinisQuest("TOPIC_ABREIBUNGGERBRANDT", "MIS_ABREIBUNGGERBRANDT", L"Взбучка для Гербрандта",
        L"Расспросите о Гербрандте в городе и разберитесь с ним по поручению. После разговора вернитесь к заказчику."),
    KhorinisQuest("TOPIC_JORASGOLD", "MIS_JORASGOLD", L"Золото Йоры",
        L"Расспросите Йору и Ренгару о пропаже. Решите, как вернуть золото, и вернитесь к Йоре."),
    KhorinisQuest("TOPIC_RENGARUSRAUBZUG", "MIS_RENGARUSRAUBZUG", L"Кража для Ренгару",
        L"Выслушайте предложение Ренгару и проверьте цель, указанную им в городе. Помните о связи с гильдией воров."),
    KhorinisQuest("TOPIC_RENGARUSDIEBESGILDE", "MIS_RENGARUSDIEBESGILDE", L"Гильдия воров",
        L"Расспросите Ренгару и других горожан. Узнайте у Кардифа о встрече около полуночи и доведите дело до контакта с гильдией."),
    KhorinisQuest("TOPIC_KASERNENKELLER", "MIS_KASERNENKELLER", L"Подвал казарм",
        L"Получите доступ в подвал казарм в занятом городе и проверьте нужный сундук."),
    KhorinisQuest("TOPIC_ALTERUESTUNG", "MIS_ALTERUESTUNG", L"Старые паладинские доспехи",
        L"Расспросите о старых доспехах. Проверьте, куда их убрали, и вернитесь с находкой."),
    KhorinisQuest("TOPIC_HAUSDESHEROLDS", "MIS_HAUSDESHEROLDS", L"Кража со взломом у Герольда",
        L"Проверьте дом Герольда после получения поручения и сообщите о находке тому, кто вас отправил."),
    KhorinisQuest("TOPIC_VERSTECKTEBEUTE", "MIS_VERSTECKTEBEUTE", L"Спрятанная добыча",
        L"Проследите подсказку о спрятанной добыче. Ищите указанный тайник и откройте его по записи в журнале."),
    KhorinisQuest("TOPIC_WEISSAGUNG", "MIS_WEISSAGUNG", L"Пророчество",
        L"Найдите Абуйина в северном лагере беженцев. Возьмите предсказание для этой главы. Позже ищите его возле гостиницы Ханны.", true),
    KhorinisQuest("TOPIC_SONNENALOEFUERIGNAZ", "MIS_SONNENALOEFUERIGNAZ", L"Противоядие",
        L"Узнайте у алхимика, что потребуется для противоядия. Принесите ингредиенты и дождитесь готового средства."),
    KhorinisQuest("TOPIC_BUDDLERTAMORA", "MIS_BUDDLERTAMORA", L"Рудокопы для Таморы",
        L"Найдите Слима, верните кирки и договоритесь с рыбаком Симоном о переправе. Сдача поручения продолжится на Таморе.", true),
    KhorinisQuest("TOPIC_SPITZHACKENBUDDLER", "MIS_SPITZHACKENBUDDLER", L"Кирки",
        L"Заберите забытые кирки у каменного круга возле обсерватории и верните Слиму."),
    KhorinisQuest("TOPIC_HEREK", "MIS_HEREK", L"Урок для Херека",
        L"Поговорите с Хереком среди людей Слима. Вызовите его на поединок и поговорите после победы."),
    KhorinisQuest("TOPIC_FISCHERDORF", "MIS_FISCHERDORF", L"Рыбацкая деревня",
        L"Уберите орков из деревни. Найдите Симона в соседних развалинах, договоритесь о лодке и сообщите Слиму."),
    KhorinisQuest("TOPIC_WASSERMAGIERGESUCHT", "MIS_WASSERMAGIERGESUCHT", L"Пропавший маг воды",
        L"Прочитайте дневник Миксира в храме раскопок. Следуйте по запискам Теофила от храма и рыбацкой деревни к пещере огров у Яркендара.", true),
    KhorinisQuest("TOPIC_ADDON_TELEPORTSNW", nullptr, L"Телепортеры",
        L"Возьмите записку Миксира и ключ в храме под пирамидой. Испытайте телепорты храма, восточных ворот, кладбища, склепа паладинов и области троллей."),
    KhorinisQuest("TOPIC_STERNWARTE", "MIS_STERNWARTE", L"Обсерватория",
        L"Найдите Сейана над раскопками и принесите дневники Ксардаса. Вернитесь на следующий день. Посмотрите в настроенный телескоп и исследуйте гробницу паладинов."),
    KhorinisQuest("TOPIC_ZAUBERBUECHER", "MIS_ZAUBERBUECHER", L"Волшебные книги Ксардаса",
        L"Найдите пять томов в обсерватории, прочитайте их и справьтесь с появившимися противниками. Доложите Сейану."),
    KhorinisQuest("TOPIC_XARDASTRUHESTERNWARTE", "MIS_XARDASTRUHESTERNWARTE", L"Сундук в обсерватории",
        L"Осмотрите сундук Ксардаса в обсерватории. Расспросите Сейана о том, что потребуется, чтобы его открыть."),
    KhorinisQuest("TOPIC_KATAKOMBEN", "MIS_KATAKOMBEN", L"Склеп паладинов",
        L"По поручению Сейана войдите в гробницу, доберитесь до сундука камня душ и поговорите с Ционом. Доложите Сейану."),
    KhorinisQuest("TOPIC_SCHWARZERTURM", "MIS_SCHWARZERTURM", L"Поиск Ксардаса в Варанте",
        L"Возьмите поручение у Сейана после гробницы. Продолжение — в башне Ксардаса в западном Варанте, где нужно прочитать книгу из скрытого сундука.", true),
    KhorinisQuest("TOPIC_STUETZPUNKTIMWALD", "MIS_STUETZPUNKTIMWALD", L"База в лесу",
        L"Поговорите с ополчением о лесном лагере. Найдите лагерь и доложите о его состоянии."),
    KhorinisQuest("TOPIC_KHORINISORKTRUPP", "MIS_KHORINISORKTRUPP", L"Оркский патруль",
        L"Узнайте в лесном лагере, где ходит орочий отряд. Зачистите маршрут и вернитесь с докладом."),
    KhorinisQuest("TOPIC_KHORINISBRUECKENWACHEN", "MIS_KHORINISBRUECKENWACHEN", L"Охранники моста",
        L"Выясните, какой мост контролируют орки. Снимите охрану и доложите в лагере."),
    KhorinisQuest("TOPIC_STUETZPUNKTINGEFAHR", "MIS_STUETZPUNKTINGEFAHR", L"База в опасности",
        L"Вернитесь к людям в лесном лагере. Отбейте нападение и проверьте окрестности, если задание не обновилось."),
    KhorinisQuest("TOPIC_UNTERSTUETZUNGCREW", "MIS_UNTERSTUETZUNGCREW", L"Гернот просит о помощи",
        L"Доберитесь до Гернота, расскажите, какая помощь нужна ополчению, и передайте его ответ."),
    KhorinisQuest("TOPIC_PIRATENGOBLINS", "MIS_PIRATENGOBLINS", L"Гоблины-пираты",
        L"За рыбацкой деревней найдите поселение гоблинов. В болоте слева от спуска ищите три последних плота. Вернитесь в поселение и по верхним мостам пройдите к Спенсеру.", true),
    KhorinisQuest("TOPIC_GOBLINDORF", "MIS_GOBLINDORF", L"Адмирал",
        L"Осмотрите поселение к северу от рыбацкой деревни и верхние мосты. Ищите Спенсера в доме на скале."),
    KhorinisQuest("TOPIC_SCHATZSUCHEFUERSPENCER", "MIS_SCHATZSUCHEFUERSPENCER", L"Охота за сокровищами на болоте",
        L"Поговорите со Спенсером в поселении гоблинов и расспросите о кладе. Ищите его в болоте по подсказке из журнала."),
    KhorinisQuest("TOPIC_RAUHBEINSSCHWERT", "MIS_RAUHBEINSSCHWERT", L"Пиратские обломки на болоте",
        L"По поручению Спенсера обыщите каюту затонувшего корабля в болоте под деревней гоблинов. Заберите оружие Раубейна и отнесите его Спенсеру."),
    KhorinisQuest("TOPIC_JHARKENDAR", "MIS_JHARKENDAR", L"Неизвестная долина",
        L"Прочитайте прощальную записку отшельника в его хижине. Ищите отшельника в Яркендаре.", true),
    KhorinisQuest("TOPIC_RITUAL", "MIS_RITUAL", L"Ритуал",
        L"Расспросите того, кто описал ритуал, о необходимых предметах. Соберите их перед возвращением."),
    KhorinisQuest("TOPIC_TOTENSCHAEDEL", "MIS_TOTENSCHAEDEL", L"Череп мертвеца",
        L"Выясните в разговоре, чей череп нужен для ритуала, и осмотрите указанное место."),
    KhorinisQuest("TOPIC_GOLEMLAVAHOEHLE", "MIS_GOLEMLAVAHOEHLE", L"Сердце огненного голема",
        L"Для ритуала потребуется сердце именно огненного голема. Проверьте, где его найти, и заберите сердце после боя."),
    KhorinisQuest("TOPIC_MAGISCHERSTAB", "MIS_MAGISCHERSTAB", L"Магический посох",
        L"Расспросите о посохе в цепочке ритуала. Найдите нужный предмет и вернитесь к заказчику."),

    baldwinMessage,
};

inline Step KhorinisStep(const Quest& quest, const OQIKondehra::Facts& facts,
                         OQIKondehra::Status status, bool minersReady = false,
                         bool prophecyRead = false) {
    using OQIKondehra::Journal;
    using OQIKondehra::Status;
    if (status == Status::Done) return Step::Done;
    if (status == Status::Missed) return Step::Missed;
    const std::string_view flag = quest.flag ? quest.flag : "";
    if (flag == "MIS_SCHWARZERTURM" || flag == "MIS_SERGIOWAFFENGEFAEHRTE"
        || flag == "MIS_FINSTEREGESTALTEN") return Step::Deferred;
    if (flag == "MIS_WEISSAGUNG" && prophecyRead) return Step::Done;
    if (flag == "MIS_BUDDLERTAMORA" && minersReady) return Step::Done;
    if (flag == "MIS_BOTSCHAFTANLORDBALDWIN" && status == Status::Running) return Step::Done;
    return OQIDeparture::Whole(status, true, facts.flag == 0 && facts.journal == Journal::Absent);
}

inline Step KhorinisPirateGoldStep(OQIKondehra::Status status, bool onVisit, bool treasureHandedIn) {
    using OQIKondehra::Status;
    if (status == Status::Done || (status == Status::Running && treasureHandedIn)) return Step::Done;
    if (status == Status::Missed) return Step::Missed;
    return onVisit ? OQIDeparture::Whole(status, true) : Step::Unknown;
}

}  // namespace OQIChapterThree
