# C++ Console Web & RSS Reader

A lightweight, offline-capable terminal browser and RSS/Atom feed reader built for Windows 11 Terminal.

Installation: Download Scrape.exe if you don't want to compile. It was compiled on Windows 11 x64.

## Dependencies

- **libcurl** (`curl/curl.h`) — HTTP/HTTPS client library for loading web pages and RSS/Atom feeds.
- **Windows API & `comdlg32.lib`** (`windows.h`, `commdlg.h`, `conio.h`) — Windows console scrolling/cursor control, single-key input, and the Windows print dialog.
- **C++11+ Toolchain** (e.g., Visual Studio / MSVC on Windows x64) — Required for threads, atomics, mutexes, regular expressions, and standard containers.

## 1. Getting Started

### Startup Screen
When you launch the app, you will see the **Main Menu**:

- **`[Z]` Resume Last Session** — Reopens the last website or RSS feed you visited (stored in `last_session.txt`). Also restores your **`[I]` Reader Mode** and **`[O]` Auto-RSS** toggle settings from the previous session.
- **`[N]` New URL** — Opens the URL prompt to enter any website address (e.g., `example.com`) or type `exit` to quit.
- **`[K]` Bookmarks** — Browse and open your saved bookmarks by category (`[0]` for All Bookmarks), delete bookmarks (`d#`), or rename categories (`[RN]`).
- **`[R]` Read Articles** — Browse, read, export (`e#` to `article_<n>.txt`), or delete (`d#`) saved offline articles by category (`[0]` for All Saved Articles), or rename categories (`[RN]`).
- **`[D]` RSS Feeds** — Manage RSS/Atom feed subscriptions (`[+]` to subscribe to the current or auto-discovered feed, `[A]` to add a feed URL, `d#` to unsubscribe, `[RN]` to rename feed categories), read a combined digest (`[0]`) or category digest (`[C]`), and mark items as read (`[R]`).

## 2. Reading & Scrolling Controls

### Keyboard Scrolling
- **`Up` / `Down` Arrow** — Scroll up or down 3 lines at a time.
- **`Page Up` / `Page Down`** — Jump up or down 20 lines at a time.

### Quick Jump Shortcuts
- **`[A]` Article** — Jump straight to the start of the article body (skipping top site navigation menus).
- **`[I]` Reader Mode** — Toggle distraction-free reading (`ON`/`OFF`). Strips navigation bars, `<header>`, `<footer>`, `<aside>`, `<form>`, `<dialog>`, `<menu>`, `<iframe>`, and common cookie/consent/GDPR/sidebar/nav/banner/ad blocks. If a substantial `<article>` or `<main>` element is found, it is extracted as the sole content. Your Reader Mode state is saved to `last_session.txt` and restored automatically when you resume with **`[Z]`**.
- **`[T]` Top** — Jump to the very top of the page (URL bar and announcement banner).
- **`[B]` Bottom** — Jump to the bottom of the screen.
- **`[L]` Links** — Jump down to the **Page Links & Navigation** menu.

## 3. Searching Inside a Page

- **`/word` + `Enter`** — Type `/` followed by any word or phrase (e.g., `/security`) and press `Enter` to jump to and highlight the first match.
- **`F3`** — Jump to the next occurrence of your last search term (wraps back to the top at the end of the article).

## 4. Navigating Links & History

- **Link Selection (`#` + `Enter`)** — Enter a link number from the **Page Links & Navigation** menu and confirm with `Y`/`N` (without pressing `Enter` on confirmation) to open the link.
- **`[P]` Previous / `[F]` Forward** — Step backward or forward through your session navigation history.
- **Link Pagination (`,`, `.`, `[E]`)** — Page through links 50 at a time with `,` and `.`, or expand all links on the page with `[E]`.

## 5. Saving, Bookmarks, Feeds, Categories & Printing

- **`[M]` Bookmark Page** — Save the current page with a custom or default title, pick an existing category by number or enter a category name (automatically matching existing categories case-insensitively without creating duplicates), and confirm with a single `Y`/`N` key press.
- **`[S]` Save Offline Article** — Save the current article or feed digest to `saved_articles.txt` using the numbered category picker, case-insensitive category matching, and single-key `Y`/`N` confirmation.
- **Renaming Categories (`[RN]`)** — Available in **`[K]` Bookmarks**, **`[R]` Read Articles**, and **`[D]` RSS Feeds** to rename an existing category (case-insensitively merging into an existing category if matched) with single-key `Y`/`N` confirmation and immediate persistence.
- **`[O]` Auto-RSS** — Toggle background RSS feed polling (`ON`/`OFF`, saved in `last_session.txt`, checking every 10 minutes), showing a live `NEW` item count badge on `[D]` when updates are found.
- **`[W]` Print** — Print the current article or saved content via the Windows print dialog.
- **`[X]` Exit** — Prompt with single-key `Y`/`N` confirmation to quit the application.

## 6. Color Themes

- **`[C]` Change Color Theme — Select from a list of color themes. State is saved to `last_session.txt` and restored when program is launched.
- **`[G]' Change Background Color — Pressing G will cycle through background colors.  State is also saved and restored when program is launched.

## Subscriptions
<img width="974" height="502" alt="scrape_subscriptions" src="https://github.com/user-attachments/assets/3352786d-679f-4bd3-98c2-ef13343f9c09" />

## Category Digest: 
  **reads all feeds in user created category
<img width="974" height="506" alt="scrape_category_digest" src="https://github.com/user-attachments/assets/03d65b41-6275-46ea-840b-a36da372cd0d" />

## Bookmarks
<img width="970" height="510" alt="scrape_bookmarks" src="https://github.com/user-attachments/assets/553cd93d-8a87-4098-927b-02b4817459d1" />

## Numbered List of Articles
  **Select articles by number
<img width="973" height="505" alt="scrape_article_numbered_list" src="https://github.com/user-attachments/assets/96008dbf-d288-41c8-b563-f645e17c44fc" />

## Viewing Single RSS Feed
<img width="973" height="504" alt="scrape_article_list" src="https://github.com/user-attachments/assets/96c5d919-492f-4bf8-93df-759a1d727d61" />

## Article View
<img width="971" height="510" alt="scrape_article" src="https://github.com/user-attachments/assets/ff4efcb0-9bb1-4d03-ba9b-54b35b51985f" />

## Code Formatting
<img width="970" height="504" alt="scrape_code_formatting" src="https://github.com/user-attachments/assets/f2088820-bc19-4989-a6b0-8c59d8f5ac45" />

## Color Themes
<img width="965" height="481" alt="scrape_theme_blue" src="https://github.com/user-attachments/assets/63b3810e-393e-4b49-98d0-bd0084ce263b" />
<img width="973" height="504" alt="scrape_theme_amber" src="https://github.com/user-attachments/assets/f36ab9e4-89ed-4102-9fb0-d3201f3372b7" />
<img width="971" height="488" alt="scrape_theme_selection" src="https://github.com/user-attachments/assets/acdc99ae-be11-49fa-b97f-b618c3fff144" />

