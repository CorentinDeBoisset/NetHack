#include "wingodot.hpp"
#include "godot_game_manager.hpp"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/main_loop.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/window.hpp>

extern "C" {
    #include "hack.h"
    #include "dlb.h"
}

using namespace godot;

void GDGameManager::_bind_methods() {
    ClassDB::bind_method(D_METHOD("store_input_event", "key", "mod"), &GDGameManager::store_input_event);

    // Content requests
    ADD_SIGNAL(MethodInfo("yn_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING, "label")));
    ADD_SIGNAL(MethodInfo("line_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING, "label")));
    ADD_SIGNAL(MethodInfo("extended_command_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING, "label")));
    ADD_SIGNAL(MethodInfo("player_selection_requested", PropertyInfo(Variant::OBJECT, "node")));

    // Subwindow management
    ADD_SIGNAL(MethodInfo("subwindow_init_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::INT, "winid"), PropertyInfo(Variant::STRING_NAME, "type")));
    ADD_SIGNAL(MethodInfo("subwindow_clearing_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::INT, "winid")));
    ADD_SIGNAL(MethodInfo("subwindow_display_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::INT, "winid"), PropertyInfo(Variant::BOOL, "acknowledge_needed")));
    ADD_SIGNAL(MethodInfo("subwindow_destroy_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::INT, "winid")));

    // Menu management
    ADD_SIGNAL(MethodInfo("start_menu_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING, "winid")));
    ADD_SIGNAL(MethodInfo("add_menu_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING, "winid"), PropertyInfo(Variant::OBJECT, "menu_item")));
    ADD_SIGNAL(MethodInfo("end_menu_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING, "winid"), PropertyInfo(Variant::STRING, "prompt_label")));
    ADD_SIGNAL(MethodInfo("select_menu_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING, "winid"), PropertyInfo(Variant::STRING_NAME, "constraint")));

    // Status display
    ADD_SIGNAL(MethodInfo("toggle_status_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING_NAME, "property"), PropertyInfo(Variant::BOOL, "enabled")));
    ADD_SIGNAL(MethodInfo("update_status_requested", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING_NAME, "property"), PropertyInfo(Variant::INT, "value")));

    // Display management
    ADD_SIGNAL(MethodInfo("print_glyph", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::VECTOR2, "pos"), PropertyInfo(Variant::INT, "glyph"), PropertyInfo(Variant::INT, "background")));
    ADD_SIGNAL(MethodInfo("print_text", PropertyInfo(Variant::OBJECT, "node"), PropertyInfo(Variant::STRING, "content")));
}

GDGameManager::GDGameManager() {
    // Allocate memory
}

GDGameManager::~GDGameManager() {
    // Free memory
}

void GDGameManager::start_game() {
    NHGameInstance& game_instance = NHGameInstance::get_instance();
    game_instance.start_game();
}

void GDGameManager::_process(double delta) {
}

GDGameManager* GDGameManager::get_current_instance() {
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

void GDGameManager::store_input_event(int key, int mod) {
}

void GDGameManager::request_yn(char *label) {
    this->call_deferred("emit_signal", "yn_requested", String(label));
}

void GDGameManager::request_line(char *label) {
    this->call_deferred("emit_signal", "line_requested", String(label));
}

void GDGameManager::request_extended_command_line(char *label) {
    this->call_deferred("emit_signal", "extended_command_requested", String(label));
}

void GDGameManager::request_player_selection() {
    this->call_deferred("emit_signal", "player_selection_requested");
}

void GDGameManager::request_subwindow_init(winid id, int type) {
}

void GDGameManager::request_subwindow_clearing(winid id) {

}

void GDGameManager::request_subwindow_display(winid id, bool acknowledged_needed) {

}

void GDGameManager::request_subwindow_destroy(winid id) {

}

void GDGameManager::request_start_menu(winid id) {

}

void GDGameManager::request_add_menu(winid id) {

}

void GDGameManager::request_end_menu(winid id, char* label) {

}

void GDGameManager::request_select_menu(winid id, int constraint) {

}

void GDGameManager::request_toggle_status(int property, bool enabled) {

}

void GDGameManager::request_update_status(int property, int value) {

}

void GDGameManager::request_print_glyph(int x, int y, int glyph, int background) {

}

void GDGameManager::request_print_text(char *content) {

}
