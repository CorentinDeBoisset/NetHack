/* NetHack 5.0 winshim.c    $NHDT-Date: 1596498345 2020/08/03 23:45:45 $
 * $NHDT-Branch: NetHack-3.7 $:$NHDT-Revision: 1.259 $ */
/* Copyright (c) Corentin de Boisset, 2026                        */
/* NetHack may be freely redistributed.  See license for details. */

#include <chrono>
#include <thread>

#include "godot_game_manager.hpp"
#include "godot_resolvers.hpp"
#include "wingodot.hpp"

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

        choose_windows(DEFAULT_WINDOW_SYS);

        initoptions();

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
            // Saving has already been handled.
            // Nothing to do here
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

// Warning: This can wait indefinitely
// if the game is not already in the shutdown routine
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
        game_manager->request_print_text(-1, str, false);
    }
}

void
godot_raw_print_bold(const char *str)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        game_manager->request_print_text(-1, str, true);
    }
}

void
godot_curs(winid window, int x, int y)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        game_manager->request_cursor_move(window, x, y);
    }
}

void
godot_putstr(winid window, int attr, const char *str)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        game_manager->request_print_text(window, str, false);
    }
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
    if (game_manager) {
        godot::InputResolver resolver;
        resolver.set_options(false);
        game_manager->request_input(&resolver);

        int key;
        int x, y, mod;
        resolver.read_answer(&key, &x, &y, &mod);

        return key;
    }

    // No instance found, we send the ESC code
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
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        game_manager->request_print_glyph(window, x, y, glyphinfo->gm.tileidx,
                                          bkglyphinfo->gm.tileidx);
    }
}

char
godot_yn_function(const char *query, const char *resp, char def)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        godot::QuestionResolver resolver;
        resolver.set_options(query, resp, def);
        game_manager->request_yn(&resolver);

        char response;
        resolver.read_answer(&response);
        return response;
    }

    return def;
}

void
godot_getlin(const char *ques, char *input)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        godot::TextResolver resolver;
        resolver.set_options(ques);
        game_manager->request_line(&resolver);

        char *answer;
        resolver.read_answer(&answer);
        strncpy(input, answer, sizeof(input) - 1);
        input[sizeof(input) - 1] = '\0';
        return;
    }

    strncpy(input, "\033\000", sizeof(input) - 1);
}

int
godot_get_ext_cmd(void)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        godot::ExtendedCommandResolver resolver;
        game_manager->request_extended_command_line(&resolver);

        int extended_command;
        resolver.read_answer(&extended_command);
        return extended_command;
    }

    return -1;
}

void
godot_player_selection(void)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        godot::PlayerSelectionResolver resolver;
        game_manager->request_player_selection(&resolver);

        char *name;
        resolver.read_answer(&name, &flags.initrace, &flags.initrole,
                             &flags.initgend, &flags.initalign);
        if (name != nullptr) {
            strncpy(svp.plname, name, sizeof(svp.plname) - 1);
            svp.plname[sizeof(svp.plname) - 1] = '\0';
            free(name);
        }
    }
}

void
godot_display_file(const char *fname, boolean complain)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();
    if (game_manager) {
        int tmp_window = godot_create_nhwindow(NHW_TEXT);
        // TODO: read the actual content of the file
        godot_putstr(tmp_window, 0, "some file content");

        godot::WindowAcknowledgementResolver resolver;
        resolver.set_options(tmp_window);
        game_manager->request_subwindow_display(&resolver);
        resolver.read_answer();

        godot_destroy_nhwindow(tmp_window);
    }
}

void
godot_update_inventory(int arg)
{
    if (iflags.perm_invent && !arg) {
        repopulate_perminvent();
    }
}

int
godot_doprev_message(void)
{
    // TODO: scroll up on the msg window
    return 0;
}

void
godot_update_positionbar(char *posbar)
{
    // no-op for now
}

void
godot_init_nhwindows(int *argcp UNUSED, char **argv UNUSED)
{
    // no-op, since this port is owned by the gui and
    // starts the game in a secondary thread
}

