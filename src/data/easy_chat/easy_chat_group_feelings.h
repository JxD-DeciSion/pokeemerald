const u8 gEasyChatWord_Meet[] = _("MEET");
const u8 gEasyChatWord_Play[] = _("PLAY");
const u8 gEasyChatWord_Hurried[] = _("HURRIED");
const u8 gEasyChatWord_Goes[] = _("GOES");
const u8 gEasyChatWord_Giddy[] = _("GIDDY");
const u8 gEasyChatWord_Happy[] = _("HAPPY");
const u8 gEasyChatWord_Happiness[] = _("HAPPINESS");
const u8 gEasyChatWord_Excite[] = _("EXCITE");
const u8 gEasyChatWord_Important[] = _("IMPORTANT");
const u8 gEasyChatWord_Funny[] = _("FUNNY");
const u8 gEasyChatWord_Got[] = _("GOT");
const u8 gEasyChatWord_GoHome[] = _("GO HOME");
const u8 gEasyChatWord_Disappointed[] = _("DISAPPOINTED");
const u8 gEasyChatWord_Disappoints[] = _("DISAPPOINTS");
const u8 gEasyChatWord_Sad[] = _("SAD");
const u8 gEasyChatWord_Try[] = _("TRY");
const u8 gEasyChatWord_Tries[] = _("TRIES");
const u8 gEasyChatWord_Hears[] = _("HEARS");
const u8 gEasyChatWord_Think[] = _("THINK");
const u8 gEasyChatWord_Hear[] = _("HEAR");
const u8 gEasyChatWord_Wants[] = _("WANTS");
const u8 gEasyChatWord_Misheard[] = _("MISHEARD");
const u8 gEasyChatWord_Dislike[] = _("DISLIKE");
const u8 gEasyChatWord_Angry[] = _("ANGRY");
const u8 gEasyChatWord_Anger[] = _("ANGER");
const u8 gEasyChatWord_Scary[] = _("SCARY");
const u8 gEasyChatWord_Lonesome[] = _("LONESOME");
const u8 gEasyChatWord_Disappoint[] = _("DISAPPOINT");
const u8 gEasyChatWord_Joy[] = _("JOY");
const u8 gEasyChatWord_Gets[] = _("GETS");
const u8 gEasyChatWord_Never[] = _("NEVER");
const u8 gEasyChatWord_Darn[] = _("DARN");
const u8 gEasyChatWord_Downcast[] = _("DOWNCAST");
const u8 gEasyChatWord_Incredible[] = _("INCREDIBLE");
const u8 gEasyChatWord_Likes[] = _("LIKES");
const u8 gEasyChatWord_Dislikes[] = _("DISLIKES");
const u8 gEasyChatWord_Boring[] = _("BORING");
const u8 gEasyChatWord_Care[] = _("CARE");
const u8 gEasyChatWord_Cares[] = _("CARES");
const u8 gEasyChatWord_AllRight[] = _("ALL RIGHT");
const u8 gEasyChatWord_Adore[] = _("ADORE");
const u8 gEasyChatWord_Disaster[] = _("DISASTER");
const u8 gEasyChatWord_Enjoy[] = _("ENJOY");
const u8 gEasyChatWord_Enjoys[] = _("ENJOYS");
const u8 gEasyChatWord_Eat[] = _("EAT");
const u8 gEasyChatWord_Lacking[] = _("LACKING");
const u8 gEasyChatWord_Bad[] = _("BAD");
const u8 gEasyChatWord_Hard[] = _("HARD");
const u8 gEasyChatWord_Terrible[] = _("TERRIBLE");
const u8 gEasyChatWord_Should[] = _("SHOULD");
const u8 gEasyChatWord_Nice[] = _("NICE");
const u8 gEasyChatWord_Drink[] = _("DRINK");
const u8 gEasyChatWord_Surprise[] = _("SURPRISE");
const u8 gEasyChatWord_Fear[] = _("FEAR");
const u8 gEasyChatWord_Want[] = _("WANT");
const u8 gEasyChatWord_Wait[] = _("WAIT");
const u8 gEasyChatWord_Satisfied[] = _("SATISFIED");
const u8 gEasyChatWord_See[] = _("SEE");
const u8 gEasyChatWord_Rare[] = _("RARE");
const u8 gEasyChatWord_Negative[] = _("NEGATIVE");
const u8 gEasyChatWord_Done[] = _("DONE");
const u8 gEasyChatWord_Danger[] = _("DANGER");
const u8 gEasyChatWord_Defeated[] = _("DEFEATED");
const u8 gEasyChatWord_Beat[] = _("BEAT");
const u8 gEasyChatWord_Great[] = _("GREAT");
const u8 gEasyChatWord_Romantic[] = _("ROMANTIC");
const u8 gEasyChatWord_Question[] = _("QUESTION");
const u8 gEasyChatWord_Understand[] = _("UNDERSTAND");
const u8 gEasyChatWord_Understands[] = _("UNDERSTANDS");

