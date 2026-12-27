const u8 gEasyChatWord_Listen[] = _("LISTEN");
const u8 gEasyChatWord_NotVery[] = _("NOT VERY");
const u8 gEasyChatWord_Mean[] = _("MEAN");
const u8 gEasyChatWord_Lie[] = _("LIE");
const u8 gEasyChatWord_Lay[] = _("LAY");
const u8 gEasyChatWord_Recommend[] = _("RECOMMEND");
const u8 gEasyChatWord_Nitwit[] = _("NITWIT");
const u8 gEasyChatWord_Quite[] = _("QUITE");
const u8 gEasyChatWord_From[] = _("FROM");
const u8 gEasyChatWord_Feeling[] = _("FEELING");
const u8 gEasyChatWord_But[] = _("BUT");
const u8 gEasyChatWord_However[] = _("HOWEVER");
const u8 gEasyChatWord_Case[] = _("CASE");
const u8 gEasyChatWord_The[] = _("THE");
const u8 gEasyChatWord_Miss[] = _("MISS");
const u8 gEasyChatWord_How[] = _("HOW");
const u8 gEasyChatWord_Hit[] = _("HIT");
const u8 gEasyChatWord_Enough[] = _("ENOUGH");
const u8 gEasyChatWord_ALot[] = _("A LOT");
const u8 gEasyChatWord_ALittle[] = _("A LITTLE");
const u8 gEasyChatWord_Absolutely[] = _("ABSOLUTELY");
const u8 gEasyChatWord_And[] = _("AND");
const u8 gEasyChatWord_Only[] = _("ONLY");
const u8 gEasyChatWord_Around[] = _("AROUND");
const u8 gEasyChatWord_Probably[] = _("PROBABLY");
const u8 gEasyChatWord_If[] = _("IF");
const u8 gEasyChatWord_Very[] = _("VERY");
const u8 gEasyChatWord_ATinyBit[] = _("A TINY BIT");
const u8 gEasyChatWord_Wild[] = _("WILD");
const u8 gEasyChatWord_Thats[] = _("THAT'S");
const u8 gEasyChatWord_Just[] = _("JUST");
const u8 gEasyChatWord_EvenSo[] = _("EVEN SO,");
const u8 gEasyChatWord_MustBe[] = _("MUST BE");
const u8 gEasyChatWord_Naturally[] = _("NATURALLY");
const u8 gEasyChatWord_ForNow[] = _("FOR NOW,");
const u8 gEasyChatWord_Understood[] = _("UNDERSTOOD");
const u8 gEasyChatWord_Joking[] = _("JOKING");
const u8 gEasyChatWord_Ready[] = _("READY");
const u8 gEasyChatWord_Something[] = _("SOMETHING");
const u8 gEasyChatWord_Somehow[] = _("SOMEHOW");
const u8 gEasyChatWord_Although[] = _("ALTHOUGH");
const u8 gEasyChatWord_Also[] = _("ALSO");
const u8 gEasyChatWord_Perfect[] = _("PERFECT");
const u8 gEasyChatWord_AsMuchAs[] = _("AS MUCH AS");
const u8 gEasyChatWord_Really[] = _("REALLY");
const u8 gEasyChatWord_Truly[] = _("TRULY");
const u8 gEasyChatWord_Seriously[] = _("SERIOUSLY");
const u8 gEasyChatWord_Totally[] = _("TOTALLY");
const u8 gEasyChatWord_Until[] = _("UNTIL");
const u8 gEasyChatWord_AsIf[] = _("AS IF");
const u8 gEasyChatWord_Mood[] = _("MOOD");
const u8 gEasyChatWord_Rather[] = _("RATHER");
const u8 gEasyChatWord_Awfully[] = _("AWFULLY");
const u8 gEasyChatWord_Mode[] = _("MODE");
const u8 gEasyChatWord_More[] = _("MORE");
const u8 gEasyChatWord_TooLate[] = _("TOO LATE");
const u8 gEasyChatWord_Finally[] = _("FINALLY");
const u8 gEasyChatWord_Any[] = _("ANY");
const u8 gEasyChatWord_Instead[] = _("INSTEAD");
const u8 gEasyChatWord_Fantastic[] = _("FANTASTIC");