void
godot_exit_nhwindows(const char *str)
{
    NHGameInstance::get_instance().notify_end_from_game();
}

winid
godot_create_nhwindow(int type)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        return game_manager->request_subwindow_creation(type);
    }

    return WIN_ERR;
}

void
godot_clear_nhwindow(winid window)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        game_manager->request_subwindow_clearing(window);
    }
}

void
godot_display_nhwindow(winid window, boolean blocking)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        if (blocking) {
            godot::WindowAcknowledgementResolver resolver;
            resolver.set_options(window);
            game_manager->request_subwindow_display(&resolver);

            resolver.read_answer();
        } else {
            game_manager->request_subwindow_display(nullptr);
        }
    }
}

void
godot_destroy_nhwindow(winid window)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        game_manager->request_subwindow_destroy(window);
    }
}

void
godot_start_menu(winid window, unsigned long mbehavior)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();
    if (game_manager) {
        game_manager->request_start_menu(window, mbehavior);
    }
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
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();

    if (game_manager) {
        game_manager->request_add_menu(window, glyphinfo, identifier, ch, gch,
                                       attr, clr, str, itemflags);
    }
}

void
godot_end_menu(winid window, const char *prompt)
{
    godot::GDGameManager *game_manager =
        godot::GDGameManager::get_current_instance();
    if (game_manager) {
        game_manager->request_end_menu(window, prompt);
    }
}

int
godot_select_menu(winid window, int how, menu_item **menu_list)
{
    // FIXME: implement this
    return -1;
}

void
godot_status_init(void)
{
    // FIXME: implement this
}

void
godot_status_update(int fldidx, genericptr_t ptr, int chg UNUSED, int percent,
                    int color, unsigned long *colormasks)
{
    // FIXME: implement this
}

void
godot_nhbell(void)
{
    // no-op for now
}

void
godot_mark_sync(void)
{
    // no-op for now
}

void
godot_wait_synch(void)
{
    // no-op for now
}

void
godot_delay_output(void)
{
    // Can this be improved by communication with the GUI?
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
}

void
godot_askname(void)
{
    char *name = (char *) malloc(sizeof(svp.plname) * sizeof(char));
    godot_getlin("What is your name?", name);

#ifdef SELECTSAVED
    if (::iflags.wc2_selectsaved) {
        char **saved = get_saved_games();
        if (saved && *saved) {
            // TODO: implement game loading menu
        }
        free_saved_games(saved);
    }
#endif

    ::iflags.renameinprogress = TRUE;

    strncpy(svp.plname, name, sizeof(svp.plname) - 1);
    free(name);
    svp.plname[sizeof(svp.plname) - 1] = '\0';
}

void
godot_cliparound(int x, int y)
{
    // TODO: in second iteration
}

void
godot_number_pad(int state)
{
    // TODO: in second iteration
}

void
godot_suspend_nhwindows(const char *str)
{
    // Not implemented
}

void
godot_resume_nhwindows(void)
{
    // Not implemented either
}

void
godot_outrip(winid window, int how, time_t when)
{
    // TODO: use custom display
    genl_outrip(window, how, when);
}

void
godot_preference_update(const char *pref)
{
    // TODO: update display preferences
}

char *
godot_getmsghistory(boolean init)
{
    // TODO: use GDGameManager to get the message history
    char *result = 0;
    return result;
}

void
godot_putmsghistory(const char *msg, boolean restoring_msghist)
{
    if (msg != nullptr) {
        godot_putstr(WIN_MESSAGE, 0, msg);
    }
}

win_request_info *
godot_ctrl_nhwindow(winid window UNUSED, int request UNUSED,
                    win_request_info *wri UNUSED)
{
    // TODO: This is used to manage settings of windows
    // I.e to control a permanent inventory

    return (win_request_info *) 0;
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
    genl_can_suspend_no,
    godot_update_inventory,
    godot_ctrl_nhwindow,
};
