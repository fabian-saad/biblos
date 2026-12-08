#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <cjson/cJSON.h>
#include <time.h>
#include "parser.h"

static const Alias bookAliases[] = {

    // Extras
    {"RDM", {"rdm", "rnd", "rand", NULL}},

    // Deuterocanonical/Apocrypha
    {"TOB", {"to", NULL}},
    {"JDT", {"judi", "jdt", "iud", NULL}},
    {"ESG", {"esg", "esthergr", "greeke", NULL}},
    {"WIS", {"wi", "we", "sap", NULL}},
    {"SIR", {"si", "jesu", "ies", "ecclesiasti", NULL}},
    {"BAR", {"ba", NULL}},
    {"S3Y", {"s3", "az", NULL}},
    {"SUS", {"su", NULL}},
    {"BEL", {"be", NULL}},
    {"1MA", {"1ma", NULL}},
    {"2MA", {"2ma", NULL}},
    {"3MA", {"3ma", NULL}},
    {"4MA", {"4ma", NULL}},
    {"1ES", {"1e", NULL}},
    {"2ES", {"2e", NULL}},
    {"MAN", {"man", NULL}},
    {"PS2", {"151ps", NULL}},
    {"PSS", {"pss", "psalmofs", "psalmsofs", "sal", "sol", NULL}},

    // Old Testament
    {"GEN", {"1m", "ge", NULL}},
    {"EXO", {"2m", "ex", NULL}},
    {"LEV", {"3m", "le", NULL}},
    {"NUM", {"4m", "nu", "li", NULL}},
    {"DEU", {"5m", "de", NULL}},
    {"JOS", {"jos", "ios", NULL}},
    {"JDG", {"ri", "judg", "jdg", NULL}},
    {"RUT", {"ru", NULL}},
    {"1SA", {"1s", NULL}},
    {"2SA", {"2s", NULL}},
    {"1KI", {"1ki", "1kö", "1re", NULL}},
    {"2KI", {"2ki", "2kö", "2re", NULL}},
    {"1CH", {"1ch", "1pa", NULL}},
    {"2CH", {"2ch", "2pa", NULL}},
    {"EZR", {"esr", "ezr", "esd", NULL}},
    {"NEH", {"ne", NULL}},
    {"EST", {"est", NULL}},
    {"JOB", {"hio", "job", NULL}},
    {"PSA", {"ps", NULL}},
    {"PRO", {"sp", "pr", NULL}},
    {"ECC", {"pre", "koh", "ec", NULL}},
    {"SNG", {"hl", "hoh", "son", "sn", "ca", NULL}},
    {"ISA", {"jes", "is", NULL}},
    {"JER", {"jer", NULL}},
    {"LAM", {"kl", "la", NULL}},
    {"EZK", {"hes", "eze", "ezk", "hie", NULL}},
    {"DAN", {"da", NULL}},
    {"HOS", {"ho", "os", NULL}},
    {"JOL", {"joe", "jol", NULL}},
    {"AMO", {"am", NULL}},
    {"OBA", {"ob", "ab", NULL}},
    {"JON", {"jon", NULL}},
    {"MIC", {"mi", NULL}},
    {"NAM", {"na", NULL}},
    {"HAB", {"hab", NULL}},
    {"ZEP", {"zep", "sof", NULL}},
    {"HAG", {"hag", "ag", NULL}},
    {"ZEC", {"sa", "zec", "za", NULL}},
    {"MAL", {"mal", NULL}},

    // New Testament
    {"MAT", {"mt", "mat", NULL}},
    {"MRK", {"mk", "mr", "mar", NULL}},
    {"LUK", {"lk", "lu", NULL}},
    {"JHN", {"jn", "jh", "joh", "ioh", NULL}},
    {"ACT", {"apos", "apg", "ac", NULL}},
    {"ROM", {"rö", "ro", NULL}},
    {"1CO", {"1ko", "1co", NULL}},
    {"2CO", {"2ko", "2co", NULL}},
    {"GAL", {"ga", NULL}},
    {"EPH", {"ep", NULL}},
    {"PHP", {"phili", "php", NULL}},
    {"COL", {"co", "kol", NULL}},
    {"1TH", {"1th", NULL}},
    {"2TH", {"2th", NULL}},
    {"1TI", {"1ti", NULL}},
    {"2TI", {"2ti", NULL}},
    {"TIT", {"ti", NULL}},
    {"PHM", {"ph", NULL}},
    {"HEB", {"he", NULL}},
    {"JAS", {"ja", "ia", NULL}},
    {"1PE", {"1p", NULL}},
    {"2PE", {"2p", NULL}},
    {"1JN", {"1j", "1i", NULL}},
    {"2JN", {"2j", "2i", NULL}},
    {"3JN", {"3j", "3i", NULL}},
    {"JUD", {"juda", "jude", "jd", "iu", NULL}},
    {"REV", {"of", "apok", "apoc", "apk", "re", NULL}},
};

