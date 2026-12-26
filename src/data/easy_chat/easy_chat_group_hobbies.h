const u8 gEasyChatWord_Idol[] = _("IDOL");
const u8 gEasyChatWord_Anime[] = _("ANIME");
const u8 gEasyChatWord_Song[] = _("SONG");
const u8 gEasyChatWord_Movie[] = _("MOVIE");
const u8 gEasyChatWord_Sweets[] = _("SWEETS");
const u8 gEasyChatWord_Chat[] = _("CHAT");
const u8 gEasyChatWord_ChildsPlay[] = _("CHILD'S PLAY");
const u8 gEasyChatWord_Toys[] = _("TOYS");
const u8 gEasyChatWord_Music[] = _("MUSIC");
const u8 gEasyChatWord_Cards[] = _("CARDS");
const u8 gEasyChatWord_Shopping[] = _("SHOPPING");
const u8 gEasyChatWord_Camera[] = _("CAMERA");
const u8 gEasyChatWord_Viewing[] = _("VIEWING");
const u8 gEasyChatWord_Spectator[] = _("SPECTATOR");
const u8 gEasyChatWord_Gourmet[] = _("GOURMET");
const u8 gEasyChatWord_Game[] = _("GAME");
const u8 gEasyChatWord_Rpg[] = _("RPG");
const u8 gEasyChatWord_Collection[] = _("COLLECTION");
const u8 gEasyChatWord_Complete[] = _("COMPLETE");
const u8 gEasyChatWord_Magazine[] = _("MAGAZINE");
const u8 gEasyChatWord_Walk[] = _("WALK");
const u8 gEasyChatWord_Bike[] = _("BIKE");
const u8 gEasyChatWord_Hobby[] = _("HOBBY");
const u8 gEasyChatWord_Sports[] = _("SPORTS");
const u8 gEasyChatWord_Software[] = _("SOFTWARE");
const u8 gEasyChatWord_Songs[] = _("SONGS");
const u8 gEasyChatWord_Diet[] = _("DIET");
const u8 gEasyChatWord_Treasure[] = _("TREASURE");
const u8 gEasyChatWord_Travel[] = _("TRAVEL");
const u8 gEasyChatWord_Dance[] = _("DANCE");
const u8 gEasyChatWord_Channel[] = _("CHANNEL");
const u8 gEasyChatWord_Making[] = _("MAKING");
const u8 gEasyChatWord_Fishing[] = _("FISHING");
const u8 gEasyChatWord_Date[] = _("DATE");
const u8 gEasyChatWord_Design[] = _("DESIGN");
const u8 gEasyChatWord_Locomotive[] = _("LOCOMOTIVE");
const u8 gEasyChatWord_PlushDoll[] = _("PLUSH DOLL");
const u8 gEasyChatWord_Pc[] = _("PC");
const u8 gEasyChatWord_Flowers[] = _("FLOWERS");
const u8 gEasyChatWord_Hero[] = _("HERO");
const u8 gEasyChatWord_Nap[] = _("NAP");
const u8 gEasyChatWord_Heroine[] = _("HEROINE");
const u8 gEasyChatWord_Fashion[] = _("FASHION");
const u8 gEasyChatWord_Adventure[] = _("ADVENTURE");
const u8 gEasyChatWord_Board[] = _("BOARD");
const u8 gEasyChatWord_Ball[] = _("BALL");
const u8 gEasyChatWord_Book[] = _("BOOK");
const u8 gEasyChatWord_Festival[] = _("FESTIVAL");
const u8 gEasyChatWord_Comics[] = _("COMICS");
const u8 gEasyChatWord_Holiday[] = _("HOLIDAY");
const u8 gEasyChatWord_Plans[] = _("PLANS");
const u8 gEasyChatWord_Trendy[] = _("TRENDY");
const u8 gEasyChatWord_Vacation[] = _("VACATION");
const u8 gEasyChatWord_Look[] = _("LOOK");

