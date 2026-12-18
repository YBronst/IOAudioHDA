//
//  HDAStrings.hpp
//  IOAudioHDA
//
//  Names shown in the Sound settings, in the language chosen with the boot
//  argument iahda-lang=xx (English without it). The kernel cannot know the
//  language of the macOS session, and a kext injected by the bootloader has
//  no bundle on disk for Core Audio to read translations from, so the names
//  are translated here. Words follow Apple's own where Apple has them.
//
//  Copyright (c) 2026 chris1111. All rights reserved.
//

#ifndef IOAudioHDA_HDAStrings_hpp
#define IOAudioHDA_HDAStrings_hpp

#include <stdint.h>

namespace hda {

// Jack colours that get a name (HDA colour codes, pin configuration bits 15:12).
// Line out colours agree with the word for "line out" in each language.
constexpr int kNumColours = 6;
constexpr uint32_t kColourCodes[kNumColours] = { 0x1, 0x2, 0x3, 0x4, 0x6, 0x9 };  // black grey blue green orange pink

struct Words {
    const char *code;            // what iahda-lang= takes (also accepted: the aliases)
    const char *aliases;         // space separated, "" if none
    const char *speakers;
    const char *headphones;
    const char *lineOut;
    const char *digitalOut;
    const char *internalMic;
    const char *externalMic;
    const char *lineIn;
    const char *microphone;      // name of the input device when it switches between two microphones
    const char *output;          // name of the output device when it switches between several outputs
    const char *colours[kNumColours];   // same order as kColourCodes
};

constexpr Words kWords[] = {
    { "en", "", "Internal Speakers", "Headphones", "Line Out", "Digital Out",
      "Internal Microphone", "External Microphone", "Line In", "Microphone", "Output",
      { "Black", "Grey", "Blue", "Green", "Orange", "Pink" } },
    { "fr", "", "Haut-parleurs internes", "Écouteurs externes", "Sortie ligne", "Sortie numérique",
      "Micro interne", "Micro externe", "Entrée ligne", "Microphone", "Sortie",
      { "noire", "grise", "bleue", "verte", "orange", "rose" } },
    { "es", "", "Altavoces internos", "Auriculares externos", "Salida de línea", "Salida digital",
      "Micrófono interno", "Micrófono externo", "Entrada de línea", "Micrófono", "Salida",
      { "negra", "gris", "azul", "verde", "naranja", "rosa" } },
    { "it", "", "Altoparlanti interni", "Cuffie esterne", "Uscita linea", "Uscita digitale",
      "Microfono interno", "Microfono esterno", "Ingresso linea", "Microfono", "Uscita",
      { "nera", "grigia", "blu", "verde", "arancione", "rosa" } },
    { "de", "", "Interne Lautsprecher", "Externe Kopfhörer", "Line-Ausgang", "Digitaler Ausgang",
      "Internes Mikrofon", "Externes Mikrofon", "Line-Eingang", "Mikrofon", "Ausgang",
      { "schwarz", "grau", "blau", "grün", "orange", "rosa" } },
    { "pt-BR", "br", "Alto-falantes Internos", "Fones de Ouvido Externos", "Saída de Linha", "Saída Digital",
      "Microfone Interno", "Microfone Externo", "Entrada de Linha", "Microfone", "Saída",
      { "preta", "cinza", "azul", "verde", "laranja", "rosa" } },
    { "pt-PT", "pt", "Altifalantes internos", "Auscultadores externos", "Saída de linha", "Saída digital",
      "Microfone interno", "Microfone externo", "Entrada de linha", "Microfone", "Saída",
      { "preta", "cinzenta", "azul", "verde", "laranja", "rosa" } },
    { "nl", "", "Interne luidsprekers", "Externe koptelefoon", "Lijnuitgang", "Digitale uitgang",
      "Interne microfoon", "Externe microfoon", "Lijningang", "Microfoon", "Uitgang",
      { "zwart", "grijs", "blauw", "groen", "oranje", "roze" } },
    { "sv", "", "Inbyggda högtalare", "Externa hörlurar", "Linjeutgång", "Digital utgång",
      "Inbyggd mikrofon", "Extern mikrofon", "Linjeingång", "Mikrofon", "Utgång",
      { "svart", "grå", "blå", "grön", "orange", "rosa" } },
    { "da", "", "Interne højttalere", "Eksterne hovedtelefoner", "Linjeudgang", "Digital udgang",
      "Intern mikrofon", "Ekstern mikrofon", "Linjeindgang", "Mikrofon", "Udgang",
      { "sort", "grå", "blå", "grøn", "orange", "lyserød" } },
    { "nb", "no nn", "Interne høyttalere", "Eksterne hodetelefoner", "Linjeutgang", "Digital utgang",
      "Intern mikrofon", "Ekstern mikrofon", "Linjeinngang", "Mikrofon", "Utgang",
      { "svart", "grå", "blå", "grønn", "oransje", "rosa" } },
    { "fi", "", "Sisäiset kaiuttimet", "Ulkoiset kuulokkeet", "Linjalähtö", "Digitaalinen lähtö",
      "Sisäinen mikrofoni", "Ulkoinen mikrofoni", "Linjatulo", "Mikrofoni", "Lähtö",
      { "musta", "harmaa", "sininen", "vihreä", "oranssi", "vaaleanpunainen" } },
    { "pl", "", "Głośniki wewnętrzne", "Słuchawki zewnętrzne", "Wyjście liniowe", "Wyjście cyfrowe",
      "Mikrofon wewnętrzny", "Mikrofon zewnętrzny", "Wejście liniowe", "Mikrofon", "Wyjście",
      { "czarne", "szare", "niebieskie", "zielone", "pomarańczowe", "różowe" } },
    { "cs", "", "Vestavěné reproduktory", "Externí sluchátka", "Linkový výstup", "Digitální výstup",
      "Vestavěný mikrofon", "Externí mikrofon", "Linkový vstup", "Mikrofon", "Výstup",
      { "černý", "šedý", "modrý", "zelený", "oranžový", "růžový" } },
    { "sk", "", "Vstavané reproduktory", "Externé slúchadlá", "Linkový výstup", "Digitálny výstup",
      "Vstavaný mikrofón", "Externý mikrofón", "Linkový vstup", "Mikrofón", "Výstup",
      { "čierny", "sivý", "modrý", "zelený", "oranžový", "ružový" } },
    { "hu", "", "Belső hangszórók", "Külső fejhallgató", "Vonali kimenet", "Digitális kimenet",
      "Belső mikrofon", "Külső mikrofon", "Vonali bemenet", "Mikrofon", "Kimenet",
      { "fekete", "szürke", "kék", "zöld", "narancs", "rózsaszín" } },
    { "ro", "", "Difuzoare interne", "Căști externe", "Ieșire linie", "Ieșire digitală",
      "Microfon intern", "Microfon extern", "Intrare linie", "Microfon", "Ieșire",
      { "neagră", "gri", "albastră", "verde", "portocalie", "roz" } },
    { "el", "", "Εσωτερικά ηχεία", "Εξωτερικά ακουστικά", "Έξοδος γραμμής", "Ψηφιακή έξοδος",
      "Εσωτερικό μικρόφωνο", "Εξωτερικό μικρόφωνο", "Είσοδος γραμμής", "Μικρόφωνο", "Έξοδος",
      { "μαύρη", "γκρι", "μπλε", "πράσινη", "πορτοκαλί", "ροζ" } },
    { "ru", "", "Встроенные динамики", "Внешние наушники", "Линейный выход", "Цифровой выход",
      "Встроенный микрофон", "Внешний микрофон", "Линейный вход", "Микрофон", "Выход",
      { "чёрный", "серый", "синий", "зелёный", "оранжевый", "розовый" } },
    { "uk", "", "Вбудовані динаміки", "Зовнішні навушники", "Лінійний вихід", "Цифровий вихід",
      "Вбудований мікрофон", "Зовнішній мікрофон", "Лінійний вхід", "Мікрофон", "Вихід",
      { "чорний", "сірий", "синій", "зелений", "помаранчевий", "рожевий" } },
    { "tr", "", "Dahili Hoparlörler", "Harici Kulaklık", "Hat Çıkışı", "Dijital Çıkış",
      "Dahili Mikrofon", "Harici Mikrofon", "Hat Girişi", "Mikrofon", "Çıkış",
      { "siyah", "gri", "mavi", "yeşil", "turuncu", "pembe" } },
    { "he", "iw", "רמקולים פנימיים", "אוזניות חיצוניות", "יציאת קו", "יציאה דיגיטלית",
      "מיקרופון פנימי", "מיקרופון חיצוני", "כניסת קו", "מיקרופון", "יציאה",
      { "שחורה", "אפורה", "כחולה", "ירוקה", "כתומה", "ורודה" } },
    { "ar", "", "السماعات الداخلية", "سماعات رأس خارجية", "مخرج الخط", "مخرج رقمي",
      "الميكروفون الداخلي", "ميكروفون خارجي", "مدخل الخط", "ميكروفون", "مخرج",
      { "أسود", "رمادي", "أزرق", "أخضر", "برتقالي", "وردي" } },
    { "ja", "", "内蔵スピーカー", "外部ヘッドフォン", "ライン出力", "デジタル出力",
      "内蔵マイク", "外部マイク", "ライン入力", "マイク", "出力",
      { "黒", "グレイ", "青", "緑", "オレンジ", "ピンク" } },
    { "ko", "", "내장 스피커", "외장 헤드폰", "라인 출력", "디지털 출력",
      "내장 마이크", "외장 마이크", "라인 입력", "마이크", "출력",
      { "검정", "회색", "파랑", "녹색", "주황", "분홍" } },
    { "zh-Hans", "zh zh-CN zh-SG", "内建扬声器", "外置耳机", "线路输出", "数码输出",
      "内建麦克风", "外置麦克风", "线路输入", "麦克风", "输出",
      { "黑色", "灰色", "蓝色", "绿色", "橙色", "粉色" } },
    { "zh-Hant", "zh-TW zh-HK zh-MO", "內建揚聲器", "外接耳機", "線路輸出", "數位輸出",
      "內建麥克風", "外接麥克風", "線路輸入", "麥克風", "輸出",
      { "黑色", "灰色", "藍色", "綠色", "橙色", "粉紅色" } },
};
constexpr int kNumLanguages = sizeof(kWords) / sizeof(kWords[0]);

// Language codes compare without case, and "_" counts as "-" (fr, FR, pt_BR, zh-hant...).
inline bool sameCode(const char *a, const char *b, uint32_t bLength) {
    uint32_t i = 0;
    for (; i < bLength; i++) {
        char x = a[i], y = b[i];
        if (!x) return false;
        if (x == '_') x = '-';
        if (y == '_') y = '-';
        if (x >= 'A' && x <= 'Z') x = static_cast<char>(x - 'A' + 'a');
        if (y >= 'A' && y <= 'Z') y = static_cast<char>(y - 'A' + 'a');
        if (x != y) return false;
    }
    return a[i] == 0;
}

inline uint32_t textLength(const char *s) {
    uint32_t n = 0;
    while (s[n]) n++;
    return n;
}

// The words for a language code; null if the code is unknown.
inline const Words *findWords(const char *code) {
    if (!code || !code[0]) return nullptr;
    for (int l = 0; l < kNumLanguages; l++) {
        const Words &w = kWords[l];
        if (sameCode(code, w.code, textLength(w.code))) return &w;
        const char *alias = w.aliases;
        while (*alias) {
            uint32_t length = 0;
            while (alias[length] && alias[length] != ' ') length++;
            if (length && sameCode(code, alias, length)) return &w;
            alias += length;
            while (*alias == ' ') alias++;
        }
    }
    return nullptr;
}

inline const Words &englishWords() { return kWords[0]; }

// The name of a jack colour in these words, or null when the colour has none.
inline const char *colourWord(const Words &words, uint32_t colour) {
    for (int c = 0; c < kNumColours; c++) {
        if (kColourCodes[c] == colour) return words.colours[c];
    }
    return nullptr;
}

} // namespace hda

#endif
