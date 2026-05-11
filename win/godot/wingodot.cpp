/* NetHack 5.0 winshim.c    $NHDT-Date: 1596498345 2020/08/03 23:45:45 $
 * $NHDT-Branch: NetHack-3.7 $:$NHDT-Revision: 1.259 $ */
/* Copyright (c) Corentin de Boisset, 2026                        */
/* NetHack may be freely redistributed.  See license for details. */

#include "wingodot.hpp"
#include "godot_game_manager.hpp"

extern "C" {
#include "dlb.h"
#include "hack.h"
}

#define MAXWIN 20 /* maximum number of windows, cop-out */

winid BASE_WINDOW;
struct WinDesc *wins[MAXWIN];

void
nethack_exit(int code)
{
    // Instead of calling exit(code),
    // we throw an exception to interrupt the code flow
    throw NHExit(code);
}

void
NHGameInstance::start_game()
{
    if (this->game_thread.joinable()) {
        return;
    }

    this->game_thread = std::thread([] {
        char *argv[0];
        early_init(0, argv);

        svh.hackpid = getpid();

        // TODO: ask a name before starting the game
        // Include developer options (such as wizard or explore modes)
        gh.hname = "godot";
        gp.plnamelen = 5;
        discover = FALSE;
        wizard = FALSE;

        // FIXME: this is probably not necessary
        choose_windows(DEFAULT_WINDOW_SYS);

        initoptions();

        // FIXME: this is useless for this window port?
        init_nhwindows(0, argv);

        set_playmode();
        plnamesuffix();
        if (wizard) {
            gl.locknum = 0;
        }

        dlb_init();

        // Initialize the vision system. This must be done starting a game
        vision_init();

        init_sound_disp_gamewindows();

        boolean resuming = FALSE;
        if (false) {
            // TODO: load a save file
            resuming = TRUE;
        } else {
            if (check_panic_save()) {
                // ask what to do about the panic save
            }
            newgame();
        }

        try {
            moveloop(resuming);
        } catch (const NHGuiTermination &) {
            // Save and exit without asking anything
            dosave0();
            program_state.savefile_completed++;
            u.uhp = -1; /* gome over indicator */
            return;
        } catch (const NHExit &) {
            return;
        }
    });
}

// This method should be called from the game thread, to alert the GUI that it
// can quit.
void
NHGameInstance::notify_end_from_game()
{
    this->exit_requested_from_game = true;
}

// Warning: This can wait indefinitely if the game is not in the shutdown
// routine
void
NHGameInstance::wait_game_termination()
{
    if (this->game_thread.joinable()) {
        this->game_thread.join();
    }
}

void
godot_raw_print(const char *str)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();
    if (game_manager) {
    }
}

void
godot_raw_print_bold(const char *str)
{
}

void
godot_curs(winid window, int x, int y)
{
}

void
godot_putstr(winid window, int attr, const char *str)
{
}

void
godot_get_nh_event(void)
{
    // no-op
}

int
godot_nhgetch(void)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();
    if (!game_manager) {
        // No instance found, so we send the ESC code
        return '\033';
    }

    return '\033';
}

int
godot_nh_poskey(coordxy *x, coordxy *y, int *mod)
{
    return godot_nhgetch();
}

void
godot_print_glyph(winid window, coordxy x, coordxy y,
                  const glyph_info *glyphinfo, const glyph_info *bkglyphinfo)
{
}

char
godot_yn_function(const char *query, const char *resp, char def)
{
    return def;
}

void
godot_getlin(const char *ques, char *input)
{
    input = "\033\000";
}

int
godot_get_ext_cmd(void)
{
    return -1;
}

void
godot_player_selection(void)
{
}

void
godot_display_file(const char *fname, boolean complain)
{
}

void
godot_update_inventory(int arg UNUSED)
{
}

int
godot_doprev_message(void)
{
    return 0;
}

void
godot_update_positionbar(char *posbar)
{
}

void
godot_init_nhwindows(int *argcp UNUSED, char **argv UNUSED)
{
    // no-op, since this port is owned by the gui and starts the game in a
    // secondary thread
}

void
godot_exit_nhwindows(const char *str)
{
    NHGameInstance::get_instance().notify_end_from_game();
}

winid
godot_create_nhwindow(int type)
{
    int newid;
    for (newid = 0; newid < MAXWIN; ++newid) {
        if (wins[newid] == 0) {
            break;
        }
    }

    if (newid == MAXWIN) {
        throw NHExit(1);
    }

    return newid;
}

void
godot_clear_nhwindow(winid window)
{
}