int randomVerse = 0;

const int bookAliasCount = sizeof(bookAliases) / sizeof(bookAliases[0]);

int parse_book(char **reference, char *book)
{
    for (int i = 0; i < bookAliasCount; i++)
    {
        for (int j = 0; bookAliases[i].aliases[j] != NULL; j++)
        {
            size_t len = strlen(bookAliases[i].aliases[j]);

            if (strncasecmp(*reference, bookAliases[i].aliases[j], len) == 0)
            {
                strcpy(book, bookAliases[i].code);

                *reference += len;

                while (**reference != '\0' && !isdigit((unsigned char)**reference))
                {
                    (*reference)++;
                }

                if (strcasecmp(book, "RDM") == 0)
                {
                    strcpy(book, bookAliases[1 + (rand() % (bookAliasCount - 1))].code);
                    randomVerse = 1;

                    while (**reference != '\0')
                    {
                        (*reference)++;
                    }
                }

                return 1;
            }
        }
    }
    return 0;
}

static const Alias translationAliases[] = {

    // French
    {"fra_ncl", {"nc", "neo", "ca", "fre", "fra", NULL}},
    {"fra_jnd", {"jn", "jo", "nel", NULL}},
    {"fra_lsg", {"lsg", "lo", "seg", NULL}},
    {"fra_ost", {"os", "sa", NULL}},

    // Spanish
    {"spa_blm", {"bl", "mu", NULL}},
    {"spa_vbl", {"vb", "ve", NULL}},
    {"spa_bes", {"be", "sen", NULL}},
    {"spa_onbv", {"on", "nu", NULL}},
    {"spa_pdt", {"pd", "pa", NULL}},
    {"spa_rvg", {"rvg", "reinag", "valerag", "reinavalerag", "go", "gó", NULL}},
    {"spa_r09", {"r0", "re", "sp", "es", NULL}},
    {"spa_v2p", {"v2", "va", NULL}},

    // Italian
    {"ita_dio", {"di", "it", NULL}},
    {"ita_riv", {"ri", NULL}},

    // Latin
    {"lat_clv", {"la", "vu", "cl", NULL}},

    // Greek
    {"grc_byz", {"by", "gr", "met", NULL}},
    {"grc_bre", {"br", "se", "lx", NULL}},

    // German
    {"deu_sch", {"sc", "ger", "de", NULL}},
    {"deu_l12", {"lu", "l1", NULL}},
    {"deu_elo", {"elo", "unr", NULL}},
    {"deu_tkw", {"ka", "wei", "tk", NULL}},
    {"deu_elbbk", {"elb", NULL}},

    // English
    {"eng_kjv", {"kjav", NULL}},
    {"eng_cpb", {"kjvc", "cp", NULL}},
    {"eng_kja", {"kj", "ki", "en", NULL}},
    {"eng_abt", {"ab", "asvb", NULL}},
    {"eng_rv5", {"rv", "re", NULL}},
    {"eng_webu", {"webu", "up", NULL}},
    {"eng_weu", {"weu", "webb", NULL}},
    {"eng_web", {"web", "wo", NULL}},
    {"eng_wyc2017", {"wy17", "wyc17", "wycliffe17", "wycliffes17", "wy2017", "wyc2017", "wycliffe2017", "wycliffes2017", NULL}},
    {"eng_wyc2018", {"wy", NULL}},
    {"eng_asv", {"as", "am", NULL}},
    {"eng_dby", {"db", "da", NULL}},
    {"eng_lsv", {"ls", "li", NULL}},
    {"eng_net", {"ne", NULL}},
    {"eng_ylt", {"yl", "yo", NULL}},
    {"eng_bbe", {"bb", "ba", NULL}},
    {"eng_fbv", {"fb", "fr", NULL}},
    {"eng_gnv", {"gn", "gen", NULL}},
    {"eng_msb", {"ms", "ma", "st", NULL}},
    {"eng_ojb", {"oj", "or", "je", "jw", "to", NULL}},
    {"eng_t4t", {"t4", "tr", NULL}},
    {"eng_ulb", {"ul", "un", NULL}},
    {"eng_wbs", {"wb", "no", "nw", NULL}},
    {"eng_wmu", {"wmu", "wmbb", "messianicb", "worldmessianicb", "meb", NULL}},
    {"eng_wmb", {"wm", "mes", "worldm", NULL}},
};

static const int translationCount = sizeof(translationAliases) / sizeof(translationAliases[0]);

