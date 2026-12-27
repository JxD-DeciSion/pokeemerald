const u8 gEasyChatWord_Wandering[] = _("WANDERING");
const u8 gEasyChatWord_Rickety[] = _("RICKETY");
const u8 gEasyChatWord_RockSolid[] = _("ROCK-SOLID");
const u8 gEasyChatWord_Hungry[] = _("HUNGRY");
const u8 gEasyChatWord_Tight[] = _("TIGHT");
const u8 gEasyChatWord_Ticklish[] = _("TICKLISH");
const u8 gEasyChatWord_Twirling[] = _("TWIRLING");
const u8 gEasyChatWord_Spiraling[] = _("SPIRALING");
const u8 gEasyChatWord_Thirsty[] = _("THIRSTY");
const u8 gEasyChatWord_Lolling[] = _("LOLLING");
const u8 gEasyChatWord_Silky[] = _("SILKY");
const u8 gEasyChatWord_Sadly[] = _("SADLY");
const u8 gEasyChatWord_Hopeless[] = _("HOPELESS");
const u8 gEasyChatWord_Useless[] = _("USELESS");
const u8 gEasyChatWord_Drooling[] = _("DROOLING");
const u8 gEasyChatWord_Exciting[] = _("EXCITING");
const u8 gEasyChatWord_Thick[] = _("THICK");
const u8 gEasyChatWord_Smooth[] = _("SMOOTH");
const u8 gEasyChatWord_Slimy[] = _("SLIMY");
const u8 gEasyChatWord_Thin[] = _("THIN");
const u8 gEasyChatWord_Break[] = _("BREAK");
const u8 gEasyChatWord_Voracious[] = _("VORACIOUS");
const u8 gEasyChatWord_Scatter[] = _("SCATTER");
const u8 gEasyChatWord_Awesome[] = _("AWESOME");
const u8 gEasyChatWord_Wimpy[] = _("WIMPY");
const u8 gEasyChatWord_Wobbly[] = _("WOBBLY");
const u8 gEasyChatWord_Shaky[] = _("SHAKY");
const u8 gEasyChatWord_Ripped[] = _("RIPPED");
const u8 gEasyChatWord_Shredded[] = _("SHREDDED");
const u8 gEasyChatWord_Increasing[] = _("INCREASING");
const u8 gEasyChatWord_Yet[] = _("YET");
const u8 gEasyChatWord_Destroyed[] = _("DESTROYED");
const u8 gEasyChatWord_Fiery[] = _("FIERY");
const u8 gEasyChatWord_LoveyDovey[] = _("LOVEY-DOVEY");
const u8 gEasyChatWord_Happily[] = _("HAPPILY");
const u8 gEasyChatWord_Anticipation[] = _("ANTICIPATION");

