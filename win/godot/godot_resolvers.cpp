#include "godot_resolvers.hpp"
#include "wingodot.hpp"
#include "godot_menu.hpp"

#include <godot_cpp/core/class_db.hpp>

extern "C" {
#include "hack.h"
#include <func_tab.h>

#undef min
#undef max
}

using namespace godot;

InputResolver::InputResolver()
{
}

InputResolver::~InputResolver()
{
}

void
InputResolver::_bind_methods()
{
    ClassDB::bind_method(
        D_METHOD("resolve", "key", "x", "y", "mouse_modifiers"),
        &InputResolver::resolve);
    ClassDB::bind_method(D_METHOD("kill_game"), &InputResolver::kill_game);
}

void
InputResolver::set_options(bool allow_clicks)
{
    this->allow_clicks = allow_clicks;
}

void
InputResolver::resolve(int key, int x, int y, int mouse_modifiers)
{
    std::unique_lock<std::mutex> lock(this->mtx);

    this->key = key;
    this->x = x;
    this->y = y;
    this->mouse_modifiers = mouse_modifiers;

    this->has_answered = true;
    this->sync_cv.notify_all();
}

void
InputResolver::kill_game()
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->has_requested_exit = true;
    this->sync_cv.notify_all();
}

void
InputResolver::read_answer(int *key, int *x, int *y, int *mouse_modifiers)
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->sync_cv.wait(
        lock, [&] { return this->has_requested_exit || this->has_answered; });

    if (this->has_requested_exit) {
        throw NHGuiTermination();
    }

    this->has_answered = false;
    if (this->key) {
        *key = this->key;
    } else {
        *x = this->x;
        *y = this->y;
        *mouse_modifiers = this->mouse_modifiers;
    }
}

WindowAcknowledgementResolver::WindowAcknowledgementResolver()
{
}

WindowAcknowledgementResolver::~WindowAcknowledgementResolver()
{
}

void
WindowAcknowledgementResolver::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("resolve", "answer"),
                         &WindowAcknowledgementResolver::resolve);
    ClassDB::bind_method(D_METHOD("kill_game"),
                         &WindowAcknowledgementResolver::kill_game);
}

void
WindowAcknowledgementResolver::set_options(int winid)
{
    this->winid = winid;
}

void
WindowAcknowledgementResolver::resolve()
{
    std::unique_lock<std::mutex> lock(this->mtx);

    this->has_answered = true;
    this->sync_cv.notify_all();
}

void
WindowAcknowledgementResolver::kill_game()
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->has_requested_exit = true;
    this->sync_cv.notify_all();
}

void
WindowAcknowledgementResolver::read_answer()
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->sync_cv.wait(
        lock, [&] { return this->has_requested_exit || this->has_answered; });

    if (this->has_requested_exit) {
        throw NHGuiTermination();
    }

    this->has_answered = false;
}

QuestionResolver::QuestionResolver()
{
}

QuestionResolver::~QuestionResolver()
{
}

void
QuestionResolver::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("resolve", "answer"),
                         &QuestionResolver::resolve);
    ClassDB::bind_method(D_METHOD("kill_game"), &QuestionResolver::kill_game);
}

void
QuestionResolver::set_options(const char *question, const char *choices,
                              const char default_choice)
{
    this->question = String(question);
    this->choices = String(choices);
    this->default_choice += default_choice;
}

void
QuestionResolver::resolve(const String answer)
{
    std::unique_lock<std::mutex> lock(this->mtx);

    if (answer.length() == 1) {
        this->answer = answer.to_ascii_buffer()[0];
    }

    this->has_answered = true;
    this->sync_cv.notify_all();
}

void
QuestionResolver::kill_game()
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->has_requested_exit = true;
    this->sync_cv.notify_all();
}

void
QuestionResolver::read_answer(char *answer)
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->sync_cv.wait(
        lock, [&] { return this->has_requested_exit || this->has_answered; });

    if (this->has_requested_exit) {
        throw NHGuiTermination();
    }

    this->has_answered = false;
    *answer = this->answer;
}

TextResolver::TextResolver()
{
}

TextResolver::~TextResolver()
{
}

void
TextResolver::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("resolve", "answer"),
                         &TextResolver::resolve);
    ClassDB::bind_method(D_METHOD("kill_game"), &TextResolver::kill_game);
}

void
TextResolver::set_options(const char *question)
{
    this->question = String(question);
}

void
TextResolver::resolve(const String answer)
{
    std::unique_lock<std::mutex> lock(this->mtx);

    CharString utf8_answer = answer.utf8();
    this->content = (char *) malloc(utf8_answer.length() * sizeof(char));
    strncpy(this->content, utf8_answer.ptr(), utf8_answer.length());

    this->has_answered = true;
    this->sync_cv.notify_all();
}

void
TextResolver::kill_game()
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->has_requested_exit = true;
    this->sync_cv.notify_all();
}

void
TextResolver::read_answer(char **content)
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->sync_cv.wait(
        lock, [&] { return this->has_requested_exit || this->has_answered; });

    if (this->has_requested_exit) {
        throw NHGuiTermination();
    }

    this->has_answered = false;
    *content = this->content;
    this->content = nullptr;
}

