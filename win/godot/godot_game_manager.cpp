#include "godot_game_manager.hpp"
#include "godot_menu.hpp"
#include "wingodot.hpp"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/main_loop.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/core/class_db.hpp>

extern "C" {
#include "dlb.h"
#include "hack.h"
}

using namespace godot;

void
GDGameManager::_bind_methods()
{
    // Content requests
    ADD_SIGNAL(MethodInfo("yn_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::OBJECT, "resolver")));

    ADD_SIGNAL(MethodInfo("line_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::OBJECT, "resolver")));

    ADD_SIGNAL(MethodInfo("extended_command_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::OBJECT, "resolver")));

    ADD_SIGNAL(MethodInfo("player_selection_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::OBJECT, "resolver")));

    // Subwindow management
    ADD_SIGNAL(MethodInfo("subwindow_creation_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::INT, "winid"),
                          PropertyInfo(Variant::STRING_NAME, "type")));

    ADD_SIGNAL(MethodInfo("subwindow_clearing_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::INT, "winid")));

    ADD_SIGNAL(MethodInfo("subwindow_display_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::INT, "winid"),
                          PropertyInfo(Variant::OBJECT, "resolver")));

    ADD_SIGNAL(MethodInfo("subwindow_destroy_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::INT, "winid")));

    // Menu management
    ADD_SIGNAL(MethodInfo("start_menu_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::STRING, "winid"),
                          PropertyInfo(Variant::INT, "behavior_flags")));

    ADD_SIGNAL(MethodInfo("add_menu_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::STRING, "winid"),
                          PropertyInfo(Variant::OBJECT, "menu_item")));

    ADD_SIGNAL(MethodInfo("end_menu_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::STRING, "winid"),
                          PropertyInfo(Variant::STRING, "prompt_label")));

    ADD_SIGNAL(MethodInfo("select_menu_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::STRING, "winid"),
                          PropertyInfo(Variant::STRING_NAME, "constraint")));

    // Status display
    ADD_SIGNAL(MethodInfo("toggle_status_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::STRING_NAME, "property"),
                          PropertyInfo(Variant::BOOL, "enabled")));

    ADD_SIGNAL(MethodInfo("update_status_requested",
                          PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::STRING_NAME, "property"),
                          PropertyInfo(Variant::INT, "value")));

    // Display management
    ADD_SIGNAL(MethodInfo(
        "print_glyph", PropertyInfo(Variant::OBJECT, "node"),
        PropertyInfo(Variant::INT, "winid"), PropertyInfo(Variant::INT, "x"),
        PropertyInfo(Variant::INT, "y"), PropertyInfo(Variant::INT, "glyph"),
        PropertyInfo(Variant::INT, "background")));

    ADD_SIGNAL(MethodInfo("print_text", PropertyInfo(Variant::OBJECT, "node"),
                          PropertyInfo(Variant::INT, "winid"),
                          PropertyInfo(Variant::STRING, "content"),
                          PropertyInfo(Variant::BOOL, "bold")));

    ADD_SIGNAL(MethodInfo(
        "cursor_move", PropertyInfo(Variant::OBJECT, "node"),
        PropertyInfo(Variant::INT, "winid"), PropertyInfo(Variant::INT, "x"),
        PropertyInfo(Variant::INT, "y")));
}

GDGameManager::GDGameManager()
{
}

GDGameManager::~GDGameManager()
{
}

void
GDGameManager::start_game()
{
    NHGameInstance &game_instance = NHGameInstance::get_instance();
    game_instance.start_game();
}

void
GDGameManager::_process(double delta)
{
}

GDGameManager *
GDGameManager::get_current_instance()
{
    Engine *engine = Engine::get_singleton();
    if (!engine) {
        return nullptr;
    }

    MainLoop *main_loop = engine->get_main_loop();
    if (!main_loop) {
        return nullptr;
    }

    SceneTree *scene_tree = Object::cast_to<SceneTree>(main_loop);
    if (!scene_tree) {
        return nullptr;
    }

    Window *root = scene_tree->get_root();
    if (!root) {
        return nullptr;
    }

    // Search for a node named "GDGameManager" recursively from the root.
    // This covers both the current scene and any Autoloads.
    Node *found_node = root->find_child("GDGameManager", true, false);
    if (found_node) {
        return Object::cast_to<GDGameManager>(found_node);
    }

    return nullptr;
}

void
GDGameManager::request_input(InputResolver *resolver)
{
    this->call_deferred("emit_signal", "input_requested", resolver);
}

void
GDGameManager::request_yn(QuestionResolver *resolver)
{
    this->call_deferred("emit_signal", "yn_requested", resolver);
}

void
GDGameManager::request_line(TextResolver *resolver)
{
    this->call_deferred("emit_signal", "line_requested", resolver);
}

void
GDGameManager::request_extended_command_line(
    ExtendedCommandResolver *resolver)
{
    this->call_deferred("emit_signal", "extended_command_requested",
                        resolver);
}

void
GDGameManager::request_player_selection(PlayerSelectionResolver *resolver)
{
    this->call_deferred("emit_signal", "player_selection_requested",
                        resolver);
}

int
GDGameManager::request_subwindow_creation(int type)
{
    int max_id = 0;
    for (int id : this->window_ids) {
        max_id = id > max_id ? id : max_id;
    }
    int new_id = max_id + 1;

    this->window_ids.insert(new_id);

    this->call_deferred("emit_signal", "subwindow_creation_requested", new_id,
                        type);

    return new_id;
}

void
GDGameManager::request_subwindow_clearing(int window)
{
    this->call_deferred("emit_signal", "subwindow_clearing_requested", this,
                        window);
}

void
GDGameManager::request_subwindow_display(
    WindowAcknowledgementResolver *resolver)
{
    this->call_deferred("emit_signal", "subwindow_display_requested", this,
                        resolver);
}

void
GDGameManager::request_subwindow_destroy(int window)
{
    if (!this->window_ids.has(window)) {
        return;
    }

    this->call_deferred("emit_signal", "subwindow_destroy_requested", this,
                        window);

    this->window_ids.erase(window);
}

void
GDGameManager::request_start_menu(int window, int behavior_flags)
{
    this->call_deferred("emit_signal", "start_menu_requested", this, window,
                        behavior_flags);
}

void
GDGameManager::request_add_menu(int window, const glyph_info *glyphinfo,
                                const void *identifier, char ch, char gch,
                                int attr, int clr, const char *str,
                                unsigned int itemflags)
{
    // TODO: find a way to avoid memory leaks lol
    GDMenuItem *new_item = new GDMenuItem();
    new_item->set_properties(glyphinfo, identifier, ch, gch, attr, clr, str,
                            itemflags);

    this->call_deferred("emit_signal", "add_menu_requested", window, new_item);
}

void
GDGameManager::request_end_menu(int window, const char *label)
{
    this->call_deferred("emit_signal", "end_menu_requested", this, window,
                        label);
}

void
GDGameManager::request_select_menu(int window, int constraint)
{
}

void
GDGameManager::request_toggle_status(int property, bool enabled)
{
}

void
GDGameManager::request_update_status(int property, int value)
{
}

void
GDGameManager::request_print_glyph(int window, int x, int y, int glyph,
                                   int background)
{
    this->call_deferred("emit_signal", "print_glyph", this, window, x, y,
                        glyph, background);
}

void
GDGameManager::request_print_text(int window, const char *content,
                                  bool bold)
{
    this->call_deferred("emit_signal", "print_text", this, window,
                        String(content), bold);
}

void
GDGameManager::request_cursor_move(int window, int x, int y)
{
    this->call_deferred("emit_signal", "cursor_move", this, window, x, y);
}
