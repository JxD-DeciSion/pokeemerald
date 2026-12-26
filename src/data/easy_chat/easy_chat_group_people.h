const u8 gEasyChatWord_Opponent[] = _("OPPONENT");
const u8 gEasyChatWord_I[] = _("I");
const u8 gEasyChatWord_You[] = _("YOU");
const u8 gEasyChatWord_Yours[] = _("YOURS");
const u8 gEasyChatWord_Son[] = _("SON");
const u8 gEasyChatWord_Your[] = _("YOUR");
const u8 gEasyChatWord_Youre[] = _("YOU'RE");
const u8 gEasyChatWord_Youve[] = _("YOU'VE");
const u8 gEasyChatWord_Mother[] = _("MOTHER");
const u8 gEasyChatWord_Grandfather[] = _("GRANDFATHER");
const u8 gEasyChatWord_Uncle[] = _("UNCLE");
const u8 gEasyChatWord_Father[] = _("FATHER");
const u8 gEasyChatWord_Boy[] = _("BOY");
const u8 gEasyChatWord_Adult[] = _("ADULT");
const u8 gEasyChatWord_Brother[] = _("BROTHER");
const u8 gEasyChatWord_Sister[] = _("SISTER");
const u8 gEasyChatWord_Grandmother[] = _("GRANDMOTHER");
const u8 gEasyChatWord_Aunt[] = _("AUNT");
const u8 gEasyChatWord_Parent[] = _("PARENT");
const u8 gEasyChatWord_Man[] = _("MAN");
const u8 gEasyChatWord_Me[] = _("ME");
const u8 gEasyChatWord_Girl[] = _("GIRL");
const u8 gEasyChatWord_Babe[] = _("BABE");
const u8 gEasyChatWord_Family[] = _("FAMILY");
const u8 gEasyChatWord_Her[] = _("HER");
const u8 gEasyChatWord_Him[] = _("HIM");
const u8 gEasyChatWord_He[] = _("HE");
const u8 gEasyChatWord_Place[] = _("PLACE");
const u8 gEasyChatWord_Daughter[] = _("DAUGHTER");
const u8 gEasyChatWord_His[] = _("HIS");
const u8 gEasyChatWord_Hes[] = _("HE'S");
const u8 gEasyChatWord_Arent[] = _("AREN'T");
const u8 gEasyChatWord_Siblings[] = _("SIBLINGS");
const u8 gEasyChatWord_Kid[] = _("KID");
const u8 gEasyChatWord_Children[] = _("CHILDREN");
const u8 gEasyChatWord_Mr[] = _("MR.");
const u8 gEasyChatWord_Mrs[] = _("MRS.");
const u8 gEasyChatWord_Myself[] = _("MYSELF");
const u8 gEasyChatWord_IWas[] = _("I WAS");
const u8 gEasyChatWord_ToMe[] = _("TO ME");
const u8 gEasyChatWord_My[] = _("MY");
const u8 gEasyChatWord_IAm[] = _("I AM");
const u8 gEasyChatWord_Ive[] = _("I'VE");
const u8 gEasyChatWord_Who[] = _("WHO");
const u8 gEasyChatWord_Someone[] = _("SOMEONE");
const u8 gEasyChatWord_WhoWas[] = _("WHO WAS");
const u8 gEasyChatWord_ToWhom[] = _("TO WHOM");
const u8 gEasyChatWord_Whose[] = _("WHOSE");
const u8 gEasyChatWord_WhoIs[] = _("WHO IS");
const u8 gEasyChatWord_Its[] = _("IT'S");
const u8 gEasyChatWord_Lady[] = _("LADY");
const u8 gEasyChatWord_Friend[] = _("FRIEND");
const u8 gEasyChatWord_Ally[] = _("ALLY");
const u8 gEasyChatWord_Person[] = _("PERSON");
const u8 gEasyChatWord_Dude[] = _("DUDE");
const u8 gEasyChatWord_They[] = _("THEY");
const u8 gEasyChatWord_TheyWere[] = _("THEY WERE");
const u8 gEasyChatWord_ToThem[] = _("TO THEM");
const u8 gEasyChatWord_Their[] = _("THEIR");
const u8 gEasyChatWord_Theyre[] = _("THEY'RE");
const u8 gEasyChatWord_Theyve[] = _("THEY'VE");
const u8 gEasyChatWord_We[] = _("WE");
const u8 gEasyChatWord_Been[] = _("BEEN");
const u8 gEasyChatWord_ToUs[] = _("TO US");
const u8 gEasyChatWord_Our[] = _("OUR");
const u8 gEasyChatWord_WeRe[] = _("WE'RE");
const u8 gEasyChatWord_Rival[] = _("RIVAL");
const u8 gEasyChatWord_Weve[] = _("WE'VE");
const u8 gEasyChatWord_Woman[] = _("WOMAN");
const u8 gEasyChatWord_She[] = _("SHE");
const u8 gEasyChatWord_SheWas[] = _("SHE WAS");
const u8 gEasyChatWord_ToHer[] = _("TO HER");
const u8 gEasyChatWord_Hers[] = _("HERS");
const u8 gEasyChatWord_SheIs[] = _("SHE IS");
const u8 gEasyChatWord_Some[] = _("SOME");

