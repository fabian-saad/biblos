#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <strings.h>
#include <cjson/cJSON.h>
#include <time.h>
#include "parser.h"

static void print_usage(FILE *stream, const char *program)
{
    fprintf(stream,
            "Usage: %s [-e] [-r] [-t translation]... [-v] passage...\n"
            "       %s -b translation\n"
            "       %s -T[language]\n"
            "       %s -h\n",
            program, program, program, program);

    fprintf(stream, "Default translation: King James Version + Apocrypha (KJVA), English\n\n");

    fprintf(stream,
            "Options:\n"
            "  -b translation     List all books of a translation\n"
            "  -h                 Print usage\n"
            "  -e                 Print extended reference\n"
            "  -r                 No reference at the end\n"
            "  -t translation     Select translation (can be repeated)\n"
            "  -T[language]       List all available translations (optionally filtered by language)\n"
            "  -v                 No verse reference in text\n");
}

int main(int argc, char *argv[])
{

    char translations[100][20];
    int translationCount = 0;

    char *reference = NULL;

    char path[50];

    char book[4];
    int chapter = 1;
    int verse = 1;

    FILE *file = NULL;

    int noReference = 0;
    int noRefInText = 0;
    int longerRef = 0;

    srand((unsigned)time(NULL));

    int opt;
    while ((opt = getopt(argc, argv, "t:hrveT::b:")) != -1)
    {
        switch (opt)
        {
        case 't':
            if (optarg == NULL || optarg[0] == '-')
            {
                fprintf(stderr, "Invalid argument for -t\n");
                return EXIT_FAILURE;
            }

            if (translationCount >= 100)
            {
                fprintf(stderr, "Too many translations\n");
                return EXIT_FAILURE;
            }

            char *translationRef = optarg;
            if (!parse_translation(&translationRef, translations[translationCount++]))
            {
                fprintf(stderr, "Unknown translation: %s\n", optarg);
                return EXIT_FAILURE;
            }

            break;
        case 'T':
            char *languageRef = optarg;
            print_translations(&languageRef);
            return EXIT_SUCCESS;
        case 'b':
            char *booksRef = optarg;
            print_books(&booksRef);
            return EXIT_SUCCESS;
        case 'h':
            print_usage(stdout, argv[0]);
            return EXIT_SUCCESS;
        case 'r':
            noReference = 1;
            break;
        case 'v':
            noRefInText = 1;
            break;
        case 'e':
            longerRef = 1;
            break;
        default:
            print_usage(stderr, argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (!translationCount)
    {
        strcpy(translations[0], "eng_kja");
        translationCount = 1;
    }

    if (optind >= argc)
    {
        fprintf(stderr, "Missing bible passage\n");
        print_usage(stderr, argv[0]);
        return EXIT_FAILURE;
    }

    int passagesStart = optind;

    for (int t = 0; t < translationCount; t++)
    {

        char booksPath[100];

        snprintf(booksPath, sizeof(booksPath), "./api/%s/books.json", translations[t]);

        FILE *booksFile = fopen(booksPath, "r");
        if (booksFile == NULL)
        {
            fprintf(stderr, "Could not open 'books.json' for translation %s\n", translations[t]);
            return EXIT_FAILURE;
        }

        fseek(booksFile, 0, SEEK_END);
        long booksFileSize = ftell(booksFile);
        rewind(booksFile);
        if (booksFileSize < 0)
        {
            fprintf(stderr, "Could not determine file size for translation %s\n", translations[t]);
            fclose(booksFile);
            return EXIT_FAILURE;
        }

        char *booksJson = malloc(booksFileSize + 1);

        if (booksJson == NULL)
        {
            fprintf(stderr, "Memory allocation failed for translation %s\n", translations[t]);
            fclose(booksFile);
            return EXIT_FAILURE;
        }

        size_t booksBytesRead = fread(booksJson, 1, booksFileSize, booksFile);
        booksJson[booksBytesRead] = '\0';

        if (booksBytesRead != (size_t)booksFileSize)
        {
            fprintf(stderr, "Could not read books file completely\n");
            free(booksJson);
            fclose(booksFile);
            return EXIT_FAILURE;
        }

        fclose(booksFile);

        cJSON *booksRoot = cJSON_Parse(booksJson);
        free(booksJson);
        if (booksRoot == NULL)
        {
            fprintf(stderr, "Could not parse JSON for translation %s\n", translations[t]);
            return EXIT_FAILURE;
        }

        cJSON *booksTranslationObject = cJSON_GetObjectItem(booksRoot, "translation");
        if (booksTranslationObject == NULL)
        {
            fprintf(stderr, "Missing 'translation' for translation %s\n", translations[t]);
            cJSON_Delete(booksRoot);
            return EXIT_FAILURE;
        }

        cJSON *booksTranslationName = cJSON_GetObjectItem(booksTranslationObject, "name");
        if (booksTranslationName == NULL)
        {
            fprintf(stderr, "Missing translation 'name' for translation %s\n", translations[t]);
            cJSON_Delete(booksRoot);
            return EXIT_FAILURE;
        }

        cJSON *allBooks = cJSON_GetObjectItem(booksRoot, "books");
        if (allBooks == NULL)
        {
            fprintf(stderr, "Missing 'books' for translation %s\n", booksTranslationName->valuestring);
            cJSON_Delete(booksRoot);
            return EXIT_FAILURE;
        }

        optind = passagesStart;

        char prevBook[4] = "";
        while (optind < argc)
        {

            reference = argv[optind++];

            int hasBook = parse_book(&reference, book);

            if (randomVerse)
            {
                snprintf(path, sizeof(path), "./api/%s/%s", translations[t], book);
                while (access(path, F_OK) != 0)
                {
                    char *randomRef = "RDM";
                    parse_book(&randomRef, book);
                    snprintf(path, sizeof(path), "./api/%s/%s", translations[t], book);
                }
            }
            else if (hasBook)
            {
                strcpy(prevBook, book);
            }
            else
            {
                if (prevBook[0] == '\0')
                {
                    fprintf(stderr, "\nUnknown or missing book: %s\n", reference);
                    continue;
                }
                strcpy(book, prevBook);
            }

            int minChapter = 0;
            int maxChapter = 0;

            cJSON *allBooksObject;
            cJSON_ArrayForEach(allBooksObject, allBooks)
            {
                cJSON *bookId = cJSON_GetObjectItem(allBooksObject, "id");

                if (cJSON_IsString(bookId) && strcasecmp(bookId->valuestring, book) == 0)
                {

                    cJSON *firstChapterNumber = cJSON_GetObjectItem(allBooksObject, "firstChapterNumber");
                    if (firstChapterNumber == NULL || !cJSON_IsNumber(firstChapterNumber))
                    {
                        fprintf(stderr, "Missing 'firstChapterNumber'\n");
                        cJSON_Delete(booksRoot);
                        return EXIT_FAILURE;
                    }

                    cJSON *numberOfChapters = cJSON_GetObjectItem(allBooksObject, "numberOfChapters");
                    if (numberOfChapters == NULL || !cJSON_IsNumber(numberOfChapters))
                    {
                        fprintf(stderr, "Missing 'numberOfChapters'\n");
                        cJSON_Delete(booksRoot);
                        return EXIT_FAILURE;
                    }

                    minChapter = firstChapterNumber->valueint;
                    maxChapter = firstChapterNumber->valueint + numberOfChapters->valueint - 1;
                    break;
                }
            }

            if (minChapter == 0)
            {
                fprintf(stderr, "\nUnknown book for translation '%s': %s. Try another translation.\n", booksTranslationName->valuestring, book);
                continue;
            }

            int i = 0;
            char strChapter[10];
            while (*reference != ':' && *reference != '\0' && i < (int)sizeof(strChapter) - 1)
            {
                strChapter[i++] = *reference++;
            }
            strChapter[i] = '\0';
            chapter = atoi(strChapter);

            if (strcmp(book, "PSA") == 0 && chapter == 151)
            {
                strcpy(book, "PS2");
                chapter = 1;
            }

            if (strcmp(book, "ESG") != 0)
            {
                if (chapter < minChapter)
                {
                    chapter = minChapter;
                }
                else if (chapter > maxChapter)
                {
                    chapter = maxChapter;
                }
            }

            if (randomVerse) {
                chapter = minChapter + (rand() % (maxChapter - minChapter + 1));
            }

            snprintf(path, sizeof(path), "./api/%s/%s/%d.json", translations[t], book, chapter);

            file = fopen(path, "r");
            if (file == NULL)
            {
                if (strcmp(book, "PS2") == 0)
                {
                    fprintf(stderr, "\nUnknown book for translation '%s': %s. Try another translation.\n", booksTranslationName->valuestring, book);
                }
                else if (strcmp(book, "ESG") == 0)
                {
                    fprintf(stderr, "\nUnknown chapter: %d. 'Additions to Esther (ESG)' needs the exact chapter number.\n", chapter);
                }
                else
                {
                    fprintf(stderr, "\nUnknown or missing book: %s\n", reference);
                }
                continue;
            }

            fseek(file, 0, SEEK_END);
            long fileSize = ftell(file);
            rewind(file);

            if (fileSize < 0)
            {
                fprintf(stderr, "Could not determine file size\n");
                fclose(file);
                return EXIT_FAILURE;
            }

            char *json = malloc(fileSize + 1);
            if (json == NULL)
            {
                fprintf(stderr, "Memory allocation failed\n");
                fclose(file);
                return EXIT_FAILURE;
            }

            size_t bytesRead = fread(json, 1, fileSize, file);
            json[bytesRead] = '\0';

            if (bytesRead != (size_t)fileSize)
            {
                fprintf(stderr, "Could not read file completely\n");
                free(json);
                fclose(file);
                return EXIT_FAILURE;
            }

            fclose(file);

            cJSON *root = cJSON_Parse(json);
            free(json);
            if (root == NULL)
            {
                fprintf(stderr, "Could not parse JSON\n");
                return EXIT_FAILURE;
            }

            cJSON *numberOfVerses = cJSON_GetObjectItem(root, "numberOfVerses");
            if (numberOfVerses == NULL)
            {
                fprintf(stderr, "Missing 'numberOfVerses'\n");
                cJSON_Delete(root);
                return EXIT_FAILURE;
            }

            cJSON *chapterObject = cJSON_GetObjectItem(root, "chapter");
            if (chapterObject == NULL)
            {
                fprintf(stderr, "Missing 'chapter'\n");
                cJSON_Delete(root);
                return EXIT_FAILURE;
            }

            cJSON *content = cJSON_GetObjectItem(chapterObject, "content");
            if (content == NULL)
            {
                fprintf(stderr, "Missing 'content'\n");
                cJSON_Delete(root);
                return EXIT_FAILURE;
            }

            cJSON *bookObject = cJSON_GetObjectItem(root, "book");
            if (bookObject == NULL)
            {
                fprintf(stderr, "Missing 'book'\n");
                cJSON_Delete(root);
                return EXIT_FAILURE;
            }

            cJSON *bookName = cJSON_GetObjectItem(bookObject, "name");
            if (bookName == NULL)
            {
                fprintf(stderr, "Missing book 'name'\n");
                cJSON_Delete(root);
                return EXIT_FAILURE;
            }

            cJSON *translationObject = cJSON_GetObjectItem(root, "translation");
            if (translationObject == NULL)
            {
                fprintf(stderr, "Missing 'translation'\n");
                cJSON_Delete(root);
                return EXIT_FAILURE;
            }

            cJSON *translationShortName = cJSON_GetObjectItem(translationObject, "shortName");
            if (translationShortName == NULL)
            {
                fprintf(stderr, "Missing translation 'shortName'\n");
                cJSON_Delete(root);
                return EXIT_FAILURE;
            }

            cJSON *translationLongName = cJSON_GetObjectItem(translationObject, "name");
            if (translationLongName == NULL)
            {
                fprintf(stderr, "Missing translation 'name'\n");
                cJSON_Delete(root);
                return EXIT_FAILURE;
            }

            cJSON *languageName = cJSON_GetObjectItem(translationObject, "languageName");
            if (languageName == NULL)
            {
                fprintf(stderr, "Missing translation 'languageName'\n");
                cJSON_Delete(root);
                return EXIT_FAILURE;
            }

            int minVerse = 0;
            cJSON *minVerseObject;
            cJSON_ArrayForEach(minVerseObject, content)
            {
                cJSON *number = cJSON_GetObjectItem(minVerseObject, "number");
                if (cJSON_IsNumber(number))
                {
                    minVerse = number->valueint;
                    break;
                }
            }
            int maxVerse = minVerse + numberOfVerses->valueint - 1;

            int firstIteration = 1;
            while (*reference == ',' || firstIteration)
            {

                int toVerse;
                if (randomVerse) {
                    verse = minVerse + (rand() % (maxVerse - minVerse + 1));
                    toVerse = verse;
                    randomVerse = 0;
                }
                else if (*reference == '\0')
                {
                    verse = 1;
                    toVerse = maxVerse;
                }
                else if (*reference == ':' || *reference == ',')
                {
                    reference++;
                    i = 0;
                    char strVerse[10];
                    while (*reference != '-' && *reference != '\0' && *reference != ',' && i < (int)sizeof(strVerse) - 1)
                    {
                        strVerse[i++] = *reference++;
                    }
                    strVerse[i] = '\0';
                    verse = atoi(strVerse);
                    if (verse == 0)
                    {
                        verse = 1;
                    }

                    toVerse = verse;
                    if (*reference == '-')
                    {

                        reference++;

                        i = 0;
                        char strToVerse[10];
                        while (*reference != '\0' && *reference != ',' && i < (int)sizeof(strToVerse) - 1)
                        {
                            strToVerse[i++] = *reference++;
                        }
                        strToVerse[i] = '\0';
                        toVerse = atoi(strToVerse);
                        if (strToVerse[0] == '\0')
                        {
                            toVerse = maxVerse;
                        }
                    }

                    if (toVerse > maxVerse)
                    {
                        toVerse = maxVerse;
                    }
                }
                else
                {
                    fprintf(stderr, "Invalid passage format\n");
                    return EXIT_FAILURE;
                }

                if (verse > maxVerse)
                {
                    verse = maxVerse;
                }
                else if (verse < minVerse)
                {
                    verse = minVerse;
                }
                if (toVerse < verse)
                {
                    toVerse = verse;
                }

                printf("\n");

                for (int i = verse; i <= toVerse; i++)
                {
                    cJSON *verseObject;
                    cJSON_ArrayForEach(verseObject, content)
                    {

                        cJSON *number = cJSON_GetObjectItem(verseObject, "number");

                        if (!cJSON_IsNumber(number))
                        {
                            continue;
                        }

                        if (number->valueint == i)
                        {

                            cJSON *verseContent = cJSON_GetObjectItem(verseObject, "content");
                            if (verseContent == NULL)
                            {
                                fprintf(stderr, "Missing verse content\n");
                                cJSON_Delete(root);
                                return EXIT_FAILURE;
                            }

                            cJSON *verseText = NULL;
                            cJSON *contentObject = NULL;
                            int alreadyDone = 0;

                            cJSON_ArrayForEach(contentObject, verseContent)
                            {
                                verseText = NULL;

                                if (cJSON_IsString(contentObject))
                                {
                                    verseText = contentObject;
                                }

                                if (cJSON_IsObject(contentObject))
                                {
                                    cJSON *text = cJSON_GetObjectItem(contentObject, "text");

                                    if (cJSON_IsString(text))
                                    {
                                        verseText = text;
                                    }
                                }

                                if (verseText != NULL)
                                {
                                    if (!noRefInText && !alreadyDone)
                                    {
                                        printf("%d ", i);
                                        alreadyDone = 1;
                                    }

                                    printf("%s ", verseText->valuestring);
                                }
                            }
                        }
                    }
                }

                if (!noReference)
                {
                    printf("(%s", bookName->valuestring);
                    if (strcmp(book, "PS2") != 0)
                    {
                        printf(" %d", chapter);
                    }
                    if ((verse != 1 || toVerse != maxVerse) || longerRef)
                    {
                        printf(":%d", verse);
                        if (verse != toVerse)
                        {
                            printf("-%d", toVerse);
                        }
                    }
                    if (longerRef)
                    {
                        printf(", %s, %s)", translationLongName->valuestring, languageName->valuestring);
                    }
                    else
                    {
                        printf(", %s)", translationShortName->valuestring);
                    }
                }
                printf("\n");

                firstIteration = 0;
            }
            cJSON_Delete(root);
        }
        cJSON_Delete(booksRoot);
        if (t != translationCount - 1)
        {
            printf("\n---\n");
        }
        else
        {
            printf("\n");
        }
    }
}