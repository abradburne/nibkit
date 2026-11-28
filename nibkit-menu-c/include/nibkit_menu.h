/* nibkit for C and C++: DSlot's menu for an app's touch screen (1024 x 768), and what its pages
 * show: DSlot's settings and an emulator's options, brightness, the clock, the battery, the volume.
 *
 * Fill a page, answer the buttons and touches, draw it:
 *
 *     NibMenu *m = nib_menu_new();
 *     nib_menu_begin(m, "MOLE PATROL", "A  choose   \xc2\xb7   B  resume");
 *     nib_menu_tab(m, "Play", 1);
 *     nib_menu_tab(m, "States", 0);
 *     nib_menu_row(m, "Resume", NIB_VALUE_NONE, NULL, 0);
 *     nib_menu_row(m, "Fast-forward", NIB_VALUE_TEXT, "Off", 0);
 *     nib_menu_status(m, "5:05 PM", 76, 0, 1, 0.0f);
 *     NibEffect e = nib_menu_key(m, NIB_KEY_DOWN);
 *     int w, h;
 *     const uint8_t *rgba = nib_menu_render(m, &w, &h);
 *
 * A page is filled again after anything changes (begin, tabs, rows or cards); the highlighted
 * row, the scroll position and the highlighted card are kept from one filling to the next, so
 * the highlight stays where the player left it. Adding a card makes the page a shelf of cards
 * (save states) instead of rows. Strings are UTF-8 and copied; a picture is copied too.
 *
 * The layout, colours, face and button rules are DSlot's: see nibkit's `menu` module.
 */

#ifndef NIBKIT_MENU_H
#define NIBKIT_MENU_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* This header's version: major * 10000 + minor * 100 + patch (0.4.1). */
#define NIBKIT_MENU_VERSION 401

/* The library's version, as NIBKIT_MENU_VERSION in the header it was built with: a program
 * that uses a function added after the oldest library it supports checks it at run time. */
int nib_menu_version(void);
/* The pixels to a screen unit for a frame `width` x `height` pixels (the screen is 1024 x 768
 * units): the most at which the screen fits in it, keeping its shape, never below 0.05. 1 on the
 * RG DS+'s panels, 0.25 on a DS screen's 256 x 192. */
float nib_menu_scale_for(int width, int height);

typedef struct NibMenu NibMenu;

/* What a row shows on its right. `text` is the value; `number` is a rating (0-5) or a level
 * (0-100). */
enum {
    NIB_VALUE_NONE = 0,      /* an action: nothing on the right */
    NIB_VALUE_TEXT = 1,      /* set here: white, with < > when highlighted */
    NIB_VALUE_INHERITED = 2, /* "Use GB (Light)": muted */
    NIB_VALUE_MORE = 3,      /* opens a page or list: "2 on >" */
    NIB_VALUE_STARS = 4,     /* number: 0-5 */
    NIB_VALUE_SLIDER = 5,    /* number: 0-100 */
    NIB_VALUE_PROMPT = 6,    /* waiting for its second press: white */
    NIB_VALUE_WARNING = 7    /* the same, for an action that deletes: red */
};

/* The buttons, by what is printed on them. */
enum {
    NIB_KEY_UP = 0,
    NIB_KEY_DOWN = 1,
    NIB_KEY_LEFT = 2,
    NIB_KEY_RIGHT = 3,
    NIB_KEY_A = 4,
    NIB_KEY_B = 5,
    NIB_KEY_X = 6,
    NIB_KEY_Y = 7,
    NIB_KEY_L = 8,
    NIB_KEY_R = 9
};

/* What a button or touch asks of the app. */
enum {
    NIB_EFFECT_NONE = 0,   /* nothing (the highlight may have moved: draw again) */
    NIB_EFFECT_CHANGE = 1, /* step row `index`'s value by `step` (-1 or +1) */
    NIB_EFFECT_CHOOSE = 2, /* act on row `index` */
    NIB_EFFECT_USE = 3,    /* Y on row `index`: back to the level above (clear it here) */
    NIB_EFFECT_PAGE = 4,   /* show tab `index` */
    NIB_EFFECT_BACK = 5,   /* B: back a level, or close the menu */
    NIB_EFFECT_CARD = 6    /* button `key` (A, X, Y) on card `index` */
};

