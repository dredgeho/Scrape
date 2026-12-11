#include <iostream>
#include <fstream>
#include <string>
#include <curl/curl.h>
#include <sstream>
#include <regex>
#define NOMINMAX
#include <windows.h>
#undef min
#undef max
#include <commdlg.h>
#include <vector>
#include <algorithm>
#include <conio.h>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>
#include <set>
#include <initializer_list>
#include <cstring>

#pragma comment(lib, "comdlg32.lib")

struct LinkItem {
    std::string title;
    std::string url;
};

struct BookmarkItem {
    std::string category;
    std::string title;
    std::string url;
};

struct SavedArticle {
    std::string category;
    std::string title;
    std::string url;
    std::string content;
    bool isRead = false;
};

struct FeedSubscription {
    std::string category;
    std::string title;
    std::string url;
};

struct AggregatedFeedItem {
    std::string category;
    std::string feedName;
    std::string title;
    std::string link;
    std::string desc;
    bool isNew;
};

struct ColorTheme {
    std::string name;
    std::string cyan;
    std::string blue;
    std::string green;
    std::string yellow;
    std::string white;
    std::string inputText;
    std::string linkText;
    std::string gray;
    std::string bgScreen;
    std::string bgBar;
    std::string bgCode;
};

struct BackgroundPreset {
    std::string name;
    std::string bgScreen;
    std::string bgBar;
    std::string bgCode;
    bool isLightBg;
};

static const std::vector<ColorTheme> g_themes = {
    {
        "Classic Dark",
        "\033[38;2;86;182;194m",
        "\033[38;2;97;175;239m",
        "\033[38;2;152;195;121m",
        "\033[38;2;229;192;123m",
        "\033[38;2;220;223;228m",
        "\033[38;2;220;223;228m",
        "\033[38;2;129;212;250m",
        "\033[38;2;145;152;168m",
        "\033[48;2;24;27;33m",
        "\033[48;2;42;47;56m",
        "\033[48;2;32;36;44m"
    },
    {
        "Light Mode",
        "\033[38;2;15;118;110m",
        "\033[38;2;29;78;216m",
        "\033[38;2;21;128;61m",
        "\033[38;2;180;83;9m",
        "\033[38;2;0;0;0m",
        "\033[38;2;0;0;0m",
        "\033[38;2;0;0;0m",
        "\033[38;2;75;85;99m",
        "\033[48;2;255;255;255m",
        "\033[48;2;241;245;249m",
        "\033[48;2;248;250;252m"
    },
    {
        "Ocean Blue",
        "\033[38;2;56;189;248m",
        "\033[38;2;96;165;250m",
        "\033[38;2;45;212;191m",
        "\033[38;2;253;224;71m",
        "\033[38;2;226;232;240m",
        "\033[38;2;56;189;248m",
        "\033[38;2;103;232;249m",
        "\033[38;2;125;150;180m",
        "\033[48;2;15;25;43m",
        "\033[48;2;24;39;66m",
        "\033[48;2;19;32;55m"
    },
    {
        "Gruvbox Warm",
        "\033[38;2;142;192;124m",
        "\033[38;2;131;165;152m",
        "\033[38;2;184;187;38m",
        "\033[38;2;250;189;47m",
        "\033[38;2;242;224;184m",
        "\033[38;2;250;189;47m",
        "\033[38;2;254;128;25m",
        "\033[38;2;179;156;126m",
        "\033[48;2;36;27;21m",
        "\033[48;2;52;39;30m",
        "\033[48;2;43;32;25m"
    },
    {
        "Red Mode",
        "\033[38;2;210;25;25m",
        "\033[38;2;185;20;20m",
        "\033[38;2;225;40;40m",
        "\033[38;2;235;95;45m",
        "\033[38;2;245;215;215m",
        "\033[38;2;255;0;0m",
        "\033[38;2;255;0;0m",
        "\033[38;2;175;90;90m",
        "\033[48;2;34;12;14m",
        "\033[48;2;52;18;22m",
        "\033[48;2;42;14;18m"
    },
    {
        "Matrix",
        "\033[38;2;0;128;0m",
        "\033[38;2;52;211;153m",
        "\033[38;2;0;255;65m",
        "\033[38;2;190;242;100m",
        "\033[38;2;52;211;153m",
        "\033[38;2;167;243;208m",
        "\033[38;2;0;255;0m",
        "\033[38;2;56;142;82m",
        "\033[48;2;6;16;9m",
        "\033[48;2;13;33;18m",
        "\033[48;2;9;24;13m"
    },
    {
        "Winter Frost",
        "\033[38;2;103;232;249m",
        "\033[38;2;147;197;253m",
        "\033[38;2;125;211;252m",
        "\033[38;2;254;240;138m",
        "\033[38;2;240;249;255m",
        "\033[38;2;103;232;249m",
        "\033[38;2;165;243;252m",
        "\033[38;2;148;176;204m",
        "\033[48;2;14;27;46m",
        "\033[48;2;23;42;68m",
        "\033[48;2;18;34;56m"
    },
    {
        "Festive Evergreen & Crimson",
        "\033[38;2;134;239;172m",
        "\033[38;2;220;38;38m",
        "\033[38;2;74;222;128m",
        "\033[38;2;253;224;71m",
        "\033[38;2;255;251;235m",
        "\033[38;2;253;224;71m",
        "\033[38;2;254;240;138m",
        "\033[38;2;154;184;164m",
        "\033[48;2;16;34;25m",
        "\033[48;2;28;52;39m",
        "\033[48;2;22;42;31m"
    },
    {
        "Retro Amber",
        "\033[38;2;253;224;71m",
        "\033[38;2;251;146;60m",
        "\033[38;2;250;204;21m",
        "\033[38;2;254;240;138m",
        "\033[38;2;255;191;36m",
        "\033[38;2;255;191;36m",
        "\033[38;2;123;58;0m",
        "\033[38;2;176;126;28m",
        "\033[48;2;26;18;6m",
        "\033[48;2;41;29;10m",
        "\033[48;2;33;23;8m"
    },
    {
        "Binary Matrix",
        "\033[38;2;45;212;191m",
        "\033[38;2;16;185;129m",
        "\033[38;2;74;222;128m",
        "\033[38;2;163;230;53m",
        "\033[38;2;167;243;208m",
        "\033[38;2;0;255;0m",
        "\033[38;2;110;231;183m",
        "\033[38;2;20;108;74m",
        "\033[48;2;5;17;13m",
        "\033[48;2;10;32;24m",
        "\033[48;2;7;24;18m"
    },
    {
        "Console",
        "\033[38;2;86;182;194m",
        "\033[38;2;97;175;239m",
        "\033[38;2;152;195;121m",
        "\033[38;2;229;192;123m",
        "\033[38;2;220;223;228m",
        "\033[38;2;220;223;228m",
        "\033[38;2;129;212;250m",
        "\033[38;2;145;152;168m",
        "\033[48;2;0;0;0m",
        "\033[48;2;42;47;56m",
        "\033[48;2;32;36;44m"
    }
};

static const std::vector<BackgroundPreset> g_backgrounds = {
    { "Black",         "\033[48;2;0;0;0m",     "\033[48;2;20;20;24m",  "\033[48;2;12;12;15m",  false },
    { "Dark Grey",     "\033[48;2;45;48;54m",  "\033[48;2;62;66;74m",  "\033[48;2;53;57;64m",  false },
    { "White",         "\033[48;2;255;255;255m","\033[48;2;241;245;249m","\033[48;2;248;250;252m",true  },
    { "Classic Dark",  "\033[48;2;24;27;33m",  "\033[48;2;42;47;56m",  "\033[48;2;32;36;44m",  false },
    { "Slate Light",   "\033[48;2;241;245;249m","\033[48;2;226;232;240m","\033[48;2;248;250;252m",true  },
    { "Warm Sand",     "\033[48;2;245;239;230m","\033[48;2;234;224;210m","\033[48;2;239;231;220m",true  },
    { "Ocean Blue",    "\033[48;2;15;25;43m",  "\033[48;2;24;39;66m",  "\033[48;2;19;32;55m",  false },
    { "Gruvbox Warm",  "\033[48;2;36;27;21m",  "\033[48;2;52;39;30m",  "\033[48;2;43;32;25m",  false },
    { "Red Mode",      "\033[48;2;34;12;14m",  "\033[48;2;52;18;22m",  "\033[48;2;42;14;18m",  false },
    { "Matrix",        "\033[48;2;6;16;9m",   "\033[48;2;13;33;18m",  "\033[48;2;9;24;13m",   false },
    { "Winter Frost",  "\033[48;2;14;27;46m",  "\033[48;2;23;42;68m",  "\033[48;2;18;34;56m",  false },
    { "Festive Pine",  "\033[48;2;16;34;25m",  "\033[48;2;28;52;39m",  "\033[48;2;22;42;31m",  false },
    { "Retro Amber",   "\033[48;2;26;18;6m",   "\033[48;2;41;29;10m",  "\033[48;2;33;23;8m",   false },
    { "Binary Matrix", "\033[48;2;5;17;13m",  "\033[48;2;10;32;24m",  "\033[48;2;7;24;18m",   false }
};

int g_activeThemeIndex = 0;
int g_activeBgIndex = 3; // Default matches Classic Dark background
ColorTheme g_theme = g_themes[0];

int articleStartRowInt = 0;
int menuStartRowInt = 0;
int g_promptRowInt = 0;
SHORT articleStartRow = 0;
SHORT menuStartRow = 0;
SHORT g_promptRow = 0;
bool g_menuRenderedForCurrentView = false;

// Background RSS Auto-Update State (Optional toggle via [O])
std::atomic<bool> g_autoUpdateEnabled(false);
std::atomic<bool> g_stopFeedThread(false);
std::atomic<int> g_newFeedItemsCount(0);
std::mutex g_feedMutex;
std::vector<AggregatedFeedItem> g_cachedDigestItems;

// ANSI Style & Dynamic Theme Macros
const std::string RESET = "\033[0m";
const std::string BOLD = "\033[1m";
const std::string DIM = "\033[2m";
const std::string ITALIC = "\033[3m";
const std::string UNDER = "\033[4m";

#define CYAN       (g_theme.cyan)
#define BLUE       (g_theme.blue)
#define GREEN      (g_theme.green)
#define YELLOW     (g_theme.yellow)
#define WHITE      (g_theme.white)
#define INPUT_TEXT (g_theme.inputText)
#define LINK_TEXT  (g_theme.linkText)
#define GRAY       (g_theme.gray)
#define BG_BAR     (g_theme.bgBar)
#define BG_CODE    (g_theme.bgCode)

std::string activeScreenBg() {
    return g_theme.bgScreen;
}

bool isCurrentBackgroundLight() {
    if (g_activeBgIndex >= 0 && g_activeBgIndex < static_cast<int>(g_backgrounds.size())) {
        return g_backgrounds[g_activeBgIndex].isLightBg;
    }
    return g_activeThemeIndex == 1;
}

bool isBinaryMatrixActive() {
    return g_activeThemeIndex == 9 || g_activeBgIndex == 13;
}

void printBinaryMatrixStrip() {
    if (!isBinaryMatrixActive()) return;
    static const std::string stream1 = "010101 00 1101100001  0110 0101000001 10110  01110110 1101000101 010110";
    static const std::string stream2 = "11011000011010 111100101 01010100 001101011 100101101 01101001 11010110";
    std::cout << "  " << GREEN << DIM << stream1 << RESET << g_theme.bgScreen << "\n"
        << "  " << CYAN << DIM << stream2 << RESET << g_theme.bgScreen << "\n\n";
}

std::string readablePrimaryTextForCurrentBg() {
    return isCurrentBackgroundLight() ? "\033[38;2;17;24;39m" : "\033[38;2;241;245;249m";
}

std::string readableSecondaryTextForCurrentBg() {
    return isCurrentBackgroundLight() ? "\033[38;2;75;85;99m" : "\033[38;2;165;177;194m";
}

WORD currentConsoleAttribute() {
    if (isCurrentBackgroundLight()) {
        return BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY;
    }
    if (g_activeThemeIndex == 4 || g_activeThemeIndex == 7) {
        return FOREGROUND_RED | FOREGROUND_INTENSITY;
    }
    if (g_activeThemeIndex == 5 || g_activeThemeIndex == 9) {
        return FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    }
    if (g_activeThemeIndex == 8) {
        return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    }
    return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
}

SHORT clampToBufferRow(int row, const CONSOLE_SCREEN_BUFFER_INFO& csbi) {
    int maxRow = std::max<int>(0, static_cast<int>(csbi.dwSize.Y) - 1);
    int clamped = std::max<int>(0, std::min<int>(row, maxRow));
    return static_cast<SHORT>(clamped);
}

void syncRowShortsFromInts() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
        articleStartRow = clampToBufferRow(articleStartRowInt, csbi);
        menuStartRow = clampToBufferRow(menuStartRowInt, csbi);
        g_promptRow = clampToBufferRow(g_promptRowInt, csbi);
    }
    else {
        articleStartRow = static_cast<SHORT>(std::max(0, std::min(articleStartRowInt, 32000)));
        menuStartRow = static_cast<SHORT>(std::max(0, std::min(menuStartRowInt, 32000)));
        g_promptRow = static_cast<SHORT>(std::max(0, std::min(g_promptRowInt, 32000)));
    }
}

void clearBufferFromRow(int startRowInt) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return;

    SHORT startR = clampToBufferRow(startRowInt, csbi);
    COORD startCoord = { 0, startR };
    DWORD cellsFromStart = static_cast<DWORD>(csbi.dwSize.X) *
        static_cast<DWORD>(std::max<int>(0, static_cast<int>(csbi.dwSize.Y) - static_cast<int>(startR)));
    DWORD written = 0;
    WORD attr = currentConsoleAttribute();

    FillConsoleOutputCharacterA(hOut, ' ', cellsFromStart, startCoord, &written);
    FillConsoleOutputAttribute(hOut, attr, cellsFromStart, startCoord, &written);
    SetConsoleCursorPosition(hOut, startCoord);
}

void syncWindowsConsoleDefaultAttributes() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    WORD attr = currentConsoleAttribute();
    SetConsoleTextAttribute(hOut, attr);

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
        DWORD totalCells = static_cast<DWORD>(csbi.dwSize.X) * static_cast<DWORD>(csbi.dwSize.Y);
        DWORD written = 0;
        FillConsoleOutputAttribute(hOut, attr, totalCells, { 0, 0 }, &written);
    }
}

void applyThemeAndBackground(int themeIdx, int bgIdx) {
    if (themeIdx < 0 || themeIdx >= static_cast<int>(g_themes.size())) {
        themeIdx = 0;
    }
    if (bgIdx < 0 || bgIdx >= static_cast<int>(g_backgrounds.size())) {
        bgIdx = 3;
    }

    g_activeThemeIndex = themeIdx;
    g_activeBgIndex = bgIdx;

    g_theme = g_themes[themeIdx];
    const BackgroundPreset& bg = g_backgrounds[bgIdx];
    g_theme.bgScreen = bg.bgScreen;
    g_theme.bgBar = bg.bgBar;
    g_theme.bgCode = bg.bgCode;

    if (bg.isLightBg) {
        g_theme.white = "\033[38;2;0;0;0m";
        g_theme.gray = "\033[38;2;75;85;99m";
        if (themeIdx == 1) {
            g_theme.inputText = "\033[38;2;0;0;0m";
            g_theme.linkText = "\033[38;2;0;0;0m";
        }
        else {
            g_theme.inputText = "\033[38;2;0;0;0m";
            if (themeIdx != 8) {
                g_theme.linkText = "\033[38;2;109;40;217m";
            }
        }
    }
    else if (themeIdx == 1) {
        g_theme.white = "\033[38;2;241;245;249m";
        g_theme.inputText = "\033[38;2;241;245;249m";
        g_theme.gray = "\033[38;2;165;177;194m";
        g_theme.linkText = "\033[38;2;192;132;252m";
    }

    syncWindowsConsoleDefaultAttributes();
    std::cout << g_theme.bgScreen << g_theme.white << std::flush;
}

void applyThemeByIndex(int idx) {
    int matchedBg = 3;
    if (idx == 0) matchedBg = 3;
    else if (idx == 1) matchedBg = 2;
    else if (idx == 2) matchedBg = 6;
    else if (idx == 3) matchedBg = 7;
    else if (idx == 4) matchedBg = 8;
    else if (idx == 5) matchedBg = 9;
    else if (idx == 6) matchedBg = 10;
    else if (idx == 7) matchedBg = 11;
    else if (idx == 8) matchedBg = 12;
    else if (idx == 9) matchedBg = 13;
    else if (idx == 10) matchedBg = 0;
    applyThemeAndBackground(idx, matchedBg);
}

bool isFestiveTheme() {
    return g_activeThemeIndex == 7;
}

std::string buildFestiveStrandString(size_t maxChars, bool includeLeadingSpace = false) {
    static const std::string FESTIVE_RED = "\033[38;2;248;113;113m";
    static const std::string FESTIVE_GREEN = "\033[38;2;74;222;128m";
    static const std::string FESTIVE_GOLD = "\033[38;2;253;224;71m";
    static const std::string FESTIVE_WIRE = "\033[38;2;154;184;164m";
    static const char bulbs[2] = { 'o', '*' };
    static const std::string colors[3] = { FESTIVE_RED, FESTIVE_GOLD, FESTIVE_GREEN };

    if (maxChars < 4) maxChars = 4;
    std::ostringstream oss;
    if (includeLeadingSpace) oss << " ";

    size_t used = includeLeadingSpace ? 1 : 0;
    size_t step = 0;
    while (used < maxChars) {
        char bulb = bulbs[step % 2];
        const std::string& col = colors[step % 3];
        oss << FESTIVE_WIRE << "-" << RESET << g_theme.bgScreen
            << col << BOLD << bulb << RESET << g_theme.bgScreen
            << FESTIVE_WIRE << "--" << RESET << g_theme.bgScreen;
        used += 4;
        step++;
    }
    return oss.str();
}

