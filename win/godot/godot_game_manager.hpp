#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/templates/hash_set.hpp>

#include "godot_resolvers.hpp"

namespace godot
{

class GDGameManager : public Node
{
    GDCLASS(GDGameManager, Node)

  private:
    HashSet<int> window_ids;

  protected:
    static void _bind_methods();

  public:
    GDGameManager();
    ~GDGameManager();

    static GDGameManager *get_current_instance();

    void _process(double delta) override;

    void start_game();

    void request_input(InputResolver *resolver);
    void request_yn(QuestionResolver *resolver);
    void request_line(TextResolver *resolver);
    void request_extended_command_line(ExtendedCommandResolver *resolver);
    void request_player_selection(PlayerSelectionResolver *resolver);

    int request_subwindow_creation(int type);
    void request_subwindow_clearing(int window);
    void request_subwindow_display(WindowAcknowledgementResolver *resolver);
    void request_subwindow_destroy(int window);

    void request_start_menu(int window, int behavior_flags);
    void request_add_menu(int window, const glyph_info *glyphinfo,
                          const void *identifier, char ch, char gch,
                          int attr, int clr, const char *str,
                          unsigned int itemflags);
    void request_end_menu(int window, const char *label);
    void request_select_menu(int window, int constraint);

    void request_toggle_status(int property, bool enabled);
    void request_update_status(int property, int value);

    void request_print_glyph(int window, int x, int y, int glyph,
                             int background);
    void request_print_text(int window, const char *content, bool bold);
    void request_cursor_move(int window, int x, int y);
};

} // namespace godot
