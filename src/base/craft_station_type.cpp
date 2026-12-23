#include "craft_station_type.h"

#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void CraftStationType::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_id", "id"), &CraftStationType::set_id);
	ClassDB::bind_method(D_METHOD("get_id"), &CraftStationType::get_id);
	// Not bound as "set_name"/"get_name": Resource already has them, and Godot 4.8+ rejects methods that shadow a base class.
	ClassDB::bind_method(D_METHOD("set_display_name", "name"), &CraftStationType::set_name);
	ClassDB::bind_method(D_METHOD("get_display_name"), &CraftStationType::get_name);
	ClassDB::bind_method(D_METHOD("set_icon", "icon"), &CraftStationType::set_icon);
	ClassDB::bind_method(D_METHOD("get_icon"), &CraftStationType::get_icon);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "id"), "set_id", "get_id");
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "name"), "set_display_name", "get_display_name");
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "icon", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_icon", "get_icon");
}

CraftStationType::CraftStationType() {
}

CraftStationType::~CraftStationType() {
}

void CraftStationType::set_id(const String &new_id) {
	id = new_id;
}

String CraftStationType::get_id() const {
	return id;
}

void CraftStationType::set_name(const String &new_name) {
	name = new_name;
}

String CraftStationType::get_name() const {
	return name;
}

void CraftStationType::set_icon(const Ref<Texture2D> &new_icon) {
	icon = new_icon;
}

Ref<Texture2D> CraftStationType::get_icon() const {
	return icon;
}