void printFestiveRule(size_t count = 60, const std::string& prefix = "") {
    if (count == 0) count = 20;
    if (count > 90) count = 90;

    if (!isFestiveTheme()) {
        std::cout << prefix << CYAN << std::string(count, '=') << RESET << g_theme.bgScreen << "\n";
        return;
    }

    std::cout << prefix << buildFestiveStrandString(count, false) << "\n";
}

std::string cleanUrlString(std::string u) {
    size_t lastPipe = u.rfind('|');
    if (lastPipe != std::string::npos) {
        u = u.substr(lastPipe + 1);
    }
    size_t first = u.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = u.find_last_not_of(" \t\r\n");
    return u.substr(first, last - first + 1);
}

bool isVirtualDigestUrl(const std::string& url) {
    return (url == "feeds://combined-digest") || (url.rfind("feeds://category/", 0) == 0);
}

void initConsoleMode() {
    SetConsoleOutputCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (GetConsoleMode(hOut, &dwMode)) {
        dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, dwMode);
    }
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
        COORD newSize = { csbi.dwSize.X, 32000 };
        SetConsoleScreenBufferSize(hOut, newSize);
    }
}

void clearScreenWithTheme() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
        DWORD totalCells = static_cast<DWORD>(csbi.dwSize.X) * static_cast<DWORD>(csbi.dwSize.Y);
        DWORD written = 0;
        WORD attr = currentConsoleAttribute();
        FillConsoleOutputCharacterA(hOut, ' ', totalCells, { 0, 0 }, &written);
        FillConsoleOutputAttribute(hOut, attr, totalCells, { 0, 0 }, &written);
        SetConsoleCursorPosition(hOut, { 0, 0 });
        SMALL_RECT topView = { 0, 0, csbi.srWindow.Right, static_cast<SHORT>(csbi.srWindow.Bottom - csbi.srWindow.Top) };
        SetConsoleWindowInfo(hOut, TRUE, &topView);
    }
    std::cout << g_theme.bgScreen << g_theme.white << "\033[2J\033[H" << std::flush;
}

void scrollToRow(int targetRowInt = 0) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
        int windowHeight = std::max<int>(1, static_cast<int>(csbi.srWindow.Bottom) - static_cast<int>(csbi.srWindow.Top));
        int maxTop = std::max<int>(0, static_cast<int>(csbi.dwSize.Y) - windowHeight - 1);
        int clampedTop = std::max<int>(0, std::min<int>(targetRowInt, maxTop));
        SHORT topShort = static_cast<SHORT>(clampedTop);
        SHORT bottomShort = static_cast<SHORT>(std::min<int>(static_cast<int>(csbi.dwSize.Y) - 1, clampedTop + windowHeight));

        SMALL_RECT windowRect = { 0, topShort, csbi.srWindow.Right, bottomShort };
        SetConsoleWindowInfo(hOut, TRUE, &windowRect);
    }
}

void scrollBy(int delta) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
        scrollToRow(static_cast<int>(csbi.srWindow.Top) + delta);
    }
}

std::vector<std::string> recordedLines(1, "");
int recordedCol = 0;
bool inAnsiSeq = false;

struct CoutRecorder : std::streambuf {
    std::streambuf* orig;
    int width = 120;

    CoutRecorder(std::streambuf* o) : orig(o) {
        syncWidth();
    }

    void syncWidth() {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi) && csbi.dwSize.X > 0) {
            width = csbi.dwSize.X;
        }
    }

    int overflow(int c) override {
        if (c != EOF) {
            unsigned char uc = static_cast<unsigned char>(c);
            if (uc == '\033') {
                inAnsiSeq = true;
            }
            else if (inAnsiSeq) {
                if ((uc >= 'A' && uc <= 'Z') || (uc >= 'a' && uc <= 'z')) {
                    inAnsiSeq = false;
                }
            }
            else if (uc == '\n') {
                recordedLines.push_back("");
                recordedCol = 0;
            }
            else if (uc == '\r') {
                recordedCol = 0;
                if (!recordedLines.empty()) {
                    recordedLines.back().clear();
                }
            }
            else {
                if ((uc & 0xC0) != 0x80) {
                    if (recordedCol >= width) {
                        recordedLines.push_back("");
                        recordedCol = 0;
                    }
                    recordedLines.back().push_back((uc < 0x80) ? static_cast<char>(uc) : ' ');
                    recordedCol++;
                }
            }
        }
        return orig->sputc(c);
    }
};

CoutRecorder* g_recorderPtr = nullptr;

void resetRecordedScreen() {
    if (g_recorderPtr) g_recorderPtr->syncWidth();
    recordedLines.assign(1, "");
    recordedCol = 0;
    inAnsiSeq = false;
    articleStartRowInt = 0;
    menuStartRowInt = 0;
    g_promptRowInt = 0;
    articleStartRow = 0;
    menuStartRow = 0;
    g_promptRow = 0;
    g_menuRenderedForCurrentView = false;
}

int lastSearchRow = -1;
SHORT lastSearchCol = -1;
std::string lastMatchedOriginal = "";
std::string lastSearchTerm = "";

void clearLastHighlight() {
    if (lastSearchRow >= 0 && lastSearchCol >= 0 && !lastMatchedOriginal.empty()) {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
            SetConsoleCursorPosition(hOut, { lastSearchCol, clampToBufferRow(lastSearchRow, csbi) });
            std::cout << g_theme.bgScreen << WHITE << lastMatchedOriginal << RESET << g_theme.bgScreen;
        }
    }
}

bool searchInPage(const std::string& keyword, int maxSearchRow) {
    if (keyword.empty() || recordedLines.empty()) return false;

    clearLastHighlight();

    std::string lowerKey = keyword;
    for (auto& c : lowerKey) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

    int total = static_cast<int>(recordedLines.size());
    int limit = (maxSearchRow > 0 && maxSearchRow <= total) ? maxSearchRow : total;
    if (limit <= 0) return false;

    bool isRepeat = (lowerKey == lastSearchTerm && lastSearchRow >= 0 && lastSearchRow < limit);
    int startRow = isRepeat ? lastSearchRow : 0;
    size_t startCol = isRepeat ? static_cast<size_t>(lastSearchCol + 1) : 0;
    lastSearchTerm = lowerKey;

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (hOut == INVALID_HANDLE_VALUE || !GetConsoleScreenBufferInfo(hOut, &csbi)) return false;

    for (int i = 0; i <= limit; ++i) {
        int r = (startRow + i) % limit;
        std::string lowerLine = recordedLines[r];
        for (auto& c : lowerLine) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

        size_t searchFrom = (i == 0) ? startCol : 0;
        if (searchFrom >= lowerLine.length()) continue;

        size_t foundPos = lowerLine.find(lowerKey, searchFrom);
        if (foundPos != std::string::npos) {
            std::string originalMatch = recordedLines[r].substr(foundPos, keyword.length());

            lastSearchRow = r;
            lastSearchCol = static_cast<SHORT>(std::min<size_t>(foundPos, static_cast<size_t>(std::max<int>(0, csbi.dwSize.X - 1))));
            lastMatchedOriginal = originalMatch;

            SetConsoleCursorPosition(hOut, { lastSearchCol, clampToBufferRow(r, csbi) });
            std::cout << "\033[43;30m" << originalMatch << RESET << g_theme.bgScreen << std::flush;

            scrollToRow(r > 2 ? r - 2 : 0);
            return true;
        }
    }

    lastSearchRow = -1;
    lastSearchCol = -1;
    lastMatchedOriginal = "";
    return false;
}

// --- Session Persistence ---
struct SessionState {
    std::string lastUrl;
    bool readerMode = false;
    bool autoRss = false;
    int themeIndex = 0;
    int bgIndex = 3;
};

void saveSessionState(const std::string& url, bool readerMode, bool autoRss, int themeIndex, int bgIndex) {
    if (themeIndex < 0 || themeIndex >= static_cast<int>(g_themes.size())) {
        themeIndex = 0;
    }
    if (bgIndex < 0 || bgIndex >= static_cast<int>(g_backgrounds.size())) {
        bgIndex = 3;
    }
    std::ofstream file("last_session.txt", std::ios::trunc);
    if (file.is_open()) {
        file << "URL=" << url << "\n"
            << "READER_MODE=" << (readerMode ? "1" : "0") << "\n"
            << "AUTO_RSS=" << (autoRss ? "1" : "0") << "\n"
            << "THEME=" << themeIndex << "\n"
            << "BG=" << bgIndex << "\n";
    }
}

SessionState loadSessionState() {
    SessionState state;
    std::ifstream file("last_session.txt");
    std::string line;
    bool firstLine = true;
    bool hasExplicitBg = false;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) continue;
        size_t last = line.find_last_not_of(" \t\r\n");
        line = line.substr(first, last - first + 1);

        if (line.rfind("URL=", 0) == 0) {
            state.lastUrl = line.substr(4);
        }
        else if (line.rfind("READER_MODE=", 0) == 0) {
            state.readerMode = (line.substr(12) == "1");
        }
        else if (line.rfind("AUTO_RSS=", 0) == 0) {
            state.autoRss = (line.substr(9) == "1");
        }
        else if (line.rfind("THEME=", 0) == 0) {
            try {
                int idx = std::stoi(line.substr(6));
                if (idx >= 0 && idx < static_cast<int>(g_themes.size())) {
                    state.themeIndex = idx;
                }
            }
            catch (...) {}
        }
        else if (line.rfind("BG=", 0) == 0) {
            try {
                int idx = std::stoi(line.substr(3));
                if (idx >= 0 && idx < static_cast<int>(g_backgrounds.size())) {
                    state.bgIndex = idx;
                    hasExplicitBg = true;
                }
            }
            catch (...) {}
        }
        else if (firstLine) {
            state.lastUrl = line;
        }
        firstLine = false;
    }

    if (!hasExplicitBg) {
        if (state.themeIndex == 0) state.bgIndex = 3;
        else if (state.themeIndex == 1) state.bgIndex = 2;
        else if (state.themeIndex == 2) state.bgIndex = 6;
        else if (state.themeIndex == 3) state.bgIndex = 7;
        else if (state.themeIndex == 4) state.bgIndex = 8;
        else if (state.themeIndex == 5) state.bgIndex = 9;
        else if (state.themeIndex == 6) state.bgIndex = 10;
        else if (state.themeIndex == 7) state.bgIndex = 11;
        else if (state.themeIndex == 8) state.bgIndex = 12;
        else if (state.themeIndex == 9) state.bgIndex = 13;
        else if (state.themeIndex == 10) state.bgIndex = 0;
        else state.bgIndex = 3;
    }
    return state;
}

// --- Bookmarks with Categories & Custom Titles ---
std::vector<BookmarkItem> loadBookmarks(const std::string& filename = "bookmarks.txt") {
    std::vector<BookmarkItem> bookmarks;
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = (p1 != std::string::npos) ? line.find('|', p1 + 1) : std::string::npos;
        if (p1 != std::string::npos && p2 != std::string::npos) {
            bookmarks.push_back({ line.substr(0, p1), line.substr(p1 + 1, p2 - p1 - 1), cleanUrlString(line.substr(p2 + 1)) });
        }
        else {
            std::string cleaned = cleanUrlString(line);
            bookmarks.push_back({ "General", cleaned, cleaned });
        }
    }
    return bookmarks;
}

void saveBookmark(const std::string& category, const std::string& title, const std::string& url, const std::string& filename = "bookmarks.txt") {
    std::string cleanedUrl = cleanUrlString(url);
    if (cleanedUrl.empty()) return;
    std::vector<BookmarkItem> existing = loadBookmarks(filename);
    for (const auto& b : existing) {
        if (b.url == cleanedUrl) return;
    }
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        std::string cat = category.empty() ? "General" : category;
        std::string ttl = title.empty() ? cleanedUrl : title;
        file << cat << "|" << ttl << "|" << cleanedUrl << "\n";
    }
}

void rewriteBookmarks(const std::vector<BookmarkItem>& bookmarks, const std::string& filename = "bookmarks.txt") {
    std::ofstream file(filename, std::ios::trunc);
    if (file.is_open()) {
        for (const auto& b : bookmarks) {
            file << b.category << "|" << b.title << "|" << cleanUrlString(b.url) << "\n";
        }
    }
}

// --- Offline Saved Articles ---
std::vector<SavedArticle> loadSavedArticles(const std::string& filename = "saved_articles.txt") {
    std::vector<SavedArticle> articles;
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) return articles;

    std::string line;
    SavedArticle current;
    bool inArticle = false;
    bool inContent = false;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.size() >= 3 && static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB && static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }

        if (line == "===ARTICLE_START===") {
            inArticle = true;
            inContent = false;
            current = SavedArticle();
            current.category = "General";
            current.isRead = false;
        }
        else if (line == "===CONTENT_START===" && inArticle) {
            inContent = true;
        }
        else if (line == "===ARTICLE_END===" && inArticle) {
            articles.push_back(current);
            inArticle = false;
            inContent = false;
        }
        else if (inArticle) {
            if (!inContent) {
                if (line.rfind("CATEGORY: ", 0) == 0) current.category = line.substr(10);
                else if (line.rfind("TITLE: ", 0) == 0) current.title = line.substr(7);
                else if (line.rfind("URL: ", 0) == 0) current.url = line.substr(5);
                else if (line.rfind("READ: ", 0) == 0) current.isRead = (line.substr(6) == "1");
            }
            else {
                current.content += line + "\n";
            }
        }
    }
    return articles;
}

void saveArticleToFile(const std::string& category, const std::string& title, const std::string& url, const std::string& content, const std::string& filename = "saved_articles.txt") {
    std::ofstream file(filename, std::ios::app | std::ios::binary);
    if (file.is_open()) {
        std::string cat = category.empty() ? "General" : category;
        file << "===ARTICLE_START===\n"
            << "CATEGORY: " << cat << "\n"
            << "TITLE: " << (title.empty() ? "Untitled Article" : title) << "\n"
            << "URL: " << url << "\n"
            << "READ: 0\n"
            << "===CONTENT_START===\n"
            << content << "\n"
            << "===ARTICLE_END===\n";
    }
}

void rewriteSavedArticles(const std::vector<SavedArticle>& articles, const std::string& filename = "saved_articles.txt") {
    std::ofstream file(filename, std::ios::trunc | std::ios::binary);
    if (file.is_open()) {
        for (const auto& a : articles) {
            file << "===ARTICLE_START===\n"
                << "CATEGORY: " << (a.category.empty() ? "General" : a.category) << "\n"
                << "TITLE: " << a.title << "\n"
                << "URL: " << a.url << "\n"
                << "READ: " << (a.isRead ? "1" : "0") << "\n"
                << "===CONTENT_START===\n"
                << a.content
                << (a.content.empty() || a.content.back() != '\n' ? "\n" : "")
                << "===ARTICLE_END===\n";
        }
    }
}

// --- Category Selection & Single-Key Confirmation ---
template <typename ItemContainer>
std::vector<std::string> collectExistingCategories(const ItemContainer& items) {
    std::vector<std::string> cats;
    for (const auto& item : items) {
        std::string c = item.category.empty() ? "General" : item.category;
        if (std::find(cats.begin(), cats.end(), c) == cats.end()) {
            cats.push_back(c);
        }
    }
    return cats;
}

std::string matchExistingCategoryCaseInsensitive(const std::string& input, const std::vector<std::string>& existing) {
    std::string lowerInput = input;
    for (auto& ch : lowerInput) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));

    for (const auto& cat : existing) {
        std::string lowerCat = cat;
        for (auto& ch : lowerCat) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (lowerCat == lowerInput) {
            return cat;
        }
    }
    return input;
}

std::string readLineThemed() {
    std::cout << g_theme.bgScreen << INPUT_TEXT << std::flush;
    std::string line;
    std::getline(std::cin, line);
    std::cout << RESET << g_theme.bgScreen;
    return line;
}

bool promptAndConfirmCategory(const std::vector<std::string>& existingCategories, std::string& outCategory) {
    while (true) {
        std::string chosenCategory = "";

        if (!existingCategories.empty()) {
            std::cout << "  " << CYAN << "Existing categories:\n" << RESET << g_theme.bgScreen;
            for (size_t i = 0; i < existingCategories.size(); ++i) {
                std::cout << "    " << CYAN << "[" << (i + 1) << "] " << YELLOW << existingCategories[i] << RESET << g_theme.bgScreen << "\n";
            }
            std::cout << "  " << CYAN << "Select # or type category name (Enter for 'General'): " << RESET << g_theme.bgScreen << std::flush;
        }
        else {
            std::cout << "  " << CYAN << "Category (Enter for 'General'): " << RESET << g_theme.bgScreen << std::flush;
        }

        std::string input = readLineThemed();
        input.erase(0, input.find_first_not_of(" \t\r\n"));
        if (!input.empty()) input.erase(input.find_last_not_of(" \t\r\n") + 1);

        if (input.empty()) {
            chosenCategory = matchExistingCategoryCaseInsensitive("General", existingCategories);
        }
        else {
            bool isNumber = !existingCategories.empty() &&
                std::all_of(input.begin(), input.end(), [](unsigned char c) { return std::isdigit(c) != 0; });

            if (isNumber) {
                try {
                    int idx = std::stoi(input);
                    if (idx >= 1 && idx <= static_cast<int>(existingCategories.size())) {
                        chosenCategory = existingCategories[idx - 1];
                    }
                    else {
                        std::cout << "  " << YELLOW << "Invalid category number. Try again.\n" << RESET << g_theme.bgScreen;
                        continue;
                    }
                }
                catch (...) {
                    std::cout << "  " << YELLOW << "Invalid input. Try again.\n" << RESET << g_theme.bgScreen;
                    continue;
                }
            }
            else {
                chosenCategory = matchExistingCategoryCaseInsensitive(input, existingCategories);
            }
        }

        std::cout << "  " << YELLOW << "Save to category '" << BOLD << chosenCategory << RESET << g_theme.bgScreen << YELLOW << "'? (y/n): " << RESET << g_theme.bgScreen << std::flush;
        while (true) {
            int key = _getch();
            if (key == 'y' || key == 'Y') {
                std::cout << static_cast<char>(key) << "\n";
                outCategory = chosenCategory;
                return true;
            }
            if (key == 'n' || key == 'N') {
                std::cout << static_cast<char>(key) << "\n";
                break;
            }
        }
    }
}

