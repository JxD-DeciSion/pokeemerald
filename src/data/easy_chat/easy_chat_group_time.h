const u8 gEasyChatWord_Fall[] = _("FALL");
const u8 gEasyChatWord_Morning[] = _("MORNING");
const u8 gEasyChatWord_Tomorrow[] = _("TOMORROW");
const u8 gEasyChatWord_Last[] = _("LAST");
const u8 gEasyChatWord_Day[] = _("DAY");
const u8 gEasyChatWord_Sometime[] = _("SOMETIME");
const u8 gEasyChatWord_Always[] = _("ALWAYS");
const u8 gEasyChatWord_Current[] = _("CURRENT");
const u8 gEasyChatWord_Forever[] = _("FOREVER");
const u8 gEasyChatWord_Days[] = _("DAYS");
const u8 gEasyChatWord_End[] = _("END");
const u8 gEasyChatWord_Tuesday[] = _("TUESDAY");
const u8 gEasyChatWord_Yesterday[] = _("YESTERDAY");
const u8 gEasyChatWord_Today[] = _("TODAY");
const u8 gEasyChatWord_Friday[] = _("FRIDAY");
const u8 gEasyChatWord_Monday[] = _("MONDAY");
const u8 gEasyChatWord_Later[] = _("LATER");
const u8 gEasyChatWord_Earlier[] = _("EARLIER");
const u8 gEasyChatWord_Another[] = _("ANOTHER");
const u8 gEasyChatWord_Time[] = _("TIME");
const u8 gEasyChatWord_Finish[] = _("FINISH");
const u8 gEasyChatWord_Wednesday[] = _("WEDNESDAY");
const u8 gEasyChatWord_Soon[] = _("SOON");
const u8 gEasyChatWord_Start[] = _("START");
const u8 gEasyChatWord_Month[] = _("MONTH");
const u8 gEasyChatWord_Stop[] = _("STOP");
const u8 gEasyChatWord_Now[] = _("NOW");
const u8 gEasyChatWord_Final[] = _("FINAL");
const u8 gEasyChatWord_Next[] = _("NEXT");
const u8 gEasyChatWord_Age[] = _("AGE");
const u8 gEasyChatWord_Saturday[] = _("SATURDAY");
const u8 gEasyChatWord_Summer[] = _("SUMMER");
const u8 gEasyChatWord_Sunday[] = _("SUNDAY");
const u8 gEasyChatWord_Beginning[] = _("BEGINNING");
const u8 gEasyChatWord_Spring[] = _("SPRING");
const u8 gEasyChatWord_Daytime[] = _("DAYTIME");
const u8 gEasyChatWord_Winter[] = _("WINTER");
const u8 gEasyChatWord_Daily[] = _("DAILY");
const u8 gEasyChatWord_Olden[] = _("OLDEN");
const u8 gEasyChatWord_Almost[] = _("ALMOST");
const u8 gEasyChatWord_Nearly[] = _("NEARLY");
const u8 gEasyChatWord_Thursday[] = _("THURSDAY");
const u8 gEasyChatWord_Nighttime[] = _("NIGHTTIME");
const u8 gEasyChatWord_Night[] = _("NIGHT");
const u8 gEasyChatWord_Week[] = _("WEEK");

