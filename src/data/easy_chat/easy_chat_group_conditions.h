const u8 gEasyChatWord_Hot[] = _("HOT");
const u8 gEasyChatWord_Exists[] = _("EXISTS");
const u8 gEasyChatWord_Excess[] = _("EXCESS");
const u8 gEasyChatWord_Approved[] = _("APPROVED");
const u8 gEasyChatWord_Has[] = _("HAS");
const u8 gEasyChatWord_Good[] = _("GOOD");
const u8 gEasyChatWord_Less[] = _("LESS");
const u8 gEasyChatWord_Momentum[] = _("MOMENTUM");
const u8 gEasyChatWord_Going[] = _("GOING");
const u8 gEasyChatWord_Weird[] = _("WEIRD");
const u8 gEasyChatWord_Busy[] = _("BUSY");
const u8 gEasyChatWord_Together[] = _("TOGETHER");
const u8 gEasyChatWord_Full[] = _("FULL");
const u8 gEasyChatWord_Absent[] = _("ABSENT");
const u8 gEasyChatWord_Being[] = _("BEING");
const u8 gEasyChatWord_Need[] = _("NEED");
const u8 gEasyChatWord_Tasty[] = _("TASTY");
const u8 gEasyChatWord_Skilled[] = _("SKILLED");
const u8 gEasyChatWord_Noisy[] = _("NOISY");
const u8 gEasyChatWord_Big[] = _("BIG");
const u8 gEasyChatWord_Late[] = _("LATE");
const u8 gEasyChatWord_Close[] = _("CLOSE");
const u8 gEasyChatWord_Docile[] = _("DOCILE");
const u8 gEasyChatWord_Amusing[] = _("AMUSING");
const u8 gEasyChatWord_Entertaining[] = _("ENTERTAINING");
const u8 gEasyChatWord_Perfection[] = _("PERFECTION");
const u8 gEasyChatWord_Pretty[] = _("PRETTY");
const u8 gEasyChatWord_Healthy[] = _("HEALTHY");
const u8 gEasyChatWord_Excellent[] = _("EXCELLENT");
const u8 gEasyChatWord_UpsideDown[] = _("UPSIDE DOWN");
const u8 gEasyChatWord_Cold[] = _("COLD");
const u8 gEasyChatWord_Refreshing[] = _("REFRESHING");
const u8 gEasyChatWord_Unavoidable[] = _("UNAVOIDABLE");
const u8 gEasyChatWord_Much[] = _("MUCH");
const u8 gEasyChatWord_Overwhelming[] = _("OVERWHELMING");
const u8 gEasyChatWord_Fabulous[] = _("FABULOUS");
const u8 gEasyChatWord_Else[] = _("ELSE");
const u8 gEasyChatWord_Expensive[] = _("EXPENSIVE");
const u8 gEasyChatWord_Correct[] = _("CORRECT");
const u8 gEasyChatWord_Impossible[] = _("IMPOSSIBLE");
const u8 gEasyChatWord_Small[] = _("SMALL");
const u8 gEasyChatWord_Different[] = _("DIFFERENT");
const u8 gEasyChatWord_Tired[] = _("TIRED");
const u8 gEasyChatWord_Skill[] = _("SKILL");
const u8 gEasyChatWord_Top[] = _("TOP");
const u8 gEasyChatWord_NonStop[] = _("NON-STOP");
const u8 gEasyChatWord_Preposterous[] = _("PREPOSTEROUS");
const u8 gEasyChatWord_None[] = _("NONE");
const u8 gEasyChatWord_Nothing[] = _("NOTHING");
const u8 gEasyChatWord_Natural[] = _("NATURAL");
const u8 gEasyChatWord_Becomes[] = _("BECOMES");
const u8 gEasyChatWord_Lukewarm[] = _("LUKEWARM");
const u8 gEasyChatWord_Fast[] = _("FAST");
const u8 gEasyChatWord_Low[] = _("LOW");
const u8 gEasyChatWord_Awful[] = _("AWFUL");
const u8 gEasyChatWord_Alone[] = _("ALONE");
const u8 gEasyChatWord_Bored[] = _("BORED");
const u8 gEasyChatWord_Secret[] = _("SECRET");
const u8 gEasyChatWord_Mystery[] = _("MYSTERY");
const u8 gEasyChatWord_Lacks[] = _("LACKS");
const u8 gEasyChatWord_Best[] = _("BEST");
const u8 gEasyChatWord_Lousy[] = _("LOUSY");
const u8 gEasyChatWord_Mistake[] = _("MISTAKE");
const u8 gEasyChatWord_Kind[] = _("KIND");
const u8 gEasyChatWord_Well[] = _("WELL");
const u8 gEasyChatWord_Weakened[] = _("WEAKENED");
const u8 gEasyChatWord_Simple[] = _("SIMPLE");
const u8 gEasyChatWord_Seems[] = _("SEEMS");
const u8 gEasyChatWord_Badly[] = _("BADLY");