// --- RSS Feed Subscriptions & Read-Item Tracking ---
std::vector<FeedSubscription> loadFeedSubscriptions(const std::string& filename = "feeds.txt") {
    std::vector<FeedSubscription> feeds;
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = (p1 != std::string::npos) ? line.find('|', p1 + 1) : std::string::npos;
        if (p1 != std::string::npos && p2 != std::string::npos) {
            feeds.push_back({ line.substr(0, p1), line.substr(p1 + 1, p2 - p1 - 1), cleanUrlString(line.substr(p2 + 1)) });
        }
        else if (p1 != std::string::npos) {
            feeds.push_back({ "General", line.substr(0, p1), cleanUrlString(line.substr(p1 + 1)) });
        }
        else {
            std::string cleaned = cleanUrlString(line);
            feeds.push_back({ "General", cleaned, cleaned });
        }
    }
    return feeds;
}

void saveFeedSubscription(const std::string& category, const std::string& title, const std::string& url, const std::string& filename = "feeds.txt") {
    std::string cleanedUrl = cleanUrlString(url);
    if (cleanedUrl.empty()) return;

    std::vector<FeedSubscription> existing = loadFeedSubscriptions(filename);
    for (const auto& f : existing) {
        if (f.url == cleanedUrl) return;
    }
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        std::string cat = category.empty() ? "General" : category;
        std::string ttl = title.empty() ? cleanedUrl : title;
        file << cat << "|" << ttl << "|" << cleanedUrl << "\n";
    }
}

void rewriteFeedSubscriptions(const std::vector<FeedSubscription>& feeds, const std::string& filename = "feeds.txt") {
    std::ofstream file(filename, std::ios::trunc);
    if (file.is_open()) {
        for (const auto& f : feeds) {
            file << f.category << "|" << f.title << "|" << cleanUrlString(f.url) << "\n";
        }
    }
}

std::set<std::string> loadReadFeedUrls(const std::string& filename = "read_feeds.txt") {
    std::set<std::string> readUrls;
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        std::string cleaned = cleanUrlString(line);
        if (!cleaned.empty()) readUrls.insert(cleaned);
    }
    return readUrls;
}

void markFeedUrlsAsRead(const std::vector<std::string>& urls, const std::string& filename = "read_feeds.txt") {
    if (urls.empty()) return;
    std::set<std::string> readUrls = loadReadFeedUrls(filename);
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        for (const auto& u : urls) {
            std::string cleaned = cleanUrlString(u);
            if (!cleaned.empty() && readUrls.find(cleaned) == readUrls.end()) {
                file << cleaned << "\n";
                readUrls.insert(cleaned);
            }
        }
    }
}

static size_t curlWriteToStringCallback(void* ptr, size_t size, size_t nmemb, void* userdata) {
    if (!ptr || !userdata) return 0;
    size_t total = size * nmemb;
    static_cast<std::string*>(userdata)->append(static_cast<char*>(ptr), total);
    return total;
}

static size_t curlWriteToFileCallback(void* ptr, size_t size, size_t nmemb, void* stream) {
    if (!ptr || !stream) return 0;
    return fwrite(ptr, size, nmemb, static_cast<FILE*>(stream));
}

bool fetchUrlToString(const std::string& rawUrl, std::string& outBody) {
    std::string url = cleanUrlString(rawUrl);
    if (url.empty()) return false;

    auto attemptFetch = [](const std::string& targetUrl, std::string& body) -> bool {
        body.clear();
        CURL* curl = curl_easy_init();
        if (!curl) return false;

        curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36");
        headers = curl_slist_append(headers, "Accept: application/rss+xml, application/atom+xml, application/xml, text/xml, */*");

        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_URL, targetUrl.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &curlWriteToStringCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

        CURLcode res = curl_easy_perform(curl);
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
        return (res == CURLE_OK && !body.empty());
        };

    if (attemptFetch(url, outBody)) return true;
    if (url.rfind("https://", 0) == 0) {
        return attemptFetch("http://" + url.substr(8), outBody);
    }
    return false;
}

bool fetchAndParseHtml(const std::string& rawUrl, const std::string& filename) {
    std::string url = cleanUrlString(rawUrl);
    if (url.empty()) return false;

    DeleteFileA(filename.c_str());
    CURL* curl;
    FILE* out_file = nullptr;
    if (fopen_s(&out_file, filename.c_str(), "wb") != 0 || !out_file)
        return false;

    bool success = false;
    curl = curl_easy_init();
    if (curl) {
        curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36");
        headers = curl_slist_append(headers, "Accept: text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8");

        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &curlWriteToFileCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, out_file);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

        CURLcode res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            success = true;
        }
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }
    fclose(out_file);
    return success;
}

void printArticleWithDialog(const std::string& title, const std::string& url, const std::string& content) {
    std::string tempPath = "print_temp.txt";
    std::ofstream out(tempPath);
    if (!out.is_open()) return;
    out << title << "\n" << url << "\n" << std::string(70, '=') << "\n\n" << content << "\n";
    out.close();

    PRINTDLGA pd = { 0 };
    pd.lStructSize = sizeof(pd);
    pd.Flags = PD_RETURNDC | PD_NOPAGENUMS | PD_NOSELECTION;
    if (PrintDlgA(&pd)) {
        DOCINFOA di = { sizeof(DOCINFOA), title.c_str(), NULL };
        if (StartDocA(pd.hDC, &di) > 0) {
            StartPage(pd.hDC);
            std::istringstream iss(title + "\n" + url + "\n\n" + content);
            std::string line;
            int y = 100;
            while (std::getline(iss, line)) {
                TextOutA(pd.hDC, 100, y, line.c_str(), static_cast<int>(line.length()));
                y += 45;
                if (y > 6200) {
                    EndPage(pd.hDC);
                    StartPage(pd.hDC);
                    y = 100;
                }
            }
            EndPage(pd.hDC);
            EndDoc(pd.hDC);
        }
        DeleteDC(pd.hDC);
    }
}

// --- Formatting & UI Helpers ---
void printWrapped(const std::string& text, int maxWidth = 90, const std::string& prefix = "  ", const std::string& style = WHITE) {
    std::istringstream words(text);
    std::string word;
    std::string line = "";

    while (words >> word) {
        if (line.empty()) {
            line = word;
        }
        else if (line.length() + 1 + word.length() <= static_cast<size_t>(maxWidth)) {
            line += " " + word;
        }
        else {
            std::cout << prefix << style << line << RESET << g_theme.bgScreen << "\n";
            line = word;
        }
    }
    if (!line.empty()) {
        std::cout << prefix << style << line << RESET << g_theme.bgScreen << "\n";
    }
}

void printBannerBox(const std::string& bannerText) {
    if (bannerText.empty()) return;
    int boxWidth = 90;
    int textWidth = boxWidth - 4;
    std::string border = isFestiveTheme() ? buildFestiveStrandString(boxWidth - 3, false) : std::string(boxWidth - 3, '-');

    std::cout << "  " << YELLOW << "+" << border << YELLOW << "+\n" << RESET << g_theme.bgScreen;

    std::istringstream words(bannerText);
    std::string word, line;
    std::vector<std::string> lines;
    while (words >> word) {
        if (line.empty()) line = word;
        else if (line.length() + 1 + word.length() <= static_cast<size_t>(textWidth)) line += " " + word;
        else { lines.push_back(line); line = word; }
    }
    if (!line.empty()) lines.push_back(line);

    for (const auto& l : lines) {
        int pad = textWidth - static_cast<int>(l.length());
        std::cout << "  " << YELLOW << "|" << RESET << BG_BAR << " " << YELLOW << BOLD << l
            << std::string(std::max<int>(0, pad), ' ') << " " << RESET << g_theme.bgScreen << YELLOW << "|\n" << RESET << g_theme.bgScreen;
    }

    std::cout << "  " << YELLOW << "+" << border << YELLOW << "+\n\n" << RESET << g_theme.bgScreen;
}

std::string normalizeCodeLine(const std::string& raw) {
    std::string clean;
    for (size_t i = 0; i < raw.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(raw[i]);
        if (c == '\t') {
            clean += "    ";
        }
        else if (c >= 32 && c < 127) {
            clean.push_back(static_cast<char>(c));
        }
        else if ((c & 0xC0) != 0x80) {
            clean.push_back(' ');
        }
    }
    return clean;
}

void printCodeBox(const std::string& codeText) {
    if (codeText.empty()) return;
    int boxWidth = 90;
    int textWidth = boxWidth - 4;
    std::string topBorder = isFestiveTheme()
        ? ("+--[ CODE ]" + buildFestiveStrandString(boxWidth - 12, false) + "+")
        : ("+--[ CODE ]" + std::string(boxWidth - 12, '-') + "+");
    std::string botBorder = isFestiveTheme()
        ? ("+" + buildFestiveStrandString(boxWidth - 2, false) + "+")
        : ("+" + std::string(boxWidth - 2, '-') + "+");

    std::cout << "  " << CYAN << topBorder << CYAN << "\n" << RESET << g_theme.bgScreen;
    std::istringstream iss(codeText);
    std::string rawLine;

    while (std::getline(iss, rawLine)) {
        if (!rawLine.empty() && rawLine.back() == '\r') rawLine.pop_back();

        std::string cleanLine = normalizeCodeLine(rawLine);
        if (cleanLine.find_first_not_of(' ') == std::string::npos) {
            continue;
        }

        size_t pos = 0;
        while (pos < cleanLine.length()) {
            size_t len = std::min<size_t>(textWidth, cleanLine.length() - pos);
            if (pos + len < cleanLine.length()) {
                size_t lastSpace = cleanLine.rfind(' ', pos + len);
                if (lastSpace != std::string::npos && lastSpace > pos) {
                    len = lastSpace - pos;
                }
            }

            std::string chunk = cleanLine.substr(pos, len);
            int pad = textWidth - static_cast<int>(chunk.length());

            std::cout << "  " << CYAN << "|" << BG_CODE << " " << GREEN << chunk
                << std::string(std::max<int>(0, pad), ' ') << " " << RESET << g_theme.bgScreen << CYAN << "|\n" << RESET << g_theme.bgScreen;

            pos += len;
            if (pos < cleanLine.length() && cleanLine[pos] == ' ') {
                pos++;
            }
        }
    }
    std::cout << "  " << CYAN << botBorder << CYAN << "\n\n" << RESET << g_theme.bgScreen;
}

int getConsoleLineWidth() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
        int winWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        int bufWidth = csbi.dwSize.X;
        int usable = std::min(winWidth > 0 ? winWidth : bufWidth, bufWidth > 0 ? bufWidth : winWidth);
        if (usable >= 40) return usable - 1;
    }
    return 96;
}

std::string truncateWithEllipsis(const std::string& text, size_t maxLen) {
    if (text.length() <= maxLen) return text;
    if (maxLen <= 3) return text.substr(0, maxLen);
    return text.substr(0, maxLen - 3) + "...";
}

void copyTextToClipboardWin32(const std::string& text) {
    if (text.empty() || !OpenClipboard(nullptr)) return;
    EmptyClipboard();
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
    if (hMem) {
        char* dst = static_cast<char*>(GlobalLock(hMem));
        if (dst) {
            std::memcpy(dst, text.c_str(), text.size() + 1);
            GlobalUnlock(hMem);
            SetClipboardData(CF_TEXT, hMem);
        }
        else {
            GlobalFree(hMem);
        }
    }
    CloseClipboard();
}

size_t visibleColumnsAnsi(const std::string& s) {
    size_t cols = 0;
    bool inEsc = false;
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char uc = static_cast<unsigned char>(s[i]);
        if (uc == '\033') {
            inEsc = true;
        }
        else if (inEsc) {
            if ((uc >= 'A' && uc <= 'Z') || (uc >= 'a' && uc <= 'z')) {
                inEsc = false;
            }
        }
        else if ((uc & 0xC0) != 0x80) {
            ++cols;
        }
    }
    return cols;
}

void printBrowserHeader(const std::string& url, bool isSecure, bool readerMode = false) {
    printBinaryMatrixStrip();

    const std::string badge = readerMode ? " [READER]" : "";
    const std::string iconPlain = isSecure ? " [HTTPS] " : " [HTTP] ";
    const std::string iconStyled = isSecure ? (GREEN + iconPlain) : (YELLOW + iconPlain);

    int maxAllowedWidth = std::max(44, std::min(96, getConsoleLineWidth() - 2));
    int innerWidth = maxAllowedWidth - 2;

    std::string border = isFestiveTheme()
        ? buildFestiveStrandString(static_cast<size_t>(innerWidth), false)
        : std::string(static_cast<size_t>(innerWidth), '-');

    int borderCols = static_cast<int>(visibleColumnsAnsi(border));
    int innerSpan = std::max(10, borderCols - 2);

    int fixedCols = static_cast<int>(iconPlain.length() + badge.length());
    int maxUrlCols = std::max(4, innerSpan - fixedCols);
    std::string displayUrl = truncateWithEllipsis(url, static_cast<size_t>(maxUrlCols));

    int usedInnerCols = static_cast<int>(iconPlain.length() + displayUrl.length() + badge.length());
    int rightPad = std::max(0, innerSpan - usedInnerCols);

    std::cout << "  " << CYAN << "╭" << border << CYAN << "╮\n" << RESET << g_theme.bgScreen;
    std::cout << "  " << CYAN << "│ " << BG_BAR
        << iconStyled
        << WHITE << BOLD << displayUrl
        << GREEN << BOLD << badge
        << std::string(static_cast<size_t>(rightPad), ' ')
        << RESET << g_theme.bgScreen
        << CYAN << " │\n" << RESET << g_theme.bgScreen;
    std::cout << "  " << CYAN << "╰" << border << CYAN << "╯\n\n" << RESET << g_theme.bgScreen;
}

bool matchEntityAt(const std::string& s, size_t pos, const std::initializer_list<int>& chars, size_t& outLen) {
    outLen = 0;
    for (int ch : chars) {
        if (pos + outLen >= s.size()) {
            outLen = 0;
            return false;
        }
        unsigned char a = static_cast<unsigned char>(s[pos + outLen]);
        unsigned char b = static_cast<unsigned char>(ch);
        if (a >= 'A' && a <= 'Z') a = static_cast<unsigned char>(a + ('a' - 'A'));
        if (b >= 'A' && b <= 'Z') b = static_cast<unsigned char>(b + ('a' - 'A'));
        if (a != b) {
            outLen = 0;
            return false;
        }
        ++outLen;
    }
    return true;
}

// --- Quote-Aware HTML Tag Stripper & Entity Decoder ---
std::string decodeHtmlEntities(const std::string& s) {
    std::string decoded;
    decoded.reserve(s.size());

    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '&') {
            size_t len = 0;
            if (matchEntityAt(s, i, { '&','a','m','p',';' }, len)) { decoded.push_back('&'); i += len - 1; continue; }
            if (matchEntityAt(s, i, { '&','l','t',';' }, len)) { decoded.push_back('<'); i += len - 1; continue; }
            if (matchEntityAt(s, i, { '&','g','t',';' }, len)) { decoded.push_back('>'); i += len - 1; continue; }
            if (matchEntityAt(s, i, { '&','q','u','o','t',';' }, len) ||
                matchEntityAt(s, i, { '&','l','d','q','u','o',';' }, len) ||
                matchEntityAt(s, i, { '&','r','d','q','u','o',';' }, len)) {
                decoded.push_back(static_cast<char>(34)); i += len - 1; continue;
            }
            if (matchEntityAt(s, i, { '&','a','p','o','s',';' }, len) ||
                matchEntityAt(s, i, { '&','l','s','q','u','o',';' }, len) ||
                matchEntityAt(s, i, { '&','r','s','q','u','o',';' }, len)) {
                decoded.push_back(static_cast<char>(39)); i += len - 1; continue;
            }
            if (matchEntityAt(s, i, { '&','n','b','s','p',';' }, len)) { decoded.push_back(' '); i += len - 1; continue; }
            if (matchEntityAt(s, i, { '&','m','d','a','s','h',';' }, len)) { decoded.append("--"); i += len - 1; continue; }
            if (matchEntityAt(s, i, { '&','n','d','a','s','h',';' }, len)) { decoded.push_back('-'); i += len - 1; continue; }
            if (matchEntityAt(s, i, { '&','h','e','l','l','i','p',';' }, len)) { decoded.append("..."); i += len - 1; continue; }
            if (matchEntityAt(s, i, { '&','b','u','l','l',';' }, len)) { decoded.push_back('*'); i += len - 1; continue; }
            if (i + 3 < s.size() && s[i + 1] == '#') {
                size_t semi = s.find(';', i + 2);
                if (semi != std::string::npos && semi - i <= 10) {
                    std::string numStr = s.substr(i + 2, semi - (i + 2));
                    try {
                        unsigned long code = 0;
                        if (!numStr.empty() && (numStr[0] == 'x' || numStr[0] == 'X')) {
                            code = std::stoul(numStr.substr(1), nullptr, 16);
                        }
                        else {
                            code = std::stoul(numStr, nullptr, 10);
                        }
                        if (code == 38) { decoded += '&'; i = semi; continue; }
                        if (code == 60) { decoded += '<'; i = semi; continue; }
                        if (code == 62) { decoded += '>'; i = semi; continue; }
                        if (code == 160) { decoded += ' '; i = semi; continue; }
                        if (code >= 32 && code < 127) { decoded.push_back(static_cast<char>(code)); i = semi; continue; }
                        if (code == 8216 || code == 8217) { decoded.push_back('\''); i = semi; continue; }
                        if (code == 8220 || code == 8221) { decoded.push_back('"'); i = semi; continue; }
                        if (code == 8211 || code == 8212) { decoded += "--"; i = semi; continue; }
                        if (code == 8230) { decoded += "..."; i = semi; continue; }
                        if (code == 8226) { decoded += '*'; i = semi; continue; }
                        if (code > 127) { decoded.push_back(' '); i = semi; continue; }
                    }
                    catch (...) {}
                }
            }
        }
        decoded.push_back(s[i]);
    }
    return decoded;
}