ExtendedCommandResolver::ExtendedCommandResolver()
{
    for (int i = 0; extcmdlist[i].ef_txt != NULL; i++) {
        if (extcmdlist[i].flags & (CMD_NOT_AVAILABLE | INTERNALCMD)) {
            continue;
        }
        if (extcmdlist[i].flags & AUTOCOMPLETE) {
            this->autocomplete_choices.append(String(extcmdlist[i].ef_txt));
        }
    }
}

ExtendedCommandResolver::~ExtendedCommandResolver()
{
}

void
ExtendedCommandResolver::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("resolve", "answer"),
                         &ExtendedCommandResolver::resolve);
    ClassDB::bind_method(D_METHOD("kill_game"),
                         &ExtendedCommandResolver::kill_game);
}

void
ExtendedCommandResolver::resolve(const StringName answer)
{
    std::unique_lock<std::mutex> lock(this->mtx);
    for (int i = 0; extcmdlist[i].ef_txt != NULL; i++) {
        if (extcmdlist[i].flags & (CMD_NOT_AVAILABLE | INTERNALCMD)) {
            continue;
        }

        if (answer == StringName(extcmdlist[i].ef_txt)) {
            this->extended_command = i;
            this->has_answered = true;
            this->sync_cv.notify_all();
            return;
        }
    }

    this->extended_command = -1;
    this->has_answered = true;
    this->sync_cv.notify_all();
}

void
ExtendedCommandResolver::kill_game()
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->has_requested_exit = true;
    this->sync_cv.notify_all();
}

void
ExtendedCommandResolver::read_answer(int *extended_command)
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->sync_cv.wait(
        lock, [&] { return this->has_requested_exit || this->has_answered; });

    if (this->has_requested_exit) {
        throw NHGuiTermination();
    }

    this->has_answered = false;
    *extended_command = this->extended_command;
}

PlayerSelectionResolver::PlayerSelectionResolver()
{
}

PlayerSelectionResolver::~PlayerSelectionResolver()
{
}

void
PlayerSelectionResolver::_bind_methods()
{
    ClassDB::bind_method(
        D_METHOD("resolve", "name", "race", "role", "gender", "alignment"),
        &PlayerSelectionResolver::resolve);
    ClassDB::bind_method(D_METHOD("kill_game"),
                         &PlayerSelectionResolver::kill_game);
}

void
PlayerSelectionResolver::resolve(const String name, int race, int role,
                                 int gender, int alignment)
{
    std::unique_lock<std::mutex> lock(this->mtx);

    CharString utf8_name = name.utf8();
    this->name = (char *) malloc((utf8_name.length() + 1) * sizeof(char));
    if (this->name) {
        strncpy(this->name, utf8_name.ptr(), utf8_name.length());
        this->name[utf8_name.length()] = '\0';
    }
    this->race = race;
    this->role = role;
    this->gender = gender;
    this->alignment = alignment;

    this->has_answered = true;
    this->sync_cv.notify_all();
}

void
PlayerSelectionResolver::kill_game()
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->has_requested_exit = true;
    this->sync_cv.notify_all();
}

void
PlayerSelectionResolver::read_answer(char **name, int *race, int *role,
                                     int *gender, int *alignment)
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->sync_cv.wait(
        lock, [&] { return this->has_requested_exit || this->has_answered; });

    if (this->has_requested_exit) {
        throw NHGuiTermination();
    }

    this->has_answered = false;
    *name = this->name;
    *race = this->race;
    *role = this->role;
    *gender = this->gender;
    *alignment = this->alignment;

    this->name = nullptr;
}

MenuSelectionResolver::MenuSelectionResolver()
{
}

MenuSelectionResolver::~MenuSelectionResolver()
{
}

void
MenuSelectionResolver::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("resolve", "selected_items"),
                         &ExtendedCommandResolver::resolve);
    ClassDB::bind_method(D_METHOD("kill_game"),
                         &ExtendedCommandResolver::kill_game);
}

void
MenuSelectionResolver::resolve(const TypedArray<GDMenuItem> selected_items)
{
    std::unique_lock<std::mutex> lock(this->mtx);

    this->selected_count = selected_items.size();
    this->selected_identifiers =
        (void *) malloc(selected_items.size() * sizeof(void));

    for (int i = 0; i < selected_items.size(); i++) {
        this->selected_identifiers = godot::GDMenuItem::cast_to<GDMenuItem>(selected_items.get(i))->get_identifier();
    }

    this->has_answered = true;
    this->sync_cv.notify_all();
}

void
MenuSelectionResolver::kill_game()
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->has_requested_exit = true;
    this->sync_cv.notify_all();
}

void
MenuSelectionResolver::read_answer(int *selected_count,
                                   const void **selected_identifiers)
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->sync_cv.wait(
        lock, [&] { return this->has_requested_exit || this->has_answered; });

    if (this->has_requested_exit) {
        throw NHGuiTermination();
    }

    this->has_answered = false;
    *selected_count = this->selected_count;
    *selected_identifiers = this->selected_identifiers;
    this->selected_identifiers = nullptr;
}