typedef struct {
    int kind;
    int index;
    int step;
    int key;
} NibEffect;

NibMenu *nib_menu_new(void);
void nib_menu_free(NibMenu *m);

/* Starts filling a page: its title (the line under the tabs) and its hint line. */
void nib_menu_begin(NibMenu *m, const char *title, const char *hint);
void nib_menu_tab(NibMenu *m, const char *label, int selected);
/* A heading over the rows that follow: small and faint, never highlighted. */
void nib_menu_heading(NibMenu *m, const char *label);
void nib_menu_row(NibMenu *m, const char *label, int value_kind, const char *text, int number);
/* A card on a shelf: a picture (RGBA, rows top first; NULL for an empty slot) and its label. */
void nib_menu_card(NibMenu *m, const char *label, const uint8_t *rgba, int width, int height);
/* The resume point (written when the game was left), added before the slots: drawn apart from
 * them and differently, its label when it was written ("Today 4:41 PM"). A loads it; X and Y
 * do nothing on it. Open the shelf on nib_menu_first_slot(m), the first numbered slot. */
void nib_menu_resume_card(NibMenu *m, const char *label, const uint8_t *rgba, int width,
                          int height);
int nib_menu_first_slot(const NibMenu *m);
/* The bar: the clock as shown, the battery (-1 if none) and whether it is charging, and the slot
 * in the bar's edge: 1 for the DS card slot, 2 for slot-2 with carts `cart_width` wide (GBA 560). */
void nib_menu_status(NibMenu *m, const char *clock, int battery, int charging, int slot, float cart_width);

/* The highlighted row (counting headings) or card, and moving it. */
int nib_menu_row_at(const NibMenu *m);
void nib_menu_set_row(NibMenu *m, int row);
int nib_menu_card_at(const NibMenu *m);
void nib_menu_set_card(NibMenu *m, int card);

NibEffect nib_menu_key(NibMenu *m, int key);
/* A finger down at (x, y), in screen units (0-1024, 0-768). */
NibEffect nib_menu_touch(NibMenu *m, float x, float y);
/* A finger on a page of text to read (the Help page's topics, below), which has no highlight
 * and no rows to tap: give it every touch, NIB_DRAG_DOWN where the finger comes down,
 * NIB_DRAG_MOVE where it moves to, NIB_DRAG_UP when it lifts (y in screen units). The page
 * follows the finger a line at a time; 1 if it scrolled (draw it again). Since 0.3.0. */
enum { NIB_DRAG_DOWN = 0, NIB_DRAG_MOVE = 1, NIB_DRAG_UP = 2 };
int nib_menu_drag(NibMenu *m, int phase, float y);

/* The page drawn, RGBA, rows top first, `*width` x `*height` (1024 x 768): valid until the next
 * call on `m`. */
const uint8_t *nib_menu_render(NibMenu *m, int *width, int *height);

/* The top screen while the menu is open, in the same kind of buffer as nib_menu_render.
 *
 * Paused: `game` (RGBA, any size, rows top first; NULL for none) scaled by nearest pixel to fill
 * the screen keeping its shape, dimmed, with `title` ("Paused") large and `subtitle` (the game's
 * name and time today) under it. */
const uint8_t *nib_top_paused(NibMenu *m, const uint8_t *game, int gw, int gh,
                              const char *title, const char *subtitle, int *width, int *height);

/* Saving on exit (0.4.1): `game` scaled by nearest pixel behind a deep 82% black scrim, with `title`
 * (the game's name) large in bold white and `status` ("Saving your place…" / "Saving…") in bold
 * gold underneath. */
const uint8_t *nib_top_saving(NibMenu *m, const uint8_t *game, int gw, int gh,
                              const char *title, const char *status, int *width, int *height);

/* On a shelf of save states: the highlighted one's `picture` large (NULL for an empty slot), its
 * `name` ("Slot 2") beside it, `under` that ("Quick slot", or NULL), then `n` lines of
 * `labels[i]` and `values[i]` ("Saved", "Today 4:41 PM"). */
const uint8_t *nib_top_state(NibMenu *m, const uint8_t *picture, int pw, int ph,
                             const char *name, const char *under,
                             const char *const *labels, const char *const *values, int n,
                             int *width, int *height);

