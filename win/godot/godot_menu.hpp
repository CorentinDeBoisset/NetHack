#pragma once

#include <godot_cpp/classes/object.hpp>

extern "C" {
#include "hack.h"
#undef min
#undef max // remove conflicts with godot
}

namespace godot
{

class GDMenuItem : public Object
{
    GDCLASS(GDMenuItem, Object)

  private:
    const glyph_info *glyphinfo;
    const void *identifier;

    String ch;
    String gch;
    int name_attributes;
    int name_color;
    String name;
    int64_t flags;

  protected:
    static void _bind_methods();

  public:
    GDMenuItem();
    GDMenuItem(GDMenuItem &p_from);
    ~GDMenuItem();

    void set_properties(const glyph_info *glyphinfo, const void *identifier,
                        char ch, char gch, int name_attributes,
                        int name_color, const char *name, unsigned int flags);

    const void *get_identifier();
    String get_character();
    String get_group_accelerator();
    int get_name_attributes();
    int get_name_color();
    String get_name();
    int get_flags();
};
} // namespace godot
