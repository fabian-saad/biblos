# Biblos

Biblos is a Bible reader for the terminal written in C. It allows you to search for Bible passages, compare different translations, and customize the displayed references.

## Features

* Search for Bible passages by book, chapter, and verse reference
* Support for deuterocanonical and other apocryphal books
* Support for multiple Bible translations in multiple languages
* Multiple translations can be selected at once
* Multiple book aliases for easier usage
* Verse ranges and multiple passage selections
* Option to display extended references
* Option to hide the final reference
* Option to hide verse numbers in the text
* Show all available translations
* Show all books of a translation
* Display a random verse

## Usage

```text
Usage: ./biblos [-e] [-r] [-t translation]... [-v] passage...
       ./biblos -b translation
       ./biblos -T[language]
       ./biblos -h
```

The default translation is **King James Version + Apocrypha (KJVA)**.

### Options

| Option           | Description                                                          |
| ---------------- | -------------------------------------------------------------------- |
| `-b translation` | Display all books of a translation                                   |
| `-h`             | Display the help message                                             |
| `-e`             | Display the extended reference                                       |
| `-r`             | Do not display the reference at the end                              |
| `-t translation` | Select a translation (can be repeated multiple times)                |
| `-T[language]`   | Display all available translations (optionally filtered by language) |
| `-v`             | Do not display verse numbers in the text                             |

### Supported Translations

<details>
<summary>View all translations</summary>

```text
$ ./biblos -T
Sainte Bible néo-Crampon Libre (NCL), French, 66 + 7 books
Bible J.N. Darby (JND), French, 66 books
Louis Segond 1910 (LSG), French, 66 books
La Sainte Bible (OST), French, 66 books
Santa Biblia libre para el mundo (BLM), Spanish, 66 + 15 books
Versión Biblia Libre (VBL), Spanish, 66 books
La Biblia en Español Sencillo (BES), Spanish, 66 books
Biblica® Open Nueva Biblia Viva 2008 (ONBV), Spanish, 66 books
Palabra de Dios para ti (PDT), Spanish, 66 books
Santa Biblia Reina Valera Gómez (RVG), Spanish, 66 books
Santa Biblia — Reina Valera 1909 (R09), Spanish, 66 books
Santa Biblia Valera 1602 Purificada (V2P), Spanish, 66 books
Diodati Bibbia 1885 (DIO), Italian, 66 books
Riveduta Bibbia 1927 (RIV), Italian, 66 books
Bibbia Vulgata Clementina na 1598 (CLV), Latin, 66 + 7 books
Η Καινή Διαθήκη (BYZ), Ancient Greek, 27 books
μετάφραση των εβδομήκοντα (BRE), Ancient Greek, 36 + 16 books
Die Schlachter-Bibel 1951 (SCH), German, 66 books
Lutherbibel 1912 (L12), German, 66 books
Darby Unrevidierte Elberfelder (ELO), German, 66 books
Textbibel von Kautzsch und Weizsäcker (TKW), German, 66 books
Elberfelder Übersetzung (Version von bibelkommentare.de) (ELBBK), German, 66 books
King James (Authorized) Version (KJAV), English, 66 books
KJV Cambridge Paragraph Bible (KJVCP), English, 66 + 14 books
King James Version + Apocrypha (KJVA), English, 66 + 14 books
American Standard Version Byzantine Text (ASVBT), English, 66 + 18 books
Revised Version with Apocrypha (1895) (RVA), English, 66 + 14 books
World English Bible Updated (WEBU), English, 66 + 15 books
World English Bible British Edition with Deuterocanon (WEBBE), English, 66 + 15 books
World English Bible Classic (WEBC), English, 66 + 15 books
Wycliffe's Bible with Modern Spelling (WBMS), English, 66 + 14 books
Wycliffe's Bible with Modern Spelling (Enhanced) (WBMSE), English, 66 + 14 books
American Standard Version (1901) (ASV), English, 66 books
Darby Translation (DBY), English, 66 books
Literal Standard Version (LSV), English, 66 books
NET Bible (NETB), English, 66 books
Young's Literal Translation (YLT), English, 66 books
Bible in Basic English (BBE), English, 66 books
Free Bible Version (FBV), English, 66 books
Geneva Bible 1599 (GNV), English, 66 books
Majority Standard Bible (MSB), English, 66 books
The Orthodox Jewish Bible (TOJB), English, 66 books
Translation for Translators (T4T), English, 66 books
Unlocked Literal Bible (ULB), English, 66 books
Noah Webster Bible (NWB), English, 66 books
World Messianic Bible British Edition (WMBBE), English, 66 books
World Messianic Bible (WMB), English, 66 books
```
</details>

## Examples

A single verse:

```bash
./biblos isa7:14
```
The first verse:

```bash
./biblos genesis1:
```

Multiple verses in a chapter:

```bash
./biblos joh3:16,18,21
```

Range of verses:

```bash
./biblos jhn1:14-17
```

All verses to the end or from the start of the chapter:

```bash
./biblos dan7:20-
./biblos daniel8:-14
```

A whole chapter:

```bash
./biblos psa51
```

Multiple passages:

```bash
./biblos rom8:28,31,38-39 ps23 ephesians4:32
```

Multiple passages, same book:

```bash
./biblos revel21:5 22:3-5
```

Random bible verse:

```bash
./biblos random
```

Use other translations:

```bash
./biblos -t kjv luke16:10
```
Passages using multiple translations:

```bash
./biblos -t luth -t sch -t kjv eph4:32 matt6:33
```

Hide the final reference and the verse number in the text:

```bash
./biblos -r -v james1:19
```

Display an extended final reference:

```bash
./biblos -e matthew1
```

## Prerequisites

Install the required dependencies:

```bash
sudo apt update
sudo apt install gcc make libcjson-dev
```

## Building

Build the binary:

```bash
make
```

To remove the compiled files:

```bash
make clean
```

## Data Sources

The Bible texts included with Biblos are provided by the [Free Use Bible API](https://bible.helloao.org/) by AO Lab.

The Free Use Bible API provides Bible translations in JSON format. The API itself is licensed under the MIT License. Individual Bible translations may have their own licensing terms, which are specified by the respective translation providers.

Biblos does not claim ownership of the Bible texts. The copyright and licensing terms of each translation remain with their respective copyright holders.

For more information about the API and the licensing of individual translations, see the [Free Use Bible API documentation](https://bible.helloao.org/docs/) and the [API reference](https://bible.helloao.org/docs/reference/).

## License

This project is licensed under the [MIT License](LICENSE).