/* ---- DSlot's settings and an emulator's options -------------------------------------------
 *
 * The same file, rows and words as DSlot's own pages (DSlot's docs/emulators.md, "One place for
 * each option"). Values cross as text: a string as it is, a number in decimal, a toggle "true" or
 * "false". A scope is "system", a console ("NDS") or a game ("NDS/<ROM name>", the ROM's file
 * name without its extension). Strings returned are valid until the next call on the same
 * handle. */

typedef struct NibSettings NibSettings;
typedef struct NibOptions NibOptions;

/* DSlot's settings file (nibOS); NULL where there is none (the stock OS). */
NibSettings *nib_settings_open(void);
NibSettings *nib_settings_open_file(const char *path);
void nib_settings_free(NibSettings *s);
/* Reads the file again; writes it (atomically): 0 on success, -1 on failure. */
void nib_settings_reload(NibSettings *s);
int nib_settings_save(NibSettings *s);
/* A key ("dsperate.hires3d") set at a scope exactly, as text; NULL if unset. */
const char *nib_settings_get(NibSettings *s, const char *scope, const char *key);
void nib_settings_set_text(NibSettings *s, const char *scope, const char *key, const char *value);
void nib_settings_set_int(NibSettings *s, const char *scope, const char *key, int64_t value);
void nib_settings_set_bool(NibSettings *s, const char *scope, const char *key, int value);
/* Clears a key at a scope, so the level above applies there ("Use ..."). */
void nib_settings_reset(NibSettings *s, const char *scope, const char *key);

/* Emulator `id`'s ("dsperate") options for `system` ("NDS"), from the descriptions DSlot reads;
 * or from a description's text. NULL if there is none, or it isn't valid. */
NibOptions *nib_options_load(const char *id, const char *system);
NibOptions *nib_options_from_text(const char *id, const char *description, const char *system);
void nib_options_free(NibOptions *o);
int nib_options_count(NibOptions *o);

/* Option `i`: its key in the settings file, its label, its kind (0 a choice, 1 a toggle,
 * 2 a number), a choice's values (`label` 0: the value as text; 1: its label as shown), a
 * number's range and step (returns its unit; NULL if it isn't a number), its default (NULL: the
 * emulator's own, not passed). */
const char *nib_option_key(NibOptions *o, int i);
const char *nib_option_label(NibOptions *o, int i);
int nib_option_kind(NibOptions *o, int i);
int nib_option_choices(NibOptions *o, int i);
const char *nib_option_choice(NibOptions *o, int i, int j, int label);
const char *nib_option_range(NibOptions *o, int i, int64_t *min, int64_t *max, int64_t *step);
const char *nib_option_default(NibOptions *o, int i);

/* A value as its row shows it; the value one step on or back (`dir` +1 or -1) from `from` (NULL:
 * from the default), round a choice and held at a number's ends. */
const char *nib_option_show(NibOptions *o, int i, const char *value);
const char *nib_option_step(NibOptions *o, int i, const char *from, int dir);

/* Option `i`'s value seen from the game's page (`rom`: the ROM's name without its extension) or
 * the console's (`rom` NULL); NULL when set nowhere and with no default. `*level`: 3 the game,
 * 2 the console, 1 the system, 0 its default or nowhere. */
const char *nib_option_value(NibOptions *o, int i, NibSettings *s, const char *rom, int *level);
/* What its row shows when not set at its page's level: "Use NDS (2x)", "Use default (On)" or
 * "Use DSperate's own". */
const char *nib_option_inherit(NibOptions *o, int i, NibSettings *s, const char *rom);
/* Sets option `i` at `scope` (text, parsed by its kind): 0, or -1 if it isn't one of its
 * values. Save with nib_settings_save. */
int nib_option_set(NibOptions *o, int i, NibSettings *s, const char *scope, const char *value);
/* The command-line words a value adds: how many, then each. */
int nib_option_words(NibOptions *o, int i, const char *value);
const char *nib_option_word(NibOptions *o, int j);

/* ---- The System page ------------------------------------------------------------------------
 *
 * -1 where the system doesn't let an app have one (the stock OS keeps brightness and volume). */