int parse_translation(char **reference, char *translation)
{
    for (int i = 0; i < translationCount; i++)
    {
        for (int j = 0; translationAliases[i].aliases[j] != NULL; j++)
        {
            size_t len = strlen(translationAliases[i].aliases[j]);

            if (strncasecmp(*reference, translationAliases[i].aliases[j], len) == 0)
            {
                strcpy(translation, translationAliases[i].code);

                *reference += len;

                while (**reference != '\0' && **reference != ' ')
                {
                    (*reference)++;
                }

                while (**reference == ' ')
                {
                    (*reference)++;
                }

                return 1;
            }
        }
    }
    return 0;
}

static const Alias languageAliases[] = {

    {"eng", {"en", NULL}},
    {"deu", {"d", "ge", NULL}},
    {"lat", {"l", NULL}},
    {"grc", {"a", "gr", NULL}},
    {"fra", {"f", NULL}},
    {"spa", {"s", "es", NULL}},
    {"ita", {"i", NULL}},
};

static const int languageCount = sizeof(languageAliases) / sizeof(languageAliases[0]);

void print_translations(char **reference)
{
    int languageFound = 0;
    for (int i = 0; i < translationCount; i++)
    {
        char path[100];

        snprintf(path, sizeof(path), "./api/%s/books.json", translationAliases[i].code);

        FILE *file = fopen(path, "r");
        if (file == NULL)
        {
            fprintf(stderr, "Could not open 'books.json' for translation %s\n", translationAliases[i].code);
            exit(EXIT_FAILURE);
        }

        fseek(file, 0, SEEK_END);
        long fileSize = ftell(file);
        rewind(file);
        if (fileSize < 0)
        {
            fprintf(stderr, "Could not determine file size for translation %s\n", translationAliases[i].code);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        char *json = malloc(fileSize + 1);

        if (json == NULL)
        {
            fprintf(stderr, "Memory allocation failed for translation %s\n", translationAliases[i].code);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        size_t bytesRead = fread(json, 1, fileSize, file);
        json[bytesRead] = '\0';

        if (bytesRead != (size_t)fileSize)
        {
            fprintf(stderr, "Could not read file completely\n");
            free(json);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        fclose(file);

        cJSON *root = cJSON_Parse(json);
        free(json);
        if (root == NULL)
        {
            fprintf(stderr, "Could not parse JSON for translation %s\n", translationAliases[i].code);
            exit(EXIT_FAILURE);
        }

        cJSON *translation = cJSON_GetObjectItem(root, "translation");
        if (translation == NULL)
        {
            fprintf(stderr, "Missing 'translation' for translation %s\n", translationAliases[i].code);
            cJSON_Delete(root);
            exit(EXIT_FAILURE);
        }

        cJSON *name = cJSON_GetObjectItem(translation, "name");
        if (name == NULL)
        {
            fprintf(stderr, "Missing 'name' for translation %s\n", translationAliases[i].code);
            cJSON_Delete(root);
            exit(EXIT_FAILURE);
        }

        cJSON *shortName = cJSON_GetObjectItem(translation, "shortName");
        if (shortName == NULL)
        {
            fprintf(stderr, "Missing 'shortName' for translation %s\n", translationAliases[i].code);
            cJSON_Delete(root);
            exit(EXIT_FAILURE);
        }

        cJSON *languageEnglishName = cJSON_GetObjectItem(translation, "languageEnglishName");
        if (languageEnglishName == NULL)
        {
            fprintf(stderr, "Missing 'languageEnglishName' for translation %s\n", translationAliases[i].code);
            cJSON_Delete(root);
            exit(EXIT_FAILURE);
        }

        cJSON *language = cJSON_GetObjectItem(translation, "language");
        if (language == NULL)
        {
            fprintf(stderr, "Missing 'language' for translation %s\n", translationAliases[i].code);
            cJSON_Delete(root);
            exit(EXIT_FAILURE);
        }

        cJSON *numberOfBooks = cJSON_GetObjectItem(translation, "numberOfBooks");
        if (numberOfBooks == NULL)
        {
            fprintf(stderr, "Missing 'numberOfBooks' for translation %s\n", translationAliases[i].code);
            cJSON_Delete(root);
            exit(EXIT_FAILURE);
        }

        int apocryphalBooks = 1;

        cJSON *numberOfApocryphalBooks = cJSON_GetObjectItem(translation, "numberOfApocryphalBooks");
        if (numberOfApocryphalBooks == NULL)
        {
            apocryphalBooks = 0;
        }

        if (*reference != NULL)
        {
            for (int i = 0; i < languageCount; i++)
            {
                for (int j = 0; languageAliases[i].aliases[j] != NULL; j++)
                {
                    size_t len = strlen(languageAliases[i].aliases[j]);

                    if (strncasecmp(*reference, languageAliases[i].aliases[j], len) == 0 && strcasecmp(languageAliases[i].code, language->valuestring) == 0)
                    {
                        printf("%s (%s), %s, %d ", name->valuestring, shortName->valuestring, languageEnglishName->valuestring, numberOfBooks->valueint);
                        languageFound = 1;
                        if (apocryphalBooks)
                        {
                            printf("+ %d ", numberOfApocryphalBooks->valueint);
                        }
                        printf("books\n");
                    }
                }
            }
        }
        else
        {

            printf("%s (%s), %s, %d ", name->valuestring, shortName->valuestring, languageEnglishName->valuestring, numberOfBooks->valueint);
            languageFound = 1;
            if (apocryphalBooks)
            {
                printf("+ %d ", numberOfApocryphalBooks->valueint);
            }
            printf("books\n");
        }

        cJSON_Delete(root);
    }
    if (!languageFound)
    {
        printf("\nNo translations for language '%s' found. Try another language.\n\n", *reference);
    }
}

void print_books(char **reference)
{
    for (int i = 0; i < translationCount; i++)
    {
        for (int j = 0; translationAliases[i].aliases[j] != NULL; j++)
        {
            size_t len = strlen(translationAliases[i].aliases[j]);

            if (strncasecmp(*reference, translationAliases[i].aliases[j], len) == 0)
            {
                char path[100];

                snprintf(path, sizeof(path), "./api/%s/books.json", translationAliases[i].code);

                FILE *file = fopen(path, "r");
                if (file == NULL)
                {
                    fprintf(stderr, "Could not open 'books.json' for translation %s\n", translationAliases[i].code);
                    exit(EXIT_FAILURE);
                }

                fseek(file, 0, SEEK_END);
                long fileSize = ftell(file);
                rewind(file);
                if (fileSize < 0)
                {
                    fprintf(stderr, "Could not determine file size for translation %s\n", translationAliases[i].code);
                    fclose(file);
                    exit(EXIT_FAILURE);
                }

                char *json = malloc(fileSize + 1);

                if (json == NULL)
                {
                    fprintf(stderr, "Memory allocation failed for translation %s\n", translationAliases[i].code);
                    fclose(file);
                    exit(EXIT_FAILURE);
                }

                size_t bytesRead = fread(json, 1, fileSize, file);
                json[bytesRead] = '\0';

                if (bytesRead != (size_t)fileSize)
                {
                    fprintf(stderr, "Could not read file completely\n");
                    free(json);
                    fclose(file);
                    exit(EXIT_FAILURE);
                }

                fclose(file);

                cJSON *root = cJSON_Parse(json);
                free(json);
                if (root == NULL)
                {
                    fprintf(stderr, "Could not parse JSON for translation %s\n", translationAliases[i].code);
                    exit(EXIT_FAILURE);
                }

                cJSON *translation = cJSON_GetObjectItem(root, "translation");
                if (translation == NULL)
                {
                    fprintf(stderr, "Missing 'translation' for translation %s\n", translationAliases[i].code);
                    cJSON_Delete(root);
                    exit(EXIT_FAILURE);
                }

                cJSON *name = cJSON_GetObjectItem(translation, "name");
                if (name == NULL)
                {
                    fprintf(stderr, "Missing 'name' for translation %s\n", translationAliases[i].code);
                    cJSON_Delete(root);
                    exit(EXIT_FAILURE);
                }

                cJSON *shortName = cJSON_GetObjectItem(translation, "shortName");
                if (shortName == NULL)
                {
                    fprintf(stderr, "Missing 'shortName' for translation %s\n", translationAliases[i].code);
                    cJSON_Delete(root);
                    exit(EXIT_FAILURE);
                }

                cJSON *books = cJSON_GetObjectItem(root, "books");
                if (books == NULL)
                {
                    fprintf(stderr, "Missing 'book' for translation %s\n", translationAliases[i].code);
                    cJSON_Delete(root);
                    exit(EXIT_FAILURE);
                }

                printf("%s (%s):\n", name->valuestring, shortName->valuestring);

                cJSON *bookObject;
                cJSON_ArrayForEach(bookObject, books)
                {
                    if (cJSON_IsObject(bookObject))
                    {
                        cJSON *id = cJSON_GetObjectItem(bookObject, "id");
                        if (id == NULL)
                        {
                            continue;
                        }

                        cJSON *bookName = cJSON_GetObjectItem(bookObject, "name");
                        if (bookName == NULL)
                        {
                            fprintf(stderr, "Missing book 'name' for translation %s\n", translationAliases[i].code);
                            cJSON_Delete(root);
                            exit(EXIT_FAILURE);
                        }

                        printf("- %s (%s)\n", bookName->valuestring, id->valuestring);
                    }
                }
            }
        }
    }
}