const struct EasyChatWordInfo gEasyChatGroup_Conditions[] = {
    [EC_INDEX(EC_WORD_HOT)] =
    {
        .text = gEasyChatWord_Hot,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ABSENT), EC_INDEX(EC_WORD_PREPOSTEROUS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EXISTS)] =
    {
        .text = gEasyChatWord_Exists,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ALONE), EC_INDEX(EC_WORD_ABSENT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EXCESS)] =
    {
        .text = gEasyChatWord_Excess,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AMUSING), EC_INDEX(EC_WORD_ALONE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_APPROVED)] =
    {
        .text = gEasyChatWord_Approved,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_APPROVED), EC_INDEX(EC_WORD_AMUSING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HAS)] =
    {
        .text = gEasyChatWord_Has,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AWFUL), EC_INDEX(EC_WORD_ELSE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GOOD)] =
    {
        .text = gEasyChatWord_Good,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BADLY), EC_INDEX(EC_WORD_BUSY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LESS)] =
    {
        .text = gEasyChatWord_Less,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BECOMES), EC_INDEX(EC_WORD_BEST)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MOMENTUM)] =
    {
        .text = gEasyChatWord_Momentum,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BEING), EC_INDEX(EC_WORD_NEED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GOING)] =
    {
        .text = gEasyChatWord_Going,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BEST), EC_INDEX(EC_WORD_SIMPLE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WEIRD)] =
    {
        .text = gEasyChatWord_Weird,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BIG), EC_INDEX(EC_WORD_REFRESHING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BUSY)] =
    {
        .text = gEasyChatWord_Busy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BORED), EC_INDEX(EC_WORD_EXISTS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TOGETHER)] =
    {
        .text = gEasyChatWord_Together,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BUSY), EC_INDEX(EC_WORD_EXCELLENT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FULL)] =
    {
        .text = gEasyChatWord_Full,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CLOSE), EC_INDEX(EC_WORD_FABULOUS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ABSENT)] =
    {
        .text = gEasyChatWord_Absent,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_COLD), EC_INDEX(EC_WORD_MISTAKE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BEING)] =
    {
        .text = gEasyChatWord_Being,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CORRECT), EC_INDEX(EC_WORD_LACKS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NEED)] =
    {
        .text = gEasyChatWord_Need,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DIFFERENT), EC_INDEX(EC_WORD_GOOD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TASTY)] =
    {
        .text = gEasyChatWord_Tasty,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DOCILE), EC_INDEX(EC_WORD_MYSTERY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SKILLED)] =
    {
        .text = gEasyChatWord_Skilled,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ELSE), EC_INDEX(EC_WORD_SECRET)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NOISY)] =
    {
        .text = gEasyChatWord_Noisy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ENTERTAINING), EC_INDEX(EC_WORD_GOING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BIG)] =
    {
        .text = gEasyChatWord_Big,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EXCELLENT), EC_INDEX(EC_WORD_BORED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LATE)] =
    {
        .text = gEasyChatWord_Late,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EXCESS), EC_INDEX(EC_WORD_APPROVED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CLOSE)] =
    {
        .text = gEasyChatWord_Close,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EXISTS), EC_INDEX(EC_WORD_SKILL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DOCILE)] =
    {
        .text = gEasyChatWord_Docile,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EXPENSIVE), EC_INDEX(EC_WORD_SKILLED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AMUSING)] =
    {
        .text = gEasyChatWord_Amusing,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FABULOUS), EC_INDEX(EC_WORD_WEAKENED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ENTERTAINING)] =
    {
        .text = gEasyChatWord_Entertaining,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FAST), EC_INDEX(EC_WORD_HEALTHY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PERFECTION)] =
    {
        .text = gEasyChatWord_Perfection,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FULL), EC_INDEX(EC_WORD_BIG)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PRETTY)] =
    {
        .text = gEasyChatWord_Pretty,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GOING), EC_INDEX(EC_WORD_HAS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HEALTHY)] =
    {
        .text = gEasyChatWord_Healthy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GOOD), EC_INDEX(EC_WORD_HOT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EXCELLENT)] =
    {
        .text = gEasyChatWord_Excellent,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HAS), EC_INDEX(EC_WORD_KIND)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_UPSIDE_DOWN)] =
    {
        .text = gEasyChatWord_UpsideDown,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HEALTHY), EC_INDEX(EC_WORD_PRETTY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_COLD)] =
    {
        .text = gEasyChatWord_Cold,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HOT), EC_INDEX(EC_WORD_COLD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_REFRESHING)] =
    {
        .text = gEasyChatWord_Refreshing,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_IMPOSSIBLE), EC_INDEX(EC_WORD_NONE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_UNAVOIDABLE)] =
    {
        .text = gEasyChatWord_Unavoidable,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_KIND), EC_INDEX(EC_WORD_SMALL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MUCH)] =
    {
        .text = gEasyChatWord_Much,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LACKS), EC_INDEX(EC_WORD_LOUSY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_OVERWHELMING)] =
    {
        .text = gEasyChatWord_Overwhelming,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LATE), EC_INDEX(EC_WORD_NOISY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FABULOUS)] =
    {
        .text = gEasyChatWord_Fabulous,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LESS), EC_INDEX(EC_WORD_LUKEWARM)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ELSE)] =
    {
        .text = gEasyChatWord_Else,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LOUSY), EC_INDEX(EC_WORD_TASTY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EXPENSIVE)] =
    {
        .text = gEasyChatWord_Expensive,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LOW), EC_INDEX(EC_WORD_BADLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CORRECT)] =
    {
        .text = gEasyChatWord_Correct,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LUKEWARM), EC_INDEX(EC_WORD_OVERWHELMING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_IMPOSSIBLE)] =
    {
        .text = gEasyChatWord_Impossible,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MISTAKE), EC_INDEX(EC_WORD_TIRED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SMALL)] =
    {
        .text = gEasyChatWord_Small,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MOMENTUM), EC_INDEX(EC_WORD_CLOSE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DIFFERENT)] =
    {
        .text = gEasyChatWord_Different,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MUCH), EC_INDEX(EC_WORD_NATURAL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TIRED)] =
    {
        .text = gEasyChatWord_Tired,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MYSTERY), EC_INDEX(EC_WORD_NOTHING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SKILL)] =
    {
        .text = gEasyChatWord_Skill,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NATURAL), EC_INDEX(EC_WORD_LOW)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TOP)] =
    {
        .text = gEasyChatWord_Top,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NEED), EC_INDEX(EC_WORD_NON_STOP)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NON_STOP)] =
    {
        .text = gEasyChatWord_NonStop,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NOISY), EC_INDEX(EC_WORD_PERFECTION)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PREPOSTEROUS)] =
    {
        .text = gEasyChatWord_Preposterous,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NON_STOP), EC_INDEX(EC_WORD_CORRECT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NONE)] =
    {
        .text = gEasyChatWord_None,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NONE), EC_INDEX(EC_WORD_DOCILE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NOTHING)] =
    {
        .text = gEasyChatWord_Nothing,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NOTHING), EC_INDEX(EC_WORD_SEEMS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NATURAL)] =
    {
        .text = gEasyChatWord_Natural,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_OVERWHELMING), EC_INDEX(EC_WORD_WELL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BECOMES)] =
    {
        .text = gEasyChatWord_Becomes,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PERFECTION), EC_INDEX(EC_WORD_AWFUL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LUKEWARM)] =
    {
        .text = gEasyChatWord_Lukewarm,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PREPOSTEROUS), EC_INDEX(EC_WORD_FAST)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FAST)] =
    {
        .text = gEasyChatWord_Fast,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PRETTY), EC_INDEX(EC_WORD_MOMENTUM)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LOW)] =
    {
        .text = gEasyChatWord_Low,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_REFRESHING), EC_INDEX(EC_WORD_BEING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AWFUL)] =
    {
        .text = gEasyChatWord_Awful,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SECRET), EC_INDEX(EC_WORD_LATE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ALONE)] =
    {
        .text = gEasyChatWord_Alone,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SEEMS), EC_INDEX(EC_WORD_EXPENSIVE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BORED)] =
    {
        .text = gEasyChatWord_Bored,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SIMPLE), EC_INDEX(EC_WORD_TOP)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SECRET)] =
    {
        .text = gEasyChatWord_Secret,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SKILL), EC_INDEX(EC_WORD_EXCESS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MYSTERY)] =
    {
        .text = gEasyChatWord_Mystery,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SKILLED), EC_INDEX(EC_WORD_UPSIDE_DOWN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LACKS)] =
    {
        .text = gEasyChatWord_Lacks,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SMALL), EC_INDEX(EC_WORD_IMPOSSIBLE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BEST)] =
    {
        .text = gEasyChatWord_Best,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TASTY), EC_INDEX(EC_WORD_ENTERTAINING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LOUSY)] =
    {
        .text = gEasyChatWord_Lousy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TIRED), EC_INDEX(EC_WORD_UNAVOIDABLE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MISTAKE)] =
    {
        .text = gEasyChatWord_Mistake,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TOGETHER), EC_INDEX(EC_WORD_WEIRD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_KIND)] =
    {
        .text = gEasyChatWord_Kind,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TOP), EC_INDEX(EC_WORD_DIFFERENT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WELL)] =
    {
        .text = gEasyChatWord_Well,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_UNAVOIDABLE), EC_INDEX(EC_WORD_MUCH)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WEAKENED)] =
    {
        .text = gEasyChatWord_Weakened,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_UPSIDE_DOWN), EC_INDEX(EC_WORD_FULL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SIMPLE)] =
    {
        .text = gEasyChatWord_Simple,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WEAKENED), EC_INDEX(EC_WORD_LESS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SEEMS)] =
    {
        .text = gEasyChatWord_Seems,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WEIRD), EC_INDEX(EC_WORD_BECOMES)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BADLY)] =
    {
        .text = gEasyChatWord_Badly,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WELL), EC_INDEX(EC_WORD_TOGETHER)),
        .enabled = TRUE,
    },
};