/* `screen` 0 the top, 1 the bottom; set at once as a slider moves, save when it is let go of. */
int nib_backlight_get(int screen);
void nib_backlight_set(int screen, int percent);
void nib_backlight_save(void);
/* 12-hour (1) or 24-hour (0), for every app; setting it: 0 on success, -1 on failure. */
int nib_clock_hour12(void);
int nib_clock_set_hour12(int on);
/* The time now as the bar shows it ("17:05", "5:05 PM"); valid until the next call on `m`. */
const char *nib_menu_clock(NibMenu *m);
/* The battery's charge in percent and whether it is charging (`charging` may be NULL). */
int nib_battery(int *charging);
int nib_volume_get(void);
void nib_volume_set(int percent);

/* ---- The Connections page -------------------------------------------------------------------
 *
 * Wi-Fi and Bluetooth on or off and the paired Bluetooth devices, each connected or disconnected
 * with one press (its battery shown where it says), as DSlot's Wi-Fi and Bluetooth pages show
 * them: a page of its own in a pause menu. Keep one while the menu is open:
 *
 *     NibConnections *c = nib_connections_new();          // NULL: none here (the stock OS)
 *     // filling the page, each time it is shown:
 *     nib_menu_begin(m, nib_connections_title(c), nib_connections_hint());
 *     nib_menu_tab(m, "Play", 0); ... nib_menu_tab(m, "Connections", 1);
 *     int first = nib_connections_fill(c, m);
 *     // on NIB_EFFECT_CHOOSE or NIB_EFFECT_CHANGE for row `index`:
 *     nib_connections_act(c, e.index - first);
 *     // the menu closing:
 *     nib_connections_free(c);
 *
 * The work (D-Bus to iwd and BlueZ) is done on a thread of its own; fill the page again every
 * frame or so to show how it went. */
typedef struct NibConnections NibConnections;
NibConnections *nib_connections_new(void);
void nib_connections_free(NibConnections *c);
/* What is being done ("Connecting..."), what it came to, or the page's name; valid until the
 * next call on `c`. */
const char *nib_connections_title(NibConnections *c);
const char *nib_connections_hint(void);
/* Adds the page's rows to `m`; returns the index of the first. */
int nib_connections_fill(NibConnections *c, NibMenu *m);
/* Acts on the page's row `row` (counted from its first): 1 if it did something. */
int nib_connections_act(NibConnections *c, int row);

/* ---- The Help page ---------------------------------------------------------------------------
 *
 * What's new in the running release and the system's help topics (nibOS keeps them as text
 * files in /usr/share/nibos: nibkit's `guide`), listed, and each read as a page of text, as
 * DSlot's System -> Help shows them: a page of its own, or a row on the System page that opens
 * it. Up / down scroll a topic a line, left / right a screen, and a finger drags it. Keep one
 * while the menu is open (since 0.3.0):
 *
 *     NibHelp *h = nib_help_new();          // NULL: no files here (the stock OS)
 *     // filling the page, each time it is shown:
 *     nib_menu_begin(m, nib_help_title(h), nib_help_hint(h));
 *     nib_menu_tab(m, "Play", 0); ... nib_menu_tab(m, "System", 1);
 *     nib_help_fill(h, m);                  // the rows are the page's whole
 *     // on NIB_EFFECT_CHOOSE for row `index`:
 *     nib_help_choose(h, e.index);
 *     // on NIB_EFFECT_BACK: back to the list, or (0) leave the page as B would
 *     if (!nib_help_back(h)) { ... }
 *     // every touch, for a topic dragged with a finger:
 *     nib_menu_drag(m, NIB_DRAG_DOWN, y); ...
 *     // the menu closing:
 *     nib_help_free(h);
 */
typedef struct NibHelp NibHelp;
NibHelp *nib_help_new(void);
void nib_help_free(NibHelp *h);
/* The topic being read ("Controls"), or "Help"; valid until the next call on `h`. */
const char *nib_help_title(NibHelp *h);
/* The list's hint, or the one for reading; valid until this is next called on `h`. */
const char *nib_help_hint(NibHelp *h);
/* Puts the page's title, hint and rows on `m`, the list or the topic's lines; returns 0. */
int nib_help_fill(NibHelp *h, NibMenu *m);
/* Reads the topic on the list's row `row`: 1 if it opened one. */
int nib_help_choose(NibHelp *h, int row);
/* From a topic back to the list: 1; 0 on the list (B is the app's). */
int nib_help_back(NibHelp *h);
/* 1 while a topic is read. */
int nib_help_reading(NibHelp *h);

