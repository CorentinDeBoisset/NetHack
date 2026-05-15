#include "godot_menu.hpp"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

GDMenuItem::GDMenuItem()
{
}

GDMenuItem::GDMenuItem(GDMenuItem &p_from)
{
    this->glyphinfo = p_from.glyphinfo;
    this->identifier = p_from.identifier;
    this->ch = String(p_from.ch);
    this->gch = String(p_from.gch);
    this->name_attributes = p_from.name_attributes;
    this->name_color = p_from.name_color;
    this->name = String(p_from.name);
    this->flags = p_from.flags;
}

GDMenuItem::~GDMenuItem()
{
}

void GDMenuItem::_bind_methods()
{
}

void
GDMenuItem::set_properties(const glyph_info *glyphinfo,
                           const void *identifier, char ch, char gch,
                           int name_attributes, int name_color,
                           const char *name, unsigned int flags)
{
    this->glyphinfo = glyphinfo;
    this->identifier = identifier;
    this->ch += ch;
    this->gch += gch;
    this->name_attributes = name_attributes;
    this->name_color = name_color;
    this->name = String(name);
    this->flags = (int64_t) flags;
}

const void *
GDMenuItem::get_identifier()
{
    return this->identifier;
}

String
GDMenuItem::get_character()
{
    return this->ch;
}

String
GDMenuItem::get_group_accelerator()
{
    return this->gch;
}

int
GDMenuItem::get_name_attributes()
{
    return this->name_attributes;
}

int
GDMenuItem::get_name_color()
{
    return this->name_color;
}

String
GDMenuItem::get_name()
{
    return this->name;
}

int
GDMenuItem::get_flags()
{
    return this->flags;
}
