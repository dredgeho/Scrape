#include <iostream>
#include <fstream>
#include <string>
#include <curl/curl.h>
#include <sstream>
#include <regex>
#include <windows.h>
#include <commdlg.h>
#include <vector>
#include <algorithm>
#include <conio.h>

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
};

SHORT articleStartRow = 0;
SHORT menuStartRow = 0;

// ANSI Color & Style Codes for Windows 11 Terminal
const std::string RESET = "\033[0m";
const std::string BOLD = "\033[1m";
const std::string DIM = "\033[2m";
const std::string ITALIC = "\033[3m";
const std::string UNDER = "\033[4m";
const std::string CYAN = "\033[38;2;86;182;194m";
const std::string BLUE = "\033[38;2;97;175;239m";
const std::string GREEN = "\033[38;2;152;195;121m";
const std::string YELLOW = "\033[38;2;229;192;123m";
const std::string WHITE = "\033[38;2;220;223;228m";
const std::string GRAY = "\033[38;2;130;137;151m";
const std::string BG_BAR = "\033[48;2;40;44;52m";
const std::string BG_CODE = "\033[48;2;30;33;39m";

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

void scrollToRow(SHORT targetRow = 0) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
        SHORT windowHeight = csbi.srWindow.Bottom - csbi.srWindow.Top;
        if (targetRow < 0) targetRow = 0;
        if (targetRow + windowHeight > csbi.dwSize.Y) {
            targetRow = std::max<SHORT>(0, csbi.dwSize.Y - windowHeight);
        }
        SetConsoleCursorPosition(hOut, { 0, targetRow });
        SMALL_RECT windowRect = { 0, targetRow, csbi.srWindow.Right, static_cast<SHORT>(targetRow + windowHeight) };
        SetConsoleWindowInfo(hOut, TRUE, &windowRect);
    }
}

void scrollBy(SHORT delta) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
        scrollToRow(csbi.srWindow.Top + delta);
    }
}

std::vector<std::string> recordedLines(1, "");
int recordedCol = 0;
bool inAnsiSeq = false;

struct CoutRecorder : std::streambuf {
    std::streambuf* orig;
    int width = 120;

