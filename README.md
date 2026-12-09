# C++ Console Web & RSS Reader



Use the .exe file if you don't want to compile. It was compiled on Windows 11 x64. 



A lightweight, offline-capable terminal browser and RSS/Atom feed reader built for Windows 11 Terminal.



## 1. Getting Started



### Startup Screen

When you launch the app, you will see the **Main Menu**:



- **`[Z]` Resume Last Session** — Reopens the last website or RSS feed you visited (stored in `last_session.txt`). Also restores your **`[I]` Reader Mode** and **`[O]` Auto-RSS** toggle settings from the previous session.

- **`[N]` New URL** — Opens the URL prompt to enter any website address (e.g., `example.com`) or type `exit` to quit.

- **`[K]` Bookmarks** — Browse and open your saved bookmarks by category.

- **`[R]` Read Articles** — Browse, read, export, or delete saved offline articles by category.



## 2. Reading & Scrolling Controls



### Keyboard Scrolling

- **`Up` / `Down` Arrow** — Scroll up or down 3 lines at a time.

- **`Page Up` / `Page Down`** — Jump up or down 20 lines at a time.



### Quick Jump Shortcuts

- **`[A]` Article** — Jump straight to the start of the article body (skipping top site navigation menus).

- **`[I]` Reader Mode** — Toggle distraction-free reading (`ON`/`OFF`). Strips navigation bars, `<header>`, `<footer>`, `<aside>`, cookie/consent/GDPR banners, sidebars, share buttons, newsletters, and ad blocks. If a substantial `<article>` or `<main>` element is found, it is extracted as the sole content. Your Reader Mode state is saved to `last_session.txt` and restored automatically when you resume with **`[Z]`**.

- **`[T]` Top** — Jump to the very top of the page (URL bar and announcement banner).

- **`[B]` Bottom** — Jump to the bottom of the screen.

- **`[L]` Links** — Jump down to the **Page Links & Navigation** menu.



## 3. Searching Inside a Page



- **`/word` + `Enter`** — Type `/` followed by any word or phrase (e.g., `/security`) and press `Enter` to jump to and highlight the first match.

- **`F3`** — Jump to the next occurrence of your last search term (wraps back to the top at the end of the article).



## 4. Navigating Links & History



Every clickable link on a web page or item in an RSS feed is numbered in the **Page Links & Navigation** menu at the bottom of the page:



- **`[1]` – `[N]` + `Enter`** — Type a link number and press `Enter`, then press `Y` to open it (or `N` to cancel).

- **`[,]` / `[.]`** — Page backward or forward through links 50 at a time on large pages.

- **`[E]` Show All** — Expand and display every link on the page at once.

- **`[P]` Previous** — Go back to the previous page in your browsing history.

- **`[F]` Forward** — Step forward to the next page in your history after going back with `[P]`.



## 5. RSS Feeds & Auto-Update



### Subscribing to Feeds (`[D]`)

Press **`[D]`** from any page to open the **RSS Feed Subscriptions** menu. From there:



- **`[+]` Subscribe** — Subscribes to the feed of the page you are currently viewing. If the current page is already an RSS/Atom feed, it subscribes to that URL directly. If the page is a regular website, the app auto-discovers the RSS/Atom feed from the `<head>` section (looking for `<link type="application/rss+xml">` or `<link type="application/atom+xml">`) and subscribes to that. You will be prompted for a **Feed Name** (defaults to the page title) and a **Category** (defaults to `General`).

- **`[A]` Add Feed** — Manually enter any RSS/Atom feed URL. The app will prepend `https://` if you omit the protocol. You will be prompted for a **Feed Name** and a **Category**.

- **`[0]` Read Combined Digest** — Fetches the latest items from **all** subscribed feeds at once and displays them in a single scrollable digest. Unseen items are tagged with a green **[NEW]** badge. After you view the digest, all displayed items are marked as seen so they will not show `[NEW]` again.

- **`[1]` – `[N]`** — Open a single subscribed feed directly (full RSS view with all items from that source).

- **`d#`** — Unsubscribe from a feed (e.g., `d2` removes the second feed). You will be prompted to confirm with `Y`.

- **`Enter`** — Close the feed menu and return to the current page.



### New Item Badge

- When you open the Combined Digest via **`[D]`** → **`[0]`**, any feed item whose URL has **not** appeared before is prefixed with a green bold **[NEW]** tag.

- If **`[O]` Auto-RSS** is enabled and new items arrive in the background, a live count badge appears next to **`[D]`** in the navigation bar (e.g., **`[D]` Feeds (3 NEW)**). The badge clears once you open the digest and the items are marked as seen.

- Seen-item tracking is stored in `seen_feeds.txt` so `[NEW]` badges persist across app restarts.



### Background Auto-Update (`[O]`)

- **`[O]` Auto-RSS** — Toggle background feed polling `ON`/`OFF`. When **`ON`**, the app silently re-checks all subscribed feeds every **10 minutes** in a background thread. New items are cached and the **NEW count badge** next to **`[D]`** updates in real time without interrupting your reading. When **`OFF`**, no background polling occurs and you must manually refresh via **`[D]`** → **`[0]`**.

- Your **`[O]`** state is saved to `last_session.txt` and restored automatically when you resume with **`[Z]`**.

- The toggle works from any page, including offline saved articles. It does not require you to be on a feed page.



## 6. Bookmarks & Offline Articles



### Saving & Managing Bookmarks

- **`[M]` Bookmark** — Save the current URL. Enter a custom title (or press `Enter` to keep the page title) and assign a category (defaults to `General`).

- **`[K]` Bookmarks**

  1. Pick a **Category number** (or `0` for All).

  2. Enter a bookmark `#` to open it, `d#` (e.g., `d2`) to delete it, or `[B]` to go back to the category list.



### Saving, Reading, Exporting & Printing Articles

- **`[S]` Save Articles** — Save the full text of the current page or feed for offline reading under a category of your choice (defaults to `General`).

- **`[R]` Read Articles**

  1. Pick a **Category number** (or `0` for All).

  2. Enter an article `#` to read it offline, `e#` (e.g., `e1`) to export it as a `.txt` file, `d#` to delete it, or `[B]` to go back to the category list.

- **`[W]` Print** — Open the Windows Print dialog to print the current page or offline article.



## 7. Local Data Files



The reader stores all data in plain text files in the same folder as the executable:



| File | Purpose |
| :--- | :--- |
| `bookmarks.txt` | Saved bookmarks (`Category\|Title\|URL`) |
| `saved_articles.txt` | Full offline articles with categories, titles, and URLs |
| `last_session.txt` | Most recently visited URL, **`[I]` Reader Mode** state (`READER_MODE=0/1`), and **`[O]` Auto-RSS** state (`AUTO_RSS=0/1`) for **`[Z]`** Resume |
| `feeds.txt` | RSS/Atom feed subscriptions (`Category\|Title\|URL`) |
| `seen_feeds.txt` | URLs of feed items already viewed (drives the **[NEW]** badge) |
| `page.html` | Temporary cached HTML for the current page (auto-overwritten each load) |
| `print_temp.txt` | Temporary file used by **`[W]`** Print (auto-deleted after printing) |