std::string stripHtmlTagsQuoteAware(const std::string& html) {
    std::string out;
    out.reserve(html.size());
    bool inTag = false;
    char quoteChar = 0;

    for (size_t i = 0; i < html.size(); ++i) {
        char c = html[i];
        if (!inTag) {
            if (c == '<') {
                inTag = true;
                quoteChar = 0;
            }
            else {
                out.push_back(c);
            }
        }
        else {
            if (quoteChar == 0) {
                if (c == '"' || c == '\'') quoteChar = c;
                else if (c == '>') inTag = false;
            }
            else if (c == quoteChar) {
                quoteChar = 0;
            }
        }
    }
    return decodeHtmlEntities(out);
}

bool isFrameworkJunkLine(const std::string& line) {
    if (line.find("\"children\":[") != std::string::npos) return true;
    if (line.find("\"updatedAt\":") != std::string::npos) return true;
    if (line.find("\"avatarUrl\":") != std::string::npos) return true;
    if (line.find("\"isValid\":") != std::string::npos) return true;
    if (line.find(":last-child]:") != std::string::npos) return true;
    if (line.find(":first-child]:") != std::string::npos) return true;
    return false;
}

std::string discoverRssFeedUrl(const std::string& html, const std::string& baseUrl) {
    std::regex altRegex("<link[^>]+type=[\"']application/(rss|atom)\\+xml[\"'][^>]*>", std::regex::icase);
    std::smatch m;
    if (std::regex_search(html, m, altRegex)) {
        std::string tag = m[0].str();
        std::smatch hrefMatch;
        if (std::regex_search(tag, hrefMatch, std::regex("href=[\"']([^\"']+)[\"']", std::regex::icase))) {
            std::string href = cleanUrlString(hrefMatch[1].str());
            if (href.rfind("//", 0) == 0) return "https:" + href;
            if (!href.empty() && href[0] == '/') return baseUrl + href;
            if (href.find("://") == std::string::npos) return baseUrl + "/" + href;
            return href;
        }
    }
    return "";
}

std::string applyReaderModeFilter(std::string html) {
    for (int pass = 0; pass < 2; ++pass) {
        html = std::regex_replace(
            html,
            std::regex("<(nav|header|footer|aside|form|dialog|menu|iframe)\\b[^>]*>[\\s\\S]*?</\\1>", std::regex::icase),
            ""
        );
    }

    html = std::regex_replace(
        html,
        std::regex("<(div|section)\\b[^>]*(class|id|role)=[\"'][^\"']*(cookie|consent|gdpr|sidebar|navbar|nav-|menu|footer|breadcrumb|share-buttons|social-share|newsletter|subscribe|promo|advert|related-posts|comments)[^\"']*[\"'][^>]*>[\\s\\S]*?</\\1>", std::regex::icase),
        ""
    );

    std::smatch articleMatch;
    if (std::regex_search(html, articleMatch, std::regex("<(article|main)\\b[^>]*>([\\s\\S]*?)</\\1>", std::regex::icase))) {
        std::string candidate = articleMatch[0].str();
        std::string textCheck = stripHtmlTagsQuoteAware(candidate);
        textCheck = std::regex_replace(textCheck, std::regex("\\s+"), " ");
        if (textCheck.length() > 250) {
            return candidate;
        }
    }

    return html;
}

std::string extractTagContentFast(const std::string& src, const std::string& tagName, size_t startPos, size_t endPos, size_t* outNextPos = nullptr) {
    if (startPos >= endPos || endPos > src.size()) return "";
    std::string lowerSrc = src.substr(startPos, endPos - startPos);
    for (auto& c : lowerSrc) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

    std::string openNeedle = "<" + tagName;
    size_t openIdx = lowerSrc.find(openNeedle);
    while (openIdx != std::string::npos) {
        size_t afterName = openIdx + openNeedle.size();
        if (afterName < lowerSrc.size() && (lowerSrc[afterName] == '>' || isspace(static_cast<unsigned char>(lowerSrc[afterName])))) {
            break;
        }
        openIdx = lowerSrc.find(openNeedle, afterName);
    }
    if (openIdx == std::string::npos) return "";

    size_t tagCloseBracket = lowerSrc.find('>', openIdx);
    if (tagCloseBracket == std::string::npos) return "";

    if (tagCloseBracket > openIdx && lowerSrc[tagCloseBracket - 1] == '/') {
        if (outNextPos) *outNextPos = startPos + tagCloseBracket + 1;
        return "";
    }

    size_t contentStart = tagCloseBracket + 1;
    std::string closeNeedle = "</" + tagName + ">";
    size_t closeIdx = lowerSrc.find(closeNeedle, contentStart);
    if (closeIdx == std::string::npos) return "";

    if (outNextPos) *outNextPos = startPos + closeIdx + closeNeedle.size();
    return src.substr(startPos + contentStart, closeIdx - contentStart);
}

std::string stripCdataAndCleanText(std::string text) {
    if (text.size() > 8000) text.resize(8000);

    size_t pos = 0;
    while ((pos = text.find("<![CDATA[", pos)) != std::string::npos) {
        text.erase(pos, 9);
    }
    pos = 0;
    while ((pos = text.find("]]>", pos)) != std::string::npos) {
        text.erase(pos, 3);
    }
    text = stripHtmlTagsQuoteAware(text);
    std::string collapsed;
    collapsed.reserve(text.size());
    bool lastWasSpace = false;
    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char uc = static_cast<unsigned char>(text[i]);
        if (uc == 0xE2 && i + 2 < text.size()) {
            unsigned char b2 = static_cast<unsigned char>(text[i + 1]);
            unsigned char b3 = static_cast<unsigned char>(text[i + 2]);
            if (b2 == 0x80 && (b3 == 0x98 || b3 == 0x99)) { collapsed.push_back('\''); lastWasSpace = false; i += 2; continue; }
            if (b2 == 0x80 && (b3 == 0x9C || b3 == 0x9D)) { collapsed.push_back('"'); lastWasSpace = false; i += 2; continue; }
            if (b2 == 0x80 && (b3 == 0x93 || b3 == 0x94)) { collapsed += "--"; lastWasSpace = false; i += 2; continue; }
            if (b2 == 0x80 && b3 == 0xA6) { collapsed += "..."; lastWasSpace = false; i += 2; continue; }
            if (b2 == 0x80 && b3 == 0xA2) { collapsed.push_back('*'); lastWasSpace = false; i += 2; continue; }
        }

        if (uc <= 0x20 || uc == 0x7F) {
            if (!lastWasSpace) {
                collapsed.push_back(' ');
                lastWasSpace = true;
            }
        }
        else if (uc < 0x80) {
            collapsed.push_back(static_cast<char>(uc));
            lastWasSpace = false;
        }
    }
    size_t first = collapsed.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    size_t last = collapsed.find_last_not_of(' ');
    return collapsed.substr(first, last - first + 1);
}

std::string extractAtomOrRssLink(const std::string& block) {
    std::string lowerBlock = block;
    for (auto& c : lowerBlock) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

    size_t linkPos = 0;
    while ((linkPos = lowerBlock.find("<link", linkPos)) != std::string::npos) {
        size_t after = linkPos + 5;
        if (after < lowerBlock.size() && (lowerBlock[after] == '>' || isspace(static_cast<unsigned char>(lowerBlock[after])) || lowerBlock[after] == '/')) {
            size_t gt = lowerBlock.find('>', linkPos);
            if (gt == std::string::npos) break;
            std::string openTag = block.substr(linkPos, gt - linkPos + 1);
            std::string lowerOpenTag = lowerBlock.substr(linkPos, gt - linkPos + 1);

            size_t hrefPos = lowerOpenTag.find("href=");
            if (hrefPos != std::string::npos && hrefPos + 6 < openTag.size()) {
                char q = openTag[hrefPos + 5];
                if (q == '"' || q == '\'') {
                    size_t endQ = openTag.find(q, hrefPos + 6);
                    if (endQ != std::string::npos) {
                        std::string href = cleanUrlString(openTag.substr(hrefPos + 6, endQ - (hrefPos + 6)));
                        if (!href.empty()) return href;
                    }
                }
            }

            size_t closeLink = lowerBlock.find("</link>", gt + 1);
            if (closeLink != std::string::npos) {
                std::string inner = cleanUrlString(stripCdataAndCleanText(block.substr(gt + 1, closeLink - (gt + 1))));
                if (!inner.empty()) return inner;
            }
        }
        linkPos = after;
    }
    return "";
}

// --- RSS / Atom Feed Parser ---
void parseRssFeed(const std::string& rawXml, std::vector<LinkItem>& pageLinks, std::string& outTitle, std::string& outPlainContent) {
    outTitle = stripCdataAndCleanText(extractTagContentFast(rawXml, "title", 0, rawXml.size()));
    if (outTitle.empty()) outTitle = "RSS / Atom Feed";

    articleStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
    syncRowShortsFromInts();
    std::cout << CYAN << BOLD << outTitle << RESET << g_theme.bgScreen << "\n";
    printFestiveRule(std::min<size_t>(90, outTitle.length()));
    std::cout << "\n";

    std::string lowerXml = rawXml;
    for (auto& c : lowerXml) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    std::string itemTag = (lowerXml.find("<item") != std::string::npos) ? "item" : "entry";

    struct SingleFeedEntry {
        std::string title;
        std::string link;
        std::string desc;
        bool isRead;
    };

    std::set<std::string> readUrls = loadReadFeedUrls();
    std::vector<SingleFeedEntry> entries;

    size_t cursor = 0;
    while (cursor < rawXml.size()) {
        size_t nextPos = cursor;
        std::string block = extractTagContentFast(rawXml, itemTag, cursor, rawXml.size(), &nextPos);
        if (block.empty() || nextPos <= cursor) break;
        cursor = nextPos;

        std::string itemTitle = stripCdataAndCleanText(extractTagContentFast(block, "title", 0, block.size()));
        std::string itemLink = cleanUrlString(extractAtomOrRssLink(block));
        std::string itemDesc = extractTagContentFast(block, "description", 0, block.size());
        if (itemDesc.empty()) itemDesc = extractTagContentFast(block, "summary", 0, block.size());
        if (itemDesc.empty()) itemDesc = extractTagContentFast(block, "content", 0, block.size());
        itemDesc = stripCdataAndCleanText(itemDesc);

        if (!itemTitle.empty()) {
            bool alreadyRead = !itemLink.empty() && (readUrls.find(itemLink) != readUrls.end());
            entries.push_back({ itemTitle, itemLink, itemDesc, alreadyRead });
        }
    }

    std::stable_sort(entries.begin(), entries.end(), [](const SingleFeedEntry& a, const SingleFeedEntry& b) {
        return !a.isRead && b.isRead;
        });

    int count = 0;
    for (const auto& entry : entries) {
        count++;
        std::cout << "  " << YELLOW << BOLD << count << ". ";
        if (!entry.isRead) {
            std::cout << GREEN << BOLD << "[NEW] " << RESET << g_theme.bgScreen << LINK_TEXT << entry.title << RESET << g_theme.bgScreen << "\n";
            outPlainContent += std::to_string(count) + ". [NEW] " + entry.title + "\n";
        }
        else {
            std::cout << BLUE << "[READ] " << LINK_TEXT << entry.title << RESET << g_theme.bgScreen << "\n";
            outPlainContent += std::to_string(count) + ". [READ] " + entry.title + "\n";
        }

        if (!entry.desc.empty()) {
            std::string shortDesc = (entry.desc.length() > 260) ? (entry.desc.substr(0, 257) + "...") : entry.desc;
            printWrapped(shortDesc, 86, "     ", GRAY);
            outPlainContent += "   " + shortDesc + "\n";
        }
        std::cout << "\n";
        outPlainContent += "\n";

        if (!entry.link.empty()) {
            pageLinks.push_back({ entry.title, entry.link });
        }
    }
}

// --- Combined Feed Fetcher for Subscriptions ([D]) & Background Auto-Updater ---
std::vector<AggregatedFeedItem> fetchAllSubscribedFeeds(const std::string& filterCategory = "") {
    std::vector<FeedSubscription> subs = loadFeedSubscriptions();
    std::set<std::string> readUrls = loadReadFeedUrls();
    std::vector<AggregatedFeedItem> combined;

    for (const auto& sub : subs) {
        std::string subCat = sub.category.empty() ? "General" : sub.category;
        if (!filterCategory.empty() && subCat != filterCategory) continue;

        std::string xml;
        if (!fetchUrlToString(sub.url, xml) || xml.empty()) continue;

        std::string lowerXml = xml;
        for (auto& c : lowerXml) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        std::string itemTag = (lowerXml.find("<item") != std::string::npos) ? "item" : "entry";

        int perFeedCount = 0;
        size_t cursor = 0;
        while (cursor < xml.size() && perFeedCount < 15) {
            size_t nextPos = cursor;
            std::string block = extractTagContentFast(xml, itemTag, cursor, xml.size(), &nextPos);
            if (block.empty() || nextPos <= cursor) break;
            cursor = nextPos;

            std::string itemTitle = stripCdataAndCleanText(extractTagContentFast(block, "title", 0, block.size()));
            std::string itemLink = cleanUrlString(extractAtomOrRssLink(block));
            std::string itemDesc = extractTagContentFast(block, "description", 0, block.size());
            if (itemDesc.empty()) itemDesc = extractTagContentFast(block, "summary", 0, block.size());
            if (itemDesc.empty()) itemDesc = extractTagContentFast(block, "content", 0, block.size());
            itemDesc = stripCdataAndCleanText(itemDesc);

            if (!itemTitle.empty()) {
                perFeedCount++;
                bool isUnreadNew = itemLink.empty() || (readUrls.find(itemLink) == readUrls.end());
                combined.push_back({ subCat, sub.title, itemTitle, itemLink, itemDesc, isUnreadNew });
            }
        }
    }

    std::vector<std::string> categoryOrder;
    for (const auto& item : combined) {
        if (std::find(categoryOrder.begin(), categoryOrder.end(), item.category) == categoryOrder.end()) {
            categoryOrder.push_back(item.category);
        }
    }

    std::stable_sort(combined.begin(), combined.end(), [&](const AggregatedFeedItem& a, const AggregatedFeedItem& b) {
        if (a.category != b.category) {
            auto idxA = std::find(categoryOrder.begin(), categoryOrder.end(), a.category) - categoryOrder.begin();
            auto idxB = std::find(categoryOrder.begin(), categoryOrder.end(), b.category) - categoryOrder.begin();
            return idxA < idxB;
        }
        return a.isNew && !b.isNew;
        });

    return combined;
}

void renderCombinedFeedDigest(
    const std::vector<AggregatedFeedItem>& items,
    const std::string& digestTitle,
    std::vector<LinkItem>& pageLinks,
    std::string& outTitle,
    std::string& outPlainContent
) {
    outTitle = digestTitle;
    articleStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
    syncRowShortsFromInts();
    std::cout << CYAN << BOLD << outTitle << RESET << g_theme.bgScreen << "\n";
    printFestiveRule(std::min<size_t>(90, outTitle.length()));
    std::cout << "\n";

    if (items.empty()) {
        std::cout << GRAY << "  No articles found in your subscribed feeds.\n\n" << RESET << g_theme.bgScreen;
        return;
    }

    std::string currentCatHeader = "";
    int count = 0;
    for (const auto& item : items) {
        if (item.category != currentCatHeader) {
            currentCatHeader = item.category;
            if (isFestiveTheme()) {
                printFestiveRule(44, "  ");
                std::cout << YELLOW << BOLD << "  * [" << currentCatHeader << "] *" << RESET << g_theme.bgScreen << "\n";
                printFestiveRule(44, "  ");
                std::cout << "\n";
            }
            else {
                std::cout << YELLOW << BOLD << "  === [" << currentCatHeader << "] ===" << RESET << g_theme.bgScreen << "\n\n";
            }
            outPlainContent += "=== [" + currentCatHeader + "] ===\n\n";
        }

        count++;
        std::cout << "  " << YELLOW << BOLD << count << ". ";
        if (item.isNew) {
            std::cout << GREEN << BOLD << "[NEW] " << RESET << g_theme.bgScreen << CYAN << "[" << item.feedName << "] " << LINK_TEXT << item.title << RESET << g_theme.bgScreen << "\n";
            outPlainContent += std::to_string(count) + ". [NEW] [" + item.feedName + "] " + item.title + "\n";
        }
        else {
            std::cout << BLUE << "[READ] " << CYAN << "[" << item.feedName << "] " << LINK_TEXT << item.title << RESET << g_theme.bgScreen << "\n";
            outPlainContent += std::to_string(count) + ". [READ] [" + item.feedName + "] " + item.title + "\n";
        }

        if (!item.desc.empty()) {
            std::string shortDesc = (item.desc.length() > 240) ? (item.desc.substr(0, 237) + "...") : item.desc;
            printWrapped(shortDesc, 86, "     ", GRAY);
            outPlainContent += "   " + shortDesc + "\n";
        }
        std::cout << "\n";
        outPlainContent += "\n";

        std::string cleanedLink = cleanUrlString(item.link);
        if (!cleanedLink.empty()) {
            pageLinks.push_back({ "[" + item.feedName + "] " + item.title, cleanedLink });
        }
    }
}