void
godot_display_nhwindow(winid window, boolean blocking)
{
}

void
godot_destroy_nhwindow(winid window)
{
}

void
godot_start_menu(winid window, unsigned long mbehavior)
{
}

void
godot_add_menu(
    winid window,                /* window to use, must be of type NHW_MENU */
    const glyph_info *glyphinfo, /* glyph info with glyph to
                                  * display with item */
    const anything *identifier,  /* what to return if selected */
    char ch,                     /* selector letter (0 = pick our own) */
    char gch,                    /* group accelerator (0 = no group) */
    int attr,               /* attribute for string (like godot_putstr()) */
    int clr,                /* color for string */
    const char *str,        /* menu string */
    unsigned int itemflags) /* itemflags such as MENU_ITEMFLAGS_SELECTED */
{
}

void
godot_end_menu(winid window, const char *prompt)
{
}

int
godot_select_menu(winid window, int how, menu_item **menu_list)
{
    return -1;
}

void
godot_status_init(void)
{
}

void
godot_status_update(int fldidx, genericptr_t ptr, int chg UNUSED, int percent,
                    int color, unsigned long *colormasks)
{
}

void
godot_nhbell(void)
{
}

void
godot_mark_sync(void)
{
}

void
godot_wait_synch(void)
{
}

void
godot_delay_output(void)
{
    // sleep 50ms ?
}

void
godot_askname(void)
{
}

void
godot_cliparound(int x, int y)
{
}

void
godot_number_pad(int state)
{
}

void
godot_suspend_nhwindows(const char *str)
{
}

void
godot_resume_nhwindows(void)
{
}

void
godot_outrip(winid tmpwin, int how, time_t when)
{
}

void
godot_preference_update(const char *pref)
{
}

char *
godot_getmsghistory(boolean init)
{
    char *result = 0;
    return result;
}

void
godot_putmsghistory(const char *msg, boolean restoring_msghist)
{
}

win_request_info *
godot_ctrl_nhwindow(winid window UNUSED, int request, win_request_info *wri)
{
    return wri;
}

/* Interface definition used in windows.c */
struct window_procs godot_procs = {
    WPID(Godot),
    (WC_COLOR | WC_HILITE_PET | WC_ASCII_MAP | WC_TILED_MAP | WC_FONT_MAP
     | WC_TILE_FILE | WC_TILE_WIDTH | WC_TILE_HEIGHT | WC_POPUP_DIALOG
     | WC_PLAYER_SELECTION | WC_SPLASH_SCREEN | WC_MOUSE_SUPPORT),
    (WC2_HITPOINTBAR
#if defined(SELECTSAVED)
     | WC2_SELECTSAVED
#endif
#ifdef ENHANCED_SYMBOLS
     | WC2_U_UTF8STR
#endif
     | WC2_EXTRACOLORS | WC2_STATUSLINES),
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
      1 }, /* color availability */
    godot_init_nhwindows,
    godot_player_selection,
    godot_askname,
    godot_get_nh_event,
    godot_exit_nhwindows,
    godot_suspend_nhwindows,
    godot_resume_nhwindows,
    godot_create_nhwindow,
    godot_clear_nhwindow,
    godot_display_nhwindow,
    godot_destroy_nhwindow,
    godot_curs,
    godot_putstr,
    genl_putmixed,
    godot_display_file,
    godot_start_menu,
    godot_add_menu,
    godot_end_menu,
    godot_select_menu,
    genl_message_menu,
    godot_mark_sync,
    godot_wait_synch,
#ifdef CLIPPING
    godot_cliparound,
#endif
#ifdef POSITIONBAR
    godot_update_positionbar,
#endif
    godot_print_glyph,
    godot_raw_print,
    godot_raw_print_bold,
    godot_nhgetch,
    godot_nh_poskey,
    godot_nhbell,
    godot_doprev_message,
    godot_yn_function,
    godot_getlin,
    godot_get_ext_cmd,
    godot_number_pad,
    godot_delay_output,
#ifdef CHANGE_COLOR /* the Mac uses a palette device */
    godot_change_color,
#ifdef MAC /* old OS 9, not OSX */
    donull,
    donull,
#endif
    godot_get_color_string,
#endif

    godot_outrip,
    godot_preference_update,
    godot_getmsghistory,
    godot_putmsghistory,
    godot_status_init,
    genl_status_finish,
    genl_status_enablefield,
#ifdef STATUS_HILITES
    godot_status_update,
#else
    genl_status_update,
#endif
    genl_can_suspend_yes,
    godot_update_inventory,
    godot_ctrl_nhwindow,
};
