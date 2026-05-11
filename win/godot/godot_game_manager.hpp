#pragma once

#include <godot_cpp/classes/node.hpp>

namespace godot {

class GDGameManager : public Node {
	GDCLASS(GDGameManager, Node)

private:

protected:
	static void _bind_methods();

public:
	GDGameManager();
	~GDGameManager();

	static GDGameManager* get_current_instance();

	void _process(double delta) override;

	void start_game();
	void store_input_event(int event, int mod);

	void request_yn(char *label);
	void request_line(char *label);
	void request_extended_command_line(char *label);
	void request_player_selection();

	void request_subwindow_init(winid id, int type);
	void request_subwindow_clearing(winid id);
	void request_subwindow_display(winid id, bool acknowledged_needed);
	void request_subwindow_destroy(winid id);

	void request_start_menu(winid id);
	void request_add_menu(winid id); // TODO: add other arguments
	void request_end_menu(winid id, char* label);
	void request_select_menu(winid id, int constraint);

	void request_toggle_status(int property, bool enabled);
	void request_update_status(int property, int value);

	void request_print_glyph(int x, int y, int glyph, int background);
	void request_print_text(char *content);
};

} // namespace godot
