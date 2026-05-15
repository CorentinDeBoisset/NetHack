#pragma once

#include <atomic>
#include <condition_variable>
#include <mutex>

#include <godot_cpp/classes/object.hpp>

#include "godot_menu.hpp"

namespace godot
{

class InputResolver : public Object
{
    GDCLASS(InputResolver, Object)

  private:
    bool allow_clicks;

    std::mutex mtx;
    std::condition_variable sync_cv;
    bool has_answered;
    bool has_requested_exit;

    int key;

    int x;
    int y;
    int mouse_modifiers;

  protected:
    static void _bind_methods();

  public:
    InputResolver();
    ~InputResolver();

    void set_options(bool allow_clicks);
    void resolve(int key, int x, int y, int mouse_modifiers);
    void kill_game();

    void read_answer(int *key, int *x, int *y, int *mouse_modifiers);
};


class WindowAcknowledgementResolver : public Object
{
    GDCLASS(WindowAcknowledgementResolver, Object)

  private:
    int winid;

    std::mutex mtx;
    std::condition_variable sync_cv;
    bool has_answered;
    bool has_requested_exit;

  protected:
    static void _bind_methods();

  public:
    WindowAcknowledgementResolver();
    ~WindowAcknowledgementResolver();

    void set_options(int winid);
    void resolve();
    void kill_game();

    void read_answer();
};

class QuestionResolver : public Object
{
    GDCLASS(QuestionResolver, Object)

  private:
    String question;
    String choices;
    String default_choice;

    std::mutex mtx;
    std::condition_variable sync_cv;
    bool has_answered;
    bool has_requested_exit;

    char answer;

  protected:
    static void _bind_methods();

  public:
    QuestionResolver();
    ~QuestionResolver();

    void set_options(const char *question, const char *choices,
                     const char default_choice);
    void resolve(const String answer);
    void kill_game();

    void read_answer(char *answer);
};

class TextResolver : public Object
{
    GDCLASS(TextResolver, Object)

  private:
    String question;
    std::mutex mtx;
    std::condition_variable sync_cv;
    bool has_answered;
    bool has_requested_exit;

    char *content;

  protected:
    static void _bind_methods();

  public:
    TextResolver();
    ~TextResolver();

    void set_options(const char *question);
    void resolve(const String answer);
    void kill_game();

    void read_answer(char **content);
};

class ExtendedCommandResolver : public Object
{
    GDCLASS(ExtendedCommandResolver, Object)

  private:
    TypedArray<String> autocomplete_choices;

    std::mutex mtx;
    std::condition_variable sync_cv;
    bool has_answered;
    bool has_requested_exit;

    int extended_command;

  protected:
    static void _bind_methods();

  public:
    ExtendedCommandResolver();
    ~ExtendedCommandResolver();

    void resolve(const StringName answer);
    void kill_game();

    void read_answer(int *extended_command);
};

class PlayerSelectionResolver : public Object
{
    GDCLASS(PlayerSelectionResolver, Object)

  private:
    std::mutex mtx;
    std::condition_variable sync_cv;
    bool has_answered;
    bool has_requested_exit;

    char *name;
    int race;
    int role;
    int gender;
    int alignment;

  protected:
    static void _bind_methods();

  public:
    PlayerSelectionResolver();
    ~PlayerSelectionResolver();

    void resolve(const String name, int race, int role, int gender,
                 int alignment);
    void kill_game();

    void read_answer(char **name, int *race, int *role, int *gender,
                     int *alignment);
};

class MenuSelectionResolver : public Object
{
    GDCLASS(MenuSelectionResolver, Object)

  private:
    std::mutex mtx;
    std::condition_variable sync_cv;
    bool has_answered;
    bool has_requested_exit;

    int selected_count;
    const void *selected_identifiers;

  protected:
    static void _bind_methods();

  public:
    MenuSelectionResolver();
    ~MenuSelectionResolver();

    void resolve(const TypedArray<GDMenuItem> selected_identifiers);
    void kill_game();

    const void read_answer(int *selected_count, const void **selected_identifiers);
};

} // namespace godot