const struct EasyChatWordInfo gEasyChatGroup_Time[] = {
    [EC_INDEX(EC_WORD_FALL)] =
    {
        .text = gEasyChatWord_Fall,
        .alphabeticalOrder = EC_INDEX(EC_WORD_AGE),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MORNING)] =
    {
        .text = gEasyChatWord_Morning,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ALMOST), EC_INDEX(EC_WORD_ANOTHER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TOMORROW)] =
    {
        .text = gEasyChatWord_Tomorrow,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ALWAYS), EC_INDEX(EC_WORD_BEGINNING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LAST)] =
    {
        .text = gEasyChatWord_Last,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_ANOTHER), EC_INDEX(EC_WORD_SOON)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DAY)] =
    {
        .text = gEasyChatWord_Day,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_BEGINNING), EC_INDEX(EC_WORD_NEARLY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SOMETIME)] =
    {
        .text = gEasyChatWord_Sometime,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_CURRENT), EC_INDEX(EC_WORD_NIGHTTIME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ALWAYS)] =
    {
        .text = gEasyChatWord_Always,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DAILY), EC_INDEX(EC_WORD_OLDEN)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_CURRENT)] =
    {
        .text = gEasyChatWord_Current,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DAY), EC_INDEX(EC_WORD_TUESDAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FOREVER)] =
    {
        .text = gEasyChatWord_Forever,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DAYS), EC_INDEX(EC_WORD_THURSDAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DAYS)] =
    {
        .text = gEasyChatWord_Days,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_DAYTIME), EC_INDEX(EC_WORD_END)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_END)] =
    {
        .text = gEasyChatWord_End,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_EARLIER), EC_INDEX(EC_WORD_FOREVER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TUESDAY)] =
    {
        .text = gEasyChatWord_Tuesday,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_END), EC_INDEX(EC_WORD_ALMOST)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_YESTERDAY)] =
    {
        .text = gEasyChatWord_Yesterday,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FALL), EC_INDEX(EC_WORD_FRIDAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TODAY)] =
    {
        .text = gEasyChatWord_Today,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FINAL), EC_INDEX(EC_WORD_EARLIER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FRIDAY)] =
    {
        .text = gEasyChatWord_Friday,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FINISH), EC_INDEX(EC_WORD_SPRING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MONDAY)] =
    {
        .text = gEasyChatWord_Monday,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FOREVER), EC_INDEX(EC_WORD_YESTERDAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_LATER)] =
    {
        .text = gEasyChatWord_Later,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_FRIDAY), EC_INDEX(EC_WORD_FALL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_EARLIER)] =
    {
        .text = gEasyChatWord_Earlier,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LAST), EC_INDEX(EC_WORD_TODAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ANOTHER)] =
    {
        .text = gEasyChatWord_Another,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_LATER), EC_INDEX(EC_WORD_ALWAYS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_TIME)] =
    {
        .text = gEasyChatWord_Time,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MONDAY), EC_INDEX(EC_WORD_SOMETIME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FINISH)] =
    {
        .text = gEasyChatWord_Finish,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MONTH), EC_INDEX(EC_WORD_NOW)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WEDNESDAY)] =
    {
        .text = gEasyChatWord_Wednesday,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_MORNING), EC_INDEX(EC_WORD_LAST)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SOON)] =
    {
        .text = gEasyChatWord_Soon,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NEARLY), EC_INDEX(EC_WORD_FINAL)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_START)] =
    {
        .text = gEasyChatWord_Start,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NEXT), EC_INDEX(EC_WORD_WEDNESDAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_MONTH)] =
    {
        .text = gEasyChatWord_Month,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NIGHT), EC_INDEX(EC_WORD_CURRENT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_STOP)] =
    {
        .text = gEasyChatWord_Stop,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NIGHTTIME), EC_INDEX(EC_WORD_MONTH)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NOW)] =
    {
        .text = gEasyChatWord_Now,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_NOW), EC_INDEX(EC_WORD_MONDAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_FINAL)] =
    {
        .text = gEasyChatWord_Final,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_OLDEN), EC_INDEX(EC_WORD_MORNING)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NEXT)] =
    {
        .text = gEasyChatWord_Next,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SATURDAY), EC_INDEX(EC_WORD_NEXT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_AGE)] =
    {
        .text = gEasyChatWord_Age,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SOMETIME), EC_INDEX(EC_WORD_NIGHT)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SATURDAY)] =
    {
        .text = gEasyChatWord_Saturday,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SOON), EC_INDEX(EC_WORD_SATURDAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SUMMER)] =
    {
        .text = gEasyChatWord_Summer,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SPRING), EC_INDEX(EC_WORD_FINISH)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SUNDAY)] =
    {
        .text = gEasyChatWord_Sunday,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_START), EC_INDEX(EC_WORD_SUMMER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_BEGINNING)] =
    {
        .text = gEasyChatWord_Beginning,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_STOP), EC_INDEX(EC_WORD_SUNDAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_SPRING)] =
    {
        .text = gEasyChatWord_Spring,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SUMMER), EC_INDEX(EC_WORD_LATER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DAYTIME)] =
    {
        .text = gEasyChatWord_Daytime,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_SUNDAY), EC_INDEX(EC_WORD_START)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WINTER)] =
    {
        .text = gEasyChatWord_Winter,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_THURSDAY), EC_INDEX(EC_WORD_STOP)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_DAILY)] =
    {
        .text = gEasyChatWord_Daily,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TIME), EC_INDEX(EC_WORD_DAY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_OLDEN)] =
    {
        .text = gEasyChatWord_Olden,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TODAY), EC_INDEX(EC_WORD_DAYS)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_ALMOST)] =
    {
        .text = gEasyChatWord_Almost,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TOMORROW), EC_INDEX(EC_WORD_DAYTIME)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NEARLY)] =
    {
        .text = gEasyChatWord_Nearly,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_TUESDAY), EC_INDEX(EC_WORD_DAILY)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_THURSDAY)] =
    {
        .text = gEasyChatWord_Thursday,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WEDNESDAY), EC_INDEX(EC_WORD_TOMORROW)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NIGHTTIME)] =
    {
        .text = gEasyChatWord_Nighttime,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WEEK), EC_INDEX(EC_WORD_WINTER)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_NIGHT)] =
    {
        .text = gEasyChatWord_Night,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_WINTER), EC_INDEX(EC_WORD_WEEK)),
        .enabled = TRUE,
    },
    [EC_INDEX(EC_WORD_WEEK)] =
    {
        .text = gEasyChatWord_Week,
        .alphabeticalOrder = BY_LANGUAGE(EC_INDEX(EC_WORD_YESTERDAY), EC_INDEX(EC_WORD_TIME)),
        .enabled = TRUE,
    },
};