void backgroundFeedPoller() {
    int elapsedSeconds = 0;
    const int pollIntervalSeconds = 600;

    while (!g_stopFeedThread) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if (!g_autoUpdateEnabled) {
            elapsedSeconds = 0;
            continue;
        }

        elapsedSeconds++;
        if (elapsedSeconds >= pollIntervalSeconds) {
            elapsedSeconds = 0;
            std::vector<AggregatedFeedItem> latest = fetchAllSubscribedFeeds();
            int unreadNewCount = 0;
            for (const auto& item : latest) {
                if (item.isNew) unreadNewCount++;
            }
            {
                std::lock_guard<std::mutex> lock(g_feedMutex);
                g_cachedDigestItems = latest;
            }
            g_newFeedItemsCount = unreadNewCount;
        }
    }
}

// --- HTML Web Page Parser ---
void parseHtmlPage(std::string html, const std::string& baseUrl, std::vector<LinkItem>& pageLinks, std::string& outTitle, std::string& outPlainContent, bool readerMode = false) {
    html = std::regex_replace(html, std::regex("<(script|style|noscript|template|svg)[^>]*>[\\s\\S]*?</\\1>", std::regex::icase), "");

    std::smatch titleMatch;
    if (std::regex_search(html, titleMatch, std::regex("<title[^>]*>([\\s\\S]*?)</title>", std::regex::icase))) {
        outTitle = stripHtmlTagsQuoteAware(titleMatch[1].str());
        outTitle = std::regex_replace(outTitle, std::regex("\\s+"), " ");
    }
    if (outTitle.empty()) outTitle = "Web Page";

    if (readerMode) {
        html = applyReaderModeFilter(html);
    }

    std::regex linkRegex("<a\\s+[^>]*href=[\"']([^\"'#]+)[\"'][^>]*>([\\s\\S]*?)</a>", std::regex::icase);
    auto linksBegin = std::sregex_iterator(html.begin(), html.end(), linkRegex);
    auto linksEnd = std::sregex_iterator();
    for (auto it = linksBegin; it != linksEnd; ++it) {
        std::string href = cleanUrlString((*it)[1].str());
        std::string text = stripHtmlTagsQuoteAware((*it)[2].str());
        text = std::regex_replace(text, std::regex("\\s+"), " ");
        text.erase(0, text.find_first_not_of(" "));
        if (!text.empty()) text.erase(text.find_last_not_of(" ") + 1);

        if (text.length() < 2 || href.rfind("javascript:", 0) == 0 || href.rfind("mailto:", 0) == 0) continue;

        if (href.rfind("//", 0) == 0) href = "https:" + href;
        else if (href[0] == '/') href = baseUrl + href;
        else if (href.find("://") == std::string::npos) href = baseUrl + "/" + href;

        bool dup = false;
        for (const auto& existing : pageLinks) {
            if (existing.url == href) { dup = true; break; }
        }
        if (!dup) pageLinks.push_back({ text, href });
    }

    if (!readerMode) {
        std::smatch bannerMatch;
        if (std::regex_search(html, bannerMatch, std::regex("<(div|section|aside)[^>]*(class|id|role)=[\"'][^\"']*(banner|announcement|alert|notice|callout)[^\"']*[\"'][^>]*>([\\s\\S]*?)</\\1>", std::regex::icase))) {
            std::string bText = stripHtmlTagsQuoteAware(bannerMatch[4].str());
            bText = std::regex_replace(bText, std::regex("\\s+"), " ");
            if (bText.length() > 15 && bText.length() < 320 && !isFrameworkJunkLine(bText)) {
                printBannerBox(bText);
            }
        }
    }

    articleStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
    syncRowShortsFromInts();
    std::cout << CYAN << BOLD << outTitle << RESET << g_theme.bgScreen;
    if (readerMode) {
        std::cout << "  " << GREEN << BOLD << "[READER MODE]" << RESET << g_theme.bgScreen;
    }
    std::cout << "\n";
    printFestiveRule(std::min<size_t>(90, outTitle.length() + (readerMode ? 15 : 0)));
    std::cout << "\n";

    std::string processedHtml = html;
    std::smatch mainMatch;
    if (std::regex_search(processedHtml, mainMatch, std::regex("<(article|main|h1)\\b[^>]*>", std::regex::icase))) {
        processedHtml.insert(mainMatch.position(), "\n[[ARTICLE_BODY_START]]\n");
    }

    std::vector<std::string> codeBlocks;
    std::regex preRegex("<pre[^>]*>([\\s\\S]*?)</pre>", std::regex::icase);
    std::string tempHtml;
    size_t lastPos = 0;
    for (auto it = std::sregex_iterator(processedHtml.begin(), processedHtml.end(), preRegex); it != std::sregex_iterator(); ++it) {
        tempHtml += processedHtml.substr(lastPos, it->position() - lastPos);
        std::string codeBody = stripHtmlTagsQuoteAware((*it)[1].str());
        codeBlocks.push_back(codeBody);
        tempHtml += "\n[[CODE_BLOCK_" + std::to_string(codeBlocks.size() - 1) + "]]\n";
        lastPos = it->position() + it->length();
    }
    tempHtml += processedHtml.substr(lastPos);

    tempHtml = std::regex_replace(tempHtml, std::regex("</(p|div|h[1-6]|li|tr|blockquote|br)>", std::regex::icase), "\n");
    tempHtml = std::regex_replace(tempHtml, std::regex("<br\\s*/?>", std::regex::icase), "\n");
    std::string plainText = stripHtmlTagsQuoteAware(tempHtml);

    std::istringstream stream(plainText);
    std::string line;
    while (std::getline(stream, line)) {
        line = std::regex_replace(line, std::regex("[ \\t]+"), " ");
        line.erase(0, line.find_first_not_of(" \r\n"));
        if (!line.empty()) line.erase(line.find_last_not_of(" \r\n") + 1);

        if (line.empty() || isFrameworkJunkLine(line)) continue;

        if (line == "[[ARTICLE_BODY_START]]") {
            continue;
        }

        if (line.rfind("[[CODE_BLOCK_", 0) == 0) {
            size_t endBracket = line.find("]]");
            if (endBracket != std::string::npos) {
                int idx = std::stoi(line.substr(13, endBracket - 13));
                if (idx >= 0 && idx < static_cast<int>(codeBlocks.size())) {
                    printCodeBox(codeBlocks[idx]);
                    outPlainContent += "\n--- CODE ---\n" + codeBlocks[idx] + "\n------------\n\n";
                }
            }
        }
        else {
            printWrapped(line, 90, "  ", WHITE);
            std::cout << "\n";
            outPlainContent += line + "\n\n";
        }
    }
}

void writeMainPromptAtRow(int rowInt, const std::string& typedSoFar = "", bool updateRowRecord = false) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return;

    if (updateRowRecord) {
        g_promptRowInt = std::max<int>(0, rowInt);
    }
    syncRowShortsFromInts();

    COORD promptCoord = { 0, g_promptRow };
    DWORD rowCells = static_cast<DWORD>(csbi.dwSize.X);
    DWORD written = 0;
    WORD attr = currentConsoleAttribute();
    FillConsoleOutputCharacterA(hOut, ' ', rowCells, promptCoord, &written);
    FillConsoleOutputAttribute(hOut, attr, rowCells, promptCoord, &written);

    SetConsoleCursorPosition(hOut, promptCoord);
    std::cout << g_theme.bgScreen << "\033[2K" << GREEN << "  Select option > " << RESET << g_theme.bgScreen << INPUT_TEXT << typedSoFar << RESET << g_theme.bgScreen << std::flush;
}

// --- Paginated Links & Navigation Menu Renderer ---
void renderNavigationMenu(
    const std::vector<LinkItem>& pageLinks,
    int linkPage,
    bool expandAllLinks,
    const std::vector<std::string>& history,
    int historyIndex,
    bool readerMode,
    bool forceRedraw = false
) {
    if (g_menuRenderedForCurrentView && !forceRedraw) {
        writeMainPromptAtRow(g_promptRowInt, "", false);
        return;
    }

    if (g_recorderPtr) g_recorderPtr->syncWidth();
    syncRowShortsFromInts();
    clearBufferFromRow(menuStartRowInt);

    if (static_cast<size_t>(menuStartRowInt) < recordedLines.size()) {
        recordedLines.resize(static_cast<size_t>(menuStartRowInt) + 1);
        recordedLines.back().clear();
        recordedCol = 0;
        inAnsiSeq = false;
    }

    std::string boxRule = isFestiveTheme() ? buildFestiveStrandString(60, false) : std::string(60, '-');
    std::cout << CYAN << "+" << boxRule << CYAN << "+\n"
        << "| " << WHITE << BOLD << "PAGE LINKS & NAVIGATION" << CYAN << "                                    |\n"
        << "+" << boxRule << CYAN << "+\n" << RESET << g_theme.bgScreen;

    int totalLinks = static_cast<int>(pageLinks.size());
    if (totalLinks == 0) {
        std::cout << GRAY << "  No clickable links found on this page.\n" << RESET << g_theme.bgScreen;
    }
    else {
        int pageSize = 50;
        int totalPages = std::max<int>(1, (totalLinks + pageSize - 1) / pageSize);
        int safePage = std::max<int>(0, std::min<int>(linkPage, totalPages - 1));
        int startIdx = expandAllLinks ? 0 : (safePage * pageSize);
        int endIdx = expandAllLinks ? totalLinks : std::min<int>(totalLinks, startIdx + pageSize);

        for (int i = startIdx; i < endIdx; ++i) {
            std::cout << "  " << CYAN << "[" << (i + 1) << "] " << RESET << g_theme.bgScreen << LINK_TEXT << pageLinks[i].title << RESET << g_theme.bgScreen << "\n";
        }

        if (!expandAllLinks && totalLinks > pageSize) {
            std::cout << GRAY << "  Showing links " << (startIdx + 1) << "-" << endIdx << " of " << totalLinks
                << " (Page " << (safePage + 1) << "/" << totalPages << ")  "
                << CYAN << "[,]" << GRAY << " Prev 50  "
                << CYAN << "[.]" << GRAY << " Next 50  "
                << CYAN << "[E]" << GRAY << " Show All\n" << RESET << g_theme.bgScreen;
        }
    }

    std::string activeBgName = (g_activeBgIndex >= 0 && g_activeBgIndex < static_cast<int>(g_backgrounds.size()))
        ? g_backgrounds[g_activeBgIndex].name
        : "Default";

    std::cout << GRAY << "  ----------------------------------------------------------\n" << RESET << g_theme.bgScreen;
    if (historyIndex > 0 && historyIndex < static_cast<int>(history.size())) {
        std::cout << "  " << YELLOW << "[P]" << WHITE << " Previous: " << GRAY << history[historyIndex - 1] << RESET << g_theme.bgScreen << "\n";
    }
    if (historyIndex >= 0 && historyIndex + 1 < static_cast<int>(history.size())) {
        std::cout << "  " << YELLOW << "[F]" << WHITE << " Forward:  " << GRAY << history[historyIndex + 1] << RESET << g_theme.bgScreen << "\n";
    }
    std::cout << "  " << CYAN << "[A]" << WHITE << " Article   "
        << CYAN << "[I]" << WHITE << " Reader: " << (readerMode ? (GREEN + "ON ") : (GRAY + "OFF")) << WHITE << "  "
        << CYAN << "[T]" << WHITE << " Top   "
        << CYAN << "[B]" << WHITE << " Bottom   "
        << CYAN << "[L]" << WHITE << " Links\n"
        << "  " << CYAN << "[/word]" << WHITE << " Find   "
        << CYAN << "[F3]" << WHITE << " Next   "
        << GREEN << "[M]" << WHITE << " Bookmark  "
        << GREEN << "[K]" << WHITE << " Bookmarks  "
        << GREEN << "[W]" << WHITE << " Print\n"
        << "  " << GREEN << "[D]" << WHITE << " Feeds";
    int pendingNew = g_newFeedItemsCount.load();
    if (pendingNew > 0) {
        std::cout << GREEN << BOLD << " (" << pendingNew << " NEW)" << RESET << g_theme.bgScreen;
    }
    std::cout << "  " << CYAN << "[O]" << WHITE << " Auto-RSS: "
        << (g_autoUpdateEnabled.load() ? (GREEN + "ON ") : (GRAY + "OFF")) << WHITE << "  "
        << CYAN << "[C]" << WHITE << " Theme: " << YELLOW << g_theme.name << RESET << g_theme.bgScreen << "  "
        << CYAN << "[G]" << WHITE << " BG: " << YELLOW << activeBgName << RESET << g_theme.bgScreen << "\n"
        << "  " << GREEN << "[S]" << WHITE << " Save   "
        << GREEN << "[R]" << WHITE << " Saved   "
        << GREEN << "[N]" << WHITE << " New URL   "
        << CYAN << "[U]" << WHITE << " Full URL   "
        << YELLOW << "[X]" << WHITE << " Exit\n"
        << GRAY << "  (Up/Down/PgUp/PgDn to scroll)\n\n" << RESET << g_theme.bgScreen << std::flush;

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbiEnd;
    int actualPromptRow = std::max<int>(menuStartRowInt, static_cast<int>(recordedLines.size()) - 1);
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbiEnd)) {
        actualPromptRow = std::max<int>(menuStartRowInt, static_cast<int>(csbiEnd.dwCursorPosition.Y));
    }
    writeMainPromptAtRow(actualPromptRow, "", true);
    g_menuRenderedForCurrentView = true;
}

template <typename ItemContainer>
size_t renameCategoryInItems(ItemContainer& items, const std::string& oldCategory, const std::string& newCategory) {
    size_t updatedCount = 0;
    for (auto& item : items) {
        std::string currentCat = item.category.empty() ? "General" : item.category;
        if (currentCat == oldCategory) {
            item.category = newCategory;
            ++updatedCount;
        }
    }
    return updatedCount;
}

bool promptRenameCategory(
    const std::vector<std::string>& existingCategories,
    std::string& outOldCategory,
    std::string& outNewCategory
) {
    if (existingCategories.empty()) {
        std::cout << "  " << YELLOW << "No categories available to rename.\n" << RESET << g_theme.bgScreen;
        return false;
    }

    std::cout << "\n  " << CYAN << "Select category # to rename (or Enter to cancel) > " << RESET << g_theme.bgScreen << std::flush;
    std::string pickStr = readLineThemed();
    pickStr.erase(0, pickStr.find_first_not_of(" \t\r\n"));
    if (!pickStr.empty()) pickStr.erase(pickStr.find_last_not_of(" \t\r\n") + 1);
    if (pickStr.empty()) return false;

    int catIdx = 0;
    try {
        catIdx = std::stoi(pickStr);
    }
    catch (...) {
        std::cout << "  " << YELLOW << "Invalid selection.\n" << RESET << g_theme.bgScreen;
        return false;
    }

    if (catIdx < 1 || catIdx > static_cast<int>(existingCategories.size())) {
        std::cout << "  " << YELLOW << "Category number out of range.\n" << RESET << g_theme.bgScreen;
        return false;
    }

    std::string sourceCat = existingCategories[catIdx - 1];

    while (true) {
        std::cout << "  " << CYAN << "New name for '" << YELLOW << sourceCat << CYAN << "' (or Enter to cancel): " << RESET << g_theme.bgScreen << std::flush;
        std::string rawNew = readLineThemed();
        rawNew.erase(0, rawNew.find_first_not_of(" \t\r\n"));
        if (!rawNew.empty()) rawNew.erase(rawNew.find_last_not_of(" \t\r\n") + 1);
        if (rawNew.empty()) return false;

        std::string resolvedNew = matchExistingCategoryCaseInsensitive(rawNew, existingCategories);

        std::cout << "  " << YELLOW << "Rename '" << sourceCat << "' -> '" << BOLD << resolvedNew << RESET << g_theme.bgScreen << YELLOW << "'? (y/n): " << RESET << g_theme.bgScreen << std::flush;
        while (true) {
            int key = _getch();
            if (key == 'y' || key == 'Y') {
                std::cout << static_cast<char>(key) << "\n";
                outOldCategory = sourceCat;
                outNewCategory = resolvedNew;
                return true;
            }
            if (key == 'n' || key == 'N') {
                std::cout << static_cast<char>(key) << "\n";
                break;
            }
        }
    }
}

void pushHistoryEntry(std::vector<std::string>& history, int& historyIndex, const std::string& entry) {
    if (entry.empty()) return;
    if (historyIndex < 0 || history[historyIndex] != entry) {
        if (historyIndex + 1 < static_cast<int>(history.size())) {
            history.erase(history.begin() + historyIndex + 1, history.end());
        }
        history.push_back(entry);
        historyIndex = static_cast<int>(history.size()) - 1;
    }
}