    CoutRecorder(std::streambuf* o) : orig(o) {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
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
            else if (uc != '\r') {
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

void resetRecordedScreen() {
    recordedLines.assign(1, "");
    recordedCol = 0;
    inAnsiSeq = false;
}

SHORT lastSearchRow = -1;
SHORT lastSearchCol = -1;
std::string lastMatchedOriginal = "";
std::string lastSearchTerm = "";

void clearLastHighlight() {
    if (lastSearchRow >= 0 && lastSearchCol >= 0 && !lastMatchedOriginal.empty()) {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleCursorPosition(hOut, { lastSearchCol, lastSearchRow });
        std::cout << WHITE << lastMatchedOriginal << RESET;
    }
}

bool searchInPage(const std::string& keyword, SHORT maxSearchRow) {
    if (keyword.empty() || recordedLines.empty()) return false;

    clearLastHighlight();

    std::string lowerKey = keyword;
    for (auto& c : lowerKey) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

    SHORT total = static_cast<SHORT>(recordedLines.size());
    SHORT limit = (maxSearchRow > 0 && maxSearchRow <= total) ? maxSearchRow : total;
    if (limit <= 0) return false;

    bool isRepeat = (lowerKey == lastSearchTerm && lastSearchRow >= 0);
    SHORT startRow = isRepeat ? lastSearchRow : 0;
    size_t startCol = isRepeat ? static_cast<size_t>(lastSearchCol + 1) : 0;
    lastSearchTerm = lowerKey;

    for (SHORT i = 0; i <= limit; ++i) {
        SHORT r = (startRow + i) % limit;
        std::string lowerLine = recordedLines[r];
        for (auto& c : lowerLine) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

        size_t searchFrom = (i == 0) ? startCol : 0;
        if (searchFrom >= lowerLine.length()) continue;

        size_t foundPos = lowerLine.find(lowerKey, searchFrom);
        if (foundPos != std::string::npos) {
            std::string originalMatch = recordedLines[r].substr(foundPos, keyword.length());

            lastSearchRow = r;
            lastSearchCol = static_cast<SHORT>(foundPos);
            lastMatchedOriginal = originalMatch;

            HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
            SetConsoleCursorPosition(hOut, { lastSearchCol, r });
            std::cout << "\033[43;30m" << originalMatch << RESET;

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
void saveLastSessionUrl(const std::string& url) {
    if (url.empty()) return;
    std::ofstream file("last_session.txt", std::ios::trunc);
    if (file.is_open()) file << url << "\n";
}

std::string loadLastSessionUrl() {
    std::ifstream file("last_session.txt");
    std::string url;
    if (std::getline(file, url)) {
        url.erase(0, url.find_first_not_of(" \t\r\n"));
        if (!url.empty()) url.erase(url.find_last_not_of(" \t\r\n") + 1);
    }
    return url;
}

// --- Bookmarks with Categories & Custom Titles ---
std::vector<BookmarkItem> loadBookmarks(const std::string& filename = "bookmarks.txt") {
    std::vector<BookmarkItem> bookmarks;
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = (p1 != std::string::npos) ? line.find('|', p1 + 1) : std::string::npos;
        if (p1 != std::string::npos && p2 != std::string::npos) {
            bookmarks.push_back({ line.substr(0, p1), line.substr(p1 + 1, p2 - p1 - 1), line.substr(p2 + 1) });
        }
        else {
            bookmarks.push_back({ "General", line, line });
        }
    }
    return bookmarks;
}

void saveBookmark(const std::string& category, const std::string& title, const std::string& url, const std::string& filename = "bookmarks.txt") {
    std::vector<BookmarkItem> existing = loadBookmarks(filename);
    for (const auto& b : existing) {
        if (b.url == url) return;
    }
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        std::string cat = category.empty() ? "General" : category;
        std::string ttl = title.empty() ? url : title;
        file << cat << "|" << ttl << "|" << url << "\n";
    }
}

void rewriteBookmarks(const std::vector<BookmarkItem>& bookmarks, const std::string& filename = "bookmarks.txt") {
    std::ofstream file(filename, std::ios::trunc);
    if (file.is_open()) {
        for (const auto& b : bookmarks) {
            file << b.category << "|" << b.title << "|" << b.url << "\n";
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
                << "===CONTENT_START===\n"
                << a.content
                << (a.content.empty() || a.content.back() != '\n' ? "\n" : "")
                << "===ARTICLE_END===\n";
        }
    }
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
            std::cout << prefix << style << line << RESET << "\n";
            line = word;
        }
    }
    if (!line.empty()) {
        std::cout << prefix << style << line << RESET << "\n";
    }
}

void printBannerBox(const std::string& bannerText) {
    if (bannerText.empty()) return;
    int boxWidth = 90;
    int textWidth = boxWidth - 4;
    std::string border(boxWidth - 3, '-');

    std::cout << "  " << YELLOW << "+" << border << "+\n" << RESET;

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
            << std::string(std::max<int>(0, pad), ' ') << " " << RESET << YELLOW << "|\n" << RESET;
    }

    std::cout << "  " << YELLOW << "+" << border << "+\n\n" << RESET;
}

// Helper to expand tabs and strip non-ASCII/control chars so column width matches byte length
std::string normalizeCodeLine(const std::string& raw) {
    std::string clean;
    for (size_t i = 0; i < raw.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(raw[i]);
        if (c == '\t') {
            clean += "    "; // Expand tabs to 4 spaces so alignment stays exact
        }
        else if (c >= 32 && c < 127) {
            clean.push_back(static_cast<char>(c));
        }
        else if ((c & 0xC0) != 0x80) {
            clean.push_back(' '); // Replace multi-byte UTF-8 chars with 1 space to prevent misalignment
        }
    }
    return clean;
}

void printCodeBox(const std::string& codeText) {
    if (codeText.empty()) return;
    int boxWidth = 90;
    int textWidth = boxWidth - 4; // 86 visible characters inside the box
    std::string topBorder = "+--[ CODE ]" + std::string(boxWidth - 12, '-') + "+";
    std::string botBorder = "+" + std::string(boxWidth - 2, '-') + "+";

    std::cout << "  " << CYAN << topBorder << "\n" << RESET;
    std::istringstream iss(codeText);
    std::string rawLine;

    while (std::getline(iss, rawLine)) {
        if (!rawLine.empty() && rawLine.back() == '\r') rawLine.pop_back();

        std::string cleanLine = normalizeCodeLine(rawLine);

        // Skip blank / whitespace-only lines
        if (cleanLine.find_first_not_of(' ') == std::string::npos) {
            continue;
        }

        // Word-wrap long lines to fit textWidth while keeping code formatting
        size_t pos = 0;
        while (pos < cleanLine.length()) {
            size_t len = std::min<size_t>(textWidth, cleanLine.length() - pos);

            // Try to break cleanly at a space if the line is longer than textWidth
            if (pos + len < cleanLine.length()) {
                size_t lastSpace = cleanLine.rfind(' ', pos + len);
                if (lastSpace != std::string::npos && lastSpace > pos) {
                    len = lastSpace - pos;
                }
            }

            std::string chunk = cleanLine.substr(pos, len);
            int pad = textWidth - static_cast<int>(chunk.length());

            std::cout << "  " << CYAN << "|" << BG_CODE << " " << GREEN << chunk
                << std::string(std::max<int>(0, pad), ' ') << " " << RESET << CYAN << "|\n" << RESET;

            pos += len;
            // Skip the space we broke on so the wrapped line doesn't start with an extra space
            if (pos < cleanLine.length() && cleanLine[pos] == ' ') {
                pos++;
            }
        }
    }
    std::cout << "  " << CYAN << botBorder << "\n\n" << RESET;
}

void printBrowserHeader(const std::string& url, bool isSecure, bool readerMode = false) {
    int innerWidth = std::max<int>(92, static_cast<int>(url.length()) + (readerMode ? 22 : 8));
    std::string border(innerWidth, '-');
    std::string icon = isSecure ? (GREEN + " \xF0\x9F\x94\x92 ") : (YELLOW + " \xF0\x9F\x94\x93 ");
    std::string badge = readerMode ? (CYAN + " [READER MODE]") : "";
    int visibleExtra = readerMode ? 14 : 0;

    std::cout << CYAN << "╭" << border << "╮\n" << RESET;
    std::cout << CYAN << "│ " << RESET << BG_BAR << icon << WHITE << BOLD << url << RESET << BG_BAR << badge << RESET;
    int padding = (innerWidth - 6) - static_cast<int>(url.length()) - visibleExtra;
    if (padding > 0) std::cout << BG_BAR << std::string(padding, ' ') << RESET;
    std::cout << CYAN << " │\n" << RESET;
    std::cout << CYAN << "╰" << border << "╯\n\n" << RESET;
}

bool fetchAndParseHtml(const std::string& url, const std::string& filename) {
    DeleteFileA(filename.c_str());
    CURL* curl;
    FILE* out_file = nullptr;
    if (fopen_s(&out_file, filename.c_str(), "wb") != 0 || !out_file)
        return false;

    bool success = false;
    curl = curl_easy_init();
    if (curl) {
        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36");

        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, [](void* ptr, size_t size, size_t nmemb, void* stream) -> size_t {
            return fwrite(ptr, size, nmemb, (FILE*)stream);
            });
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, out_file);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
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

// --- Quote-Aware HTML Tag Stripper & Entity Decoder ---
std::string decodeHtmlEntities(std::string s) {
    s = std::regex_replace(s, std::regex("&amp;"), "&");
    s = std::regex_replace(s, std::regex("&lt;"), "<");
    s = std::regex_replace(s, std::regex("&gt;"), ">");
    s = std::regex_replace(s, std::regex("&quot;|&#34;|&#x22;", std::regex::icase), "\"");
    s = std::regex_replace(s, std::regex("&#39;|&apos;|&#x27;", std::regex::icase), "'");
    s = std::regex_replace(s, std::regex("&nbsp;|&#160;", std::regex::icase), " ");
    return s;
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

// --- Reader Mode Noise Filter ---
// Strips navigation, header, footer, aside, form/dialog noise, and focuses on <article>/<main> if substantial
std::string applyReaderModeFilter(std::string html) {
    // Strip structural boilerplate & non-content containers (run twice to handle 1-level nesting cleanly)
    std::regex noiseBlocks(
        "<(nav|header|footer|aside|form|dialog|menu|iframe)[^>]*>[\\s\\S]*?</\\1>",
        std::regex::icase
    );
    html = std::regex_replace(html, noiseBlocks, "");
    html = std::regex_replace(html, noiseBlocks, "");

    // Strip common cookie-consent / sidebar / promo / social-share divs by class or id
    std::regex noiseContainers(
        "<(div|section)[^>]*(class|id|role)=[\"'][^\"']*(cookie|consent|gdpr|sidebar|navbar|nav-bar|menu|footer|breadcrumb|share-buttons|social-links|newsletter|subscribe|promo|advert|related-posts|comments)[^\"']*[\"'][^>]*>[\\s\\S]*?</\\1>",
        std::regex::icase
    );
    html = std::regex_replace(html, noiseContainers, "");

    // If a dedicated <article> or <main> block exists and has meaningful text, isolate it
    std::smatch contentMatch;
    if (std::regex_search(html, contentMatch, std::regex("<(article|main)\\b[^>]*>([\\s\\S]*?)</\\1>", std::regex::icase))) {
        std::string extracted = contentMatch[2].str();
        std::string textCheck = stripHtmlTagsQuoteAware(extracted);
        textCheck = std::regex_replace(textCheck, std::regex("\\s+"), " ");
        if (textCheck.length() > 250) {
            return extracted;
        }
    }

    return html;
}

// --- RSS / Atom Feed Parser ---
void parseRssFeed(const std::string& rawXml, std::vector<LinkItem>& pageLinks, std::string& outTitle, std::string& outPlainContent) {
    std::smatch titleMatch;
    if (std::regex_search(rawXml, titleMatch, std::regex("<title[^>]*>([\\s\\S]*?)</title>", std::regex::icase))) {
        outTitle = stripHtmlTagsQuoteAware(titleMatch[1].str());
        outTitle = std::regex_replace(outTitle, std::regex("\\s+"), " ");
    }
    if (outTitle.empty()) outTitle = "RSS / Atom Feed";

    articleStartRow = static_cast<SHORT>(recordedLines.size() - 1);
    std::cout << CYAN << BOLD << outTitle << RESET << "\n";
    std::cout << CYAN << std::string(std::min<size_t>(90, outTitle.length()), '=') << RESET << "\n\n";

    std::regex itemRegex("<(item|entry)[^>]*>([\\s\\S]*?)</\\1>", std::regex::icase);
    auto itemsBegin = std::sregex_iterator(rawXml.begin(), rawXml.end(), itemRegex);
    auto itemsEnd = std::sregex_iterator();

    int count = 0;
    for (auto it = itemsBegin; it != itemsEnd; ++it) {
        std::string block = (*it)[2].str();
        std::string itemTitle, itemLink, itemDesc;

        std::smatch m;
        if (std::regex_search(block, m, std::regex("<title[^>]*>([\\s\\S]*?)</title>", std::regex::icase))) {
            itemTitle = stripHtmlTagsQuoteAware(m[1].str());
            itemTitle = std::regex_replace(itemTitle, std::regex("<!\\[CDATA\\[|\\]\\]>"), "");
            itemTitle = std::regex_replace(itemTitle, std::regex("\\s+"), " ");
        }
        if (std::regex_search(block, m, std::regex("<link[^>]*href=[\"']([^\"']+)[\"']", std::regex::icase))) {
            itemLink = m[1].str();
        }
        else if (std::regex_search(block, m, std::regex("<link[^>]*>([\\s\\S]*?)</link>", std::regex::icase))) {
            itemLink = stripHtmlTagsQuoteAware(m[1].str());
            itemLink = std::regex_replace(itemLink, std::regex("\\s+"), "");
        }
        if (std::regex_search(block, m, std::regex("<(description|summary|content)[^>]*>([\\s\\S]*?)</\\1>", std::regex::icase))) {
            itemDesc = m[2].str();
            itemDesc = std::regex_replace(itemDesc, std::regex("<!\\[CDATA\\[|\\]\\]>"), "");
            itemDesc = stripHtmlTagsQuoteAware(itemDesc);
            itemDesc = std::regex_replace(itemDesc, std::regex("\\s+"), " ");
        }

        if (!itemTitle.empty()) {
            count++;
            std::cout << "  " << YELLOW << BOLD << count << ". " << WHITE << itemTitle << RESET << "\n";
            outPlainContent += std::to_string(count) + ". " + itemTitle + "\n";

            if (!itemDesc.empty()) {
                if (itemDesc.length() > 260) itemDesc = itemDesc.substr(0, 257) + "...";
                printWrapped(itemDesc, 86, "     ", GRAY);
                outPlainContent += "   " + itemDesc + "\n";
            }
            std::cout << "\n";
            outPlainContent += "\n";

            if (!itemLink.empty()) {
                pageLinks.push_back({ itemTitle, itemLink });
            }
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

    // Apply Reader Mode noise filtering before extracting links and article text
    if (readerMode) {
        html = applyReaderModeFilter(html);
    }

    // Extract clickable links
    std::regex linkRegex("<a\\s+[^>]*href=[\"']([^\"'#]+)[\"'][^>]*>([\\s\\S]*?)</a>", std::regex::icase);
    auto linksBegin = std::sregex_iterator(html.begin(), html.end(), linkRegex);
    auto linksEnd = std::sregex_iterator();
    for (auto it = linksBegin; it != linksEnd; ++it) {
        std::string href = (*it)[1].str();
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

    // Extract top banner / announcement if present (skipped in Reader Mode)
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

    articleStartRow = static_cast<SHORT>(recordedLines.size() - 1);
    std::cout << CYAN << BOLD << outTitle << RESET;
    if (readerMode) {
        std::cout << "  " << GREEN << BOLD << "[READER MODE]" << RESET;
    }
    std::cout << "\n";
    std::cout << CYAN << std::string(std::min<size_t>(90, outTitle.length() + (readerMode ? 15 : 0)), '=') << RESET << "\n\n";

    // Mark real article body start (<article>, <main>, or <h1>) so [A] skips nav menus
    std::string processedHtml = html;
    std::smatch mainMatch;
    if (std::regex_search(processedHtml, mainMatch, std::regex("<(article|main|h1)\\b[^>]*>", std::regex::icase))) {
        processedHtml.insert(mainMatch.position(), "\n[[ARTICLE_BODY_START]]\n");
    }

    // Preserve <pre> code blocks via placeholders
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

    // Replace block tags with newlines before stripping remaining tags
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
            articleStartRow = static_cast<SHORT>(recordedLines.size() - 1);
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

// --- Paginated Links & Navigation Menu Renderer ---
void renderNavigationMenu(
    const std::vector<LinkItem>& pageLinks,
    int linkPage,
    bool expandAllLinks,
    const std::vector<std::string>& history,
    int historyIndex,
    bool readerMode
) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(hOut, { 0, menuStartRow });
    std::cout << "\033[J";

    if (static_cast<size_t>(menuStartRow) < recordedLines.size()) {
        recordedLines.resize(menuStartRow + 1);
        recordedLines.back().clear();
        recordedCol = 0;
        inAnsiSeq = false;
    }

    std::cout << CYAN << "+------------------------------------------------------------+\n"
        << "| " << WHITE << BOLD << "PAGE LINKS & NAVIGATION" << CYAN << "                                    |\n"
        << "+------------------------------------------------------------+\n" << RESET;

    int totalLinks = static_cast<int>(pageLinks.size());
    if (totalLinks == 0) {
        std::cout << GRAY << "  No clickable links found on this page.\n" << RESET;
    }
    else {
        int pageSize = 50;
        int startIdx = expandAllLinks ? 0 : (linkPage * pageSize);
        int endIdx = expandAllLinks ? totalLinks : std::min<int>(totalLinks, startIdx + pageSize);

        for (int i = startIdx; i < endIdx; ++i) {
            std::cout << "  " << CYAN << "[" << (i + 1) << "] " << RESET << WHITE << pageLinks[i].title << RESET << "\n";
        }

        if (!expandAllLinks && totalLinks > pageSize) {
            int totalPages = (totalLinks + pageSize - 1) / pageSize;
            std::cout << GRAY << "  Showing links " << (startIdx + 1) << "-" << endIdx << " of " << totalLinks
                << " (Page " << (linkPage + 1) << "/" << totalPages << ")  "
                << CYAN << "[,]" << GRAY << " Prev 50  "
                << CYAN << "[.]" << GRAY << " Next 50  "
                << CYAN << "[E]" << GRAY << " Show All\n" << RESET;
        }
    }

    std::cout << GRAY << "  ----------------------------------------------------------\n" << RESET;
    if (historyIndex > 0 && historyIndex < static_cast<int>(history.size())) {
        std::cout << "  " << YELLOW << "[P]" << WHITE << " Previous: " << GRAY << history[historyIndex - 1] << RESET << "\n";
    }
    if (historyIndex >= 0 && historyIndex + 1 < static_cast<int>(history.size())) {
        std::cout << "  " << YELLOW << "[F]" << WHITE << " Forward:  " << GRAY << history[historyIndex + 1] << RESET << "\n";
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
        << "  " << GREEN << "[S]" << WHITE << " Save Articles  "
        << GREEN << "[R]" << WHITE << " Read Articles  "
        << GREEN << "[N]" << WHITE << " New URL   "
        << YELLOW << "[X]" << WHITE << " Exit\n"
        << GRAY << "  (Up/Down/PgUp/PgDn to scroll)\n\n" << RESET;

    std::cout << GREEN << "  Select option > " << RESET << std::flush;
}

int main() {
    initConsoleMode();
    CoutRecorder recorder(std::cout.rdbuf());
    std::cout.rdbuf(&recorder);

    curl_global_init(CURL_GLOBAL_DEFAULT);

    std::vector<std::string> history;
    int historyIndex = -1;
    bool isHistoryNav = false;
    bool isRerenderOnly = false;
    bool readerMode = false;

    std::string nextUrl = "";
    std::string currentActiveUrl = "";
    bool isStartupMenu = true;

    while (true) {
        std::string inputUrl = "";
        std::string currentPageTitle = "Main Menu";
        std::string currentPageContent = "";
        std::vector<LinkItem> pageLinks;
        bool isOfflineArticleView = false;

        lastSearchRow = -1;
        lastSearchCol = -1;
        lastMatchedOriginal = "";
        lastSearchTerm = "";

        if (isStartupMenu) {
            system("cls");
            resetRecordedScreen();

            std::string lastUrl = loadLastSessionUrl();
            std::cout << CYAN << "+------------------------------------------------------------+\n"
                << "| " << WHITE << BOLD << "C++ CONSOLE WEB & RSS READER" << CYAN << "                               |\n"
                << "+------------------------------------------------------------+\n" << RESET;
            if (!lastUrl.empty()) {
                std::cout << "  " << YELLOW << "[Z]" << WHITE << " Resume Last Session: " << GRAY << lastUrl << RESET << "\n\n";
            }
            else {
                std::cout << "\n";
            }

            articleStartRow = 0;
            menuStartRow = static_cast<SHORT>(recordedLines.size() - 1);
            renderNavigationMenu(pageLinks, 0, false, history, historyIndex, readerMode);
            scrollToRow(0);
            isStartupMenu = false;
        }
        else {
            if (!nextUrl.empty()) {
                inputUrl = nextUrl;
                nextUrl = "";
            }
            else {
                system("cls");
                resetRecordedScreen();
                std::cout << CYAN << "\n+------------------------------------------------------------+\n"
                    << "| " << WHITE << BOLD << "Enter Website or RSS URL" << RESET << GRAY << " (or type 'exit' to quit)" << CYAN << "           |\n"
                    << "+------------------------------------------------------------+\n" << RESET
                    << GREEN << "  > " << RESET << std::flush;
                std::getline(std::cin, inputUrl);
                inputUrl.erase(0, inputUrl.find_first_not_of(" \t\r\n"));
                if (!inputUrl.empty()) inputUrl.erase(inputUrl.find_last_not_of(" \t\r\n") + 1);
                if (inputUrl.empty()) continue;
                if (inputUrl == "exit" || inputUrl == "EXIT") break;
            }

            if (inputUrl.find("://") == std::string::npos) {
                inputUrl = "https://" + inputUrl;
            }

            system("cls");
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
                std::cout << "  " << YELLOW << "Failed to load URL (connection or SSL verification error).\n\n" << RESET;
                articleStartRow = 0;
                isHistoryNav = false;
                isRerenderOnly = false;
            }
            else {
                currentActiveUrl = inputUrl;

                if (!isHistoryNav && !isRerenderOnly) {
                    if (historyIndex < 0 || history[historyIndex] != inputUrl) {
                        // Truncate any forward history branch when navigating to a new page
                        if (historyIndex + 1 < static_cast<int>(history.size())) {
                            history.erase(history.begin() + historyIndex + 1, history.end());
                        }
                        history.push_back(inputUrl);
                        historyIndex = static_cast<int>(history.size()) - 1;
                    }
                }
                isHistoryNav = false;
                isRerenderOnly = false;

                saveLastSessionUrl(inputUrl);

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

                if (isRssFeed) {
                    parseRssFeed(headContent, pageLinks, currentPageTitle, currentPageContent);
                }
                else {
                    parseHtmlPage(headContent, baseUrl, pageLinks, currentPageTitle, currentPageContent, readerMode);
                }
            }

            std::cout << "\n";
            menuStartRow = static_cast<SHORT>(recordedLines.size() - 1);
            renderNavigationMenu(pageLinks, 0, false, history, historyIndex, readerMode);
            scrollToRow(articleStartRow);
        }

        int linkPage = 0;
        bool expandAllLinks = false;

        while (true) {
            SHORT promptRow = static_cast<SHORT>(recordedLines.size() - 1);
            std::string choice = "";

            while (true) {
                int ch = _getch();
                if (ch == 0 || ch == 224) {
                    int ext = _getch();
                    if (ext == 72) scrollBy(-3);       // Up Arrow
                    else if (ext == 80) scrollBy(3);   // Down Arrow
                    else if (ext == 73) scrollBy(-20); // Page Up
                    else if (ext == 81) scrollBy(20);  // Page Down
                    else if (ext == 61) {              // F3 Find Next
                        if (!lastSearchTerm.empty()) {
                            if (!searchInPage(lastSearchTerm, menuStartRow)) {
                                scrollToRow(menuStartRow);
                                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                                std::cout << YELLOW << "  End of page reached for: " << lastSearchTerm << "          " << RESET << std::flush;
                            }
                        }
                    }
                }
                else if (choice.empty() && (ch == 'l' || ch == 'L')) {
                    scrollToRow(menuStartRow);
                }
                else if (choice.empty() && (ch == 'a' || ch == 'A')) {
                    scrollToRow(articleStartRow);
                }
                else if (choice.empty() && (ch == 't' || ch == 'T')) {
                    scrollToRow(0);
                }
                else if (choice.empty() && (ch == 'b' || ch == 'B')) {
                    CONSOLE_SCREEN_BUFFER_INFO csbiBottom;
                    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbiBottom)) {
                        SHORT winHeight = csbiBottom.srWindow.Bottom - csbiBottom.srWindow.Top;
                        scrollToRow(std::max<SHORT>(0, promptRow - winHeight));
                    }
                }
                else if (choice.empty() && (ch == 'i' || ch == 'I')) {
                    readerMode = !readerMode;
                    if (!currentActiveUrl.empty() && !isOfflineArticleView) {
                        nextUrl = currentActiveUrl;
                        isRerenderOnly = true;
                        choice = "toggle_reader";
                        break;
                    }
                    else {
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode);
                        promptRow = static_cast<SHORT>(recordedLines.size() - 1);
                    }
                }
                else if (choice.empty() && ch == ',') {
                    if (!expandAllLinks && linkPage > 0) {
                        linkPage--;
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode);
                        promptRow = static_cast<SHORT>(recordedLines.size() - 1);
                        scrollToRow(menuStartRow);
                    }
                    else {
                        scrollToRow(menuStartRow);
                    }
                }
                else if (choice.empty() && ch == '.') {
                    int totalPages = (static_cast<int>(pageLinks.size()) + 49) / 50;
                    if (!expandAllLinks && linkPage + 1 < totalPages) {
                        linkPage++;
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode);
                        promptRow = static_cast<SHORT>(recordedLines.size() - 1);
                        scrollToRow(menuStartRow);
                    }
                }
                else if (choice.empty() && (ch == 'e' || ch == 'E')) {
                    if (!expandAllLinks && pageLinks.size() > 50) {
                        expandAllLinks = true;
                        renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode);
                        promptRow = static_cast<SHORT>(recordedLines.size() - 1);
                        scrollToRow(menuStartRow);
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
                    std::string lastUrl = loadLastSessionUrl();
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
                        std::cout << "\b \b" << std::flush;
                    }
                }
                else if (isprint(ch)) {
                    if (choice.empty()) {
                        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, promptRow });
                        std::cout << GREEN << "  Select option > " << RESET << std::string(40, ' ') << std::flush;
                        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 18, promptRow });
                    }
                    choice += static_cast<char>(ch);
                    std::cout << static_cast<char>(ch) << std::flush;
                }
            }

            if (choice.empty()) continue;

            if (choice == "resume" || choice == "toggle_reader") {
                break;
            }
            else if (choice == "x" || choice == "X") {
                scrollToRow(menuStartRow);
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                std::cout << "  " << YELLOW << "Exit program? (y/n): " << RESET << std::flush;

                int confirm = _getch();
                if (confirm == 'y' || confirm == 'Y') {
                    curl_global_cleanup();
                    return 0;
                }

                std::cout << "\r\033[J" << std::flush;
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, promptRow });
                std::cout << GREEN << "  Select option > " << RESET << std::string(20, ' ') << std::flush;
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 18, promptRow });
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
                if (!searchInPage(term, menuStartRow)) {
                    scrollToRow(menuStartRow);
                    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                    std::cout << YELLOW << "  Not found (or end of page): " << term << "          " << RESET << std::flush;
                }
                continue;
            }
            else if ((choice == "m" || choice == "M") && !inputUrl.empty() && !isOfflineArticleView) {
                scrollToRow(menuStartRow);
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                std::cout << "  " << CYAN << "Bookmark Title (Enter for '" << currentPageTitle << "'): " << RESET << std::flush;
                std::string customTitle;
                std::getline(std::cin, customTitle);
                if (customTitle.empty()) customTitle = currentPageTitle;

                std::cout << "  " << CYAN << "Category (Enter for 'General'): " << RESET << std::flush;
                std::string customCat;
                std::getline(std::cin, customCat);
                if (customCat.empty()) customCat = "General";

                saveBookmark(customCat, customTitle, inputUrl);
                std::cout << "  " << GREEN << "Saved bookmark [" << customCat << "] " << customTitle << RESET << "\n";
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, promptRow });
                std::cout << GREEN << "  Select option > " << RESET << std::string(20, ' ') << std::flush;
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 18, promptRow });
                continue;
            }
            else if (choice == "k" || choice == "K") {
                while (true) {
                    std::vector<BookmarkItem> bookmarks = loadBookmarks();
                    scrollToRow(menuStartRow);
                    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                    std::cout << "\033[J\n" << CYAN << "  === BOOKMARK CATEGORIES ===\n" << RESET;

                    if (bookmarks.empty()) {
                        std::cout << GRAY << "  No bookmarks saved yet.\n" << RESET
                            << "\n  " << GREEN << "Press Enter to close > " << RESET << std::flush;
                        std::string dummy;
                        std::getline(std::cin, dummy);
                        break;
                    }

                    std::vector<std::string> categories;
                    for (const auto& b : bookmarks) {
                        if (std::find(categories.begin(), categories.end(), b.category) == categories.end()) {
                            categories.push_back(b.category);
                        }
                    }

                    for (size_t i = 0; i < categories.size(); ++i) {
                        int count = 0;
                        for (const auto& b : bookmarks) {
                            if (b.category == categories[i]) count++;
                        }
                        std::cout << "  " << CYAN << "[" << (i + 1) << "] " << YELLOW << categories[i]
                            << GRAY << " (" << count << ")\n" << RESET;
                    }
                    std::cout << "  " << CYAN << "[0] " << WHITE << "All Bookmarks"
                        << GRAY << " (" << bookmarks.size() << ")\n" << RESET;

                    std::cout << "\n  " << GREEN << "Select category # (or Enter to close) > " << RESET << std::flush;
                    std::string catChoice;
                    std::getline(std::cin, catChoice);
                    if (catChoice.empty()) break;

                    try {
                        int catIdx = std::stoi(catChoice);
                        if (catIdx < 0 || catIdx > static_cast<int>(categories.size())) break;

                        std::string selectedCat = (catIdx == 0) ? "All Bookmarks" : categories[catIdx - 1];
                        std::vector<size_t> matchingIndices;
                        for (size_t i = 0; i < bookmarks.size(); ++i) {
                            if (catIdx == 0 || bookmarks[i].category == selectedCat) {
                                matchingIndices.push_back(i);
                            }
                        }

                        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                        std::cout << "\033[J\n" << CYAN << "  === BOOKMARKS: " << YELLOW << selectedCat << CYAN << " ===\n" << RESET;

                        for (size_t i = 0; i < matchingIndices.size(); ++i) {
                            const auto& b = bookmarks[matchingIndices[i]];
                            std::cout << "  " << CYAN << "[" << (i + 1) << "] " << WHITE << b.title
                                << GRAY << " (" << b.url << ")" << RESET << "\n";
                        }

                        std::cout << "\n  " << GREEN << "Enter # to open, d# to delete, [B] Back, or Enter to close > " << RESET << std::flush;
                        std::string bmCmd;
                        std::getline(std::cin, bmCmd);

                        if (bmCmd == "b" || bmCmd == "B") {
                            continue;
                        }
                        else if (!bmCmd.empty() && (bmCmd[0] == 'd' || bmCmd[0] == 'D')) {
                            int delNum = std::stoi(bmCmd.substr(1));
                            if (delNum >= 1 && delNum <= static_cast<int>(matchingIndices.size())) {
                                size_t realIdx = matchingIndices[delNum - 1];
                                std::cout << "  " << YELLOW << "Delete bookmark '" << bookmarks[realIdx].title << "'? (y/n): " << RESET << std::flush;
                                int c = _getch();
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
                renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode);
                scrollToRow(menuStartRow);
                continue;
            }
            else if ((choice == "s" || choice == "S") && !currentPageContent.empty()) {
                scrollToRow(menuStartRow);
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                std::cout << "  " << CYAN << "Category (Enter for 'General'): " << RESET << std::flush;
                std::string artCat;
                std::getline(std::cin, artCat);
                if (artCat.empty()) artCat = "General";

                saveArticleToFile(artCat, currentPageTitle, inputUrl, currentPageContent);
                std::cout << "  " << GREEN << "Saved article [" << artCat << "] " << currentPageTitle << RESET << "\n";
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, promptRow });
                std::cout << GREEN << "  Select option > " << RESET << std::string(20, ' ') << std::flush;
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 18, promptRow });
                continue;
            }
            else if (choice == "r" || choice == "R") {
                while (true) {
                    std::vector<SavedArticle> articles = loadSavedArticles();
                    scrollToRow(menuStartRow);
                    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                    std::cout << "\033[J\n" << CYAN << "  === SAVED ARTICLE CATEGORIES ===\n" << RESET;

                    if (articles.empty()) {
                        std::cout << GRAY << "  No saved articles found.\n" << RESET
                            << "\n  " << GREEN << "Press Enter to close > " << RESET << std::flush;
                        std::string dummy;
                        std::getline(std::cin, dummy);
                        break;
                    }

                    std::vector<std::string> categories;
                    for (const auto& a : articles) {
                        std::string cat = a.category.empty() ? "General" : a.category;
                        if (std::find(categories.begin(), categories.end(), cat) == categories.end()) {
                            categories.push_back(cat);
                        }
                    }

                    for (size_t i = 0; i < categories.size(); ++i) {
                        int count = 0;
                        for (const auto& a : articles) {
                            if ((a.category.empty() ? "General" : a.category) == categories[i]) count++;
                        }
                        std::cout << "  " << CYAN << "[" << (i + 1) << "] " << YELLOW << categories[i]
                            << GRAY << " (" << count << ")\n" << RESET;
                    }
                    std::cout << "  " << CYAN << "[0] " << WHITE << "All Saved Articles"
                        << GRAY << " (" << articles.size() << ")\n" << RESET;

                    std::cout << "\n  " << GREEN << "Select category # (or Enter to close) > " << RESET << std::flush;
                    std::string catChoice;
                    std::getline(std::cin, catChoice);
                    if (catChoice.empty()) break;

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

                        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                        std::cout << "\033[J\n" << CYAN << "  === ARTICLES: " << YELLOW << selectedCat << CYAN << " ===\n" << RESET;

                        for (size_t i = 0; i < matchingIndices.size(); ++i) {
                            const auto& a = articles[matchingIndices[i]];
                            std::cout << "  " << CYAN << "[" << (i + 1) << "] " << WHITE << a.title << RESET << "\n";
                        }

                        std::cout << "\n  " << GREEN << "Enter # to read, e# to export .txt, d# to delete, [B] Back, or Enter to close > " << RESET << std::flush;
                        std::string artCmd;
                        std::getline(std::cin, artCmd);

                        if (artCmd == "b" || artCmd == "B") {
                            continue;
                        }
                        else if (!artCmd.empty() && (artCmd[0] == 'd' || artCmd[0] == 'D')) {
                            int delNum = std::stoi(artCmd.substr(1));
                            if (delNum >= 1 && delNum <= static_cast<int>(matchingIndices.size())) {
                                size_t realIdx = matchingIndices[delNum - 1];
                                std::cout << "  " << YELLOW << "Delete article '" << articles[realIdx].title << "'? (y/n): " << RESET << std::flush;
                                int c = _getch();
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
                                    std::cout << "  " << GREEN << "Exported to " << safeName << RESET << "\n";
                                }
                            }
                            continue;
                        }
                        else if (!artCmd.empty()) {
                            int readNum = std::stoi(artCmd);
                            if (readNum >= 1 && readNum <= static_cast<int>(matchingIndices.size())) {
                                size_t realIdx = matchingIndices[readNum - 1];
                                system("cls");
                                resetRecordedScreen();

                                inputUrl = articles[realIdx].url;
                                currentPageTitle = articles[realIdx].title;
                                currentPageContent = articles[realIdx].content;
                                pageLinks.clear();
                                isOfflineArticleView = true;

                                printBrowserHeader(inputUrl.empty() ? "Offline Saved Article" : inputUrl, false);
                                articleStartRow = static_cast<SHORT>(recordedLines.size() - 1);
                                std::cout << CYAN << BOLD << currentPageTitle << RESET << "\n";
                                std::cout << CYAN << std::string(std::min<size_t>(90, currentPageTitle.length()), '=') << RESET << "\n\n";

                                std::istringstream iss(currentPageContent);
                                std::string line;
                                while (std::getline(iss, line)) {
                                    if (!line.empty()) {
                                        printWrapped(line, 90, "  ", WHITE);
                                        std::cout << "\n";
                                    }
                                }

                                std::cout << "\n";
                                menuStartRow = static_cast<SHORT>(recordedLines.size() - 1);
                                linkPage = 0;
                                expandAllLinks = false;
                                renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode);
                                scrollToRow(articleStartRow);
                                goto skip_menu_redraw;
                            }
                        }
                    }
                    catch (...) {}
                    break;
                }

                renderNavigationMenu(pageLinks, linkPage, expandAllLinks, history, historyIndex, readerMode);
                scrollToRow(menuStartRow);
            skip_menu_redraw:;
                continue;
            }
            else if ((choice == "w" || choice == "W") && !currentPageContent.empty()) {
                printArticleWithDialog(currentPageTitle, inputUrl, currentPageContent);
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, promptRow });
                std::cout << GREEN << "  Select option > " << RESET << std::string(20, ' ') << std::flush;
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 18, promptRow });
                continue;
            }
            else {
                try {
                    int idx = std::stoi(choice);
                    if (idx >= 1 && idx <= static_cast<int>(pageLinks.size())) {
                        std::string selectedTitle = pageLinks[idx - 1].title;
                        std::string selectedUrl = pageLinks[idx - 1].url;

                        scrollToRow(menuStartRow);
                        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });

                        std::cout << "  " << CYAN << "Navigate to: " << WHITE << BOLD << selectedTitle << RESET
                            << "\n  " << GRAY << selectedUrl << RESET
                            << "\n  " << YELLOW << "Confirm? (y/n): " << RESET << std::flush;

                        int confirm = _getch();
                        if (confirm == 'y' || confirm == 'Y') {
                            nextUrl = selectedUrl;
                            break;
                        }
                        else {
                            std::cout << "\033[3A\r\033[J"
                                << GREEN << "  Select option > " << RESET << std::flush;
                        }
                    }
                    else {
                        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                        std::cout << YELLOW << "  Invalid selection.                    " << RESET << std::flush;
                    }
                }
                catch (...) {
                    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, static_cast<SHORT>(promptRow + 1) });
                    std::cout << YELLOW << "  Invalid input.                        " << RESET << std::flush;
                }
            }
        }
    }

    curl_global_cleanup();
    return 0;
}