/* ---- Toasts over a game that is playing -----------------------------------------------------
 *
 * DSlot's style for a short notice, the same in every app: a rounded panel with a heading in
 * the colour of its kind, a title in white with an unlock's points in gold at its right, a
 * detail line under them, and a badge (RGBA, rows top first) square at the left, as tall as the
 * lines; as wide as its longest line wants within two thirds of the screen, long lines ending
 * in an ellipsis. Drawn for a frame of any size at nib_menu_scale_for's scale, into RGBA with
 * straight alpha (clear corners, the panel a little see-through), `*width` x `*height`, sized to
 * the toast, with `*x`, `*y` where its top left goes on the frame: the bottom right, a margin
 * in, the corner every app's toast sits in. Any out pointer may be NULL.
 *
 * A NibToast is filled a call at a time, as a page is: nib_toast_begin (or nib_toast_unlock)
 * clears it, then the parts. Strings and the badge are copied, so they need only live through
 * the call. Draw one yourself with nib_toast_render, or queue it:
 *
 *     NibToasts *q = nib_toasts_new();
 *     NibToast *t = nib_toast_new();
 *     // something to say:
 *     nib_toast_unlock(t, "First Blood", "Win a battle", 25);
 *     nib_toast_await_badge(t, "123456");          // fetched elsewhere, by its name
 *     nib_toasts_push(q, t);                       // copied: t can be begun again at once
 *     // the badge arrives (copied):
 *     nib_toasts_badge(q, "123456", rgba, 64, 64);
 *     // once a frame:
 *     uint64_t shown = nib_toasts_tick(q, now_ms);
 *     if (shown != last) {                         // another toast, or its badge came
 *         int w, h, x, y;
 *         const uint8_t *px = nib_toasts_render(q, frame_w, frame_h, &w, &h, &x, &y);
 *         // px NULL: nothing to show; else lay it over the frame at (x, y) until it changes
 *         last = shown;
 *     }
 *
 * The queue shows one toast at a time, in turn, each for its kind's time (an unlock 4 s,
 * anything else 2.5 s; nib_toast_shows for another), an unlock awaiting its badge waiting for
 * it up to 1.5 s at the head of the queue and then showing without it (taking it if it comes
 * later). `now_ms` is any clock in milliseconds that only goes forward: SDL_GetTicks(), or the
 * frames played x 1000 / 60 for toasts that wait while the game is paused. A picture is valid
 * until the next call on its NibToast or NibToasts. Drawing is text rasterised (a few
 * milliseconds): nib_toasts_render draws once per toast and frame size and hands back the same
 * picture after, but keep the call that draws off a real-time thread (or drop to SCHED_OTHER
 * around it). */
typedef struct NibToast NibToast;
typedef struct NibToasts NibToasts;

enum {
    NIB_TOAST_INFO = 0,    /* the heading dim */
    NIB_TOAST_UNLOCK = 1,  /* the heading gold: an achievement */
    NIB_TOAST_PROBLEM = 2, /* the heading red */
    NIB_TOAST_PROGRESS = 3,  /* an indicator: the heading dim (0.1.3) */
    NIB_TOAST_CHALLENGE = 4, /* an indicator: the heading gold (0.1.3) */
};

NibToast *nib_toast_new(void);
void nib_toast_free(NibToast *t);
/* Starts a toast of `kind` saying `title`: no heading, detail, points or badge, its kind's
 * time. */
void nib_toast_begin(NibToast *t, int kind, const char *title);
/* Starts an achievement unlocked: headed "Achievement unlocked" in gold, its title, detail (NULL
 * for none) and points. */
void nib_toast_unlock(NibToast *t, const char *title, const char *detail, int points);
/* Starts a progress indicator: headed "Progress", its title, `measured` ("42/100") under it.
 * (0.1.3) */
void nib_toast_progress(NibToast *t, const char *title, const char *measured);
/* Starts a challenge indicator: its title and (nib_toast_badge) badge. NibIndicators shows a
 * challenge as its badge alone; the title and the "Challenge" heading in gold are drawn only
 * when it shares the progress panel. (0.1.3) */