int main() {
    initConsoleMode();
    CoutRecorder recorder(std::cout.rdbuf());
    g_recorderPtr = &recorder;
    std::cout.rdbuf(&recorder);

    curl_global_init(CURL_GLOBAL_DEFAULT);

    std::thread feedWorker(backgroundFeedPoller);

    std::vector<std::string> history;
    int historyIndex = -1;
    bool isHistoryNav = false;
    bool isRerenderOnly = false;

    SessionState initialSession = loadSessionState();
    bool readerMode = initialSession.readerMode;
    g_autoUpdateEnabled = initialSession.autoRss;
    applyThemeAndBackground(initialSession.themeIndex, initialSession.bgIndex);

    std::string nextUrl = "";
    std::string currentActiveUrl = "";
    std::string discoveredFeedOnPage = "";
    bool currentPageIsFeed = false;
    bool nextFeedIsSubscribed = false;
    bool isStartupMenu = true;

    while (true) {
        std::string inputUrl = "";
        std::string currentPageTitle = "Main Menu";
        std::string currentPageContent = "";
        std::vector<LinkItem> pageLinks;
        bool isOfflineArticleView = false;
        discoveredFeedOnPage = "";
        currentPageIsFeed = false;

        lastSearchRow = -1;
        lastSearchCol = -1;
        lastMatchedOriginal = "";
        lastSearchTerm = "";

        if (isStartupMenu) {
            clearScreenWithTheme();
            resetRecordedScreen();

            std::string lastUrl = loadSessionState().lastUrl;
            std::string titleRule = isFestiveTheme() ? buildFestiveStrandString(60, false) : std::string(60, '-');
            std::cout << CYAN << "+" << titleRule << CYAN << "+\n"
                << "| " << WHITE << BOLD << "C++ CONSOLE WEB & RSS READER" << CYAN << "                               |\n"
                << "+" << titleRule << CYAN << "+\n" << RESET << g_theme.bgScreen;
            if (!lastUrl.empty()) {
                std::cout << "  " << YELLOW << "[Z]" << WHITE << " Resume Last Session: " << GRAY << lastUrl << RESET << g_theme.bgScreen << "\n\n";
            }
            else {
                std::cout << "\n";
            }

            articleStartRowInt = 0;
            menuStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
            syncRowShortsFromInts();
            renderNavigationMenu(pageLinks, 0, false, history, historyIndex, readerMode, true);
            scrollToRow(0);
            isStartupMenu = false;
        }
        else {
            if (!nextUrl.empty()) {
                inputUrl = nextUrl;
                nextUrl = "";
            }
            else {
                clearScreenWithTheme();
                resetRecordedScreen();
                std::string urlRule = isFestiveTheme() ? buildFestiveStrandString(60, false) : std::string(60, '-');
                std::cout << CYAN << "\n+" << urlRule << CYAN << "+\n"
                    << "| " << WHITE << BOLD << "Enter Website or RSS URL" << RESET << g_theme.bgScreen << GRAY << " (or type 'exit' to quit)" << CYAN << "           |\n"
                    << "+" << urlRule << CYAN << "+\n" << RESET << g_theme.bgScreen
                    << GREEN << "  > " << RESET << g_theme.bgScreen << INPUT_TEXT << std::flush;
                inputUrl = readLineThemed();
                inputUrl.erase(0, inputUrl.find_first_not_of(" \t\r\n"));
                if (!inputUrl.empty()) inputUrl.erase(inputUrl.find_last_not_of(" \t\r\n") + 1);
                if (inputUrl.empty()) continue;
                if (inputUrl == "exit" || inputUrl == "EXIT") break;
            }

            if (inputUrl == "feeds://combined-digest") {
                std::vector<FeedSubscription> subs = loadFeedSubscriptions();
                clearScreenWithTheme();
                resetRecordedScreen();
                std::cout << "\n  " << CYAN << "Fetching latest headlines from " << subs.size() << " subscribed feed(s)..." << RESET << g_theme.bgScreen << std::flush;

                std::vector<AggregatedFeedItem> items;
                try {
                    items = fetchAllSubscribedFeeds();
                }
                catch (...) {
                    items.clear();
                }
                {
                    std::lock_guard<std::mutex> lock(g_feedMutex);
                    g_cachedDigestItems = items;
                }

                clearScreenWithTheme();
                resetRecordedScreen();

                if (!isHistoryNav) {
                    pushHistoryEntry(history, historyIndex, inputUrl);
                }
                isHistoryNav = false;
                isRerenderOnly = false;

                currentActiveUrl = "";
                currentPageTitle = "Subscribed Feeds Digest";
                currentPageContent = "";
                pageLinks.clear();
                isOfflineArticleView = true;

                printBrowserHeader("Subscribed RSS Feeds Digest (" + std::to_string(subs.size()) + " feeds)", true, false);
                renderCombinedFeedDigest(items, "Subscribed Feeds - Latest Headlines", pageLinks, currentPageTitle, currentPageContent);

                std::cout << "\n";
                menuStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
                syncRowShortsFromInts();
                renderNavigationMenu(pageLinks, 0, false, history, historyIndex, readerMode, true);
                scrollToRow(articleStartRowInt);
            }
            else if (inputUrl.rfind("feeds://category/", 0) == 0) {
                std::string chosenCat = inputUrl.substr(17);
                clearScreenWithTheme();
                resetRecordedScreen();
                std::cout << "\n  " << CYAN << "Fetching latest headlines for [" << chosenCat << "]..." << RESET << g_theme.bgScreen << std::flush;

                std::vector<AggregatedFeedItem> items = fetchAllSubscribedFeeds(chosenCat);

                clearScreenWithTheme();
                resetRecordedScreen();

                if (!isHistoryNav) {
                    pushHistoryEntry(history, historyIndex, inputUrl);
                }
                isHistoryNav = false;
                isRerenderOnly = false;

                currentActiveUrl = "";
                currentPageTitle = "Feeds: " + chosenCat;
                currentPageContent = "";
                pageLinks.clear();
                isOfflineArticleView = true;

                printBrowserHeader("Subscribed RSS Feeds - Category: " + chosenCat, true, false);
                renderCombinedFeedDigest(items, "Category Digest: " + chosenCat, pageLinks, currentPageTitle, currentPageContent);

                std::cout << "\n";
                menuStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
                syncRowShortsFromInts();
                renderNavigationMenu(pageLinks, 0, false, history, historyIndex, readerMode, true);
                scrollToRow(articleStartRowInt);
            }
            else {
                if (inputUrl.find("://") == std::string::npos) {
                    inputUrl = "https://" + inputUrl;
                }
                inputUrl = cleanUrlString(inputUrl);

                clearScreenWithTheme();
                resetRecordedScreen();

                bool fetchOk = true;
                if (!isRerenderOnly) {
                    fetchOk = fetchAndParseHtml(inputUrl, "page.html");
                    if (!fetchOk && inputUrl.rfind("https://", 0) == 0) {
                        std::string httpFallback = "http://" + inputUrl.substr(8);
                        if (fetchAndParseHtml(httpFallback, "page.html")) {
                            inputUrl = httpFallback;
                            fetchOk = true;
                        }
                    }
                }
                bool isSecure = fetchOk && (inputUrl.find("https://") == 0);

                printBrowserHeader(inputUrl, isSecure, readerMode);
                if (!fetchOk) {
                    std::cout << "  " << YELLOW << "Failed to load URL (connection or SSL verification error).\n\n" << RESET << g_theme.bgScreen;
                    articleStartRowInt = 0;
                    syncRowShortsFromInts();
                    isHistoryNav = false;
                    isRerenderOnly = false;
                }
                else {
                    currentActiveUrl = inputUrl;

                    if (!isHistoryNav && !isRerenderOnly) {
                        pushHistoryEntry(history, historyIndex, inputUrl);
                    }
                    isHistoryNav = false;
                    isRerenderOnly = false;

                    saveSessionState(inputUrl, readerMode, g_autoUpdateEnabled.load(), g_activeThemeIndex, g_activeBgIndex);

                    std::string baseUrl = inputUrl;
                    size_t first_slash = baseUrl.find("/", 8);
                    if (first_slash != std::string::npos) {
                        baseUrl = baseUrl.substr(0, first_slash);
                    }

                    std::ifstream checkFile("page.html");
                    std::string headContent((std::istreambuf_iterator<char>(checkFile)), std::istreambuf_iterator<char>());
                    checkFile.close();

                    bool isRssFeed = (inputUrl.find(".xml") != std::string::npos ||
                        inputUrl.find(".rss") != std::string::npos ||
                        inputUrl.find("/rss") != std::string::npos ||
                        inputUrl.find("/feed") != std::string::npos ||
                        headContent.find("<rss") != std::string::npos ||
                        headContent.find("<feed") != std::string::npos);

                    currentPageIsFeed = isRssFeed;
                    if (isRssFeed) {
                        nextFeedIsSubscribed = false;
                        parseRssFeed(headContent, pageLinks, currentPageTitle, currentPageContent);
                    }
                    else {
                        nextFeedIsSubscribed = false;
                        discoveredFeedOnPage = discoverRssFeedUrl(headContent, baseUrl);
                        parseHtmlPage(headContent, baseUrl, pageLinks, currentPageTitle, currentPageContent, readerMode);
                    }
                }

                std::cout << "\n";
                menuStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
                syncRowShortsFromInts();
                renderNavigationMenu(pageLinks, 0, false, history, historyIndex, readerMode, true);
                scrollToRow(articleStartRowInt);
            }
        }

        int linkPage = 0;
        bool expandAllLinks = false;
        int lastShownNewBadge = g_newFeedItemsCount.load();

        while (true) {
            std::string choice = "";

            while (true) {
                while (!_kbhit()) {
                    if (g_autoUpdateEnabled.load() && g_newFeedItemsCount.load() != lastShownNewBadge && choice.empty()) {
                        lastShownNewBadge = g_newFeedItemsCount.load();
                        CONSOLE_SCREEN_BUFFER_INFO csbiKeep;
                        int savedTop = 0;
                        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbiKeep)) {
                            savedTop = static_cast<int>(csbiKeep.srWindow.Top);
                        }
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                        scrollToRow(savedTop);
                    }
                    Sleep(50);
                }

                int ch = _getch();
                if (ch == 0 || ch == 224) {
                    int ext = _getch();
                    if (ext == 72) scrollBy(-3);
                    else if (ext == 80) scrollBy(3);
                    else if (ext == 73) scrollBy(-20);
                    else if (ext == 81) scrollBy(20);
                    else if (ext == 61) {
                        if (!lastSearchTerm.empty()) {
                            if (!searchInPage(lastSearchTerm, menuStartRowInt)) {
                                scrollToRow(menuStartRowInt);
                                HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                                CONSOLE_SCREEN_BUFFER_INFO csbi;
                                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                                }
                                std::cout << YELLOW << "  End of page reached for: " << lastSearchTerm << "          " << RESET << g_theme.bgScreen << std::flush;
                            }
                        }
                    }
                }
                else if (choice.empty() && (ch == 'l' || ch == 'L')) {
                    scrollToRow(menuStartRowInt);
                }
                else if (choice.empty() && (ch == 'a' || ch == 'A')) {
                    int topWithSpace = (articleStartRowInt > 0) ? (articleStartRowInt - 1) : 0;
                    scrollToRow(topWithSpace);
                }
                else if (choice.empty() && (ch == 't' || ch == 'T')) {
                    scrollToRow(0);
                }
                else if (choice.empty() && (ch == 'b' || ch == 'B')) {
                    CONSOLE_SCREEN_BUFFER_INFO csbiBottom;
                    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbiBottom)) {
                        int winHeight = std::max<int>(1, static_cast<int>(csbiBottom.srWindow.Bottom) - static_cast<int>(csbiBottom.srWindow.Top));
                        scrollToRow(std::max<int>(0, g_promptRowInt - winHeight + 1));
                    }
                }
                else if (choice.empty() && (ch == 'i' || ch == 'I')) {
                    readerMode = !readerMode;
                    saveSessionState(loadSessionState().lastUrl, readerMode, g_autoUpdateEnabled.load(), g_activeThemeIndex, g_activeBgIndex);
                    if (!currentActiveUrl.empty() && !isOfflineArticleView) {
                        nextUrl = currentActiveUrl;
                        isRerenderOnly = true;
                        choice = "toggle_reader";
                        break;
                    }
                    else {
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                    }
                }
                else if (choice.empty() && (ch == 'o' || ch == 'O')) {
                    bool newState = !g_autoUpdateEnabled.load();
                    g_autoUpdateEnabled = newState;
                    saveSessionState(loadSessionState().lastUrl, readerMode, newState, g_activeThemeIndex, g_activeBgIndex);
                    renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                    scrollToRow(menuStartRowInt);
                    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                    CONSOLE_SCREEN_BUFFER_INFO csbi;
                    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                        SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                    }
                    if (newState) {
                        std::cout << "  " << GREEN << "Auto-RSS background updates ENABLED (checks feeds every 10 min)." << RESET << g_theme.bgScreen << std::flush;
                    }
                    else {
                        std::cout << "  " << YELLOW << "Auto-RSS background updates DISABLED (manual refresh via [D])." << RESET << g_theme.bgScreen << std::flush;
                    }
                    writeMainPromptAtRow(g_promptRowInt, "", false);
                }
                else if (choice.empty() && (ch == 'c' || ch == 'C')) {
                    choice = "theme";
                    break;
                }
                else if (choice.empty() && (ch == 'g' || ch == 'G')) {
                    int nextBg = (g_activeBgIndex + 1) % static_cast<int>(g_backgrounds.size());
                    applyThemeAndBackground(g_activeThemeIndex, nextBg);
                    SessionState curState = loadSessionState();
                    saveSessionState(curState.lastUrl, readerMode, g_autoUpdateEnabled.load(), g_activeThemeIndex, g_activeBgIndex);

                    if (!currentActiveUrl.empty() && !isOfflineArticleView) {
                        nextUrl = currentActiveUrl;
                        isRerenderOnly = true;
                        choice = "toggle_bg";
                        break;
                    }
                    else {
                        clearScreenWithTheme();
                        resetRecordedScreen();
                        if (isStartupMenu) {
                            std::string titleRule = isFestiveTheme() ? buildFestiveStrandString(60, false) : std::string(60, '-');
                            std::cout << CYAN << "+" << titleRule << CYAN << "+\n"
                                << "| " << WHITE << BOLD << "C++ CONSOLE WEB & RSS READER" << CYAN << "                               |\n"
                                << "+" << titleRule << CYAN << "+\n\n" << RESET << g_theme.bgScreen;
                        }
                        menuStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
                        syncRowShortsFromInts();
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                        scrollToRow(menuStartRowInt);
                        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                        CONSOLE_SCREEN_BUFFER_INFO csbi;
                        if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                            SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                        }
                        std::cout << "  " << GREEN << "Background -> " << g_backgrounds[g_activeBgIndex].name << RESET << g_theme.bgScreen << std::flush;
                        writeMainPromptAtRow(g_promptRowInt, "", false);
                    }
                }
                else if (choice.empty() && ch == ',') {
                    if (!expandAllLinks && linkPage > 0) {
                        linkPage--;
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                        scrollToRow(menuStartRowInt);
                    }
                    else {
                        scrollToRow(menuStartRowInt);
                    }
                }
                else if (choice.empty() && ch == '.') {
                    int totalPages = std::max<int>(1, (static_cast<int>(pageLinks.size()) + 49) / 50);
                    if (!expandAllLinks && linkPage + 1 < totalPages) {
                        linkPage++;
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                        scrollToRow(menuStartRowInt);
                    }
                }
                else if (choice.empty() && (ch == 'e' || ch == 'E')) {
                    if (!expandAllLinks && pageLinks.size() > 50) {
                        expandAllLinks = true;
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                        scrollToRow(menuStartRowInt);
                    }
                }
                else if (choice.empty() && (ch == 'p' || ch == 'P')) {
                    if (historyIndex > 0) {
                        choice = "back";
                        break;
                    }
                }
                else if (choice.empty() && (ch == 'f' || ch == 'F')) {
                    if (historyIndex >= 0 && historyIndex + 1 < static_cast<int>(history.size())) {
                        choice = "forward";
                        break;
                    }
                }
                else if (choice.empty() && (ch == 'z' || ch == 'Z')) {
                    std::string lastUrl = loadSessionState().lastUrl;
                    if (!lastUrl.empty()) {
                        nextUrl = lastUrl;
                        choice = "resume";
                        break;
                    }
                }
                else if (choice.empty() && (ch == 'x' || ch == 'X')) {
                    choice = "x";
                    break;
                }
                else if (ch == '\r') {
                    break;
                }
                else if (ch == '\b') {
                    if (!choice.empty()) {
                        choice.pop_back();
                        writeMainPromptAtRow(g_promptRowInt, choice, false);
                    }
                }
                else if (isprint(ch)) {
                    choice += static_cast<char>(ch);
                    writeMainPromptAtRow(g_promptRowInt, choice, false);
                }
            }

            if (choice.empty()) {
                writeMainPromptAtRow(g_promptRowInt, "", false);
                continue;
            }

            if (choice == "resume" || choice == "toggle_reader" || choice == "toggle_bg") {
                break;
            }
            else if (choice == "u" || choice == "U") {
                scrollToRow(menuStartRowInt);
                HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                CONSOLE_SCREEN_BUFFER_INFO csbi;
                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                }
                std::cout << g_theme.bgScreen << "\033[J";
                if (currentActiveUrl.empty()) {
                    std::cout << "  " << YELLOW << "No active URL on this screen." << RESET << g_theme.bgScreen << std::flush;
                }
                else {
                    copyTextToClipboardWin32(currentActiveUrl);
                    std::cout << "  " << CYAN << "Full URL (copied to clipboard):\n"
                        << "  " << WHITE << BOLD << currentActiveUrl << RESET << g_theme.bgScreen << std::flush;
                }
                writeMainPromptAtRow(g_promptRowInt, "", false);
                continue;
            }
            else if (choice == "theme") {
                scrollToRow(menuStartRowInt);
                HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                CONSOLE_SCREEN_BUFFER_INFO csbi;
                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                }
                std::cout << g_theme.bgScreen << "\033[J\n" << CYAN << "  === COLOR THEMES (Active: " << YELLOW << g_theme.name << CYAN << ") ===\n" << RESET << g_theme.bgScreen;
                for (size_t i = 0; i < g_themes.size(); ++i) {
                    const auto& t = g_themes[i];
                    std::string previewLabelColor = t.white;
                    if (i == 1 && !isCurrentBackgroundLight()) {
                        previewLabelColor = "\033[38;2;255;255;255m";
                    }
                    else if (i != 1 && isCurrentBackgroundLight()) {
                        previewLabelColor = "\033[38;2;17;24;39m";
                    }
                    std::cout << "  " << CYAN << "[" << (i + 1) << "] "
                        << previewLabelColor << BOLD << t.name << RESET << g_theme.bgScreen << "  "
                        << t.cyan << "[Cyan]" << RESET << g_theme.bgScreen << " "
                        << t.blue << "[Blue]" << RESET << g_theme.bgScreen << " "
                        << t.green << "[Green]" << RESET << g_theme.bgScreen << " "
                        << t.yellow << "[Accent]" << RESET << g_theme.bgScreen << " "
                        << t.linkText << "[Link]" << RESET << g_theme.bgScreen
                        << (static_cast<int>(i) == g_activeThemeIndex ? (GREEN + "  <-- ACTIVE") : "")
                        << RESET << g_theme.bgScreen << "\n";
                }
                std::cout << "\n  " << GREEN << "Select theme # (or Enter to cancel) > " << RESET << g_theme.bgScreen << std::flush;

                std::string pickStr = readLineThemed();
                pickStr.erase(0, pickStr.find_first_not_of(" \t\r\n"));
                if (!pickStr.empty()) pickStr.erase(pickStr.find_last_not_of(" \t\r\n") + 1);

                if (!pickStr.empty()) {
                    try {
                        int sel = std::stoi(pickStr);
                        if (sel >= 1 && sel <= static_cast<int>(g_themes.size())) {
                            applyThemeByIndex(sel - 1);
                            SessionState curState = loadSessionState();
                            saveSessionState(curState.lastUrl, readerMode, g_autoUpdateEnabled.load(), g_activeThemeIndex, g_activeBgIndex);

                            if (!currentActiveUrl.empty() && !isOfflineArticleView) {
                                nextUrl = currentActiveUrl;
                                isRerenderOnly = true;
                                break;
                            }
                            else {
                                clearScreenWithTheme();
                                resetRecordedScreen();
                                if (isStartupMenu) {
                                    std::string titleRule = isFestiveTheme() ? buildFestiveStrandString(60, false) : std::string(60, '-');
                                    std::cout << CYAN << "+" << titleRule << CYAN << "+\n"
                                        << "| " << WHITE << BOLD << "C++ CONSOLE WEB & RSS READER" << CYAN << "                               |\n"
                                        << "+" << titleRule << CYAN << "+\n\n" << RESET << g_theme.bgScreen;
                                }
                                menuStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
                                syncRowShortsFromInts();
                                renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                                scrollToRow(menuStartRowInt);
                                HANDLE hOut2 = GetStdHandle(STD_OUTPUT_HANDLE);
                                CONSOLE_SCREEN_BUFFER_INFO csbi2;
                                if (hOut2 != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut2, &csbi2)) {
                                    SetConsoleCursorPosition(hOut2, { 0, clampToBufferRow(g_promptRowInt + 1, csbi2) });
                                }
                                std::cout << "  " << GREEN << "Saved theme '" << g_theme.name << "' to last_session.txt." << RESET << g_theme.bgScreen << std::flush;
                                writeMainPromptAtRow(g_promptRowInt, "", false);
                                continue;
                            }
                        }
                    }
                    catch (...) {}
                }

                renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                scrollToRow(menuStartRowInt);
                continue;
            }
            else if (choice == "x" || choice == "X") {
                scrollToRow(menuStartRowInt);
                HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                CONSOLE_SCREEN_BUFFER_INFO csbi;
                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                }
                std::cout << g_theme.bgScreen << "\033[J  " << YELLOW << "Exit program? (y/n): " << RESET << g_theme.bgScreen << std::flush;

                int confirm = _getch();
                if (confirm == 'y' || confirm == 'Y') {
                    g_stopFeedThread = true;
                    if (feedWorker.joinable()) feedWorker.join();
                    curl_global_cleanup();
                    return 0;
                }

                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                }
                std::cout << g_theme.bgScreen << "\033[J" << std::flush;
                writeMainPromptAtRow(g_promptRowInt, "", false);
                continue;
            }
            else if (choice == "d" || choice == "D") {
                while (true) {
                    std::vector<FeedSubscription> subs = loadFeedSubscriptions();
                    scrollToRow(menuStartRowInt);
                    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                    CONSOLE_SCREEN_BUFFER_INFO csbi;
                    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                        SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                    }
                    std::cout << g_theme.bgScreen << "\033[J\n" << CYAN << "  === RSS FEED SUBSCRIPTIONS (" << subs.size() << ") ===\n" << RESET << g_theme.bgScreen;

                    if (currentPageIsFeed && !currentActiveUrl.empty()) {
                        std::cout << "  " << GREEN << "[+] " << WHITE << "Subscribe to current feed (" << currentPageTitle << ")\n" << RESET << g_theme.bgScreen;
                    }
                    else if (!discoveredFeedOnPage.empty()) {
                        std::cout << "  " << GREEN << "[+] " << WHITE << "Subscribe to discovered site feed (" << discoveredFeedOnPage << ")\n" << RESET << g_theme.bgScreen;
                    }
                    std::cout << "  " << GREEN << "[A] " << WHITE << "Add a new RSS/Atom feed URL\n" << RESET << g_theme.bgScreen;

                    if (!subs.empty()) {
                        std::cout << "  " << YELLOW << "[0] " << BOLD << "Read Combined Feed Digest (All Categories)\n" << RESET << g_theme.bgScreen;
                        for (size_t i = 0; i < subs.size(); ++i) {
                            std::cout << "  " << CYAN << "[" << (i + 1) << "] " << YELLOW << "[" << subs[i].category << "] "
                                << WHITE << subs[i].title << GRAY << " (" << subs[i].url << ")\n" << RESET << g_theme.bgScreen;
                        }
                    }
                    else {
                        std::cout << GRAY << "  No feeds subscribed yet.\n" << RESET << g_theme.bgScreen;
                    }

                    std::cout << "\n  " << GREEN << "[0] All Digest, [C] Digest by Category, [RN] Rename Category, # Open Feed, [+] Subscribe, [A] Add URL, d# Unsubscribe, [R] Mark All Read, or Enter > " << RESET << g_theme.bgScreen << std::flush;
                    std::string feedCmd = readLineThemed();
                    feedCmd.erase(0, feedCmd.find_first_not_of(" \t\r\n"));
                    if (!feedCmd.empty()) feedCmd.erase(feedCmd.find_last_not_of(" \t\r\n") + 1);

                    if (feedCmd.empty()) {
                        break;
                    }
                    else if (feedCmd == "rn" || feedCmd == "RN") {
                        if (subs.empty()) {
                            std::cout << "  " << YELLOW << "No feed subscriptions to rename categories for.\n" << RESET << g_theme.bgScreen;
                            std::cout << "  " << GREEN << "Press Enter to continue > " << RESET << g_theme.bgScreen << std::flush;
                            std::string pauseLine = readLineThemed();
                            continue;
                        }

                        std::vector<std::string> feedCats = collectExistingCategories(subs);
                        std::cout << "\n  " << CYAN << "Feed Categories:\n" << RESET << g_theme.bgScreen;
                        for (size_t i = 0; i < feedCats.size(); ++i) {
                            std::cout << "  " << CYAN << "[" << (i + 1) << "] " << YELLOW << feedCats[i] << "\n" << RESET << g_theme.bgScreen;
                        }

                        std::string oldCat, newCat;
                        if (promptRenameCategory(feedCats, oldCat, newCat)) {
                            size_t count = renameCategoryInItems(subs, oldCat, newCat);
                            rewriteFeedSubscriptions(subs);
                            {
                                std::lock_guard<std::mutex> lock(g_feedMutex);
                                renameCategoryInItems(g_cachedDigestItems, oldCat, newCat);
                            }
                            std::cout << "  " << GREEN << "Renamed feed category '" << oldCat << "' to '" << newCat << "' (" << count << " feed(s) updated).\n" << RESET << g_theme.bgScreen;
                            std::cout << "  " << GREEN << "Press Enter to continue > " << RESET << g_theme.bgScreen << std::flush;
                            std::string pauseLine = readLineThemed();
                        }
                        continue;
                    }
                    else if (feedCmd == "+") {
                        std::string targetFeedUrl = "";
                        std::string targetFeedTitle = currentPageTitle;

                        if (currentPageIsFeed && !currentActiveUrl.empty()) {
                            targetFeedUrl = currentActiveUrl;
                        }
                        else if (!discoveredFeedOnPage.empty()) {
                            targetFeedUrl = discoveredFeedOnPage;
                            targetFeedTitle = discoveredFeedOnPage;
                        }

                        if (targetFeedUrl.empty()) {
                            std::cout << "  " << YELLOW << "No feed detected on this page. Use [A] to enter a feed URL.\n" << RESET << g_theme.bgScreen;
                            std::cout << "  " << GREEN << "Press Enter to continue > " << RESET << g_theme.bgScreen << std::flush;
                            std::string pauseLine = readLineThemed();
                            continue;
                        }

                        std::cout << "  " << CYAN << "Feed Title (Enter for '" << targetFeedTitle << "'): " << RESET << g_theme.bgScreen << std::flush;
                        std::string customTitle = readLineThemed();
                        customTitle.erase(0, customTitle.find_first_not_of(" \t\r\n"));
                        if (!customTitle.empty()) customTitle.erase(customTitle.find_last_not_of(" \t\r\n") + 1);
                        if (customTitle.empty()) customTitle = targetFeedTitle;

                        std::vector<std::string> existingCats = collectExistingCategories(subs);
                        std::string feedCat;
                        if (!promptAndConfirmCategory(existingCats, feedCat)) {
                            continue;
                        }

                        saveFeedSubscription(feedCat, customTitle, targetFeedUrl);
                        std::cout << "  " << GREEN << "Subscribed to [" << feedCat << "] " << customTitle << "\n" << RESET << g_theme.bgScreen;
                        std::cout << "  " << GREEN << "Press Enter to continue > " << RESET << g_theme.bgScreen << std::flush;
                        std::string pauseLine = readLineThemed();
                        continue;
                    }
                    else if (feedCmd == "a" || feedCmd == "A") {
                        std::cout << "  " << CYAN << "Feed URL: " << RESET << g_theme.bgScreen << std::flush;
                        std::string newFeedUrl = cleanUrlString(readLineThemed());
                        if (newFeedUrl.empty()) continue;
                        if (newFeedUrl.find("://") == std::string::npos) {
                            newFeedUrl = "https://" + newFeedUrl;
                        }

                        std::cout << "  " << CYAN << "Feed Title (Enter to use URL): " << RESET << g_theme.bgScreen << std::flush;
                        std::string newFeedTitle = readLineThemed();
                        newFeedTitle.erase(0, newFeedTitle.find_first_not_of(" \t\r\n"));
                        if (!newFeedTitle.empty()) newFeedTitle.erase(newFeedTitle.find_last_not_of(" \t\r\n") + 1);
                        if (newFeedTitle.empty()) newFeedTitle = newFeedUrl;

                        std::vector<std::string> existingCats = collectExistingCategories(subs);
                        std::string feedCat;
                        if (!promptAndConfirmCategory(existingCats, feedCat)) {
                            continue;
                        }

                        saveFeedSubscription(feedCat, newFeedTitle, newFeedUrl);
                        std::cout << "  " << GREEN << "Subscribed to [" << feedCat << "] " << newFeedTitle << "\n" << RESET << g_theme.bgScreen;
                        std::cout << "  " << GREEN << "Press Enter to continue > " << RESET << g_theme.bgScreen << std::flush;
                        std::string pauseLine = readLineThemed();
                        continue;
                    }
                    else if (feedCmd.size() > 1 && (feedCmd[0] == 'd' || feedCmd[0] == 'D')) {
                        try {
                            int delIdx = std::stoi(feedCmd.substr(1));
                            if (delIdx >= 1 && delIdx <= static_cast<int>(subs.size())) {
                                std::cout << "  " << YELLOW << "Unsubscribe from '" << subs[delIdx - 1].title << "'? (y/n): " << RESET << g_theme.bgScreen << std::flush;
                                int c = _getch();
                                std::cout << static_cast<char>(c) << "\n";
                                if (c == 'y' || c == 'Y') {
                                    subs.erase(subs.begin() + (delIdx - 1));
                                    rewriteFeedSubscriptions(subs);
                                }
                            }
                        }
                        catch (...) {}
                        continue;
                    }
                    else if (feedCmd == "r" || feedCmd == "R") {
                        std::cout << "  " << CYAN << "Marking all current feed items as read..." << RESET << g_theme.bgScreen << std::flush;
                        std::vector<AggregatedFeedItem> allItems = fetchAllSubscribedFeeds();
                        std::vector<std::string> urlsToMark;
                        for (const auto& it : allItems) {
                            std::string cleanedLink = cleanUrlString(it.link);
                            if (!cleanedLink.empty()) urlsToMark.push_back(cleanedLink);
                        }
                        markFeedUrlsAsRead(urlsToMark);
                        g_newFeedItemsCount = 0;
                        std::cout << " " << GREEN << "Done!\n" << RESET << g_theme.bgScreen;
                        continue;
                    }
                    else if ((feedCmd == "c" || feedCmd == "C") && !subs.empty()) {
                        std::vector<std::string> cats = collectExistingCategories(subs);
                        std::cout << "\n  " << CYAN << "Feed Categories:\n" << RESET << g_theme.bgScreen;
                        for (size_t i = 0; i < cats.size(); ++i) {
                            std::cout << "  " << CYAN << "[" << (i + 1) << "] " << YELLOW << cats[i] << "\n" << RESET << g_theme.bgScreen;
                        }
                        std::cout << "  " << GREEN << "Select category # > " << RESET << g_theme.bgScreen << std::flush;
                        std::string catPick = readLineThemed();
                        try {
                            int cIdx = std::stoi(catPick);
                            if (cIdx >= 1 && cIdx <= static_cast<int>(cats.size())) {
                                nextUrl = "feeds://category/" + cats[cIdx - 1];
                                break;
                            }
                        }
                        catch (...) {}
                        continue;
                    }
                    else if (feedCmd == "0" && !subs.empty()) {
                        nextUrl = "feeds://combined-digest";
                        break;
                    }
                    else {
                        try {
                            int openIdx = std::stoi(feedCmd);
                            if (openIdx >= 1 && openIdx <= static_cast<int>(subs.size())) {
                                nextUrl = subs[openIdx - 1].url;
                                nextFeedIsSubscribed = true;
                                break;
                            }
                        }
                        catch (...) {}
                    }
                    break;
                }

                if (!nextUrl.empty()) break;
                renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                scrollToRow(menuStartRowInt);
                continue;
            }
            else if (choice == "n" || choice == "N") {
                break;
            }
            else if (choice == "back" && historyIndex > 0) {
                historyIndex--;
                nextUrl = history[historyIndex];
                isHistoryNav = true;
                break;
            }
            else if (choice == "forward" && historyIndex >= 0 && historyIndex + 1 < static_cast<int>(history.size())) {
                historyIndex++;
                nextUrl = history[historyIndex];
                isHistoryNav = true;
                break;
            }
            else if (choice[0] == '/' && choice.length() > 1) {
                std::string term = choice.substr(1);
                if (!searchInPage(term, menuStartRowInt)) {
                    scrollToRow(menuStartRowInt);
                    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                    CONSOLE_SCREEN_BUFFER_INFO csbi;
                    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                        SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                    }
                    std::cout << YELLOW << "  Not found (or end of page): " << term << "          " << RESET << g_theme.bgScreen << std::flush;
                }
                writeMainPromptAtRow(g_promptRowInt, "", false);
                continue;
            }
            else if ((choice == "m" || choice == "M") && !inputUrl.empty() && !isOfflineArticleView && !isVirtualDigestUrl(inputUrl)) {
                scrollToRow(menuStartRowInt);
                HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                CONSOLE_SCREEN_BUFFER_INFO csbi;
                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                }
                std::cout << g_theme.bgScreen << "\033[J  " << CYAN << "Bookmark Title (Enter for '" << currentPageTitle << "'): " << RESET << g_theme.bgScreen << std::flush;
                std::string customTitle = readLineThemed();
                if (customTitle.empty()) customTitle = currentPageTitle;

                std::vector<std::string> existingCats = collectExistingCategories(loadBookmarks());
                std::string customCat;
                if (!promptAndConfirmCategory(existingCats, customCat)) {
                    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                        SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                    }
                    std::cout << g_theme.bgScreen << "\033[J" << std::flush;
                    writeMainPromptAtRow(g_promptRowInt, "", false);
                    continue;
                }

                saveBookmark(customCat, customTitle, inputUrl);
                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                }
                std::cout << g_theme.bgScreen << "\033[J  " << GREEN << "Saved bookmark [" << customCat << "] " << customTitle << RESET << g_theme.bgScreen << std::flush;
                writeMainPromptAtRow(g_promptRowInt, "", false);
                continue;
            }
            else if (choice == "k" || choice == "K") {
                while (true) {
                    std::vector<BookmarkItem> bookmarks = loadBookmarks();
                    scrollToRow(menuStartRowInt);
                    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                    CONSOLE_SCREEN_BUFFER_INFO csbi;
                    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                        SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                    }
                    std::cout << g_theme.bgScreen << "\033[J\n" << CYAN << "  === BOOKMARK CATEGORIES ===\n" << RESET << g_theme.bgScreen;

                    if (bookmarks.empty()) {
                        std::cout << GRAY << "  No bookmarks saved yet.\n" << RESET << g_theme.bgScreen
                            << "\n  " << GREEN << "Press Enter to close > " << RESET << g_theme.bgScreen << std::flush;
                        std::string dummy = readLineThemed();
                        break;
                    }

                    std::vector<std::string> categories = collectExistingCategories(bookmarks);

                    for (size_t i = 0; i < categories.size(); ++i) {
                        int count = 0;
                        for (const auto& b : bookmarks) {
                            std::string bCat = b.category.empty() ? "General" : b.category;
                            if (bCat == categories[i]) count++;
                        }
                        std::cout << "  " << CYAN << "[" << (i + 1) << "] " << YELLOW << categories[i]
                            << GRAY << " (" << count << ")\n" << RESET << g_theme.bgScreen;
                    }
                    std::cout << "  " << CYAN << "[0] " << WHITE << "All Bookmarks"
                        << GRAY << " (" << bookmarks.size() << ")\n" << RESET << g_theme.bgScreen;

                    std::cout << "\n  " << GREEN << "Select category #, [RN] Rename Category (or Enter to close) > " << RESET << g_theme.bgScreen << std::flush;
                    std::string catChoice = readLineThemed();
                    catChoice.erase(0, catChoice.find_first_not_of(" \t\r\n"));
                    if (!catChoice.empty()) catChoice.erase(catChoice.find_last_not_of(" \t\r\n") + 1);
                    if (catChoice.empty()) break;

                    if (catChoice == "rn" || catChoice == "RN") {
                        std::string oldCat, newCat;
                        if (promptRenameCategory(categories, oldCat, newCat)) {
                            size_t count = renameCategoryInItems(bookmarks, oldCat, newCat);
                            rewriteBookmarks(bookmarks);
                            std::cout << "  " << GREEN << "Renamed '" << oldCat << "' to '" << newCat << "' (" << count << " bookmark(s) updated).\n" << RESET << g_theme.bgScreen;
                            std::cout << "  " << GREEN << "Press Enter to continue > " << RESET << g_theme.bgScreen << std::flush;
                            std::string pauseLine = readLineThemed();
                        }
                        continue;
                    }

                    try {
                        int catIdx = std::stoi(catChoice);
                        if (catIdx < 0 || catIdx > static_cast<int>(categories.size())) break;

                        std::string selectedCat = (catIdx == 0) ? "All Bookmarks" : categories[catIdx - 1];
                        std::vector<size_t> matchingIndices;
                        for (size_t i = 0; i < bookmarks.size(); ++i) {
                            std::string bCat = bookmarks[i].category.empty() ? "General" : bookmarks[i].category;
                            if (catIdx == 0 || bCat == selectedCat) {
                                matchingIndices.push_back(i);
                            }
                        }

                        if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                            SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                        }
                        std::cout << g_theme.bgScreen << "\033[J\n" << CYAN << "  === BOOKMARKS: " << YELLOW << selectedCat << CYAN << " ===\n" << RESET << g_theme.bgScreen;

                        for (size_t i = 0; i < matchingIndices.size(); ++i) {
                            const auto& b = bookmarks[matchingIndices[i]];
                            std::cout << "  " << CYAN << "[" << (i + 1) << "] " << WHITE << b.title
                                << GRAY << " (" << b.url << ")" << RESET << g_theme.bgScreen << "\n";
                        }

                        std::cout << "\n  " << GREEN << "Enter # to open, d# to delete, [B] Back, or Enter to close > " << RESET << g_theme.bgScreen << std::flush;
                        std::string bmCmd = readLineThemed();
                        bmCmd.erase(0, bmCmd.find_first_not_of(" \t\r\n"));
                        if (!bmCmd.empty()) bmCmd.erase(bmCmd.find_last_not_of(" \t\r\n") + 1);

                        if (bmCmd == "b" || bmCmd == "B") {
                            continue;
                        }
                        else if (!bmCmd.empty() && (bmCmd[0] == 'd' || bmCmd[0] == 'D')) {
                            int delNum = std::stoi(bmCmd.substr(1));
                            if (delNum >= 1 && delNum <= static_cast<int>(matchingIndices.size())) {
                                size_t realIdx = matchingIndices[delNum - 1];
                                std::cout << "  " << YELLOW << "Delete bookmark '" << bookmarks[realIdx].title << "'? (y/n): " << RESET << g_theme.bgScreen << std::flush;
                                int c = _getch();
                                std::cout << static_cast<char>(c) << "\n";
                                if (c == 'y' || c == 'Y') {
                                    bookmarks.erase(bookmarks.begin() + realIdx);
                                    rewriteBookmarks(bookmarks);
                                }
                            }
                            continue;
                        }
                        else if (!bmCmd.empty()) {
                            int openNum = std::stoi(bmCmd);
                            if (openNum >= 1 && openNum <= static_cast<int>(matchingIndices.size())) {
                                nextUrl = bookmarks[matchingIndices[openNum - 1]].url;
                                break;
                            }
                        }
                    }
                    catch (...) {}
                    break;
                }

                if (!nextUrl.empty()) break;
                renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                scrollToRow(menuStartRowInt);
                continue;
            }
            else if ((choice == "s" || choice == "S") && !currentPageContent.empty()) {
                scrollToRow(menuStartRowInt);
                HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                CONSOLE_SCREEN_BUFFER_INFO csbi;
                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                }
                std::cout << g_theme.bgScreen << "\033[J" << std::flush;

                std::vector<std::string> existingCats = collectExistingCategories(loadSavedArticles());
                std::string artCat;
                if (!promptAndConfirmCategory(existingCats, artCat)) {
                    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                        SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                    }
                    std::cout << g_theme.bgScreen << "\033[J" << std::flush;
                    writeMainPromptAtRow(g_promptRowInt, "", false);
                    continue;
                }

                saveArticleToFile(artCat, currentPageTitle, isVirtualDigestUrl(inputUrl) ? "" : inputUrl, currentPageContent);
                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                }
                std::cout << g_theme.bgScreen << "\033[J  " << GREEN << "Saved article [" << artCat << "] " << currentPageTitle << RESET << g_theme.bgScreen << std::flush;
                writeMainPromptAtRow(g_promptRowInt, "", false);
                continue;
            }
            else if (choice == "r" || choice == "R") {
                while (true) {
                    std::vector<SavedArticle> articles = loadSavedArticles();
                    scrollToRow(menuStartRowInt);
                    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                    CONSOLE_SCREEN_BUFFER_INFO csbi;
                    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                        SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                    }
                    std::cout << g_theme.bgScreen << "\033[J\n" << CYAN << "  === SAVED ARTICLE CATEGORIES ===\n" << RESET << g_theme.bgScreen;

                    if (articles.empty()) {
                        std::cout << GRAY << "  No saved articles found.\n" << RESET << g_theme.bgScreen
                            << "\n  " << GREEN << "Press Enter to close > " << RESET << g_theme.bgScreen << std::flush;
                        std::string dummy = readLineThemed();
                        break;
                    }

                    std::vector<std::string> categories = collectExistingCategories(articles);

                    for (size_t i = 0; i < categories.size(); ++i) {
                        int count = 0;
                        int unreadCount = 0;
                        for (const auto& a : articles) {
                            std::string cat = a.category.empty() ? "General" : a.category;
                            if (cat == categories[i]) {
                                count++;
                                if (!a.isRead) unreadCount++;
                            }
                        }
                        std::cout << "  " << CYAN << "[" << (i + 1) << "] " << YELLOW << categories[i]
                            << GRAY << " (" << count << " total";
                        if (unreadCount > 0) {
                            std::cout << ", " << YELLOW << unreadCount << " unread" << GRAY;
                        }
                        std::cout << ")\n" << RESET << g_theme.bgScreen;
                    }
                    std::cout << "  " << CYAN << "[0] " << WHITE << "All Saved Articles"
                        << GRAY << " (" << articles.size() << ")\n" << RESET << g_theme.bgScreen;

                    std::cout << "\n  " << GREEN << "Select category #, [RN] Rename Category (or Enter to close) > " << RESET << g_theme.bgScreen << std::flush;
                    std::string catChoice = readLineThemed();
                    catChoice.erase(0, catChoice.find_first_not_of(" \t\r\n"));
                    if (!catChoice.empty()) catChoice.erase(catChoice.find_last_not_of(" \t\r\n") + 1);
                    if (catChoice.empty()) break;

                    if (catChoice == "rn" || catChoice == "RN") {
                        std::string oldCat, newCat;
                        if (promptRenameCategory(categories, oldCat, newCat)) {
                            size_t count = renameCategoryInItems(articles, oldCat, newCat);
                            rewriteSavedArticles(articles);
                            std::cout << "  " << GREEN << "Renamed '" << oldCat << "' to '" << newCat << "' (" << count << " article(s) updated).\n" << RESET << g_theme.bgScreen;
                            std::cout << "  " << GREEN << "Press Enter to continue > " << RESET << g_theme.bgScreen << std::flush;
                            std::string pauseLine = readLineThemed();
                        }
                        continue;
                    }

                    try {
                        int catIdx = std::stoi(catChoice);
                        if (catIdx < 0 || catIdx > static_cast<int>(categories.size())) break;

                        std::string selectedCat = (catIdx == 0) ? "All Saved Articles" : categories[catIdx - 1];
                        std::vector<size_t> matchingIndices;
                        for (size_t i = 0; i < articles.size(); ++i) {
                            std::string cat = articles[i].category.empty() ? "General" : articles[i].category;
                            if (catIdx == 0 || cat == selectedCat) {
                                matchingIndices.push_back(i);
                            }
                        }

                        if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                            SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                        }
                        std::cout << g_theme.bgScreen << "\033[J\n" << CYAN << "  === ARTICLES: " << YELLOW << selectedCat << CYAN << " ===\n" << RESET << g_theme.bgScreen;

                        for (size_t i = 0; i < matchingIndices.size(); ++i) {
                            const auto& a = articles[matchingIndices[i]];
                            std::cout << "  " << CYAN << "[" << (i + 1) << "] ";
                            if (a.isRead) {
                                std::cout << GRAY << "[READ] " << a.title << RESET << g_theme.bgScreen << "\n";
                            }
                            else {
                                std::cout << YELLOW << BOLD << "[UNREAD] " << RESET << g_theme.bgScreen << WHITE << a.title << RESET << g_theme.bgScreen << "\n";
                            }
                        }

                        std::cout << "\n  " << GREEN << "Enter # to read, e# to export .txt, d# to delete, [B] Back, or Enter to close > " << RESET << g_theme.bgScreen << std::flush;
                        std::string artCmd = readLineThemed();
                        artCmd.erase(0, artCmd.find_first_not_of(" \t\r\n"));
                        if (!artCmd.empty()) artCmd.erase(artCmd.find_last_not_of(" \t\r\n") + 1);

                        if (artCmd == "b" || artCmd == "B") {
                            continue;
                        }
                        else if (!artCmd.empty() && (artCmd[0] == 'd' || artCmd[0] == 'D')) {
                            int delNum = std::stoi(artCmd.substr(1));
                            if (delNum >= 1 && delNum <= static_cast<int>(matchingIndices.size())) {
                                size_t realIdx = matchingIndices[delNum - 1];
                                std::cout << "  " << YELLOW << "Delete article '" << articles[realIdx].title << "'? (y/n): " << RESET << g_theme.bgScreen << std::flush;
                                int c = _getch();
                                std::cout << static_cast<char>(c) << "\n";
                                if (c == 'y' || c == 'Y') {
                                    articles.erase(articles.begin() + realIdx);
                                    rewriteSavedArticles(articles);
                                }
                            }
                            continue;
                        }
                        else if (!artCmd.empty() && (artCmd[0] == 'e' || artCmd[0] == 'E')) {
                            int expNum = std::stoi(artCmd.substr(1));
                            if (expNum >= 1 && expNum <= static_cast<int>(matchingIndices.size())) {
                                size_t realIdx = matchingIndices[expNum - 1];
                                std::string safeName = "article_" + std::to_string(realIdx + 1) + ".txt";
                                std::ofstream expFile(safeName);
                                if (expFile.is_open()) {
                                    expFile << articles[realIdx].title << "\n" << articles[realIdx].url << "\n\n" << articles[realIdx].content;
                                    expFile.close();
                                    std::cout << "  " << GREEN << "Exported to " << safeName << RESET << g_theme.bgScreen << "\n";
                                }
                            }
                            continue;
                        }
                        else if (!artCmd.empty()) {
                            int readNum = std::stoi(artCmd);
                            if (readNum >= 1 && readNum <= static_cast<int>(matchingIndices.size())) {
                                size_t realIdx = matchingIndices[readNum - 1];
                                if (!articles[realIdx].isRead) {
                                    articles[realIdx].isRead = true;
                                    rewriteSavedArticles(articles);
                                }

                                clearScreenWithTheme();
                                resetRecordedScreen();

                                inputUrl = articles[realIdx].url;
                                currentPageTitle = articles[realIdx].title;
                                currentPageContent = articles[realIdx].content;
                                pageLinks.clear();
                                isOfflineArticleView = true;

                                printBrowserHeader(inputUrl.empty() ? "Offline Saved Article" : inputUrl, false);
                                articleStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
                                syncRowShortsFromInts();
                                std::cout << CYAN << BOLD << currentPageTitle << RESET << g_theme.bgScreen << "\n";
                                printFestiveRule(std::min<size_t>(90, currentPageTitle.length()));
                                std::cout << "\n";

                                std::istringstream iss(currentPageContent);
                                std::string line;
                                while (std::getline(iss, line)) {
                                    if (!line.empty()) {
                                        printWrapped(line, 90, "  ", WHITE);
                                        std::cout << "\n";
                                    }
                                }

                                std::cout << "\n";
                                menuStartRowInt = std::max<int>(0, static_cast<int>(recordedLines.size()) - 1);
                                syncRowShortsFromInts();
                                linkPage = 0;
                                expandAllLinks = false;
                                renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                                scrollToRow(articleStartRowInt);
                                goto skip_menu_redraw;
                            }
                        }
                    }
                    catch (...) {}
                    break;
                }

                renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode, true);
                scrollToRow(menuStartRowInt);
            skip_menu_redraw:;
                continue;
            }
            else if ((choice == "w" || choice == "W") && !currentPageContent.empty()) {
                printArticleWithDialog(currentPageTitle, inputUrl, currentPageContent);
                HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                CONSOLE_SCREEN_BUFFER_INFO csbi;
                if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                    SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                }
                std::cout << g_theme.bgScreen << "\033[J" << std::flush;
                writeMainPromptAtRow(g_promptRowInt, "", false);
                continue;
            }
            else {
                try {
                    int idx = std::stoi(choice);
                    if (idx >= 1 && idx <= static_cast<int>(pageLinks.size())) {
                        std::string selectedTitle = pageLinks[idx - 1].title;
                        std::string selectedUrl = cleanUrlString(pageLinks[idx - 1].url);

                        scrollToRow(menuStartRowInt);
                        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                        CONSOLE_SCREEN_BUFFER_INFO csbi;
                        if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                            SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                        }

                        std::cout << g_theme.bgScreen << "\033[J  " << CYAN << "Navigate to: " << WHITE << BOLD << selectedTitle << RESET << g_theme.bgScreen
                            << "\n  " << GRAY << selectedUrl << RESET << g_theme.bgScreen
                            << "\n  " << YELLOW << "Confirm? (y/n): " << RESET << g_theme.bgScreen << std::flush;

                        int confirm = _getch();
                        if (confirm == 'y' || confirm == 'Y') {
                            markFeedUrlsAsRead({ selectedUrl });
                            nextUrl = selectedUrl;
                            break;
                        }
                        else {
                            if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                                SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                            }
                            std::cout << g_theme.bgScreen << "\033[J" << std::flush;
                            writeMainPromptAtRow(g_promptRowInt, "", false);
                        }
                    }
                    else {
                        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                        CONSOLE_SCREEN_BUFFER_INFO csbi;
                        if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                            SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                        }
                        std::cout << g_theme.bgScreen << "\033[J" << YELLOW << "  Invalid selection." << RESET << g_theme.bgScreen << std::flush;
                        writeMainPromptAtRow(g_promptRowInt, "", false);
                    }
                }
                catch (...) {
                    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
                    CONSOLE_SCREEN_BUFFER_INFO csbi;
                    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
                        SetConsoleCursorPosition(hOut, { 0, clampToBufferRow(g_promptRowInt + 1, csbi) });
                    }
                    std::cout << g_theme.bgScreen << "\033[J" << YELLOW << "  Invalid input." << RESET << g_theme.bgScreen << std::flush;
                    writeMainPromptAtRow(g_promptRowInt, "", false);
                }
            }
        }
    }

    curl_global_cleanup();
    return 0;
}