const struct EasyChatWordInfo gEasyChatGroup_Adjectives[] = {
    [EC_INDEX(EC_WORD_WANDERING)] =
    {
        .text = gEasyChatWord_Wandering,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ANTICIPATION), EC_INDEX(EC_WORD_WIMPY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_RICKETY)] =
    {
        .text = gEasyChatWord_Rickety,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AWESOME), EC_INDEX(EC_WORD_SHREDDED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ROCK_SOLID)] =
    {
        .text = gEasyChatWord_RockSolid,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BREAK), EC_INDEX(EC_WORD_SMOOTH)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HUNGRY)] =
    {
        .text = gEasyChatWord_Hungry,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DESTROYED), EC_INDEX(EC_WORD_SLIMY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TIGHT)] =
    {
        .text = gEasyChatWord_Tight,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DROOLING), EC_INDEX(EC_WORD_ANTICIPATION)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TICKLISH)] =
    {
        .text = gEasyChatWord_Ticklish,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EXCITING), EC_INDEX(EC_WORD_AWESOME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TWIRLING)] =
    {
        .text = gEasyChatWord_Twirling,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FIERY), EC_INDEX(EC_WORD_EXCITING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SPIRALING)] =
    {
        .text = gEasyChatWord_Spiraling,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HAPPILY), EC_INDEX(EC_WORD_TICKLISH)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THIRSTY)] =
    {
        .text = gEasyChatWord_Thirsty,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HOPELESS), EC_INDEX(EC_WORD_THIN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LOLLING)] =
    {
        .text = gEasyChatWord_Lolling,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HUNGRY), EC_INDEX(EC_WORD_TIGHT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SILKY)] =
    {
        .text = gEasyChatWord_Silky,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_INCREASING), EC_INDEX(EC_WORD_WANDERING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SADLY)] =
    {
        .text = gEasyChatWord_Sadly,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LOLLING), EC_INDEX(EC_WORD_THIRSTY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HOPELESS)] =
    {
        .text = gEasyChatWord_Hopeless,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LOVEY_DOVEY), EC_INDEX(EC_WORD_LOLLING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_USELESS)] =
    {
        .text = gEasyChatWord_Useless,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_RICKETY), EC_INDEX(EC_WORD_HUNGRY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DROOLING)] =
    {
        .text = gEasyChatWord_Drooling,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_RIPPED), EC_INDEX(EC_WORD_VORACIOUS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EXCITING)] =
    {
        .text = gEasyChatWord_Exciting,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ROCK_SOLID), EC_INDEX(EC_WORD_HAPPILY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THICK)] =
    {
        .text = gEasyChatWord_Thick,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SADLY), EC_INDEX(EC_WORD_USELESS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SMOOTH)] =
    {
        .text = gEasyChatWord_Smooth,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SCATTER), EC_INDEX(EC_WORD_YET)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SLIMY)] =
    {
        .text = gEasyChatWord_Slimy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SHAKY), EC_INDEX(EC_WORD_HOPELESS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THIN)] =
    {
        .text = gEasyChatWord_Thin,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SHREDDED), EC_INDEX(EC_WORD_RIPPED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BREAK)] =
    {
        .text = gEasyChatWord_Break,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SILKY), EC_INDEX(EC_WORD_DESTROYED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_VORACIOUS)] =
    {
        .text = gEasyChatWord_Voracious,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SLIMY), EC_INDEX(EC_WORD_DROOLING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SCATTER)] =
    {
        .text = gEasyChatWord_Scatter,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SMOOTH), EC_INDEX(EC_WORD_BREAK)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AWESOME)] =
    {
        .text = gEasyChatWord_Awesome,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SPIRALING), EC_INDEX(EC_WORD_TWIRLING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WIMPY)] =
    {
        .text = gEasyChatWord_Wimpy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THICK), EC_INDEX(EC_WORD_SCATTER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WOBBLY)] =
    {
        .text = gEasyChatWord_Wobbly,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THIN), EC_INDEX(EC_WORD_LOVEY_DOVEY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SHAKY)] =
    {
        .text = gEasyChatWord_Shaky,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THIRSTY), EC_INDEX(EC_WORD_SADLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_RIPPED)] =
    {
        .text = gEasyChatWord_Ripped,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TICKLISH), EC_INDEX(EC_WORD_SHAKY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SHREDDED)] =
    {
        .text = gEasyChatWord_Shredded,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TIGHT), EC_INDEX(EC_WORD_THICK)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_INCREASING)] =
    {
        .text = gEasyChatWord_Increasing,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TWIRLING), EC_INDEX(EC_WORD_ROCK_SOLID)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_YET)] =
    {
        .text = gEasyChatWord_Yet,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_USELESS), EC_INDEX(EC_WORD_RICKETY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DESTROYED)] =
    {
        .text = gEasyChatWord_Destroyed,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_VORACIOUS), EC_INDEX(EC_WORD_SPIRALING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FIERY)] =
    {
        .text = gEasyChatWord_Fiery,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WANDERING), EC_INDEX(EC_WORD_INCREASING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LOVEY_DOVEY)] =
    {
        .text = gEasyChatWord_LoveyDovey,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WIMPY), EC_INDEX(EC_WORD_SILKY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HAPPILY)] =
    {
        .text = gEasyChatWord_Happily,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WOBBLY), EC_INDEX(EC_WORD_FIERY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ANTICIPATION)] =
    {
        .text = gEasyChatWord_Anticipation,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_YET), EC_INDEX(EC_WORD_WOBBLY)),
        .enabled = TRUE,
    },
};