const struct EasyChatWordInfo gEasyChatGroup_People[] = {
    [EC_INDEX(EC_WORD_OPPONENT)] =
    {
        .text = gEasyChatWord_Opponent,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ADULT), EC_INDEX(EC_WORD_BROTHER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_I)] =
    {
        .text = gEasyChatWord_I,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ALLY), EC_INDEX(EC_WORD_LADY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_YOU)] =
    {
        .text = gEasyChatWord_You,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AREN_T), EC_INDEX(EC_WORD_IT_S)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_YOURS)] =
    {
        .text = gEasyChatWord_Yours,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_AUNT), EC_INDEX(EC_WORD_SON)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SON)] =
    {
        .text = gEasyChatWord_Son,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BABE), EC_INDEX(EC_WORD_YOURS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_YOUR)] =
    {
        .text = gEasyChatWord_Your,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BEEN), EC_INDEX(EC_WORD_YOUR)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_YOU_RE)] =
    {
        .text = gEasyChatWord_Youre,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BOY), EC_INDEX(EC_WORD_BABE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_YOU_VE)] =
    {
        .text = gEasyChatWord_Youve,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BROTHER), EC_INDEX(EC_WORD_YOU)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MOTHER)] =
    {
        .text = gEasyChatWord_Mother,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CHILDREN), EC_INDEX(EC_WORD_YOU_RE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GRANDFATHER)] =
    {
        .text = gEasyChatWord_Grandfather,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DAUGHTER), EC_INDEX(EC_WORD_YOU_VE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_UNCLE)] =
    {
        .text = gEasyChatWord_Uncle,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DUDE), EC_INDEX(EC_WORD_PARENT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FATHER)] =
    {
        .text = gEasyChatWord_Father,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FAMILY), EC_INDEX(EC_WORD_HE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BOY)] =
    {
        .text = gEasyChatWord_Boy,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FATHER), EC_INDEX(EC_WORD_HE_S)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ADULT)] =
    {
        .text = gEasyChatWord_Adult,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FRIEND), EC_INDEX(EC_WORD_ADULT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BROTHER)] =
    {
        .text = gEasyChatWord_Brother,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GIRL), EC_INDEX(EC_WORD_THEIR)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SISTER)] =
    {
        .text = gEasyChatWord_Sister,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GRANDFATHER), EC_INDEX(EC_WORD_HERS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GRANDMOTHER)] =
    {
        .text = gEasyChatWord_Grandmother,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_GRANDMOTHER), EC_INDEX(EC_WORD_FAMILY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AUNT)] =
    {
        .text = gEasyChatWord_Aunt,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HE), EC_INDEX(EC_WORD_OPPONENT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PARENT)] =
    {
        .text = gEasyChatWord_Parent,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HE_S), EC_INDEX(EC_WORD_MRS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MAN)] =
    {
        .text = gEasyChatWord_Man,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HER), EC_INDEX(EC_WORD_FRIEND)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ME)] =
    {
        .text = gEasyChatWord_Me,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HERS), EC_INDEX(EC_WORD_TO_HER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_GIRL)] =
    {
        .text = gEasyChatWord_Girl,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HIM), EC_INDEX(EC_WORD_TO_THEM)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BABE)] =
    {
        .text = gEasyChatWord_Babe,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_HIS), EC_INDEX(EC_WORD_TO_US)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FAMILY)] =
    {
        .text = gEasyChatWord_Family,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_I), EC_INDEX(EC_WORD_TO_WHOM)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HER)] =
    {
        .text = gEasyChatWord_Her,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_I_AM), EC_INDEX(EC_WORD_SIBLINGS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HIM)] =
    {
        .text = gEasyChatWord_Him,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_I_WAS), EC_INDEX(EC_WORD_GRANDMOTHER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HE)] =
    {
        .text = gEasyChatWord_He,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_I_VE), EC_INDEX(EC_WORD_GRANDFATHER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PLACE)] =
    {
        .text = gEasyChatWord_Place,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_IT_S), EC_INDEX(EC_WORD_MR)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DAUGHTER)] =
    {
        .text = gEasyChatWord_Daughter,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_KID), EC_INDEX(EC_WORD_I)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HIS)] =
    {
        .text = gEasyChatWord_His,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LADY), EC_INDEX(EC_WORD_I_AM)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HE_S)] =
    {
        .text = gEasyChatWord_Hes,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MAN), EC_INDEX(EC_WORD_I_VE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AREN_T)] =
    {
        .text = gEasyChatWord_Arent,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ME), EC_INDEX(EC_WORD_I_WAS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SIBLINGS)] =
    {
        .text = gEasyChatWord_Siblings,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MOTHER), EC_INDEX(EC_WORD_HIM)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_KID)] =
    {
        .text = gEasyChatWord_Kid,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MR), EC_INDEX(EC_WORD_THEY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CHILDREN)] =
    {
        .text = gEasyChatWord_Children,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MRS), EC_INDEX(EC_WORD_HER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MR)] =
    {
        .text = gEasyChatWord_Mr,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MY), EC_INDEX(EC_WORD_SOMEONE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MRS)] =
    {
        .text = gEasyChatWord_Mrs,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MYSELF), EC_INDEX(EC_WORD_BOY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MYSELF)] =
    {
        .text = gEasyChatWord_Myself,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_OPPONENT), EC_INDEX(EC_WORD_KID)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_I_WAS)] =
    {
        .text = gEasyChatWord_IWas,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_OUR), EC_INDEX(EC_WORD_CHILDREN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TO_ME)] =
    {
        .text = gEasyChatWord_ToMe,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PARENT), EC_INDEX(EC_WORD_GIRL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MY)] =
    {
        .text = gEasyChatWord_My,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PERSON), EC_INDEX(EC_WORD_MAN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_I_AM)] =
    {
        .text = gEasyChatWord_IAm,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_PLACE), EC_INDEX(EC_WORD_MY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_I_VE)] =
    {
        .text = gEasyChatWord_Ive,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_RIVAL), EC_INDEX(EC_WORD_WHO_WAS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WHO)] =
    {
        .text = gEasyChatWord_Who,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SHE), EC_INDEX(EC_WORD_ME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SOMEONE)] =
    {
        .text = gEasyChatWord_Someone,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SHE_IS), EC_INDEX(EC_WORD_MYSELF)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WHO_WAS)] =
    {
        .text = gEasyChatWord_WhoWas,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SHE_WAS), EC_INDEX(EC_WORD_MOTHER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TO_WHOM)] =
    {
        .text = gEasyChatWord_ToWhom,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SIBLINGS), EC_INDEX(EC_WORD_UNCLE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WHOSE)] =
    {
        .text = gEasyChatWord_Whose,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SISTER), EC_INDEX(EC_WORD_PLACE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WHO_IS)] =
    {
        .text = gEasyChatWord_WhoIs,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SOME), EC_INDEX(EC_WORD_PERSON)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_IT_S)] =
    {
        .text = gEasyChatWord_Its,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SOMEONE), EC_INDEX(EC_WORD_RIVAL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LADY)] =
    {
        .text = gEasyChatWord_Lady,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SON), EC_INDEX(EC_WORD_SISTER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FRIEND)] =
    {
        .text = gEasyChatWord_Friend,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THEIR), EC_INDEX(EC_WORD_HIS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ALLY)] =
    {
        .text = gEasyChatWord_Ally,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THEY), EC_INDEX(EC_WORD_SHE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_PERSON)] =
    {
        .text = gEasyChatWord_Person,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THEY_WERE), EC_INDEX(EC_WORD_THEY_VE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DUDE)] =
    {
        .text = gEasyChatWord_Dude,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THEY_RE), EC_INDEX(EC_WORD_SOME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THEY)] =
    {
        .text = gEasyChatWord_They,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THEY_VE), EC_INDEX(EC_WORD_SHE_IS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THEY_WERE)] =
    {
        .text = gEasyChatWord_TheyWere,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TO_HER), EC_INDEX(EC_WORD_WOMAN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TO_THEM)] =
    {
        .text = gEasyChatWord_ToThem,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TO_ME), EC_INDEX(EC_WORD_THEY_RE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THEIR)] =
    {
        .text = gEasyChatWord_Their,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TO_THEM), EC_INDEX(EC_WORD_SHE_WAS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THEY_RE)] =
    {
        .text = gEasyChatWord_Theyre,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TO_US), EC_INDEX(EC_WORD_THEY_WERE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THEY_VE)] =
    {
        .text = gEasyChatWord_Theyve,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TO_WHOM), EC_INDEX(EC_WORD_AREN_T)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WE)] =
    {
        .text = gEasyChatWord_We,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_UNCLE), EC_INDEX(EC_WORD_AUNT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BEEN)] =
    {
        .text = gEasyChatWord_Been,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WE), EC_INDEX(EC_WORD_DAUGHTER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TO_US)] =
    {
        .text = gEasyChatWord_ToUs,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WE_RE), EC_INDEX(EC_WORD_DUDE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_OUR)] =
    {
        .text = gEasyChatWord_Our,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WE_VE), EC_INDEX(EC_WORD_OUR)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WE_RE)] =
    {
        .text = gEasyChatWord_WeRe,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WHO), EC_INDEX(EC_WORD_FATHER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_RIVAL)] =
    {
        .text = gEasyChatWord_Rival,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WHO_IS), EC_INDEX(EC_WORD_ALLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WE_VE)] =
    {
        .text = gEasyChatWord_Weve,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WHO_WAS), EC_INDEX(EC_WORD_BEEN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WOMAN)] =
    {
        .text = gEasyChatWord_Woman,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WHOSE), EC_INDEX(EC_WORD_WHO)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SHE)] =
    {
        .text = gEasyChatWord_She,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WOMAN), EC_INDEX(EC_WORD_WHO_IS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SHE_WAS)] =
    {
        .text = gEasyChatWord_SheWas,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_YOU), EC_INDEX(EC_WORD_WHOSE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TO_HER)] =
    {
        .text = gEasyChatWord_ToHer,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_YOU_RE), EC_INDEX(EC_WORD_WE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_HERS)] =
    {
        .text = gEasyChatWord_Hers,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_YOU_VE), EC_INDEX(EC_WORD_WE_VE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SHE_IS)] =
    {
        .text = gEasyChatWord_SheIs,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_YOUR), EC_INDEX(EC_WORD_WE_RE)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SOME)] =
    {
        .text = gEasyChatWord_Some,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_YOURS), EC_INDEX(EC_WORD_TO_ME)),
        .enabled = TRUE,
    },
};
