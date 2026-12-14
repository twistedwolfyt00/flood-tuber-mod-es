/*
 * Copyright (C) 2025-2026 justflood (Original Flood Tuber)
 * Copyright (C) 2026 twistedwolfyt00 (Flood Tuber Mod ES - Idle Motion, Multi-Slot Actions & Translations)
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include "flood-tuber-props.h"
#include "flood-tuber.h"
#include <util/dstr.h>
#include <util/config-file.h>
#include <util/platform.h>
#include <string.h>
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#else
#include <spawn.h>
#include <unistd.h>
#include <sys/wait.h>
extern char **environ;
#endif

static void os_open_url_or_path(const char *target)
{
	if (!target || !*target) return;
#if defined(_WIN32)
	wchar_t *wtarget = NULL;
	os_utf8_to_wcs_ptr(target, 0, &wtarget);
	if (wtarget) {
		ShellExecuteW(NULL, L"open", wtarget, NULL, NULL, SW_SHOWNORMAL);
		bfree(wtarget);
	}
#elif defined(__APPLE__)
	pid_t pid;
	char *argv[] = {(char *)"open", (char *)target, NULL};
	if (posix_spawnp(&pid, "open", NULL, NULL, argv, environ) == 0) {
		int status;
		waitpid(pid, &status, WNOHANG);
	}
#else
	pid_t pid;
	char *argv[] = {(char *)"xdg-open", (char *)target, NULL};
	if (posix_spawnp(&pid, "xdg-open", NULL, NULL, argv, environ) == 0) {
		int status;
		waitpid(pid, &status, WNOHANG);
	}
#endif
}

static const char *get_file_extension(const char *path)
{
	if (!path || !*path) return ".png";
	const char *dot = strrchr(path, '.');
	const char *slash1 = strrchr(path, '/');
	const char *slash2 = strrchr(path, '\\');
	const char *last_slash = (slash1 > slash2) ? slash1 : slash2;
	if (dot && (!last_slash || dot > last_slash) && dot[1] != '\0') {
		return dot;
	}
	return ".png";
}

static bool has_valid_image_ext(const char *filename)
{
	if (!filename) return false;
	const char *ext = strrchr(filename, '.');
	if (!ext) return false;
#ifdef _WIN32
	return (_strcmpi(ext, ".png") == 0 || _strcmpi(ext, ".jpg") == 0 ||
		_strcmpi(ext, ".jpeg") == 0 || _strcmpi(ext, ".bmp") == 0 ||
		_strcmpi(ext, ".tga") == 0 || _strcmpi(ext, ".webp") == 0 ||
		_strcmpi(ext, ".gif") == 0 || _strcmpi(ext, ".apng") == 0);
#else
	return (strcasecmp(ext, ".png") == 0 || strcasecmp(ext, ".jpg") == 0 ||
		strcasecmp(ext, ".jpeg") == 0 || strcasecmp(ext, ".bmp") == 0 ||
		strcasecmp(ext, ".tga") == 0 || strcasecmp(ext, ".webp") == 0 ||
		strcasecmp(ext, ".gif") == 0 || strcasecmp(ext, ".apng") == 0);
#endif
}

static void collect_sorted_images_from_dir(const char *dir, std::vector<std::string> &out)
{
	os_dir_t *d = os_opendir(dir);
	if (!d) return;

	std::vector<std::string> files;
	struct os_dirent *ent;
	while ((ent = os_readdir(d)) != NULL) {
		if (ent->directory || ent->d_name[0] == '.') continue;
		if (has_valid_image_ext(ent->d_name)) {
			std::string full = std::string(dir) + "/" + ent->d_name;
			files.push_back(full);
		}
	}
	os_closedir(d);

	std::sort(files.begin(), files.end());
	for (const auto &f : files) {
		out.push_back(f);
	}
}
static const char *get_custom_dir(obs_data_t *settings)
{
	const char *path = obs_data_get_string(settings, "custom_avatars_path");
	return (path && *path) ? path : NULL;
}

static char *resolve_avatar_dir(const char *avatar_name, obs_data_t *settings)
{
	const char *custom = get_custom_dir(settings);
	if (custom) {
		struct dstr user_path = {0};
		dstr_copy(&user_path, custom);
		dstr_cat(&user_path, "/");
		dstr_cat(&user_path, avatar_name);

		bool has_images = false;
		const char *idle_exts[] = {".png", ".gif", ".webp", ".apng", ".jpg", ".jpeg", ".bmp", ".tga", NULL};
		for (int i = 0; idle_exts[i]; i++) {
			struct dstr idle_check = {0};
			dstr_copy(&idle_check, user_path.array);
			dstr_cat(&idle_check, "/idle");
			dstr_cat(&idle_check, idle_exts[i]);
			if (os_file_exists(idle_check.array)) {
				has_images = true;
				dstr_free(&idle_check);
				break;
			}
			dstr_free(&idle_check);
		}

		if (has_images) {
			BLOG(LOG_DEBUG, "resolve: found custom avatar: %s", user_path.array);
			char *result = bstrdup(user_path.array);
			dstr_free(&user_path);
			return result;
		}
		dstr_free(&user_path);
	}

	struct dstr rel = {0};
	dstr_catf(&rel, "avatars/%s", avatar_name);
	char *data_path = obs_module_file(rel.array);
	dstr_free(&rel);
	if (data_path)
		BLOG(LOG_DEBUG, "resolve: found built-in avatar: %s", data_path);
	else
		BLOG(LOG_WARNING, "resolve: avatar not found: %s", avatar_name);
	return data_path;
}

static bool enum_audio_sources(void *data, obs_source_t *source)
{
	obs_property_t *list = (obs_property_t *)data;
	uint32_t flags = obs_source_get_output_flags(source);
	if (flags & OBS_SOURCE_AUDIO) {
		const char *name = obs_source_get_name(source);
		obs_property_list_add_string(list, name, name);
	}
	return true;
}

void flood_tuber_list_avatars(obs_data_t *settings, std::vector<std::string> &out)
{
	auto add_unique = [&](const char *name) {
		for (const auto &n : out)
			if (n == name) return;
		out.emplace_back(name);
	};

	auto scan = [&](const char *dir) {
		if (!dir || !*dir) return;
		os_dir_t *d = os_opendir(dir);
		if (!d) return;
		struct os_dirent *ent;
		while ((ent = os_readdir(d)) != NULL)
			if (ent->directory && ent->d_name[0] != '.')
				add_unique(ent->d_name);
		os_closedir(d);
	};

	char *builtin = obs_module_file("avatars");
	scan(builtin);
	if (builtin) bfree(builtin);

	const char *custom = settings ? get_custom_dir(settings) : NULL;
	if (custom && os_file_exists(custom))
		scan(custom);
}

static void fill_avatar_list(obs_property_t *list, const std::vector<std::string> &names, bool with_none)
{
	if (!list) return;
	obs_property_list_clear(list);
	if (with_none)
		obs_property_list_add_string(list, obs_module_text("slot_none"), "");
	for (const auto &n : names)
		obs_property_list_add_string(list, n.c_str(), n.c_str());
}

static void fill_all_lists(obs_properties_t *props_root, obs_data_t *settings)
{
	std::vector<std::string> names;
	flood_tuber_list_avatars(settings, names);

	fill_avatar_list(obs_properties_get(props_root, "avatar_list"), names, false);
	for (int i = 1; i <= FLOOD_SLOT_COUNT; i++) {
		char key[16];
		snprintf(key, sizeof(key), "slot_%d", i);
		fill_avatar_list(obs_properties_get(props_root, key), names, true);
	}
}

static bool refresh_avatar_lists(obs_properties_t *props, obs_property_t *p, void *data)
{
	(void)p;
	struct flood_tuber_data *tuber = (struct flood_tuber_data *)data;
	if (!tuber || !tuber->source) return false;

	obs_data_t *settings = obs_source_get_settings(tuber->source);
	fill_all_lists(props, settings);
	obs_data_release(settings);
	return true;
}

bool apply_avatar_to_settings(obs_data_t *settings, const char *avatar_name, bool as_default)
{
	char *base_dir = resolve_avatar_dir(avatar_name, settings);
	if (!base_dir) return false;

	auto set_str = [&](const char *key, const char *val) {
		if (as_default) obs_data_set_default_string(settings, key, val);
		else obs_data_set_string(settings, key, val);
	};
	auto set_int = [&](const char *key, long long val) {
		if (as_default) obs_data_set_default_int(settings, key, val);
		else obs_data_set_int(settings, key, val);
	};
	auto set_dbl = [&](const char *key, double val) {
		if (as_default) obs_data_set_default_double(settings, key, val);
		else obs_data_set_double(settings, key, val);
	};
	auto set_bool = [&](const char *key, bool val) {
		if (as_default) obs_data_set_default_bool(settings, key, val);
		else obs_data_set_bool(settings, key, val);
	};
	auto set_arr = [&](const char *key, obs_data_array_t *arr) {
		if (as_default) obs_data_set_default_array(settings, key, arr);
		else obs_data_set_array(settings, key, arr);
	};
	auto set_img = [&](const char *key, const char *base_name) {
		const char *exts[] = {".png", ".gif", ".webp", ".apng", ".jpg", ".jpeg", ".bmp", ".tga", NULL};
		for (int e = 0; exts[e]; e++) {
			struct dstr final_path = {0};
			dstr_copy(&final_path, base_dir);
			dstr_cat(&final_path, "/");
			dstr_cat(&final_path, base_name);
			dstr_cat(&final_path, exts[e]);
			if (os_file_exists(final_path.array)) {
				set_str(key, final_path.array);
				dstr_free(&final_path);
				return;
			}
			dstr_free(&final_path);
		}
		set_str(key, "");
	};

	set_img("path_idle",         "idle");
	set_img("path_blink",        "blink");
	set_img("path_talk_1",       "talk_a");
	set_img("path_talk_2",       "talk_b");
	set_img("path_talk_3",       "talk_c");
	set_img("path_talk_1_blink", "talk_a_blink");
	set_img("path_talk_2_blink", "talk_b_blink");
	set_img("path_talk_3_blink", "talk_c_blink");

	struct dstr ini_path = {0};
	dstr_copy(&ini_path, base_dir);
	dstr_cat(&ini_path, "/settings.ini");

	config_t *config = NULL;
	bool has_ini = (config_open(&config, ini_path.array, CONFIG_OPEN_EXISTING) == CONFIG_SUCCESS);

	for (int i = 1; i <= FLOOD_ACTION_SLOT_COUNT; i++) {
		char mode_key[32], path_key[32], list_key[32], base_fname[32], seq_folder[32], ini_mode_key[32];
		if (i == 1) {
			snprintf(mode_key, sizeof(mode_key), "action_mode");
			snprintf(path_key, sizeof(path_key), "path_action");
			snprintf(list_key, sizeof(list_key), "seq_list_action");
			snprintf(base_fname, sizeof(base_fname), "action");
		} else {
			snprintf(mode_key, sizeof(mode_key), "action_mode_%d", i);
			snprintf(path_key, sizeof(path_key), "path_action_%d", i);
			snprintf(list_key, sizeof(list_key), "seq_list_action_%d", i);
			snprintf(base_fname, sizeof(base_fname), "action_%d", i);
		}
		snprintf(seq_folder, sizeof(seq_folder), "Action %d", i);
		snprintf(ini_mode_key, sizeof(ini_mode_key), "mode_%d", i);

		std::string mode = "file";
		if (has_ini && config_has_user_value(config, "Action", ini_mode_key)) {
			const char *m = config_get_string(config, "Action", ini_mode_key);
			if (m && *m) mode = m;
		} else {
			struct dstr seq_dir_check = {0};
			dstr_copy(&seq_dir_check, base_dir);
			dstr_cat(&seq_dir_check, "/");
			dstr_cat(&seq_dir_check, seq_folder);
			if (os_file_exists(seq_dir_check.array)) {
				mode = "sequence";
			}
			dstr_free(&seq_dir_check);
		}

		set_str(mode_key, mode.c_str());

		if (mode == "sequence") {
			set_str(path_key, "");
			struct dstr seq_dir = {0};
			dstr_copy(&seq_dir, base_dir);
			dstr_cat(&seq_dir, "/");
			dstr_cat(&seq_dir, seq_folder);

			std::vector<std::string> seq_files;
			if (os_file_exists(seq_dir.array)) {
				collect_sorted_images_from_dir(seq_dir.array, seq_files);
			}

			obs_data_array_t *arr = obs_data_array_create();
			for (const auto &sf : seq_files) {
				obs_data_t *item = obs_data_create();
				obs_data_set_string(item, "value", sf.c_str());
				obs_data_set_bool(item, "selected", false);
				obs_data_set_bool(item, "hidden", false);
				obs_data_array_push_back(arr, item);
				obs_data_release(item);
			}
			set_arr(list_key, arr);
			obs_data_array_release(arr);
			dstr_free(&seq_dir);
		} else {
			set_img(path_key, base_fname);
			obs_data_array_t *empty_arr = obs_data_array_create();
			set_arr(list_key, empty_arr);
			obs_data_array_release(empty_arr);
		}
	}

	if (has_ini) {
		auto load_dbl = [&](const char *s, const char *n, const char *k) {
			if (config_has_user_value(config, s, n))
				set_dbl(k, config_get_double(config, s, n));
		};
		auto load_int = [&](const char *s, const char *n, const char *k) {
			if (config_has_user_value(config, s, n))
				set_int(k, config_get_int(config, s, n));
		};
		auto load_bool = [&](const char *s, const char *n, const char *k) {
			if (config_has_user_value(config, s, n))
				set_bool(k, config_get_bool(config, s, n));
		};
		auto load_str = [&](const char *s, const char *n, const char *k) {
			if (config_has_user_value(config, s, n)) {
				const char *v = config_get_string(config, s, n);
				if (v) set_str(k, v);
			}
		};

		load_dbl("Audio",  "threshold",            "threshold");
		load_int("Audio",  "release_delay",        "release_delay");
		load_dbl("Audio",  "talking_speed",        "talking_speed");
		load_bool("Audio", "keep_audio_on_switch", "keep_audio_on_switch");

		load_int("Blink",  "duration",             "blink_duration");
		load_int("Blink",  "interval_min",         "blink_interval_min");
		load_int("Blink",  "interval_max",         "blink_interval_max");

		load_int("Action", "slot_count",           "action_slot_count");
		load_bool("Action","auto_duration",        "action_auto_duration");
		load_int("Action", "seq_frame_ms",         "action_seq_frame_ms");
		load_int("Action", "duration",             "action_duration");
		load_int("Action", "interval_min",         "action_interval_min");
		load_int("Action", "interval_max",         "action_interval_max");

		load_str("Motion", "type",                 "motion_type");
		load_int("Motion", "speed",                "motion_speed");
		load_int("Motion", "strength",             "motion_strength");

		load_str("IdleMotion", "type",             "idle_motion_type");
		load_int("IdleMotion", "speed",            "idle_motion_speed");
		load_int("IdleMotion", "strength",         "idle_motion_strength");

		load_bool("General", "mirror",               "mirror");
		load_bool("General", "use_reference_height", "use_reference_height");
		load_int("General",  "reference_height",     "reference_height");

		config_close(config);
	}
	dstr_free(&ini_path);
	bfree(base_dir);
	return true;
}
void flood_tuber_defaults(obs_data_t *settings)
{
	obs_data_set_default_string(settings, "audio_source", "");
	obs_data_set_default_double(settings, "threshold",          -30.0);
	obs_data_set_default_int(settings,    "release_delay",       200);
	obs_data_set_default_double(settings, "talking_speed",        0.10);

	obs_data_set_default_int(settings, "action_slot_count",        1);
	obs_data_set_default_bool(settings, "action_auto_duration",   true);
	obs_data_set_default_int(settings, "action_seq_frame_ms",    100);
	obs_data_set_default_int(settings, "action_duration",       4000);
	obs_data_set_default_int(settings, "action_interval_min",   3000);
	obs_data_set_default_int(settings, "action_interval_max",   5000);

	obs_data_set_default_string(settings, "action_mode", "file");
	for (int i = 2; i <= FLOOD_ACTION_SLOT_COUNT; i++) {
		char mode_key[32];
		snprintf(mode_key, sizeof(mode_key), "action_mode_%d", i);
		obs_data_set_default_string(settings, mode_key, "file");
	}

	obs_data_set_default_int(settings, "blink_duration",         150);
	obs_data_set_default_int(settings, "blink_interval_min",    2000);
	obs_data_set_default_int(settings, "blink_interval_max",    8000);

	obs_data_set_default_string(settings, "motion_type",           "Shake");
	obs_data_set_default_int(settings,    "motion_speed",           100);
	obs_data_set_default_int(settings,    "motion_strength",          3);

	obs_data_set_default_string(settings, "idle_motion_type",      "None");
	obs_data_set_default_int(settings,    "idle_motion_speed",      100);
	obs_data_set_default_int(settings,    "idle_motion_strength",     3);

	obs_data_set_default_bool(settings,   "use_reference_height", false);
	obs_data_set_default_int(settings,    "reference_height",       512);
	obs_data_set_default_bool(settings,   "keep_audio_on_switch", false);

	apply_avatar_to_settings(settings, "Flood Tuber Avatar", true);
	obs_data_set_default_string(settings, "avatar_list", "Flood Tuber Avatar");
	obs_data_set_default_string(settings, "custom_avatars_path", "");
	obs_data_set_default_string(settings, "hint_custom_folder", obs_module_text("hint_custom_folder"));

	obs_data_set_default_string(settings, "hint_images",      obs_module_text("hint_images"));
	obs_data_set_default_string(settings, "hint_audio",       obs_module_text("hint_audio"));
	obs_data_set_default_string(settings, "hint_blink",       obs_module_text("hint_blink"));
	obs_data_set_default_string(settings, "hint_action",      obs_module_text("hint_action"));
	obs_data_set_default_string(settings, "hint_motion",      obs_module_text("hint_motion"));
	obs_data_set_default_string(settings, "hint_idle_motion", obs_module_text("hint_idle_motion"));

	struct dstr ver_str = {0};
	dstr_catf(&ver_str, "%s  v%s", obs_module_text("about_version"), FLOOD_TUBER_VERSION);
	obs_data_set_default_string(settings, "about_version", ver_str.array);
	dstr_free(&ver_str);
	obs_data_set_default_string(settings, "about_author",  obs_module_text("about_author"));
	obs_data_set_default_string(settings, "about_license", obs_module_text("about_license"));
}

static bool clear_setting_helper(void *data, const char *setting_name)
{
	struct flood_tuber_data *tuber = (struct flood_tuber_data *)data;
	if (!tuber || !tuber->source) return false;
	obs_data_t *settings = obs_source_get_settings(tuber->source);
	if (!settings) return false;
	obs_data_set_string(settings, setting_name, "");
	obs_source_update(tuber->source, settings);
	obs_data_release(settings);
	return true;
}

static bool clear_idle(obs_properties_t *, obs_property_t *, void *d)         { return clear_setting_helper(d, "path_idle"); }
static bool clear_blink(obs_properties_t *, obs_property_t *, void *d)        { return clear_setting_helper(d, "path_blink"); }
static bool clear_action(obs_properties_t *, obs_property_t *, void *d)       { return clear_setting_helper(d, "path_action"); }
static bool clear_action_2(obs_properties_t *, obs_property_t *, void *d)     { return clear_setting_helper(d, "path_action_2"); }
static bool clear_action_3(obs_properties_t *, obs_property_t *, void *d)     { return clear_setting_helper(d, "path_action_3"); }
static bool clear_action_4(obs_properties_t *, obs_property_t *, void *d)     { return clear_setting_helper(d, "path_action_4"); }
static bool clear_action_5(obs_properties_t *, obs_property_t *, void *d)     { return clear_setting_helper(d, "path_action_5"); }
static bool clear_action_6(obs_properties_t *, obs_property_t *, void *d)     { return clear_setting_helper(d, "path_action_6"); }
static bool clear_action_7(obs_properties_t *, obs_property_t *, void *d)     { return clear_setting_helper(d, "path_action_7"); }
static bool clear_action_8(obs_properties_t *, obs_property_t *, void *d)     { return clear_setting_helper(d, "path_action_8"); }
static bool clear_action_9(obs_properties_t *, obs_property_t *, void *d)     { return clear_setting_helper(d, "path_action_9"); }
static bool clear_action_10(obs_properties_t *, obs_property_t *, void *d)    { return clear_setting_helper(d, "path_action_10"); }
static bool clear_talk_1(obs_properties_t *, obs_property_t *, void *d)       { return clear_setting_helper(d, "path_talk_1"); }
static bool clear_talk_2(obs_properties_t *, obs_property_t *, void *d)       { return clear_setting_helper(d, "path_talk_2"); }
static bool clear_talk_1_blink(obs_properties_t *, obs_property_t *, void *d) { return clear_setting_helper(d, "path_talk_1_blink"); }
static bool clear_talk_2_blink(obs_properties_t *, obs_property_t *, void *d) { return clear_setting_helper(d, "path_talk_2_blink"); }
static bool clear_talk_3(obs_properties_t *, obs_property_t *, void *d)       { return clear_setting_helper(d, "path_talk_3"); }
static bool clear_talk_3_blink(obs_properties_t *, obs_property_t *, void *d) { return clear_setting_helper(d, "path_talk_3_blink"); }

static void write_settings_ini(const char *dir_path, obs_data_t *settings, const char *override_name = NULL)
{
	struct dstr ini_path = {0};
	dstr_copy(&ini_path, dir_path);
	dstr_cat(&ini_path, "/settings.ini");

	config_t *config = NULL;
	BLOG(LOG_DEBUG, "write_settings_ini: opening %s", ini_path.array);
	if (config_open(&config, ini_path.array, CONFIG_OPEN_ALWAYS) == CONFIG_SUCCESS) {
		const char *avatar_name = (override_name && *override_name)
			? override_name
			: obs_data_get_string(settings, "avatar_list");
		if (avatar_name && *avatar_name)
			config_set_string(config, "General", "name", avatar_name);
		config_set_bool(config, "General", "mirror",
			obs_data_get_bool(settings, "mirror"));
		config_set_bool(config, "General", "use_reference_height",
			obs_data_get_bool(settings, "use_reference_height"));
		config_set_int(config, "General", "reference_height",
			(int)obs_data_get_int(settings, "reference_height"));

		config_set_double(config, "Audio", "threshold",
			obs_data_get_double(settings, "threshold"));
		config_set_int(config, "Audio", "release_delay",
			(int)obs_data_get_int(settings, "release_delay"));
		config_set_double(config, "Audio", "talking_speed",
			obs_data_get_double(settings, "talking_speed"));
		config_set_bool(config, "Audio", "keep_audio_on_switch",
			obs_data_get_bool(settings, "keep_audio_on_switch"));

		config_set_int(config, "Blink", "duration",
			(int)obs_data_get_int(settings, "blink_duration"));
		config_set_int(config, "Blink", "interval_min",
			(int)obs_data_get_int(settings, "blink_interval_min"));
		config_set_int(config, "Blink", "interval_max",
			(int)obs_data_get_int(settings, "blink_interval_max"));

		config_set_int(config, "Action", "slot_count",
			(int)obs_data_get_int(settings, "action_slot_count"));
		config_set_bool(config, "Action", "auto_duration",
			obs_data_get_bool(settings, "action_auto_duration"));
		config_set_int(config, "Action", "seq_frame_ms",
			(int)obs_data_get_int(settings, "action_seq_frame_ms"));
		config_set_int(config, "Action", "duration",
			(int)obs_data_get_int(settings, "action_duration"));
		config_set_int(config, "Action", "interval_min",
			(int)obs_data_get_int(settings, "action_interval_min"));
		config_set_int(config, "Action", "interval_max",
			(int)obs_data_get_int(settings, "action_interval_max"));

		for (int i = 1; i <= FLOOD_ACTION_SLOT_COUNT; i++) {
			char mode_key[32], ini_mode_key[32];
			if (i == 1) snprintf(mode_key, sizeof(mode_key), "action_mode");
			else snprintf(mode_key, sizeof(mode_key), "action_mode_%d", i);
			snprintf(ini_mode_key, sizeof(ini_mode_key), "mode_%d", i);

			const char *mode = obs_data_get_string(settings, mode_key);
			config_set_string(config, "Action", ini_mode_key,
				(mode && *mode) ? mode : "file");
		}

		config_set_string(config, "Motion", "type",
			obs_data_get_string(settings, "motion_type"));
		config_set_int(config, "Motion", "speed",
			(int)obs_data_get_int(settings, "motion_speed"));
		config_set_int(config, "Motion", "strength",
			(int)obs_data_get_int(settings, "motion_strength"));

		config_set_string(config, "IdleMotion", "type",
			obs_data_get_string(settings, "idle_motion_type"));
		config_set_int(config, "IdleMotion", "speed",
			(int)obs_data_get_int(settings, "idle_motion_speed"));
		config_set_int(config, "IdleMotion", "strength",
			(int)obs_data_get_int(settings, "idle_motion_strength"));

		config_save(config);
		config_close(config);
		BLOG(LOG_INFO, "write_settings_ini: saved successfully to %s", ini_path.array);
	} else {
		BLOG(LOG_ERROR, "write_settings_ini: config_open FAILED for %s", ini_path.array);
	}
	dstr_free(&ini_path);
}

static bool copy_file_safe(const char *src, const char *dst)
{
	if (!src || !*src || !os_file_exists(src)) return false;

	struct dstr norm_src = {0}, norm_dst = {0};
	dstr_copy(&norm_src, src);
	dstr_copy(&norm_dst, dst);
	dstr_replace(&norm_src, "\\", "/");
	dstr_replace(&norm_dst, "\\", "/");
#ifdef _WIN32
	bool same = (_strcmpi(norm_src.array, norm_dst.array) == 0);
#else
	bool same = (strcmp(norm_src.array, norm_dst.array) == 0);
#endif
	dstr_free(&norm_src);
	dstr_free(&norm_dst);
	if (same) return true;

	FILE *in = os_fopen(src, "rb");
	if (!in) return false;

	FILE *out = os_fopen(dst, "wb");
	if (!out) { fclose(in); return false; }

	char buf[8192];
	size_t n;
	while ((n = fread(buf, 1, sizeof(buf), in)) > 0)
		fwrite(buf, 1, n, out);

	fclose(in);
	fclose(out);
	return true;
}

static void save_avatar_assets(const char *target_dir, obs_data_t *settings)
{
	struct { const char *key; const char *base_name; } img_map[] = {
		{"path_idle",         "idle"},
		{"path_blink",        "blink"},
		{"path_talk_1",       "talk_a"},
		{"path_talk_2",       "talk_b"},
		{"path_talk_3",       "talk_c"},
		{"path_talk_1_blink", "talk_a_blink"},
		{"path_talk_2_blink", "talk_b_blink"},
		{"path_talk_3_blink", "talk_c_blink"},
		{NULL, NULL}
	};

	for (int i = 0; img_map[i].key; i++) {
		const char *src = obs_data_get_string(settings, img_map[i].key);
		if (!src || !*src || !os_file_exists(src)) continue;
		const char *ext = get_file_extension(src);

		struct dstr dst = {0};
		dstr_copy(&dst, target_dir);
		dstr_cat(&dst, "/");
		dstr_cat(&dst, img_map[i].base_name);
		dstr_cat(&dst, ext);
		copy_file_safe(src, dst.array);
		dstr_free(&dst);
	}

	for (int i = 1; i <= FLOOD_ACTION_SLOT_COUNT; i++) {
		char mode_key[32], path_key[32], list_key[32], base_fname[32], seq_folder[32];
		if (i == 1) {
			snprintf(mode_key, sizeof(mode_key), "action_mode");
			snprintf(path_key, sizeof(path_key), "path_action");
			snprintf(list_key, sizeof(list_key), "seq_list_action");
			snprintf(base_fname, sizeof(base_fname), "action");
		} else {
			snprintf(mode_key, sizeof(mode_key), "action_mode_%d", i);
			snprintf(path_key, sizeof(path_key), "path_action_%d", i);
			snprintf(list_key, sizeof(list_key), "seq_list_action_%d", i);
			snprintf(base_fname, sizeof(base_fname), "action_%d", i);
		}
		snprintf(seq_folder, sizeof(seq_folder), "Action %d", i);

		const char *mode = obs_data_get_string(settings, mode_key);
		if (mode && strcmp(mode, "sequence") == 0) {
			obs_data_array_t *arr = obs_data_get_array(settings, list_key);
			if (arr) {
				std::vector<std::string> source_files;
				size_t count = obs_data_array_count(arr);
				for (size_t idx = 0; idx < count; idx++) {
					obs_data_t *item = obs_data_array_item(arr, idx);
					if (!item) continue;
					const char *val = obs_data_get_string(item, "value");
					bool hidden = obs_data_get_bool(item, "hidden");
					if (!hidden && val && *val && os_file_exists(val)) {
						os_dir_t *test_dir = os_opendir(val);
						if (test_dir) {
							os_closedir(test_dir);
							collect_sorted_images_from_dir(val, source_files);
						} else {
							source_files.emplace_back(val);
						}
					}
					obs_data_release(item);
				}
				obs_data_array_release(arr);

				if (!source_files.empty()) {
					struct dstr seq_dir = {0};
					dstr_copy(&seq_dir, target_dir);
					dstr_cat(&seq_dir, "/");
					dstr_cat(&seq_dir, seq_folder);
					os_mkdirs(seq_dir.array);

					for (size_t f_idx = 0; f_idx < source_files.size(); f_idx++) {
						const char *src_f = source_files[f_idx].c_str();
						const char *ext = get_file_extension(src_f);
						char tmp_name[64], final_name[64];
						snprintf(tmp_name, sizeof(tmp_name), ".tmp_seq_%03d%s", (int)(f_idx + 1), ext);
						snprintf(final_name, sizeof(final_name), "Sequence %03d%s", (int)(f_idx + 1), ext);

						struct dstr tmp_dst = {0}, final_dst = {0};
						dstr_copy(&tmp_dst, seq_dir.array);
						dstr_cat(&tmp_dst, "/");
						dstr_cat(&tmp_dst, tmp_name);

						dstr_copy(&final_dst, seq_dir.array);
						dstr_cat(&final_dst, "/");
						dstr_cat(&final_dst, final_name);

						if (copy_file_safe(src_f, tmp_dst.array)) {
							os_unlink(final_dst.array);
							os_rename(tmp_dst.array, final_dst.array);
						}
						dstr_free(&tmp_dst);
						dstr_free(&final_dst);
					}
					dstr_free(&seq_dir);
				}
			}
		} else {
			const char *src = obs_data_get_string(settings, path_key);
			if (src && *src && os_file_exists(src)) {
				const char *ext = get_file_extension(src);
				struct dstr dst = {0};
				dstr_copy(&dst, target_dir);
				dstr_cat(&dst, "/");
				dstr_cat(&dst, base_fname);
				dstr_cat(&dst, ext);
				copy_file_safe(src, dst.array);
				dstr_free(&dst);
			}
		}
	}
}

static bool save_settings_to_avatar(obs_properties_t *props, obs_property_t *p, void *data)
{
	(void)props; (void)p;
	struct flood_tuber_data *tuber = (struct flood_tuber_data *)data;
	if (!tuber || !tuber->source) return false;

	obs_data_t *settings = obs_source_get_settings(tuber->source);
	if (!settings) return false;

	const char *selected = obs_data_get_string(settings, "avatar_list");
	if (!selected || !*selected) {
		BLOG(LOG_WARNING, "save_settings: no avatar selected");
		obs_data_release(settings);
		return false;
	}

	char *source_dir = resolve_avatar_dir(selected, settings);
	if (!source_dir) {
		BLOG(LOG_ERROR, "save_settings: cannot resolve avatar dir for '%s'", selected);
		obs_data_release(settings);
		return false;
	}

	const char *custom = get_custom_dir(settings);
	struct dstr target_dir = {0};

	if (custom) {
		dstr_copy(&target_dir, custom);
		dstr_cat(&target_dir, "/");
		dstr_cat(&target_dir, selected);
		os_mkdirs(target_dir.array);
	} else {
		dstr_copy(&target_dir, source_dir);
	}

	save_avatar_assets(target_dir.array, settings);
	write_settings_ini(target_dir.array, settings, selected);

	apply_avatar_to_settings(settings, selected, false);
	obs_source_update(tuber->source, settings);

	dstr_free(&target_dir);
	bfree(source_dir);
	obs_data_release(settings);
	return true;
}

static bool save_as_new_avatar(obs_properties_t *props, obs_property_t *p, void *data)
{
	(void)p;
	struct flood_tuber_data *tuber = (struct flood_tuber_data *)data;
	if (!tuber || !tuber->source) return false;

	obs_data_t *settings = obs_source_get_settings(tuber->source);
	if (!settings) return false;

	const char *raw_name = obs_data_get_string(settings, "new_avatar_name");
	if (!raw_name || !*raw_name) {
		obs_data_release(settings);
		return false;
	}

	char *new_name = bstrdup(raw_name);
	const char *custom = get_custom_dir(settings);
	struct dstr avatar_dir = {0};

	if (custom) {
		dstr_copy(&avatar_dir, custom);
		dstr_cat(&avatar_dir, "/");
		dstr_cat(&avatar_dir, new_name);
	} else {
		char *builtin = obs_module_file("avatars");
		if (!builtin) {
			bfree(new_name);
			obs_data_release(settings);
			return false;
		}
		dstr_copy(&avatar_dir, builtin);
		dstr_cat(&avatar_dir, "/");
		dstr_cat(&avatar_dir, new_name);
		bfree(builtin);
	}
	os_mkdirs(avatar_dir.array);

	save_avatar_assets(avatar_dir.array, settings);
	write_settings_ini(avatar_dir.array, settings, new_name);
	fill_all_lists(props, settings);

	obs_data_set_string(settings, "avatar_list", new_name);
	obs_data_set_string(settings, "new_avatar_name", "");
	apply_avatar_to_settings(settings, new_name, false);
	obs_source_update(tuber->source, settings);

	dstr_free(&avatar_dir);
	bfree(new_name);
	obs_data_release(settings);
	return true;
}

static bool open_library_folder(obs_properties_t *props, obs_property_t *p, void *data)
{
	(void)props; (void)p;
	struct flood_tuber_data *tuber = (struct flood_tuber_data *)data;
	if (!tuber || !tuber->source) return false;

	obs_data_t *settings = obs_source_get_settings(tuber->source);
	if (!settings) return false;

	const char *custom = get_custom_dir(settings);
	if (custom) {
		os_open_url_or_path(custom);
	} else {
		char *data_dir = obs_module_file("avatars");
		if (data_dir) {
			os_open_url_or_path(data_dir);
			bfree(data_dir);
		}
	}
	obs_data_release(settings);
	return false;
}

static bool load_avatar(obs_properties_t *props, obs_property_t *p, void *data)
{
	(void)props; (void)p;
	struct flood_tuber_data *tuber = (struct flood_tuber_data *)data;
	if (!tuber || !tuber->source) return false;

	obs_data_t *settings = obs_source_get_settings(tuber->source);
	const char *selected = obs_data_get_string(settings, "avatar_list");
	bool ok = selected && *selected && switch_to_avatar(tuber, selected);
	obs_data_release(settings);
	return ok;
}

static void add_file_prop(obs_properties_t *props, const char *name, const char *label,
                          const char *tooltip = nullptr)
{
	obs_property_t *p = obs_properties_add_path(props, name, label, OBS_PATH_FILE,
		"Image Files (*.bmp *.jpg *.jpeg *.tga *.png *.gif *.webp *.apng);;All Files (*.*)", NULL);
	if (tooltip)
		obs_property_set_long_description(p, tooltip);
}

static bool open_github_page(obs_properties_t *props, obs_property_t *p, void *data)
{
	(void)props; (void)p; (void)data;
	os_open_url_or_path("https://github.com/twistedwolfyt00/flood-tuber-mod-es");
	return false;
}

static bool open_original_page(obs_properties_t *props, obs_property_t *p, void *data)
{
	(void)props; (void)p; (void)data;
	os_open_url_or_path("https://github.com/justflood/flood-tuber");
	return false;
}

static bool open_donate_page(obs_properties_t *props, obs_property_t *p, void *data)
{
	(void)props; (void)p; (void)data;
	os_open_url_or_path("https://streamelements.com/twistedwolfyt00-f4f00/tip");
	return false;
}
static bool on_motion_type_changed(obs_properties_t *props, obs_property_t *p,
                                   obs_data_t *settings)
{
	(void)p;
	const char *type = obs_data_get_string(settings, "motion_type");
	bool show = type && strcmp(type, "None") != 0;
	obs_property_set_visible(obs_properties_get(props, "motion_speed"),    show);
	obs_property_set_visible(obs_properties_get(props, "motion_strength"), show);
	return true;
}

static bool on_idle_motion_type_changed(obs_properties_t *props, obs_property_t *p,
                                        obs_data_t *settings)
{
	(void)p;
	const char *type = obs_data_get_string(settings, "idle_motion_type");
	bool show = type && strcmp(type, "None") != 0;
	obs_property_set_visible(obs_properties_get(props, "idle_motion_speed"),    show);
	obs_property_set_visible(obs_properties_get(props, "idle_motion_strength"), show);
	return true;
}

static bool on_use_reference_height_changed(obs_properties_t *props, obs_property_t *p,
                                            obs_data_t *settings)
{
	(void)p;
	bool use_ref = obs_data_get_bool(settings, "use_reference_height");
	obs_property_set_visible(obs_properties_get(props, "reference_height"), use_ref);
	return true;
}

static bool on_action_auto_duration_changed(obs_properties_t *props, obs_property_t *p,
                                            obs_data_t *settings)
{
	(void)p;
	bool auto_dur = obs_data_get_bool(settings, "action_auto_duration");
	obs_property_t *pdur = obs_properties_get(props, "action_duration");
	if (pdur) obs_property_set_visible(pdur, !auto_dur);
	return true;
}

static void update_action_slots_visibility(obs_properties_t *props, obs_data_t *settings)
{
	int count = (int)obs_data_get_int(settings, "action_slot_count");
	if (count < 1) count = 1;
	if (count > FLOOD_ACTION_SLOT_COUNT) count = FLOOD_ACTION_SLOT_COUNT;

	for (int i = 1; i <= FLOOD_ACTION_SLOT_COUNT; i++) {
		char mode_key[32], path_key[32], clear_key[32], list_key[32];
		if (i == 1) {
			snprintf(mode_key, sizeof(mode_key), "action_mode");
			snprintf(path_key, sizeof(path_key), "path_action");
			snprintf(clear_key, sizeof(clear_key), "clear_action");
			snprintf(list_key, sizeof(list_key), "seq_list_action");
		} else {
			snprintf(mode_key, sizeof(mode_key), "action_mode_%d", i);
			snprintf(path_key, sizeof(path_key), "path_action_%d", i);
			snprintf(clear_key, sizeof(clear_key), "clear_action_%d", i);
			snprintf(list_key, sizeof(list_key), "seq_list_action_%d", i);
		}

		bool slot_enabled = (i <= count);
		const char *mode = obs_data_get_string(settings, mode_key);
		bool is_seq = (mode && strcmp(mode, "sequence") == 0);

		obs_property_t *pm = obs_properties_get(props, mode_key);
		obs_property_t *pp = obs_properties_get(props, path_key);
		obs_property_t *pc = obs_properties_get(props, clear_key);
		obs_property_t *pl = obs_properties_get(props, list_key);

		if (pm) obs_property_set_visible(pm, slot_enabled);
		if (pp) obs_property_set_visible(pp, slot_enabled && !is_seq);
		if (pc) obs_property_set_visible(pc, slot_enabled && !is_seq);
		if (pl) obs_property_set_visible(pl, slot_enabled && is_seq);
	}
}

static bool on_action_slot_ui_changed(obs_properties_t *props, obs_property_t *p,
                                      obs_data_t *settings)
{
	(void)p;
	update_action_slots_visibility(props, settings);
	return true;
}

static bool on_custom_path_changed(obs_properties_t *props, obs_property_t *p, obs_data_t *settings)
{
	(void)p;
	fill_all_lists(props, settings);
	return true;
}

static bool clear_custom_folder(obs_properties_t *props, obs_property_t *p, void *data)
{
	(void)p;
	struct flood_tuber_data *tuber = (struct flood_tuber_data *)data;
	if (!tuber || !tuber->source) return false;

	obs_data_t *settings = obs_source_get_settings(tuber->source);
	if (!settings) return false;

	obs_data_set_string(settings, "custom_avatars_path", "");
	obs_source_update(tuber->source, settings);

	on_custom_path_changed(props, NULL, settings);

	obs_data_release(settings);
	return true;
}
obs_properties_t *flood_tuber_properties(void *data)
{
	struct flood_tuber_data *tuber = (struct flood_tuber_data *)data;
	obs_properties_t *props = obs_properties_create();

	// ── 1. Avatar Library ──────────────────────────────────────────────────
	obs_properties_t *lib = obs_properties_create();
	obs_properties_add_group(props, "library_group",
		obs_module_text("library_group"), OBS_GROUP_NORMAL, lib);

	obs_properties_add_list(lib, "avatar_list",
		obs_module_text("avatar_list"), OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
	obs_properties_add_button2(lib, "refresh_avatars_btn",
		obs_module_text("refresh_avatars_btn"), refresh_avatar_lists, data);
	obs_properties_add_button2(lib, "load_avatar_btn",
		obs_module_text("load_avatar_btn"), load_avatar, data);
	obs_properties_add_button2(lib, "save_settings_btn",
		obs_module_text("save_settings_btn"), save_settings_to_avatar, data);

	obs_properties_add_text(lib, "hint_custom_folder", NULL, OBS_TEXT_INFO);
	obs_property_t *folder_prop = obs_properties_add_path(lib, "custom_avatars_path",
		obs_module_text("custom_avatars_path"), OBS_PATH_DIRECTORY, NULL, NULL);
	obs_property_set_modified_callback(folder_prop, on_custom_path_changed);
	obs_properties_add_button2(lib, "clear_custom_folder_btn",
		obs_module_text("clear_custom_folder"), clear_custom_folder, data);

	obs_properties_add_text(lib, "new_avatar_name",
		obs_module_text("new_avatar_name"), OBS_TEXT_DEFAULT);
	obs_properties_add_button2(lib, "save_as_new_btn",
		obs_module_text("save_as_new_btn"), save_as_new_avatar, data);
	obs_properties_add_button2(lib, "open_folder_btn",
		obs_module_text("open_folder_btn"), open_library_folder, data);

	// ── 2. Avatar Slots (1..10) ────────────────────────────────────────────
	obs_properties_t *slots = obs_properties_create();
	obs_properties_add_group(props, "slots_group",
		obs_module_text("slots_group"), OBS_GROUP_NORMAL, slots);

	for (int i = 1; i <= FLOOD_SLOT_COUNT; i++) {
		char key[16], label[64];
		snprintf(key, sizeof(key), "slot_%d", i);
		snprintf(label, sizeof(label), "%s %d", obs_module_text("hotkey_slot"), i);
		obs_properties_add_list(slots, key, label,
			OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
	}

	obs_data_t *cur = (tuber && tuber->source) ? obs_source_get_settings(tuber->source) : NULL;
	fill_all_lists(props, cur);
	if (cur) obs_data_release(cur);

	// ── 3. Avatar Images ───────────────────────────────────────────────────
	obs_properties_t *img = obs_properties_create();
	obs_properties_add_group(props, "images_group",
		obs_module_text("images_group"), OBS_GROUP_NORMAL, img);

	const char *clear_txt = obs_module_text("clear_image");
	obs_properties_add_text(img, "hint_images", NULL, OBS_TEXT_INFO);

	add_file_prop(img, "path_idle",   obs_module_text("path_idle"),   obs_module_text("path_idle_tooltip"));
	obs_properties_add_button2(img, "clear_idle",   clear_txt, clear_idle, data);
	add_file_prop(img, "path_blink",  obs_module_text("path_blink"),  obs_module_text("path_blink_tooltip"));
	obs_properties_add_button2(img, "clear_blink",  clear_txt, clear_blink, data);

	typedef bool (*clear_cb_t)(obs_properties_t *, obs_property_t *, void *);
	clear_cb_t action_clear_cbs[FLOOD_ACTION_SLOT_COUNT] = {
		clear_action,
		clear_action_2,
		clear_action_3,
		clear_action_4,
		clear_action_5,
		clear_action_6,
		clear_action_7,
		clear_action_8,
		clear_action_9,
		clear_action_10
	};

	for (int i = 1; i <= FLOOD_ACTION_SLOT_COUNT; i++) {
		char mode_key[32], path_key[32], clear_key[32], list_key[32];
		char mode_label[96], file_label[96], list_label[96];

		if (i == 1) {
			snprintf(mode_key, sizeof(mode_key), "action_mode");
			snprintf(path_key, sizeof(path_key), "path_action");
			snprintf(clear_key, sizeof(clear_key), "clear_action");
			snprintf(list_key, sizeof(list_key), "seq_list_action");
			snprintf(mode_label, sizeof(mode_label), "%s", obs_module_text("action_mode"));
			snprintf(file_label, sizeof(file_label), "%s", obs_module_text("path_action"));
			snprintf(list_label, sizeof(list_label), "%s", obs_module_text("seq_list_action"));
		} else {
			snprintf(mode_key, sizeof(mode_key), "action_mode_%d", i);
			snprintf(path_key, sizeof(path_key), "path_action_%d", i);
			snprintf(clear_key, sizeof(clear_key), "clear_action_%d", i);
			snprintf(list_key, sizeof(list_key), "seq_list_action_%d", i);
			snprintf(mode_label, sizeof(mode_label), "%s #%d", obs_module_text("action_mode"), i);
			snprintf(file_label, sizeof(file_label), "%s #%d", obs_module_text("path_action"), i);
			snprintf(list_label, sizeof(list_label), "%s #%d", obs_module_text("seq_list_action"), i);
		}

		obs_property_t *pm = obs_properties_add_list(img, mode_key, mode_label,
			OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
		obs_property_list_add_string(pm, obs_module_text("action_mode_file"), "file");
		obs_property_list_add_string(pm, obs_module_text("action_mode_sequence"), "sequence");
		obs_property_set_modified_callback(pm, on_action_slot_ui_changed);

		add_file_prop(img, path_key, file_label, obs_module_text("path_action_tooltip"));
		obs_properties_add_button2(img, clear_key, clear_txt, action_clear_cbs[i - 1], data);

		obs_property_t *pl = obs_properties_add_editable_list(img, list_key, list_label,
			OBS_EDITABLE_LIST_TYPE_FILES,
			"Image Files (*.bmp *.jpg *.jpeg *.tga *.png *.gif *.webp);;All Files (*.*)", NULL);
		obs_property_set_long_description(pl, obs_module_text("seq_list_action_tooltip"));
	}

	add_file_prop(img, "path_talk_1",       obs_module_text("path_talk_1"),       obs_module_text("path_talk_1_tooltip"));
	obs_properties_add_button2(img, "clear_talk_1",       clear_txt, clear_talk_1, data);
	add_file_prop(img, "path_talk_1_blink", obs_module_text("path_talk_1_blink"), obs_module_text("path_talk_1_blink_tooltip"));
	obs_properties_add_button2(img, "clear_talk_1_blink", clear_txt, clear_talk_1_blink, data);

	add_file_prop(img, "path_talk_2",       obs_module_text("path_talk_2"),       obs_module_text("path_talk_2_tooltip"));
	obs_properties_add_button2(img, "clear_talk_2",       clear_txt, clear_talk_2, data);
	add_file_prop(img, "path_talk_2_blink", obs_module_text("path_talk_2_blink"), obs_module_text("path_talk_2_blink_tooltip"));
	obs_properties_add_button2(img, "clear_talk_2_blink", clear_txt, clear_talk_2_blink, data);

	add_file_prop(img, "path_talk_3",       obs_module_text("path_talk_3"),       obs_module_text("path_talk_3_tooltip"));
	obs_properties_add_button2(img, "clear_talk_3",       clear_txt, clear_talk_3, data);
	add_file_prop(img, "path_talk_3_blink", obs_module_text("path_talk_3_blink"), obs_module_text("path_talk_3_blink_tooltip"));
	obs_properties_add_button2(img, "clear_talk_3_blink", clear_txt, clear_talk_3_blink, data);
	// ── 4. Audio & Trigger ─────────────────────────────────────────────────
	obs_properties_t *audio = obs_properties_create();
	obs_properties_add_group(props, "audio_settings",
		obs_module_text("audio_settings"), OBS_GROUP_NORMAL, audio);

	obs_properties_add_text(audio, "hint_audio", NULL, OBS_TEXT_INFO);

	obs_property_t *p_src = obs_properties_add_list(audio, "audio_source",
		obs_module_text("audio_source"), OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
	obs_property_list_add_string(p_src, "", "");
	obs_enum_sources(enum_audio_sources, p_src);

	obs_property_t *p_thresh = obs_properties_add_float_slider(audio,
		"threshold", obs_module_text("threshold"), -60.0f, 0.0f, 0.1f);
	obs_property_set_long_description(p_thresh, obs_module_text("threshold_tooltip"));

	obs_property_t *p_release = obs_properties_add_int_slider(audio,
		"release_delay", obs_module_text("release_delay"), 0, 2000, 10);
	obs_property_set_long_description(p_release, obs_module_text("release_delay_tooltip"));

	obs_property_t *p_spd = obs_properties_add_float_slider(audio,
		"talking_speed", obs_module_text("talking_speed"), 0.01, 1.0, 0.01);
	obs_property_set_long_description(p_spd, obs_module_text("talking_speed_tooltip"));

	obs_properties_add_bool(audio, "keep_audio_on_switch",
		obs_module_text("keep_audio_on_switch"));

	// ── 5. Blink Timings ───────────────────────────────────────────────────
	obs_properties_t *blink = obs_properties_create();
	obs_properties_add_group(props, "blink_settings",
		obs_module_text("blink_settings"), OBS_GROUP_NORMAL, blink);

	obs_properties_add_text(blink, "hint_blink", NULL, OBS_TEXT_INFO);

	obs_property_t *p_bd = obs_properties_add_int(blink,
		"blink_duration", obs_module_text("blink_duration"), 0, 100000, 1);
	obs_property_set_long_description(p_bd, obs_module_text("blink_duration_tooltip"));

	obs_property_t *p_bmin = obs_properties_add_int(blink,
		"blink_interval_min", obs_module_text("blink_interval_min"), 0, 600000, 100);
	obs_property_set_long_description(p_bmin, obs_module_text("blink_interval_min_tooltip"));

	obs_property_t *p_bmax = obs_properties_add_int(blink,
		"blink_interval_max", obs_module_text("blink_interval_max"), 0, 600000, 100);
	obs_property_set_long_description(p_bmax, obs_module_text("blink_interval_max_tooltip"));

	// ── 6. Idle Action Timings ─────────────────────────────────────────────
	obs_properties_t *action = obs_properties_create();
	obs_properties_add_group(props, "action_settings",
		obs_module_text("action_settings"), OBS_GROUP_NORMAL, action);

	obs_properties_add_text(action, "hint_action", NULL, OBS_TEXT_INFO);

	obs_property_t *p_aslots = obs_properties_add_int(action,
		"action_slot_count", obs_module_text("action_slot_count"), 1, FLOOD_ACTION_SLOT_COUNT, 1);
	obs_property_set_long_description(p_aslots, obs_module_text("action_slot_count_tooltip"));
	obs_property_set_modified_callback(p_aslots, on_action_slot_ui_changed);

	obs_property_t *p_aauto = obs_properties_add_bool(action,
		"action_auto_duration", obs_module_text("action_auto_duration"));
	obs_property_set_long_description(p_aauto, obs_module_text("action_auto_duration_tooltip"));
	obs_property_set_modified_callback(p_aauto, on_action_auto_duration_changed);

	obs_property_t *p_adur = obs_properties_add_int(action,
		"action_duration", obs_module_text("action_duration"), 0, 600000, 100);
	obs_property_set_long_description(p_adur, obs_module_text("action_duration_tooltip"));

	obs_property_t *p_aseq = obs_properties_add_int(action,
		"action_seq_frame_ms", obs_module_text("action_seq_frame_ms"), 10, 10000, 10);
	obs_property_set_long_description(p_aseq, obs_module_text("action_seq_frame_ms_tooltip"));

	obs_property_t *p_amin = obs_properties_add_int(action,
		"action_interval_min", obs_module_text("action_interval_min"), 0, 3600000, 1000);
	obs_property_set_long_description(p_amin, obs_module_text("action_interval_min_tooltip"));

	obs_property_t *p_amax = obs_properties_add_int(action,
		"action_interval_max", obs_module_text("action_interval_max"), 0, 3600000, 1000);
	obs_property_set_long_description(p_amax, obs_module_text("action_interval_max_tooltip"));

	// ── 7. Talking Motion ─────────────────────────────────────────────────
	obs_properties_t *motion = obs_properties_create();
	obs_properties_add_group(props, "motion_settings",
		obs_module_text("motion_settings"), OBS_GROUP_NORMAL, motion);

	obs_properties_add_text(motion, "hint_motion", NULL, OBS_TEXT_INFO);

	obs_property_t *p_mtype = obs_properties_add_list(motion, "motion_type",
		obs_module_text("motion_type"), OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
	obs_property_list_add_string(p_mtype, obs_module_text("effect_none"),        "None");
	obs_property_list_add_string(p_mtype, obs_module_text("effect_bounce"),      "Bounce");
	obs_property_list_add_string(p_mtype, obs_module_text("effect_shake"),       "Shake");
	obs_property_list_add_string(p_mtype, obs_module_text("effect_oscillating"), "Oscillating");
	obs_property_set_long_description(p_mtype, obs_module_text("motion_type_tooltip"));
	obs_property_set_modified_callback(p_mtype, on_motion_type_changed);

	obs_property_t *p_mspeed = obs_properties_add_int_slider(motion,
		"motion_speed", obs_module_text("motion_speed"), 0, 500, 10);
	obs_property_set_long_description(p_mspeed, obs_module_text("motion_speed_tooltip"));

	obs_property_t *p_mstrength = obs_properties_add_int_slider(motion,
		"motion_strength", obs_module_text("motion_strength"), 0, 200, 1);
	obs_property_set_long_description(p_mstrength, obs_module_text("motion_strength_tooltip"));

	obs_properties_add_bool(motion, "mirror", obs_module_text("mirror_label"));

	obs_property_t *p_use_ref = obs_properties_add_bool(motion, "use_reference_height",
		obs_module_text("use_reference_height"));
	obs_property_set_long_description(p_use_ref, obs_module_text("use_reference_height_tooltip"));
	obs_property_set_modified_callback(p_use_ref, on_use_reference_height_changed);

	obs_property_t *p_ref = obs_properties_add_int(motion, "reference_height",
		obs_module_text("reference_height"), 64, 4096, 1);
	obs_property_set_long_description(p_ref, obs_module_text("reference_height_tooltip"));

	// ── 8. Idle Motion (Movimiento al no hablar) ──────────────────────────
	obs_properties_t *idle_motion = obs_properties_create();
	obs_properties_add_group(props, "idle_motion_settings",
		obs_module_text("idle_motion_settings"), OBS_GROUP_NORMAL, idle_motion);

	obs_properties_add_text(idle_motion, "hint_idle_motion", NULL, OBS_TEXT_INFO);

	obs_property_t *p_imtype = obs_properties_add_list(idle_motion, "idle_motion_type",
		obs_module_text("idle_motion_type"), OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
	obs_property_list_add_string(p_imtype, obs_module_text("effect_none"),        "None");
	obs_property_list_add_string(p_imtype, obs_module_text("effect_bounce"),      "Bounce");
	obs_property_list_add_string(p_imtype, obs_module_text("effect_shake"),       "Shake");
	obs_property_list_add_string(p_imtype, obs_module_text("effect_oscillating"), "Oscillating");
	obs_property_set_long_description(p_imtype, obs_module_text("idle_motion_type_tooltip"));
	obs_property_set_modified_callback(p_imtype, on_idle_motion_type_changed);

	obs_property_t *p_imspeed = obs_properties_add_int_slider(idle_motion,
		"idle_motion_speed", obs_module_text("idle_motion_speed"), 0, 500, 10);
	obs_property_set_long_description(p_imspeed, obs_module_text("idle_motion_speed_tooltip"));

	obs_property_t *p_imstrength = obs_properties_add_int_slider(idle_motion,
		"idle_motion_strength", obs_module_text("idle_motion_strength"), 0, 200, 1);
	obs_property_set_long_description(p_imstrength, obs_module_text("idle_motion_strength_tooltip"));

	if (tuber && tuber->source) {
		obs_data_t *settings = obs_source_get_settings(tuber->source);
		if (settings) {
			on_motion_type_changed(props, p_mtype, settings);
			on_idle_motion_type_changed(props, p_imtype, settings);
			on_use_reference_height_changed(props, p_use_ref, settings);
			on_action_auto_duration_changed(props, p_aauto, settings);
			update_action_slots_visibility(props, settings);
			obs_data_release(settings);
		}
	}

	// ── 9. About ──────────────────────────────────────────────────────────
	obs_properties_t *about = obs_properties_create();
	obs_properties_add_group(props, "about_group",
		obs_module_text("about_group"), OBS_GROUP_NORMAL, about);

	obs_properties_add_text(about, "about_version", NULL, OBS_TEXT_INFO);
	obs_properties_add_text(about, "about_author",  NULL, OBS_TEXT_INFO);
	obs_properties_add_text(about, "about_license", NULL, OBS_TEXT_INFO);
	obs_properties_add_button2(about, "about_github_btn",
		obs_module_text("about_github_btn"), open_github_page, data);
	obs_properties_add_button2(about, "about_original_btn",
		obs_module_text("about_original_btn"), open_original_page, data);
	obs_properties_add_button2(about, "about_donate_btn",
		obs_module_text("about_donate_btn"), open_donate_page, data);

	return props;
}