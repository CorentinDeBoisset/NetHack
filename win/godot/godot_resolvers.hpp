#pragma once

#include <atomic>
#include <condition_variable>
#include <mutex>

#include <godot_cpp/classes/object.hpp>

extern "C" {
#include "hack.h"
}

namespace godot
{

class QuestionResolver : public Object
{
    GDCLASS(QuestionResolver, Object)

  private:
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

    void resolve(const String answer);
	void kill_game();

	void read_answer(char *answer);
};

class TextResolver : public Object
{
    GDCLASS(TextResolver, Object)

  private:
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

    void resolve(const String answer);
	void kill_game();

	void read_answer(char **content);
};

class ExtendedCommandResolver : public Object
{
    GDCLASS(ExtendedCommandResolver, Object)

  private:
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

	char* name;
	int race;
	int gender;
	int alignment;

  protected:
    static void _bind_methods();

  public:
    PlayerSelectionResolver();
    ~PlayerSelectionResolver();

    void resolve(const String name, int race, int gender, int alignment);
	void kill_game();

	void read_answer(char **name, int *race, int *gender, int *alignment);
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
	menu_item *selected_items;

  protected:
    static void _bind_methods();

  public:
    MenuSelectionResolver();
    ~MenuSelectionResolver();

    void resolve(const TypedArray<Variant> selected_items);
	void kill_game();

	void read_answer(int *selected_count, menu_item **selected_items);
};

} // namespace godot