void nib_toast_challenge(NibToast *t, const char *title);
void nib_toast_header(NibToast *t, const char *header);
void nib_toast_detail(NibToast *t, const char *detail);
/* An unlock's points, at the title's right ("1 point", "25 points"); 0 for none. */
void nib_toast_points(NibToast *t, int points);
/* The badge: `rgba` is `width` x `height` x 4 bytes, straight alpha, copied during the call. */
void nib_toast_badge(NibToast *t, const uint8_t *rgba, int width, int height);
/* The badge is on its way and will come to nib_toasts_badge as `name`. */
void nib_toast_await_badge(NibToast *t, const char *name);
/* How long it shows in a queue, instead of its kind's time. */
void nib_toast_shows(NibToast *t, int ms);
/* The toast drawn for a `frame_w` x `frame_h` frame; valid until the next call on `t`. A badge
 * is never under 56 units (the lines centred beside it). */
const uint8_t *nib_toast_render(NibToast *t, int frame_w, int frame_h, int *width, int *height,
                                int *x, int *y);
/* The badge's square in the last picture nib_toast_render gave, in its pixels: 1, or 0 (the outs
 * untouched) without a badge. (0.1.3) */
int nib_toast_badge_rect(const NibToast *t, int *x, int *y, int *width, int *height);
/* A challenge's ring: paints a gold rounded frame just outside the badge's square (x, y, w, h,
 * moved to where the panel is in `rgba`) into `rgba`, `width` x `height` pixels with straight
 * alpha drawn at `scale` (nib_menu_scale_for), at `strength` (0-1, nib_toast_pulse_strength)
 * over what is there. No text drawn: cheap enough to call on a copy of the panel's pixels at
 * each step of the pulse, on any thread. At 0 it changes nothing. (0.1.3) */
void nib_toast_pulse(uint8_t *rgba, int width, int height, int x, int y, int w, int h,
                     float scale, float strength);
/* The ring's strength `ms` after it started: a fifth to full and back every 1.8 s. (0.1.3) */
float nib_toast_pulse_strength(uint64_t ms);
/* Where indicator panels go on a `frame_w` x `frame_h` frame: one column at the bottom left, the
 * toasts' margin in, `n` panels from the top down, `sizes` (width, height pairs) in, each one's
 * top left out in `places` (x, y pairs; -1, -1 for one left out). What doesn't fit is left out:
 * the first `pinned` (the progress panel) kept first, then from the bottom up (the newest kept
 * before the oldest). Returns how many were placed. (0.1.3) */
int nib_toast_stack(int frame_w, int frame_h, int n, const int *sizes, int pinned, int *places);

NibToasts *nib_toasts_new(void);
void nib_toasts_free(NibToasts *q);
/* Queues what `t` says, after those waiting; its id (never 0), as nib_toasts_shown_id gives it. */
uint64_t nib_toasts_push(NibToasts *q, const NibToast *t);
/* A badge arrives, copied: every toast awaiting `name` has it, the one on show too. */
void nib_toasts_badge(NibToasts *q, const char *name, const uint8_t *rgba, int width, int height);
/* What is on show at `now_ms`, moving to the next toast when its time is up: 0 for nothing,
 * else a number that changes whenever what is shown does (time to render it again). */
uint64_t nib_toasts_tick(NibToasts *q, uint64_t now_ms);
/* Which toast is on show, as nib_toasts_push numbered it; 0 for none. */
uint64_t nib_toasts_shown_id(const NibToasts *q);
/* The toast on show drawn for a `frame_w` x `frame_h` frame (once, then kept); NULL for none.
 * Valid until the next call on `q`. */
const uint8_t *nib_toasts_render(NibToasts *q, int frame_w, int frame_h, int *width,
                                 int *height, int *x, int *y);
/* Drops every toast, the one on show too. */
void nib_toasts_clear(NibToasts *q);

