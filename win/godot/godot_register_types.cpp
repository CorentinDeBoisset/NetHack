#include "godot_register_types.hpp"

#include "godot_game_manager.hpp"
#include "godot_resolvers.hpp"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void initialize_libnethack_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	GDREGISTER_CLASS(GDGameManager);
	GDREGISTER_CLASS(QuestionResolver);
	GDREGISTER_CLASS(TextResolver);
	GDREGISTER_CLASS(ExtendedCommandResolver);
	GDREGISTER_CLASS(PlayerSelectionResolver);
	GDREGISTER_CLASS(MenuSelectionResolver);
}

void uninitialize_libnethack_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

extern "C" {
// Initialization.
GDExtensionBool GDE_EXPORT libnethack_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

	init_obj.register_initializer(initialize_libnethack_module);
	init_obj.register_terminator(uninitialize_libnethack_module);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

	return init_obj.init();
}
}