const struct EasyChatWordInfo gEasyChatGroup_Feelings[] = {
    [EC_INDEX(EC_WORD_MEET)] =
    {
        .text = gEasyChatWord_Meet,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ADORE), EC_INDEX(EC_WORD_DISLIKES)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PLAY)] =
    {
        .text = gEasyChatWord_Play,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ALL_RIGHT), EC_INDEX(EC_WORD_EXCITE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HURRIED)] =
    {
        .text = gEasyChatWord_Hurried,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ANGER), EC_INDEX(EC_WORD_GETS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GOES)] =
    {
        .text = gEasyChatWord_Goes,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ANGRY), EC_INDEX(EC_WORD_DEFEATED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GIDDY)] =
    {
        .text = gEasyChatWord_Giddy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BAD), EC_INDEX(EC_WORD_DISASTER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HAPPY)] =
    {
        .text = gEasyChatWord_Happy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BEAT), EC_INDEX(EC_WORD_HURRIED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HAPPINESS)] =
    {
        .text = gEasyChatWord_Happiness,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BORING), EC_INDEX(EC_WORD_LONESOME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EXCITE)] =
    {
        .text = gEasyChatWord_Excite,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CARE), EC_INDEX(EC_WORD_DOWNCAST)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_IMPORTANT)] =
    {
        .text = gEasyChatWord_Important,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CARES), EC_INDEX(EC_WORD_DISAPPOINTS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FUNNY)] =
    {
        .text = gEasyChatWord_Funny,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DANGER), EC_INDEX(EC_WORD_DISAPPOINTED)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GOT)] =
    {
        .text = gEasyChatWord_Got,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DARN), EC_INDEX(EC_WORD_EAT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GO_HOME)] =
    {
        .text = gEasyChatWord_GoHome,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DEFEATED), EC_INDEX(EC_WORD_DONE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DISAPPOINTED)] =
    {
        .text = gEasyChatWord_Disappointed,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DISAPPOINT), EC_INDEX(EC_WORD_QUESTION)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DISAPPOINTS)] =
    {
        .text = gEasyChatWord_Disappoints,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DISAPPOINTED), EC_INDEX(EC_WORD_JOY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SAD)] =
    {
        .text = gEasyChatWord_Sad,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DISAPPOINTS), EC_INDEX(EC_WORD_THINK)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TRY)] =
    {
        .text = gEasyChatWord_Try,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DISASTER), EC_INDEX(EC_WORD_DISAPPOINT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TRIES)] =
    {
        .text = gEasyChatWord_Tries,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DISLIKE), EC_INDEX(EC_WORD_FEAR)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HEARS)] =
    {
        .text = gEasyChatWord_Hears,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DISLIKES), EC_INDEX(EC_WORD_DANGER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THINK)] =
    {
        .text = gEasyChatWord_Think,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DONE), EC_INDEX(EC_WORD_GOES)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HEAR)] =
    {
        .text = gEasyChatWord_Hear,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DOWNCAST), EC_INDEX(EC_WORD_ENJOY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WANTS)] =
    {
        .text = gEasyChatWord_Wants,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DRINK), EC_INDEX(EC_WORD_ENJOYS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MISHEARD)] =
    {
        .text = gEasyChatWord_Misheard,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EAT), EC_INDEX(EC_WORD_HAPPINESS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DISLIKE)] =
    {
        .text = gEasyChatWord_Dislike,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ENJOY), EC_INDEX(EC_WORD_HAPPY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ANGRY)] =
    {
        .text = gEasyChatWord_Angry,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ENJOYS), EC_INDEX(EC_WORD_GREAT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ANGER)] =
    {
        .text = gEasyChatWord_Anger,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EXCITE), EC_INDEX(EC_WORD_ALL_RIGHT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SCARY)] =
    {
        .text = gEasyChatWord_Scary,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FEAR), EC_INDEX(EC_WORD_HEARS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LONESOME)] =
    {
        .text = gEasyChatWord_Lonesome,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FUNNY), EC_INDEX(EC_WORD_GOT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DISAPPOINT)] =
    {
        .text = gEasyChatWord_Disappoint,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GETS), EC_INDEX(EC_WORD_GO_HOME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_JOY)] =
    {
        .text = gEasyChatWord_Joy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GIDDY), EC_INDEX(EC_WORD_HEAR)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GETS)] =
    {
        .text = gEasyChatWord_Gets,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GO_HOME), EC_INDEX(EC_WORD_SEE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NEVER)] =
    {
        .text = gEasyChatWord_Never,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GOES), EC_INDEX(EC_WORD_WAIT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DARN)] =
    {
        .text = gEasyChatWord_Darn,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GOT), EC_INDEX(EC_WORD_BORING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DOWNCAST)] =
    {
        .text = gEasyChatWord_Downcast,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GREAT), EC_INDEX(EC_WORD_FUNNY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_INCREDIBLE)] =
    {
        .text = gEasyChatWord_Incredible,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HAPPINESS), EC_INDEX(EC_WORD_SHOULD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LIKES)] =
    {
        .text = gEasyChatWord_Likes,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HAPPY), EC_INDEX(EC_WORD_WANT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DISLIKES)] =
    {
        .text = gEasyChatWord_Dislikes,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HARD), EC_INDEX(EC_WORD_NEGATIVE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BORING)] =
    {
        .text = gEasyChatWord_Boring,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HEAR), EC_INDEX(EC_WORD_NICE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CARE)] =
    {
        .text = gEasyChatWord_Care,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HEARS), EC_INDEX(EC_WORD_DISLIKE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CARES)] =
    {
        .text = gEasyChatWord_Cares,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HURRIED), EC_INDEX(EC_WORD_NEVER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ALL_RIGHT)] =
    {
        .text = gEasyChatWord_AllRight,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_IMPORTANT), EC_INDEX(EC_WORD_ROMANTIC)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ADORE)] =
    {
        .text = gEasyChatWord_Adore,
        .alphabeticalOrder = EC_INDEX(EC_WORD_INCREDIBLE),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DISASTER)] =
    {
        .text = gEasyChatWord_Disaster,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_JOY), EC_INDEX(EC_WORD_BAD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ENJOY)] =
    {
        .text = gEasyChatWord_Enjoy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LACKING), EC_INDEX(EC_WORD_BEAT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ENJOYS)] =
    {
        .text = gEasyChatWord_Enjoys,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LIKES), EC_INDEX(EC_WORD_TERRIBLE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EAT)] =
    {
        .text = gEasyChatWord_Eat,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LONESOME), EC_INDEX(EC_WORD_HARD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LACKING)] =
    {
        .text = gEasyChatWord_Lacking,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MEET), EC_INDEX(EC_WORD_GIDDY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BAD)] =
    {
        .text = gEasyChatWord_Bad,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MISHEARD), EC_INDEX(EC_WORD_RARE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HARD)] =
    {
        .text = gEasyChatWord_Hard,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NEGATIVE), EC_INDEX(EC_WORD_CARE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TERRIBLE)] =
    {
        .text = gEasyChatWord_Terrible,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NEVER), EC_INDEX(EC_WORD_CARES)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SHOULD)] =
    {
        .text = gEasyChatWord_Should,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NICE), EC_INDEX(EC_WORD_PLAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NICE)] =
    {
        .text = gEasyChatWord_Nice,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PLAY), EC_INDEX(EC_WORD_SAD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DRINK)] =
    {
        .text = gEasyChatWord_Drink,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_QUESTION), EC_INDEX(EC_WORD_DRINK)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SURPRISE)] =
    {
        .text = gEasyChatWord_Surprise,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_RARE), EC_INDEX(EC_WORD_SURPRISE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FEAR)] =
    {
        .text = gEasyChatWord_Fear,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ROMANTIC), EC_INDEX(EC_WORD_SCARY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WANT)] =
    {
        .text = gEasyChatWord_Want,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SAD), EC_INDEX(EC_WORD_TRY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WAIT)] =
    {
        .text = gEasyChatWord_Wait,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SATISFIED), EC_INDEX(EC_WORD_LACKING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SATISFIED)] =
    {
        .text = gEasyChatWord_Satisfied,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SCARY), EC_INDEX(EC_WORD_DARN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SEE)] =
    {
        .text = gEasyChatWord_See,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SEE), EC_INDEX(EC_WORD_ADORE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_RARE)] =
    {
        .text = gEasyChatWord_Rare,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SHOULD), EC_INDEX(EC_WORD_MISHEARD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NEGATIVE)] =
    {
        .text = gEasyChatWord_Negative,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SURPRISE), EC_INDEX(EC_WORD_UNDERSTAND)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DONE)] =
    {
        .text = gEasyChatWord_Done,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TERRIBLE), EC_INDEX(EC_WORD_UNDERSTANDS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DANGER)] =
    {
        .text = gEasyChatWord_Danger,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THINK), EC_INDEX(EC_WORD_TRIES)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DEFEATED)] =
    {
        .text = gEasyChatWord_Defeated,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TRIES), EC_INDEX(EC_WORD_LIKES)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BEAT)] =
    {
        .text = gEasyChatWord_Beat,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TRY), EC_INDEX(EC_WORD_MEET)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GREAT)] =
    {
        .text = gEasyChatWord_Great,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_UNDERSTAND), EC_INDEX(EC_WORD_IMPORTANT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ROMANTIC)] =
    {
        .text = gEasyChatWord_Romantic,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_UNDERSTANDS), EC_INDEX(EC_WORD_WANTS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_QUESTION)] =
    {
        .text = gEasyChatWord_Question,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WAIT), EC_INDEX(EC_WORD_ANGER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_UNDERSTAND)] =
    {
        .text = gEasyChatWord_Understand,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WANT), EC_INDEX(EC_WORD_ANGRY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_UNDERSTANDS)] =
    {
        .text = gEasyChatWord_Understands,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WANTS), EC_INDEX(EC_WORD_SATISFIED)),
        .enabled = TRUE,
    },
};