/* ---- RetroAchievements' indicators (0.1.3) ---------------------------------------------------
 *
 * On screen while they last, rather than queued: the progress of the achievement being
 * measured (one at a time, updated in place, until rcheevos takes it down) as a panel, and the
 * challenges under way as icons: each just its badge (56 units, rounded corners) in a gold ring
 * that pulses slowly, the whole icon 80% opaque (0.1.4; in 0.1.3 a panel each). A challenge for
 * the achievement whose progress is shown is no icon: the progress panel shows it, headed
 * "Challenge", its badge ringed. Bottom left (the toasts are bottom right): the progress panel
 * at the top, the icons in a row under it, the newest at the right; icons that don't fit across
 * are left out, the oldest first. One awaiting its badge waits for it up to 1.5 s, as an unlock
 * does (an icon then shows a dark square until it comes).
 *
 *     NibIndicators *ind = nib_indicators_new();
 *     // rcheevos says:
 *     nib_toast_progress(t, "Collector", "42/100");
 *     nib_toast_await_badge(t, "12345");             // or nib_toast_badge
 *     nib_indicators_progress(ind, id, t);           // copied
 *     nib_toast_challenge(t, "No Damage");
 *     nib_toast_badge(t, rgba, 64, 64);
 *     nib_indicators_challenge(ind, id2, t);
 *     nib_indicators_badge(ind, "12345", rgba, 64, 64);
 *     // once a frame:
 *     uint64_t shown = nib_indicators_tick(ind, now_ms);
 *     if (shown != last) {                           // what they say, or the ring's next step
 *         int w, h, x, y;
 *         const uint8_t *px = nib_indicators_render(ind, frame_w, frame_h, &w, &h, &x, &y);
 *         // px NULL: none; else lay it over the frame at (x, y) until it changes
 *         last = shown;
 *     }
 *
 * While a ring pulses (nib_indicators_pulsing), the number changes 16 times a second; the panels
 * are drawn (text rasterised, a few milliseconds) only when what they say or the frame's size
 * changes, and the ring alone painted again otherwise. Keep a render whose tick changed off a
 * real-time thread, as a toast's. `now_ms` is any clock in milliseconds that only goes
 * forward. */
typedef struct NibIndicators NibIndicators;

NibIndicators *nib_indicators_new(void);
void nib_indicators_free(NibIndicators *i);
/* Achievement `id`'s progress, as `t` says it (nib_toast_progress and its badge): up, or updated
 * in place. Copied. */
void nib_indicators_progress(NibIndicators *i, uint32_t id, const NibToast *t);
void nib_indicators_hide_progress(NibIndicators *i);
/* Achievement `id`'s challenge, as `t` says it (nib_toast_challenge and its badge): up after
 * those up, or updated in place. Copied. */
void nib_indicators_challenge(NibIndicators *i, uint32_t id, const NibToast *t);
void nib_indicators_end_challenge(NibIndicators *i, uint32_t id);
/* Every indicator down (the game changed, the machine was reset). */
void nib_indicators_clear(NibIndicators *i);
/* A badge arrives, copied: every indicator awaiting `name` has it. */
void nib_indicators_badge(NibIndicators *i, const char *name, const uint8_t *rgba, int width,
                          int height);
/* What is on show at `now_ms`: 0 for nothing, else a number that changes whenever the picture
 * does. */
uint64_t nib_indicators_tick(NibIndicators *i, uint64_t now_ms);
/* 1 while a challenge's ring pulses. */
int nib_indicators_pulsing(const NibIndicators *i);
/* The indicators as the last tick found them, stacked in one picture for a `frame_w` x `frame_h`
 * frame (RGBA, straight alpha, clear between the panels), and where on it it goes; NULL for
 * none. Valid until the next call on `i`. */
const uint8_t *nib_indicators_render(NibIndicators *i, int frame_w, int frame_h, int *width,
                                     int *height, int *x, int *y);

/* ---- The volume and brightness indicator (0.2.3) -------------------------------------------
 *
 * nibOS changes the volume (the volume keys) and both screens' brightness (Menu + volume) from
 * anywhere, and announces each step; a NibLevels watches for that from when it is made, and
 * shows the new level as a small panel at the bottom right (where a toast goes): a speaker or a
 * sun, a bar filled to the level, the percent. It holds for 1.5 s after the last press, then
 * fades away over 0.5 s. Only the keys announce: a level the app sets itself (a slider) shows
 * only through nib_levels_show.
 *
 *     NibLevels *lv = nib_levels_new();
 *     // once a frame:
 *     uint64_t shown = nib_levels_tick(lv, now_ms);
 *     if (shown != last) {                           // another level, or the fade's next step
 *         int w, h, x, y;
 *         const uint8_t *px = nib_levels_render(lv, frame_w, frame_h, &w, &h, &x, &y);
 *         // px NULL: none; else lay it over the frame at (x, y) until it changes
 *         last = shown;
 *     }
 *     // a toast on show sits nib_levels_lift(lv, frame_w, frame_h) pixels higher meanwhile
 *
 * The opacity is in the picture's alpha (32 steps); the panel is drawn (text rasterised, under
 * a millisecond) when the level or the frame's size changes, and only faded otherwise. `now_ms`
 * is any clock in milliseconds that keeps going while the game is paused. */