const struct EasyChatWordInfo gEasyChatGroup_Speech[] = {
    [EC_INDEX(EC_WORD_LISTEN)] =
    {
        .text = gEasyChatWord_Listen,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_A_LITTLE), EC_INDEX(EC_WORD_BUT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NOT_VERY)] =
    {
        .text = gEasyChatWord_NotVery,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_A_LOT), EC_INDEX(EC_WORD_AS_IF)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MEAN)] =
    {
        .text = gEasyChatWord_Mean,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_A_TINY_BIT), EC_INDEX(EC_WORD_ALSO)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LIE)] =
    {
        .text = gEasyChatWord_Lie,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ABSOLUTELY), EC_INDEX(EC_WORD_READY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LAY)] =
    {
        .text = gEasyChatWord_Lay,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ALSO), EC_INDEX(EC_WORD_UNTIL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_RECOMMEND)] =
    {
        .text = gEasyChatWord_Recommend,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ALTHOUGH), EC_INDEX(EC_WORD_NITWIT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NITWIT)] =
    {
        .text = gEasyChatWord_Nitwit,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AND), EC_INDEX(EC_WORD_JUST)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_QUITE)] =
    {
        .text = gEasyChatWord_Quite,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ANY), EC_INDEX(EC_WORD_MISS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FROM)] =
    {
        .text = gEasyChatWord_From,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AROUND), EC_INDEX(EC_WORD_MODE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FEELING)] =
    {
        .text = gEasyChatWord_Feeling,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AS_IF), EC_INDEX(EC_WORD_THE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BUT)] =
    {
        .text = gEasyChatWord_But,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AS_MUCH_AS), EC_INDEX(EC_WORD_ABSOLUTELY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HOWEVER)] =
    {
        .text = gEasyChatWord_However,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AWFULLY), EC_INDEX(EC_WORD_RATHER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CASE)] =
    {
        .text = gEasyChatWord_Case,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BUT), EC_INDEX(EC_WORD_REALLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THE)] =
    {
        .text = gEasyChatWord_The,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CASE), EC_INDEX(EC_WORD_A_LITTLE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MISS)] =
    {
        .text = gEasyChatWord_Miss,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ENOUGH), EC_INDEX(EC_WORD_RECOMMEND)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HOW)] =
    {
        .text = gEasyChatWord_How,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EVEN_SO), EC_INDEX(EC_WORD_FINALLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HIT)] =
    {
        .text = gEasyChatWord_Hit,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FANTASTIC), EC_INDEX(EC_WORD_SERIOUSLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ENOUGH)] =
    {
        .text = gEasyChatWord_Enough,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FEELING), EC_INDEX(EC_WORD_AROUND)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_A_LOT)] =
    {
        .text = gEasyChatWord_ALot,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FINALLY), EC_INDEX(EC_WORD_SOMETHING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_A_LITTLE)] =
    {
        .text = gEasyChatWord_ALittle,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FOR_NOW), EC_INDEX(EC_WORD_PROBABLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ABSOLUTELY)] =
    {
        .text = gEasyChatWord_Absolutely,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FROM), EC_INDEX(EC_WORD_CASE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AND)] =
    {
        .text = gEasyChatWord_And,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HIT), EC_INDEX(EC_WORD_FANTASTIC)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ONLY)] =
    {
        .text = gEasyChatWord_Only,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HOW), EC_INDEX(EC_WORD_FEELING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AROUND)] =
    {
        .text = gEasyChatWord_Around,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HOWEVER), EC_INDEX(EC_WORD_FOR_NOW)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PROBABLY)] =
    {
        .text = gEasyChatWord_Probably,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_IF), EC_INDEX(EC_WORD_AWFULLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_IF)] =
    {
        .text = gEasyChatWord_If,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_INSTEAD), EC_INDEX(EC_WORD_LAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_VERY)] =
    {
        .text = gEasyChatWord_Very,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_JOKING), EC_INDEX(EC_WORD_MEAN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_A_TINY_BIT)] =
    {
        .text = gEasyChatWord_ATinyBit,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_JUST), EC_INDEX(EC_WORD_HOW)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WILD)] =
    {
        .text = gEasyChatWord_Wild,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LAY), EC_INDEX(EC_WORD_ANY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THAT_S)] =
    {
        .text = gEasyChatWord_Thats,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LIE), EC_INDEX(EC_WORD_SOMEHOW)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_JUST)] =
    {
        .text = gEasyChatWord_Just,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LISTEN), EC_INDEX(EC_WORD_HOWEVER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EVEN_SO)] =
    {
        .text = gEasyChatWord_EvenSo,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MEAN), EC_INDEX(EC_WORD_MOOD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MUST_BE)] =
    {
        .text = gEasyChatWord_MustBe,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MISS), EC_INDEX(EC_WORD_LIE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NATURALLY)] =
    {
        .text = gEasyChatWord_Naturally,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MODE), EC_INDEX(EC_WORD_MORE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FOR_NOW)] =
    {
        .text = gEasyChatWord_ForNow,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MOOD), EC_INDEX(EC_WORD_MUST_BE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_UNDERSTOOD)] =
    {
        .text = gEasyChatWord_Understood,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MORE), EC_INDEX(EC_WORD_NOT_VERY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_JOKING)] =
    {
        .text = gEasyChatWord_Joking,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MUST_BE), EC_INDEX(EC_WORD_TOTALLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_READY)] =
    {
        .text = gEasyChatWord_Ready,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NATURALLY), EC_INDEX(EC_WORD_THAT_S)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SOMETHING)] =
    {
        .text = gEasyChatWord_Something,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NITWIT), EC_INDEX(EC_WORD_ONLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SOMEHOW)] =
    {
        .text = gEasyChatWord_Somehow,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NOT_VERY), EC_INDEX(EC_WORD_ALTHOUGH)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ALTHOUGH)] =
    {
        .text = gEasyChatWord_Although,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ONLY), EC_INDEX(EC_WORD_PERFECT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ALSO)] =
    {
        .text = gEasyChatWord_Also,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PERFECT), EC_INDEX(EC_WORD_ENOUGH)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PERFECT)] =
    {
        .text = gEasyChatWord_Perfect,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PROBABLY), EC_INDEX(EC_WORD_JOKING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AS_MUCH_AS)] =
    {
        .text = gEasyChatWord_AsMuchAs,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_QUITE), EC_INDEX(EC_WORD_VERY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_REALLY)] =
    {
        .text = gEasyChatWord_Really,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_RATHER), EC_INDEX(EC_WORD_AS_MUCH_AS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TRULY)] =
    {
        .text = gEasyChatWord_Truly,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_READY), EC_INDEX(EC_WORD_INSTEAD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SERIOUSLY)] =
    {
        .text = gEasyChatWord_Seriously,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_REALLY), EC_INDEX(EC_WORD_HIT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TOTALLY)] =
    {
        .text = gEasyChatWord_Totally,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_RECOMMEND), EC_INDEX(EC_WORD_EVEN_SO)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_UNTIL)] =
    {
        .text = gEasyChatWord_Until,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SERIOUSLY), EC_INDEX(EC_WORD_AND)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AS_IF)] =
    {
        .text = gEasyChatWord_AsIf,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SOMEHOW), EC_INDEX(EC_WORD_UNDERSTOOD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MOOD)] =
    {
        .text = gEasyChatWord_Mood,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SOMETHING), EC_INDEX(EC_WORD_NATURALLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_RATHER)] =
    {
        .text = gEasyChatWord_Rather,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THAT_S), EC_INDEX(EC_WORD_A_LOT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AWFULLY)] =
    {
        .text = gEasyChatWord_Awfully,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THE), EC_INDEX(EC_WORD_FROM)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MODE)] =
    {
        .text = gEasyChatWord_Mode,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TOO_LATE), EC_INDEX(EC_WORD_TRULY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MORE)] =
    {
        .text = gEasyChatWord_More,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TOTALLY), EC_INDEX(EC_WORD_A_TINY_BIT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TOO_LATE)] =
    {
        .text = gEasyChatWord_TooLate,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TRULY), EC_INDEX(EC_WORD_IF)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FINALLY)] =
    {
        .text = gEasyChatWord_Finally,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_UNDERSTOOD), EC_INDEX(EC_WORD_WILD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ANY)] =
    {
        .text = gEasyChatWord_Any,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_UNTIL), EC_INDEX(EC_WORD_QUITE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_INSTEAD)] =
    {
        .text = gEasyChatWord_Instead,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_VERY), EC_INDEX(EC_WORD_TOO_LATE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FANTASTIC)] =
    {
        .text = gEasyChatWord_Fantastic,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WILD), EC_INDEX(EC_WORD_LISTEN)),
        .enabled = TRUE,
    },
};
