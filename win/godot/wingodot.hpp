#pragma once

#include <atomic>
#include <exception>
#include <format>
#include <string>
#include <thread>

extern "C" {
#include "hack.h"
#undef min
#undef max // remove conflicts with godot
}

class NHExit : public std::exception
{
  public:
    explicit NHExit(int code)
        : code_(code),
          message_(std::format(
              "The nethack thread has exited with the code {}.", code)) {};

    virtual const char *
    what() const noexcept override
    {
        return message_.c_str();
    }

  private:
    int code_;
    std::string message_;
};

class NHGuiTermination : public std::exception
{
  public:
    virtual const char *
    what() const noexcept override
    {
        return "The GUI has requested termination of the nethack thread.";
    }
};

// This class is a thread-safe singleton that contains the game thread.
class NHGameInstance
{
  public:
    static NHGameInstance &
    get_instance()
    {
        static NHGameInstance instance_;
        return instance_;
    }

    void start_game();
    void notify_end_from_game();
    void wait_game_termination();

    // The copy method and `=` operator are protected from outside use
    NHGameInstance(NHGameInstance const &) = delete;
    void operator=(NHGameInstance const &) = delete;

    std::atomic<bool> exit_requested_from_game{ false };

  private:
    // The constructor is private to ensure only one instance exists
    NHGameInstance() {};

    std::thread game_thread;
};

void godot_raw_print(const char *str);
void godot_raw_print_bold(const char *str);
void godot_curs(winid window, int x, int y);
void godot_putstr(winid window, int attr, const char *str);
void godot_get_nh_event(void);
void godot_print_glyph(winid window, coordxy x, coordxy y,
                       const glyph_info *glyphinfo,
                       const glyph_info *bkglyphinfo);
void godot_getlin(const char *ques, char *input);
void godot_player_selection(void);
void godot_display_file(const char *fname, boolean complain);
void godot_update_inventory(int arg);
void godot_update_positionbar(char *posbar);
void godot_init_nhwindows(int *argcp UNUSED, char **argv UNUSED);
void godot_exit_nhwindows(const char *str);
winid godot_create_nhwindow(int type);
void godot_clear_nhwindow(winid window);
void godot_display_nhwindow(winid window, boolean blocking);
void godot_destroy_nhwindow(winid window);
void godot_start_menu(winid window, unsigned long mbehavior);
void godot_add_menu(winid window, const glyph_info *glyphinfo,
                    const anything *identifier, char ch, char gch, int attr,
                    int clr, const char *str, unsigned int itemflags);
void godot_end_menu(winid window, const char *prompt);
void godot_status_init(void);
void godot_status_update(int fldidx, genericptr_t ptr, int chg UNUSED,
                         int percent, int color, unsigned long *colormasks);
void godot_nhbell(void);
void godot_mark_sync(void);
void godot_wait_synch(void);
void godot_delay_output(void);
void godot_askname(void);
void godot_cliparound(int x, int y);
void godot_number_pad(int state);
void godot_suspend_nhwindows(const char *str);
void godot_resume_nhwindows(void);
void godot_outrip(winid window, int how, time_t when);
void godot_preference_update(const char *pref);
void godot_putmsghistory(const char *msg, boolean restoring_msghist);
