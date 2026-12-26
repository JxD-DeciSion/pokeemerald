const u8 gEasyChatWord_IChooseYou[] = _("I CHOOSE YOU");
const u8 gEasyChatWord_Gotcha[] = _("GOTCHA");
const u8 gEasyChatWord_Trade[] = _("TRADE");
const u8 gEasyChatWord_Sapphire[] = _("SAPPHIRE");
const u8 gEasyChatWord_Evolve[] = _("EVOLVE");
const u8 gEasyChatWord_Encyclopedia[] = _("ENCYCLOPEDIA");
const u8 gEasyChatWord_Nature[] = _("NATURE");
const u8 gEasyChatWord_Center[] = _("CENTER");
const u8 gEasyChatWord_Egg[] = _("EGG");
const u8 gEasyChatWord_Link[] = _("LINK");
const u8 gEasyChatWord_SpAbility[] = _("SP. ABILITY");
const u8 gEasyChatWord_Trainer[] = _("TRAINER");
const u8 gEasyChatWord_Version[] = _("VERSION");
const u8 gEasyChatWord_Pokenav[] = _("POKéNAV");
const u8 gEasyChatWord_Pokemon[] = _("POKéMON");
const u8 gEasyChatWord_Get[] = _("GET");
const u8 gEasyChatWord_Pokedex[] = _("POKéDEX");
const u8 gEasyChatWord_Ruby[] = _("RUBY");
const u8 gEasyChatWord_Level[] = _("LEVEL");
const u8 gEasyChatWord_Red[] = _("RED");
const u8 gEasyChatWord_Green[] = _("GREEN");
const u8 gEasyChatWord_Bag[] = _("BAG");
const u8 gEasyChatWord_Flame[] = _("FLAME");
const u8 gEasyChatWord_Gold[] = _("GOLD");
const u8 gEasyChatWord_Leaf[] = _("LEAF");
const u8 gEasyChatWord_Silver[] = _("SILVER");
const u8 gEasyChatWord_Emerald[] = _("EMERALD");

const struct EasyChatWordInfo gEasyChatGroup_Trainer[] = {
    [EC_INDEX(EC_WORD_I_CHOOSE_YOU)] =
    {
        .text = gEasyChatWord_IChooseYou,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BAG), EC_INDEX(EC_WORD_GET)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GOTCHA)] =
    {
        .text = gEasyChatWord_Gotcha,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CENTER), EC_INDEX(EC_WORD_BAG)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TRADE)] =
    {
        .text = gEasyChatWord_Trade,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EGG), EC_INDEX(EC_WORD_LEAF)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SAPPHIRE)] =
    {
        .text = gEasyChatWord_Sapphire,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EMERALD), EC_INDEX(EC_WORD_CENTER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EVOLVE)] =
    {
        .text = gEasyChatWord_Evolve,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ENCYCLOPEDIA), EC_INDEX(EC_WORD_I_CHOOSE_YOU)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ENCYCLOPEDIA)] =
    {
        .text = gEasyChatWord_Encyclopedia,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EVOLVE), EC_INDEX(EC_WORD_EGG)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NATURE)] =
    {
        .text = gEasyChatWord_Nature,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FLAME), EC_INDEX(EC_WORD_EVOLVE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CENTER)] =
    {
        .text = gEasyChatWord_Center,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GET), EC_INDEX(EC_WORD_ENCYCLOPEDIA)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EGG)] =
    {
        .text = gEasyChatWord_Egg,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GOLD), EC_INDEX(EC_WORD_SP_ABILITY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LINK)] =
    {
        .text = gEasyChatWord_Link,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GOTCHA), EC_INDEX(EC_WORD_FLAME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SP_ABILITY)] =
    {
        .text = gEasyChatWord_SpAbility,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GREEN), EC_INDEX(EC_WORD_GOLD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TRAINER)] =
    {
        .text = gEasyChatWord_Trainer,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_I_CHOOSE_YOU), EC_INDEX(EC_WORD_GREEN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_VERSION)] =
    {
        .text = gEasyChatWord_Version,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LEAF), EC_INDEX(EC_WORD_GOTCHA)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_POKENAV)] =
    {
        .text = gEasyChatWord_Pokenav,
        .alphabeticalOrder = EC_INDEX(EC_WORD_LEVEL),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_POKEMON)] =
    {
        .text = gEasyChatWord_Pokemon,
        .alphabeticalOrder = EC_INDEX(EC_WORD_LINK),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GET)] =
    {
        .text = gEasyChatWord_Get,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NATURE), EC_INDEX(EC_WORD_POKEDEX)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_POKEDEX)] =
    {
        .text = gEasyChatWord_Pokedex,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_POKEDEX), EC_INDEX(EC_WORD_POKEMON)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_RUBY)] =
    {
        .text = gEasyChatWord_Ruby,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_POKEMON), EC_INDEX(EC_WORD_POKENAV)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LEVEL)] =
    {
        .text = gEasyChatWord_Level,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_POKENAV), EC_INDEX(EC_WORD_RED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_RED)] =
    {
        .text = gEasyChatWord_Red,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_RED), EC_INDEX(EC_WORD_RUBY)),
        .enabled = FALSE,
    },
    [EC_INDEX(EC_WORD_GREEN)] =
    {
        .text = gEasyChatWord_Green,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_RUBY), EC_INDEX(EC_WORD_SAPPHIRE)),
        .enabled = FALSE,
    },
    [EC_INDEX(EC_WORD_BAG)] =
    {
        .text = gEasyChatWord_Bag,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SAPPHIRE), EC_INDEX(EC_WORD_SILVER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FLAME)] =
    {
        .text = gEasyChatWord_Flame,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SILVER), EC_INDEX(EC_WORD_EMERALD)),
        .enabled = FALSE,
    },
    [EC_INDEX(EC_WORD_GOLD)] =
    {
        .text = gEasyChatWord_Gold,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SP_ABILITY), EC_INDEX(EC_WORD_TRADE)),
        .enabled = FALSE,
    },
    [EC_INDEX(EC_WORD_LEAF)] =
    {
        .text = gEasyChatWord_Leaf,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TRADE), EC_INDEX(EC_WORD_TRAINER)),
        .enabled = FALSE,
    },
    [EC_INDEX(EC_WORD_SILVER)] =
    {
        .text = gEasyChatWord_Silver,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TRAINER), EC_INDEX(EC_WORD_VERSION)),
        .enabled = FALSE,
    },
    [EC_INDEX(EC_WORD_EMERALD)] =
    {
        .text = gEasyChatWord_Emerald,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_VERSION), EC_INDEX(EC_WORD_NATURE)),
        .enabled = TRUE,
    },
};