const struct EasyChatWordInfo gEasyChatGroup_Hobbies[] = {
    [EC_INDEX(EC_WORD_IDOL)] =
    {
        .text = gEasyChatWord_Idol,
        .alphabeticalOrder = EC_INDEX(EC_WORD_ADVENTURE),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ANIME)] =
    {
        .text = gEasyChatWord_Anime,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ANIME), EC_INDEX(EC_WORD_FISHING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SONG)] =
    {
        .text = gEasyChatWord_Song,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BALL), EC_INDEX(EC_WORD_ANIME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MOVIE)] =
    {
        .text = gEasyChatWord_Movie,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BIKE), EC_INDEX(EC_WORD_LOOK)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SWEETS)] =
    {
        .text = gEasyChatWord_Sweets,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BOARD), EC_INDEX(EC_WORD_BALL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CHAT)] =
    {
        .text = gEasyChatWord_Chat,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BOOK), EC_INDEX(EC_WORD_VIEWING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CHILD_S_PLAY)] =
    {
        .text = gEasyChatWord_ChildsPlay,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CAMERA), EC_INDEX(EC_WORD_FLOWERS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TOYS)] =
    {
        .text = gEasyChatWord_Toys,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CARDS), EC_INDEX(EC_WORD_BOARD)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MUSIC)] =
    {
        .text = gEasyChatWord_Music,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CHANNEL), EC_INDEX(EC_WORD_BOOK)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CARDS)] =
    {
        .text = gEasyChatWord_Cards,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CHAT), EC_INDEX(EC_WORD_COMICS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SHOPPING)] =
    {
        .text = gEasyChatWord_Shopping,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CHILD_S_PLAY), EC_INDEX(EC_WORD_DESIGN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CAMERA)] =
    {
        .text = gEasyChatWord_Camera,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_COLLECTION), EC_INDEX(EC_WORD_SHOPPING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_VIEWING)] =
    {
        .text = gEasyChatWord_Viewing,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_COMICS), EC_INDEX(EC_WORD_PLANS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SPECTATOR)] =
    {
        .text = gEasyChatWord_Spectator,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_COMPLETE), EC_INDEX(EC_WORD_BIKE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GOURMET)] =
    {
        .text = gEasyChatWord_Gourmet,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DANCE), EC_INDEX(EC_WORD_HOLIDAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GAME)] =
    {
        .text = gEasyChatWord_Game,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DATE), EC_INDEX(EC_WORD_FESTIVAL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_RPG)] =
    {
        .text = gEasyChatWord_Rpg,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DESIGN), EC_INDEX(EC_WORD_MOVIE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_COLLECTION)] =
    {
        .text = gEasyChatWord_Collection,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DIET), EC_INDEX(EC_WORD_CAMERA)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_COMPLETE)] =
    {
        .text = gEasyChatWord_Complete,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FASHION), EC_INDEX(EC_WORD_GOURMET)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MAGAZINE)] =
    {
        .text = gEasyChatWord_Magazine,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FESTIVAL), EC_INDEX(EC_WORD_HERO)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WALK)] =
    {
        .text = gEasyChatWord_Walk,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FISHING), EC_INDEX(EC_WORD_HEROINE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BIKE)] =
    {
        .text = gEasyChatWord_Bike,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FLOWERS), EC_INDEX(EC_WORD_MAKING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HOBBY)] =
    {
        .text = gEasyChatWord_Hobby,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GAME), EC_INDEX(EC_WORD_HOBBY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SPORTS)] =
    {
        .text = gEasyChatWord_Sports,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GOURMET), EC_INDEX(EC_WORD_IDOL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SOFTWARE)] =
    {
        .text = gEasyChatWord_Software,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HERO), EC_INDEX(EC_WORD_CARDS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SONGS)] =
    {
        .text = gEasyChatWord_Songs,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HEROINE), EC_INDEX(EC_WORD_CHILD_S_PLAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DIET)] =
    {
        .text = gEasyChatWord_Diet,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HOBBY), EC_INDEX(EC_WORD_COMPLETE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TREASURE)] =
    {
        .text = gEasyChatWord_Treasure,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HOLIDAY), EC_INDEX(EC_WORD_TREASURE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TRAVEL)] =
    {
        .text = gEasyChatWord_Travel,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_IDOL), EC_INDEX(EC_WORD_LOCOMOTIVE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DANCE)] =
    {
        .text = gEasyChatWord_Dance,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LOCOMOTIVE), EC_INDEX(EC_WORD_MAGAZINE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CHANNEL)] =
    {
        .text = gEasyChatWord_Channel,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LOOK), EC_INDEX(EC_WORD_FASHION)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MAKING)] =
    {
        .text = gEasyChatWord_Making,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MAGAZINE), EC_INDEX(EC_WORD_MUSIC)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FISHING)] =
    {
        .text = gEasyChatWord_Fishing,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MAKING), EC_INDEX(EC_WORD_DIET)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DATE)] =
    {
        .text = gEasyChatWord_Date,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MOVIE), EC_INDEX(EC_WORD_SWEETS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DESIGN)] =
    {
        .text = gEasyChatWord_Design,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MUSIC), EC_INDEX(EC_WORD_NAP)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LOCOMOTIVE)] =
    {
        .text = gEasyChatWord_Locomotive,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NAP), EC_INDEX(EC_WORD_PC)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PLUSH_DOLL)] =
    {
        .text = gEasyChatWord_PlushDoll,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PC), EC_INDEX(EC_WORD_CHAT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PC)] =
    {
        .text = gEasyChatWord_Pc,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PLANS), EC_INDEX(EC_WORD_PLUSH_DOLL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FLOWERS)] =
    {
        .text = gEasyChatWord_Flowers,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PLUSH_DOLL), EC_INDEX(EC_WORD_TRAVEL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HERO)] =
    {
        .text = gEasyChatWord_Hero,
        .alphabeticalOrder = EC_INDEX(EC_WORD_RPG),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NAP)] =
    {
        .text = gEasyChatWord_Nap,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SHOPPING), EC_INDEX(EC_WORD_COLLECTION)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HEROINE)] =
    {
        .text = gEasyChatWord_Heroine,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SOFTWARE), EC_INDEX(EC_WORD_TRENDY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FASHION)] =
    {
        .text = gEasyChatWord_Fashion,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SONG), EC_INDEX(EC_WORD_SOFTWARE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ADVENTURE)] =
    {
        .text = gEasyChatWord_Adventure,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SONGS), EC_INDEX(EC_WORD_SONG)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BOARD)] =
    {
        .text = gEasyChatWord_Board,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SPECTATOR), EC_INDEX(EC_WORD_SONGS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BALL)] =
    {
        .text = gEasyChatWord_Ball,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SPORTS), EC_INDEX(EC_WORD_WALK)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BOOK)] =
    {
        .text = gEasyChatWord_Book,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SWEETS), EC_INDEX(EC_WORD_GAME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FESTIVAL)] =
    {
        .text = gEasyChatWord_Festival,
        .alphabeticalOrder = EC_INDEX(EC_WORD_TOYS),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_COMICS)] =
    {
        .text = gEasyChatWord_Comics,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TRAVEL), EC_INDEX(EC_WORD_SPORTS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HOLIDAY)] =
    {
        .text = gEasyChatWord_Holiday,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TREASURE), EC_INDEX(EC_WORD_DANCE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PLANS)] =
    {
        .text = gEasyChatWord_Plans,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TRENDY), EC_INDEX(EC_WORD_VACATION)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TRENDY)] =
    {
        .text = gEasyChatWord_Trendy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_VACATION), EC_INDEX(EC_WORD_DATE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_VACATION)] =
    {
        .text = gEasyChatWord_Vacation,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_VIEWING), EC_INDEX(EC_WORD_CHANNEL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LOOK)] =
    {
        .text = gEasyChatWord_Look,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WALK), EC_INDEX(EC_WORD_SPECTATOR)),
        .enabled = TRUE,
    },
};
