Scrape

========================================================================
C++ CONSOLE WEB & RSS READER - USER GUIDE
========================================================================
A lightweight, offline-capable terminal browser and RSS/Atom feed reader
built for Windows 11 Terminal.


1. GETTING STARTED
------------------------------------------------------------------------
Startup Screen:
When you launch the app, you will see the Main Menu:

  [Z] Resume Last Session : Reopens the last website or RSS feed you
                            visited (stored in last_session.txt).
  [N] New URL             : Opens the URL prompt to enter any website
                            address (e.g., example.com) or type 'exit'
                            to quit.
  [K] Bookmarks           : Browse and open your saved bookmarks by
                            category.
  [R] Read Articles       : Browse, read, export, or delete saved
                            offline articles by category.


2. READING & SCROLLING CONTROLS
------------------------------------------------------------------------
Keyboard Scrolling:
  Up / Down Arrow         : Scroll up or down 3 lines at a time.
  Page Up / Page Down     : Jump up or down 20 lines at a time.

Quick Jump Shortcuts:
  [A] Article             : Jump straight to the start of the article
                            body (skipping top site navigation menus).
  [T] Top                 : Jump to the very top of the page (URL bar
                            and announcement banner).
  [B] Bottom              : Jump to the bottom of the screen.
  [L] Links               : Jump down to the Page Links & Navigation
                            menu.


3. SEARCHING INSIDE A PAGE
------------------------------------------------------------------------
  /word + Enter           : Type '/' followed by any word or phrase
                            (e.g., /security) and press Enter to jump
                            to and highlight the first match.
  F3                      : Jump to the next occurrence of your last
                            search term (wraps back to the top at the
                            end of the article).


4. NAVIGATING LINKS & HISTORY
------------------------------------------------------------------------
Every clickable link on a web page or item in an RSS feed is numbered in
the Page Links & Navigation menu at the bottom of the page:

  [1] - [N] + Enter       : Type a link number and press Enter, then
                            press Y to open it (or N to cancel).
  [,] / [.]               : Page backward or forward through links 50
                            at a time on large pages.
  [E] Show All            : Expand and display every link on the page
                            at once.
  [P] Previous            : Go back to the previous page in your
                            browsing history.


5. BOOKMARKS & OFFLINE ARTICLES
------------------------------------------------------------------------
Saving & Managing Bookmarks:
  [M] Bookmark            : Save the current URL. Enter a custom title
                            (or press Enter to keep the page title) and
                            assign a category (defaults to General).
  [K] Bookmarks           : 1. Pick a Category number (or 0 for All).
                            2. Enter a bookmark # to open it, d# (e.g.,
                               d2) to delete it, or [B] to go back to
                               the category list.

Saving, Reading, Exporting & Printing Articles:
  [S] Save Articles       : Save the full text of the current page or
                            feed for offline reading under a category of
                            your choice (defaults to General).
  [R] Read Articles       : 1. Pick a Category number (or 0 for All).
                            2. Enter an article # to read it offline,
                               e# (e.g., e1) to export it as a .txt
                               file, d# to delete it, or [B] to go back
                               to the category list.
  [W] Print               : Open the Windows Print dialog to print the
                            current page or offline article.


6. LOCAL DATA FILES
------------------------------------------------------------------------
The reader stores all data in plain text files in the same folder as
the executable:

  bookmarks.txt           : Saved bookmarks (Category|Title|URL)
  saved_articles.txt      : Full offline articles with categories,
                            titles, and URLs
  last_session.txt        : Most recently visited URL for [Z] Resume
  page.html               : Temporary cache of the last downloaded page
  article_#.txt           : Individual text files created when
                            exporting (e#) a saved article
========================================================================