typedef struct NibLevels NibLevels;

enum {
    NIB_LEVEL_VOLUME = 0,
    NIB_LEVEL_BRIGHTNESS = 1
};

NibLevels *nib_levels_new(void);
void nib_levels_free(NibLevels *l);
/* 1 if nibOS's announcements are watched; 0 where there are none (the stock OS). */
int nib_levels_watching(const NibLevels *l);
/* Shows a level the app set itself (`what` NIB_LEVEL_*), from `now_ms`. */
void nib_levels_show(NibLevels *l, int what, int percent, uint64_t now_ms);
/* Takes in what nibOS announced; what is on show at `now_ms`: 0 for nothing, else a number
 * that changes whenever the picture does. */
uint64_t nib_levels_tick(NibLevels *l, uint64_t now_ms);
/* The indicator as the last tick found it, for a `frame_w` x `frame_h` frame (RGBA, straight
 * alpha, its opacity in the alpha), and where on it it goes; NULL for none. Valid until the
 * next call on `l`. */
const uint8_t *nib_levels_render(NibLevels *l, int frame_w, int frame_h, int *width,
                                 int *height, int *x, int *y);
/* How many pixels higher a toast goes while the indicator shows; 0 when it doesn't. */
int nib_levels_lift(const NibLevels *l, int frame_w, int frame_h);
/* Hides it at once (a menu opens over the game). */
void nib_levels_hide(NibLevels *l);

/* ---- The low battery (0.4.0) ---------------------------------------------------------------
 *
 * nibOS warns when the battery runs low (at 10% and 5%) and powers off cleanly near empty, when
 * the app gets SIGTERM as from the power menu. A NibBattery watches for that from when it is
 * made: each time the battery gets worse, news for a toast (nib_battery_news), and from 5% on an
 * indicator that stays at the top right, DSlot's battery icon in red and the percent left, till
 * the charger goes in or the device powers off. Off nibOS it never shows anything.
 *
 *     NibBattery *bat = nib_battery_new();
 *     // once a frame:
 *     uint64_t shown = nib_battery_tick(bat);
 *     const char *title, *detail;
 *     if (nib_battery_news(bat, &title, &detail))
 *         ...a problem toast: title, detail...
 *     if (shown != last) {                           // another percent, or gone (0)
 *         int w, h, x, y;
 *         const uint8_t *px = nib_battery_render(bat, frame_w, frame_h, &w, &h, &x, &y);
 *         // px NULL: none; else lay it over the frame at (x, y) until it changes
 *         last = shown;
 *     }
 *
 * The tick is cheap: the alert file is read only when inotify says it changed. The picture is
 * drawn (a few hundred pixels of text) when the percent changes. Check nib_menu_version() >=
 * 400 before calling these against a library that may be older. */
typedef struct NibBattery NibBattery;

NibBattery *nib_battery_new(void);
void nib_battery_free(NibBattery *b);
/* What is on show: 0 for nothing, else a number that changes whenever the picture does. */
uint64_t nib_battery_tick(NibBattery *b);
/* 1 once each time the battery gets worse, with a toast's title and the line under it
 * (NUL-terminated, valid until the next call on `b`); 0 with nothing new. */
int nib_battery_news(NibBattery *b, const char **title, const char **detail);
/* The indicator as the last tick found it, for a `frame_w` x `frame_h` frame: RGBA, straight
 * alpha, rows top first, its size and where its top left goes; NULL with nothing on show. Valid
 * until the next call on `b`. */
const uint8_t *nib_battery_render(NibBattery *b, int frame_w, int frame_h, int *width,
                                  int *height, int *x, int *y);

#ifdef __cplusplus
}
#endif

#endif
