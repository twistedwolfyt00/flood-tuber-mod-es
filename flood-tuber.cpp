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

#include "flood-tuber.h"
#include "flood-tuber-props.h"
#include <util/dstr.h>
#include <util/platform.h>
#include <math.h>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <algorithm>
#include <string>
#include <vector>

#ifdef _WIN32
#define STRCMPI _strcmpi
#else
#include <strings.h>
#define STRCMPI strcasecmp
#endif

static bool check_file_signature(const char *path) {
	if (!path || !*path) return false;

	FILE *f = os_fopen(path, "rb");
	if (!f) return false;

	unsigned char sig[12] = {0};
	size_t len = fread(sig, 1, 12, f);
	fclose(f);

	if (len < 4) return false;

	if (len >= 6 && sig[0] == 'G' && sig[1] == 'I' && sig[2] == 'F' &&
		sig[3] == '8' && (sig[4] == '7' || sig[4] == '9') && sig[5] == 'a') {
		return true;
	}

	if (len >= 8 && sig[0] == 0x89 && sig[1] == 0x50 && sig[2] == 0x4E && sig[3] == 0x47 &&
		sig[4] == 0x0D && sig[5] == 0x0A && sig[6] == 0x1A && sig[7] == 0x0A) {
		return true;
	}

	if (len >= 12 && sig[0] == 'R' && sig[1] == 'I' && sig[2] == 'F' && sig[3] == 'F' &&
		sig[8] == 'W' && sig[9] == 'E' && sig[10] == 'B' && sig[11] == 'P') {
		return true;
	}

	if (len >= 3 && sig[0] == 0xFF && sig[1] == 0xD8 && sig[2] == 0xFF) {
		return true;
	}

	const char *ext = strrchr(path, '.');
	if (ext && STRCMPI(ext, ".gif") == 0) {
		return false;
	}

	return true;
}
// Calculates total duration of a GIF file by summing Graphic Control Extension delays
static float get_gif_duration_sec(const char *path)
{
	FILE *f = os_fopen(path, "rb");
	if (!f) return 0.0f;

	fseek(f, 0, SEEK_END);
	long size = ftell(f);
	if (size <= 13 || size > 50 * 1024 * 1024) {
		fclose(f);
		return 0.0f;
	}
	fseek(f, 0, SEEK_SET);

	std::vector<unsigned char> buf((size_t)size);
	if (fread(buf.data(), 1, (size_t)size, f) != (size_t)size) {
		fclose(f);
		return 0.0f;
	}
	fclose(f);

	if (buf[0] != 'G' || buf[1] != 'I' || buf[2] != 'F') return 0.0f;

	size_t pos = 6;
	unsigned char packed = buf[pos + 4];
	pos += 7;
	if (packed & 0x80) {
		size_t gct_size = 3 * (1ULL << ((packed & 0x07) + 1));
		pos += gct_size;
	}

	uint64_t total_cs = 0; // centiseconds (1/100 s)
	int frame_count = 0;

	while (pos < buf.size()) {
		unsigned char block = buf[pos++];
		if (block == 0x3B) { // Trailer
			break;
		} else if (block == 0x21) { // Extension
			if (pos >= buf.size()) break;
			unsigned char label = buf[pos++];
			if (label == 0xF9 && pos + 5 <= buf.size()) { // Graphic Control Extension
				unsigned char block_size = buf[pos];
				if (block_size == 4) {
					uint16_t delay = (uint16_t)buf[pos + 2] | ((uint16_t)buf[pos + 3] << 8);
					if (delay == 0) delay = 10; // Browser/OBS default 100ms for 0-delay frames
					total_cs += delay;
				}
			}
			// Skip sub-blocks
			while (pos < buf.size()) {
				unsigned char sub_len = buf[pos++];
				if (sub_len == 0) break;
				pos += sub_len;
			}
		} else if (block == 0x2C) { // Image Descriptor
			if (pos + 9 > buf.size()) break;
			unsigned char lpacked = buf[pos + 8];
			pos += 9;
			if (lpacked & 0x80) {
				size_t lct_size = 3 * (1ULL << ((lpacked & 0x07) + 1));
				pos += lct_size;
			}
			if (pos >= buf.size()) break;
			pos++; // LZW min code size
			while (pos < buf.size()) {
				unsigned char sub_len = buf[pos++];
				if (sub_len == 0) break;
				pos += sub_len;
			}
			frame_count++;
		} else {
			break;
		}
	}

	if (frame_count <= 1) return 0.0f;
	return (float)total_cs / 100.0f;
}
static void update_image(FloodImage *image, const char *path)
{
	obs_enter_graphics();
	image->Free();

	if (path && *path) {
		image->source_path = path;
		if (!check_file_signature(path)) {
			blog(LOG_WARNING, "Invalid file signature (corrupt or fake file?): %s", path);
		} else {
			const char *ext = strrchr(path, '.');
			bool is_webp = (ext && (STRCMPI(ext, ".webp") == 0));

			if (is_webp) {
				image->type = FloodImage::CUSTOM_WEBP;
				image->webp_decoder = new WebPDecoder();
				if (!image->webp_decoder->Load(path)) {
					blog(LOG_WARNING, "Failed to load WebP: %s", path);
					image->Free();
				} else {
					uint64_t dur_ms = image->webp_decoder->GetTotalDuration();
					image->total_duration_sec = (dur_ms > 0) ? ((float)dur_ms / 1000.0f) : 0.0f;
					blog(LOG_INFO, "Loaded WebP: %s (duration: %.2fs)", path, image->total_duration_sec);
				}
			} else if (ext && (STRCMPI(ext, ".apng") == 0 || STRCMPI(ext, ".png") == 0)) {
				APNGDecoder *temp_decoder = new APNGDecoder();
				if (temp_decoder->Load(path) && temp_decoder->IsAnimated()) {
					image->type = FloodImage::CUSTOM_APNG;
					image->apng_decoder = temp_decoder;
					uint64_t dur_ms = temp_decoder->GetTotalDuration();
					image->total_duration_sec = (dur_ms > 0) ? ((float)dur_ms / 1000.0f) : 0.0f;
					blog(LOG_INFO, "Loaded Animated PNG: %s (duration: %.2fs)", path, image->total_duration_sec);
				} else {
					delete temp_decoder;
					image->type = FloodImage::OBS_STANDARD;
					flood_image_file_init(&image->obs_image, path);
					flood_image_file_init_texture(&image->obs_image);
					image->total_duration_sec = 0.0f;
				}
			} else {
				image->type = FloodImage::OBS_STANDARD;
				flood_image_file_init(&image->obs_image, path);
				flood_image_file_init_texture(&image->obs_image);
				image->total_duration_sec = get_gif_duration_sec(path);
				if (image->total_duration_sec > 0.0f) {
					blog(LOG_INFO, "Loaded GIF: %s (duration: %.2fs)", path, image->total_duration_sec);
				}
			}
		}
	}
	image->anim_time_ns = 0;
	image->seq_index = 0;
	image->seq_timer = 0.0f;
	obs_leave_graphics();
}

static void collect_files_from_folder(const char *dir, std::vector<std::string> &out)
{
	os_dir_t *d = os_opendir(dir);
	if (!d) return;

	std::vector<std::string> files;
	struct os_dirent *ent;
	while ((ent = os_readdir(d)) != NULL) {
		if (ent->directory || ent->d_name[0] == '.') continue;
		const char *ext = strrchr(ent->d_name, '.');
		if (!ext) continue;
		if (STRCMPI(ext, ".png") == 0 || STRCMPI(ext, ".jpg") == 0 ||
			STRCMPI(ext, ".jpeg") == 0 || STRCMPI(ext, ".bmp") == 0 ||
			STRCMPI(ext, ".tga") == 0 || STRCMPI(ext, ".webp") == 0 ||
			STRCMPI(ext, ".gif") == 0) {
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
// Loads a list of images from an OBS editable list array into an IMAGE_SEQUENCE FloodImage
static void update_image_sequence_from_list(FloodImage *image, obs_data_t *settings, const char *list_key)
{
	obs_enter_graphics();
	image->Free();

	obs_data_array_t *arr = obs_data_get_array(settings, list_key);
	if (arr) {
		std::vector<std::string> file_paths;
		size_t count = obs_data_array_count(arr);
		for (size_t i = 0; i < count; i++) {
			obs_data_t *item = obs_data_array_item(arr, i);
			if (!item) continue;
			const char *val = obs_data_get_string(item, "value");
			bool hidden = obs_data_get_bool(item, "hidden");
			if (!hidden && val && *val) {
				if (os_file_exists(val)) {
					os_dir_t *test_dir = os_opendir(val);
					if (test_dir) {
						os_closedir(test_dir);
						collect_files_from_folder(val, file_paths);
					} else {
						file_paths.emplace_back(val);
					}
				}
			}
			obs_data_release(item);
		}
		obs_data_array_release(arr);

		if (!file_paths.empty()) {
			image->type = FloodImage::IMAGE_SEQUENCE;
			for (const auto &f : file_paths) {
				if (!check_file_signature(f.c_str())) continue;
				flood_image_file_t frame_img;
				flood_image_file_init(&frame_img, f.c_str());
				flood_image_file_init_texture(&frame_img);
				if (frame_img.texture) {
					image->seq_images.push_back(frame_img);
				} else {
					flood_image_file_free(&frame_img);
				}
			}
			if (image->seq_images.empty()) {
				image->type = FloodImage::OBS_STANDARD;
			} else {
				blog(LOG_INFO, "Loaded Sequence List (%zu frames) from '%s'", image->seq_images.size(), list_key);
			}
		}
	}

	image->anim_time_ns = 0;
	image->seq_index = 0;
	image->seq_timer = 0.0f;
	obs_leave_graphics();
}

static void update_image_setting(FloodImage *image, obs_data_t *settings, const char *setting_key)
{
	const char *path = obs_data_get_string(settings, setting_key);
	if (path && *path && !os_file_exists(path)) {
		struct dstr norm = {0};
		dstr_copy(&norm, path);
		dstr_replace(&norm, "\\", "/");

		const char *marker = "/avatars/";
		const char *found = NULL;
		const char *search = norm.array;
		while ((search = strstr(search, marker)) != NULL) {
			found = search;
			search += strlen(marker);
		}

		if (found) {
			const char *rel_path = found + 1;
			char *new_path = obs_module_file(rel_path);
			if (new_path && os_file_exists(new_path)) {
				BLOG(LOG_INFO, "Migrated legacy avatar path '%s' -> '%s'", path, new_path);
				obs_data_set_string(settings, setting_key, new_path);
				update_image(image, new_path);
				bfree(new_path);
				dstr_free(&norm);
				return;
			}
			if (new_path)
				bfree(new_path);
		}
		dstr_free(&norm);
	}
	update_image(image, path);
}
// Rewinds an animation (GIF, WebP, APNG, or Sequence) cleanly back to frame 0
static void flood_image_rewind(FloodImage *img)
{
	img->anim_time_ns = 0;
	img->seq_index = 0;
	img->seq_timer = 0.0f;

	if (img->type == FloodImage::OBS_STANDARD && img->total_duration_sec > 0.0f && !img->source_path.empty()) {
		obs_enter_graphics();
		flood_image_file_free(&img->obs_image);
		flood_image_file_init(&img->obs_image, img->source_path.c_str());
		flood_image_file_init_texture(&img->obs_image);
		obs_leave_graphics();
	}
}

static void flood_image_tick(FloodImage *img, uint64_t elapsed_ns, float seconds, float seq_frame_time) {
	if (img->type == FloodImage::CUSTOM_WEBP) {
		if (img->webp_decoder) {
			img->anim_time_ns += elapsed_ns;
		}
	} else if (img->type == FloodImage::CUSTOM_APNG) {
		if (img->apng_decoder) {
			img->anim_time_ns += elapsed_ns;
		}
	} else if (img->type == FloodImage::IMAGE_SEQUENCE) {
		if (img->seq_images.size() > 1) {
			float interval = (seq_frame_time >= 0.01f) ? seq_frame_time : 0.10f;
			img->seq_timer += seconds;
			if (img->seq_timer >= interval) {
				img->seq_index = (img->seq_index + 1) % img->seq_images.size();
				img->seq_timer = fmodf(img->seq_timer, interval);
			}
		}
	} else {
		flood_image_file_tick(&img->obs_image, elapsed_ns);
		flood_image_file_update_texture(&img->obs_image);
	}
}

static gs_texture_t* flood_image_get_texture(FloodImage *img) {
	if (img->type == FloodImage::CUSTOM_WEBP && img->webp_decoder) {
		return img->webp_decoder->GetTextureForTime(img->anim_time_ns / 1000000ULL);
	}
	if (img->type == FloodImage::CUSTOM_APNG && img->apng_decoder) {
		return img->apng_decoder->GetTextureForTime(img->anim_time_ns / 1000000ULL);
	}
	if (img->type == FloodImage::IMAGE_SEQUENCE && !img->seq_images.empty()) {
		return img->seq_images[img->seq_index % img->seq_images.size()].texture;
	}
	return img->obs_image.texture;
}

static uint32_t flood_image_get_width(FloodImage *img) {
	if (img->type == FloodImage::CUSTOM_WEBP && img->webp_decoder) {
		return img->webp_decoder->GetWidth();
	}
	if (img->type == FloodImage::CUSTOM_APNG && img->apng_decoder) {
		return img->apng_decoder->GetWidth();
	}
	if (img->type == FloodImage::IMAGE_SEQUENCE && !img->seq_images.empty()) {
		return img->seq_images[img->seq_index % img->seq_images.size()].cx;
	}
	return img->obs_image.cx;
}

static uint32_t flood_image_get_height(FloodImage *img) {
	if (img->type == FloodImage::CUSTOM_WEBP && img->webp_decoder) {
		return img->webp_decoder->GetHeight();
	}
	if (img->type == FloodImage::CUSTOM_APNG && img->apng_decoder) {
		return img->apng_decoder->GetHeight();
	}
	if (img->type == FloodImage::IMAGE_SEQUENCE && !img->seq_images.empty()) {
		return img->seq_images[img->seq_index % img->seq_images.size()].cy;
	}
	return img->obs_image.cy;
}
static void audio_callback(void *data_ptr, obs_source_t *source, const struct audio_data *audio_data, bool muted)
{
	struct flood_tuber_data *data = (struct flood_tuber_data *)data_ptr;
	UNUSED_PARAMETER(source);
	if (muted) {
		data->current_db = -100.0f;
		return;
	}

	float max_sample = 0.0f;
	for (size_t c = 0; c < MAX_AV_PLANES; c++) {
		if (!audio_data->data[c])
			break;
		const float *samples = (const float *)audio_data->data[c];
		for (size_t i = 0; i < audio_data->frames; i++) {
			float sample = fabsf(samples[i]);
			if (sample > max_sample)
				max_sample = sample;
		}
	}
	if (max_sample > 0.0f)
		data->current_db = 20.0f * log10f(max_sample);
	else
		data->current_db = -100.0f;
}

static void copy_audio_keys(obs_data_t *from, obs_data_t *to)
{
	obs_data_set_string(to, "audio_source",  obs_data_get_string(from, "audio_source"));
	obs_data_set_double(to, "threshold",     obs_data_get_double(from, "threshold"));
	obs_data_set_int(to,    "release_delay", obs_data_get_int(from, "release_delay"));
	obs_data_set_double(to, "talking_speed", obs_data_get_double(from, "talking_speed"));
}

bool switch_to_avatar(struct flood_tuber_data *tuber, const char *name)
{
	obs_data_t *settings = obs_source_get_settings(tuber->source);
	obs_data_t *audio = obs_data_create();
	copy_audio_keys(settings, audio);

	if (!apply_avatar_to_settings(settings, name, false)) {
		BLOG(LOG_WARNING, "Avatar not found, switch cancelled: %s", name);
		obs_data_release(audio);
		obs_data_release(settings);
		return false;
	}

	if (obs_data_get_bool(settings, "keep_audio_on_switch"))
		copy_audio_keys(audio, settings);

	obs_data_set_string(settings, "avatar_list", name);
	obs_source_update(tuber->source, settings);
	obs_data_release(audio);
	obs_data_release(settings);
	return true;
}

static void switch_by_offset(struct flood_tuber_data *tuber, int offset)
{
	obs_data_t *settings = obs_source_get_settings(tuber->source);
	std::vector<std::string> names;
	flood_tuber_list_avatars(settings, names);
	std::string current = obs_data_get_string(settings, "avatar_list");
	obs_data_release(settings);

	if (names.empty()) return;

	int n = (int)names.size();
	int idx = 0;
	for (int i = 0; i < n; i++) {
		if (names[i] == current) { idx = i; break; }
	}
	switch_to_avatar(tuber, names[((idx + offset) % n + n) % n].c_str());
}

static void switch_to_slot(struct flood_tuber_data *tuber, int index)
{
	char key[16];
	snprintf(key, sizeof(key), "slot_%d", index);

	obs_data_t *settings = obs_source_get_settings(tuber->source);
	std::string name = obs_data_get_string(settings, key);
	obs_data_release(settings);

	if (!name.empty())
		switch_to_avatar(tuber, name.c_str());
}
static void on_hotkey_next(void *data, obs_hotkey_id, obs_hotkey_t *, bool pressed)
{
	if (pressed) switch_by_offset((struct flood_tuber_data *)data, +1);
}

static void on_hotkey_prev(void *data, obs_hotkey_id, obs_hotkey_t *, bool pressed)
{
	if (pressed) switch_by_offset((struct flood_tuber_data *)data, -1);
}

static void on_hotkey_slot(void *data, obs_hotkey_id, obs_hotkey_t *, bool pressed)
{
	struct flood_slot_hotkey *hk = (struct flood_slot_hotkey *)data;
	if (pressed) switch_to_slot(hk->tuber, hk->index);
}

static TalkingEffect parse_motion_effect(const char *motion_type)
{
	if (!motion_type)
		return TalkingEffect::NONE;
	if (strcmp(motion_type, "Bounce") == 0)
		return TalkingEffect::BOUNCE;
	if (strcmp(motion_type, "Shake") == 0)
		return TalkingEffect::SHAKE;
	if (strcmp(motion_type, "Oscillating") == 0)
		return TalkingEffect::OSCILLATING;
	return TalkingEffect::NONE;
}

static float compute_random_interval(float min_sec, float max_sec)
{
	if (max_sec <= min_sec) return min_sec;
	float t = (float)rand() / (float)RAND_MAX;
	return min_sec + t * (max_sec - min_sec);
}

static int pick_random_action_slot(struct flood_tuber_data *data)
{
	int count = data->action_slot_count;
	if (count < 1) count = 1;
	if (count > FLOOD_ACTION_SLOT_COUNT) count = FLOOD_ACTION_SLOT_COUNT;

	int valid_indices[FLOOD_ACTION_SLOT_COUNT];
	int valid_count = 0;

	for (int i = 0; i < count; i++) {
		if (flood_image_get_texture(&data->image_actions[i]) != nullptr) {
			valid_indices[valid_count++] = i;
		}
	}

	if (valid_count == 0) return -1;
	return valid_indices[rand() % valid_count];
}

static void *flood_tuber_create(obs_data_t *settings, obs_source_t *source)
{
	struct flood_tuber_data *data = new flood_tuber_data();
	data->source = source;
	data->audio_source = nullptr;
	data->audio_source_name[0] = '\0';
	data->capture_check_time = 0;
	data->current_db = -100.0f;
	data->current_state = AvatarState::IDLE;
	data->talking_frame_index = 0;
	data->active_action_index = 0;
	data->action_slot_count = 1;
	data->action_auto_duration = true;
	data->action_seq_frame_time = 0.10f;
	data->active_action_target_dur = 0.0f;
	data->timer_release_hold = 0.0f;
	data->timer_action = 0.0f;
	data->timer_blink = 0.0f;
	data->timer_talk_anim = 0.0f;
	data->is_blinking_now = false;
	data->timer_effect = 0.0f;
	data->was_talking_effect = false;
	data->offset_x = 0.0f;
	data->offset_y = 0.0f;
	data->hotkey_next = obs_hotkey_register_source(source, "flood_tuber.avatar_next",
		obs_module_text("hotkey_avatar_next"), on_hotkey_next, data);
	data->hotkey_prev = obs_hotkey_register_source(source, "flood_tuber.avatar_prev",
		obs_module_text("hotkey_avatar_prev"), on_hotkey_prev, data);

	for (int i = 0; i < FLOOD_SLOT_COUNT; i++) {
		struct flood_slot_hotkey *hk = &data->slot_hotkeys[i];
		hk->tuber = data;
		hk->index = i + 1;

		char name[32], desc[64];
		snprintf(name, sizeof(name), "flood_tuber.slot_%d", hk->index);
		snprintf(desc, sizeof(desc), "%s %d", obs_module_text("hotkey_slot"), hk->index);
		hk->id = obs_hotkey_register_source(source, name, desc, on_hotkey_slot, hk);
	}

	obs_source_update(source, settings);
	return data;
}

static void flood_tuber_remove_audio_capture(struct flood_tuber_data *data)
{
	if (!data->audio_source)
		return;

	obs_source_t *source = obs_weak_source_get_source(data->audio_source);
	if (source) {
		obs_source_remove_audio_capture_callback(source, audio_callback, data);
		obs_source_release(source);
	}
	obs_weak_source_release(data->audio_source);
	data->audio_source = nullptr;
}

static void flood_tuber_try_audio_capture(struct flood_tuber_data *data)
{
	if (data->audio_source) {
		obs_source_t *existing = obs_weak_source_get_source(data->audio_source);
		if (existing) {
			obs_source_release(existing);
			return;
		}
		obs_weak_source_release(data->audio_source);
		data->audio_source = nullptr;
	}

	if (!data->audio_source_name[0])
		return;

	uint64_t now = os_gettime_ns();
	if (now - data->capture_check_time < 3000000000ULL)
		return;
	data->capture_check_time = now;

	obs_source_t *capture = obs_get_source_by_name(data->audio_source_name);
	if (!capture)
		return;

	data->audio_source = obs_source_get_weak_source(capture);
	obs_source_add_audio_capture_callback(capture, audio_callback, data);
	BLOG(LOG_INFO, "Added audio capture to '%s'", obs_source_get_name(capture));
	obs_source_release(capture);
}

static void flood_tuber_destroy(void *d)
{
	struct flood_tuber_data *data = (struct flood_tuber_data *)d;

	flood_tuber_remove_audio_capture(data);
	obs_enter_graphics();
	data->image_idle.Free();
	data->image_blink.Free();
	for (int i = 0; i < FLOOD_ACTION_SLOT_COUNT; i++) {
		data->image_actions[i].Free();
	}
	data->image_talking_1.Free();
	data->image_talking_2.Free();
	data->image_talking_3.Free();
	data->image_talking_1_blink.Free();
	data->image_talking_2_blink.Free();
	data->image_talking_3_blink.Free();
	obs_leave_graphics();
	obs_hotkey_unregister(data->hotkey_next);
	obs_hotkey_unregister(data->hotkey_prev);
	for (int i = 0; i < FLOOD_SLOT_COUNT; i++)
		obs_hotkey_unregister(data->slot_hotkeys[i].id);

	delete data;
}
// Update Settings: Called when user changes property values
static void flood_tuber_update(void *data_ptr, obs_data_t *settings)
{
	struct flood_tuber_data *data = (struct flood_tuber_data *)data_ptr;

	update_image_setting(&data->image_idle, settings, "path_idle");
	update_image_setting(&data->image_blink, settings, "path_blink");

	// Load all idle action slots (file mode or sequence list mode)
	for (int i = 0; i < FLOOD_ACTION_SLOT_COUNT; i++) {
		char mode_key[32], path_key[32], list_key[32];
		if (i == 0) {
			snprintf(mode_key, sizeof(mode_key), "action_mode");
			snprintf(path_key, sizeof(path_key), "path_action");
			snprintf(list_key, sizeof(list_key), "seq_list_action");
		} else {
			snprintf(mode_key, sizeof(mode_key), "action_mode_%d", i + 1);
			snprintf(path_key, sizeof(path_key), "path_action_%d", i + 1);
			snprintf(list_key, sizeof(list_key), "seq_list_action_%d", i + 1);
		}

		const char *mode = obs_data_get_string(settings, mode_key);
		if (mode && strcmp(mode, "sequence") == 0) {
			update_image_sequence_from_list(&data->image_actions[i], settings, list_key);
		} else {
			update_image_setting(&data->image_actions[i], settings, path_key);
		}
	}

	update_image_setting(&data->image_talking_1, settings, "path_talk_1");
	update_image_setting(&data->image_talking_2, settings, "path_talk_2");
	update_image_setting(&data->image_talking_3, settings, "path_talk_3");
	update_image_setting(&data->image_talking_1_blink, settings, "path_talk_1_blink");
	update_image_setting(&data->image_talking_2_blink, settings, "path_talk_2_blink");
	update_image_setting(&data->image_talking_3_blink, settings, "path_talk_3_blink");

	data->threshold = (float)obs_data_get_double(settings, "threshold");
	data->release_delay = (float)obs_data_get_int(settings, "release_delay") / 1000.0f;

	int slot_count = (int)obs_data_get_int(settings, "action_slot_count");
	if (slot_count < 1) slot_count = 1;
	if (slot_count > FLOOD_ACTION_SLOT_COUNT) slot_count = FLOOD_ACTION_SLOT_COUNT;
	data->action_slot_count = slot_count;

	data->action_auto_duration = obs_data_get_bool(settings, "action_auto_duration");

	int seq_ms = (int)obs_data_get_int(settings, "action_seq_frame_ms");
	if (seq_ms < 10) seq_ms = 10;
	data->action_seq_frame_time = (float)seq_ms / 1000.0f;

	data->action_duration = (float)obs_data_get_int(settings, "action_duration") / 1000.0f;
	data->action_interval_min = (float)obs_data_get_int(settings, "action_interval_min") / 1000.0f;
	data->action_interval_max = (float)obs_data_get_int(settings, "action_interval_max") / 1000.0f;

	data->blink_duration = (float)obs_data_get_int(settings, "blink_duration") / 1000.0f;
	data->blink_interval_min = (float)obs_data_get_int(settings, "blink_interval_min") / 1000.0f;
	data->blink_interval_max = (float)obs_data_get_int(settings, "blink_interval_max") / 1000.0f;

	// Talking Motion
	data->talk_effect = parse_motion_effect(obs_data_get_string(settings, "motion_type"));
	data->effect_speed = (float)obs_data_get_int(settings, "motion_speed") / 100.0f;
	data->effect_strength = (float)obs_data_get_int(settings, "motion_strength");

	// Idle Motion
	data->idle_effect = parse_motion_effect(obs_data_get_string(settings, "idle_motion_type"));
	data->idle_effect_speed = (float)obs_data_get_int(settings, "idle_motion_speed") / 100.0f;
	data->idle_effect_strength = (float)obs_data_get_int(settings, "idle_motion_strength");

	data->mirror = obs_data_get_bool(settings, "mirror");
	data->use_reference_height = obs_data_get_bool(settings, "use_reference_height");
	data->reference_height = (uint32_t)obs_data_get_int(settings, "reference_height");
	if (data->reference_height < 16) data->reference_height = 512;
	data->talk_interval = (float)obs_data_get_double(settings, "talking_speed");
	if (data->talk_interval < 0.01f) data->talk_interval = 0.01f;

	const char *audio_source_name = obs_data_get_string(settings, "audio_source");
	if (!audio_source_name || !audio_source_name[0]) {
		flood_tuber_remove_audio_capture(data);
		data->audio_source_name[0] = '\0';
	} else if (strcmp(data->audio_source_name, audio_source_name) != 0) {
		flood_tuber_remove_audio_capture(data);
		size_t name_len = strlen(audio_source_name);
		if (name_len >= sizeof(data->audio_source_name))
			name_len = sizeof(data->audio_source_name) - 1;
		memcpy(data->audio_source_name, audio_source_name, name_len);
		data->audio_source_name[name_len] = '\0';
		data->capture_check_time = os_gettime_ns() - 3000000000ULL;
	}

	data->time_until_next_action = compute_random_interval(data->action_interval_min, data->action_interval_max);
	data->time_until_next_blink = compute_random_interval(data->blink_interval_min, data->blink_interval_max);
}
static float compute_action_target_duration(struct flood_tuber_data *data, int slot_idx)
{
	if (!data->action_auto_duration) {
		return data->action_duration;
	}

	FloodImage *img = &data->image_actions[slot_idx];
	if (img->type == FloodImage::IMAGE_SEQUENCE && !img->seq_images.empty()) {
		float frame_dt = (data->action_seq_frame_time >= 0.01f) ? data->action_seq_frame_time : 0.10f;
		return (float)img->seq_images.size() * frame_dt;
	}

	if (img->total_duration_sec > 0.0f) {
		return img->total_duration_sec;
	}

	return data->action_duration;
}

static void flood_tuber_tick(void *data_ptr, float seconds)
{
	struct flood_tuber_data *data = (struct flood_tuber_data *)data_ptr;

	flood_tuber_try_audio_capture(data);

	uint64_t elapsed_ns = (uint64_t)(seconds * 1000000000.0f);

	obs_enter_graphics();

	flood_image_tick(&data->image_idle, elapsed_ns, seconds, 0.1f);
	flood_image_tick(&data->image_blink, elapsed_ns, seconds, 0.1f);
	for (int i = 0; i < FLOOD_ACTION_SLOT_COUNT; i++) {
		flood_image_tick(&data->image_actions[i], elapsed_ns, seconds, data->action_seq_frame_time);
	}
	flood_image_tick(&data->image_talking_1, elapsed_ns, seconds, 0.1f);
	flood_image_tick(&data->image_talking_2, elapsed_ns, seconds, 0.1f);
	flood_image_tick(&data->image_talking_3, elapsed_ns, seconds, 0.1f);
	flood_image_tick(&data->image_talking_1_blink, elapsed_ns, seconds, 0.1f);
	flood_image_tick(&data->image_talking_2_blink, elapsed_ns, seconds, 0.1f);
	flood_image_tick(&data->image_talking_3_blink, elapsed_ns, seconds, 0.1f);

	obs_leave_graphics();

	float magnitude = data->current_db;
	bool raw_talking = (magnitude > data->threshold) && (magnitude > -95.0f);

	if (raw_talking) {
		data->timer_release_hold = 0.0f;
		data->current_state = AvatarState::TALKING;
		data->timer_action = 0.0f;
	} else {
		if (data->current_state == AvatarState::TALKING) {
			data->timer_release_hold += seconds;
			if (data->timer_release_hold > data->release_delay) {
				data->current_state = AvatarState::IDLE;
				data->timer_action = 0.0f;
				data->time_until_next_action = compute_random_interval(data->action_interval_min, data->action_interval_max);
			}
		}
	}

	if (data->current_state == AvatarState::TALKING) {
		data->timer_talk_anim += seconds;
		if (data->timer_talk_anim > data->talk_interval) {
			data->talking_frame_index = (data->talking_frame_index + 1) % 3;
			data->timer_talk_anim = 0.0f;
		}
	}
	if (data->current_state != AvatarState::TALKING) {
		if (data->current_state == AvatarState::ACTION) {
			data->timer_action += seconds;
			if (data->timer_action >= data->active_action_target_dur) {
				data->current_state = AvatarState::IDLE;
				data->timer_action = 0.0f;
				data->time_until_next_action = compute_random_interval(data->action_interval_min, data->action_interval_max);
			}
		} else {
			data->timer_action += seconds;
			if (data->timer_action >= data->time_until_next_action) {
				int chosen = pick_random_action_slot(data);
				if (chosen >= 0) {
					float target_dur = compute_action_target_duration(data, chosen);
					if (target_dur > 0.0f) {
						data->active_action_index = chosen;
						data->active_action_target_dur = target_dur;
						flood_image_rewind(&data->image_actions[chosen]);
						data->current_state = AvatarState::ACTION;
					}
				}
				data->timer_action = 0.0f;
				if (data->current_state != AvatarState::ACTION) {
					data->time_until_next_action = compute_random_interval(data->action_interval_min, data->action_interval_max);
				}
			}
		}
	}

	if (flood_image_get_texture(&data->image_blink)) {
		data->timer_blink += seconds;

		if (!data->is_blinking_now && data->timer_blink >= data->time_until_next_blink) {
			data->is_blinking_now = true;
			data->timer_blink = 0.0f;
		}

		if (data->is_blinking_now && data->timer_blink >= data->blink_duration) {
			data->is_blinking_now = false;
			data->timer_blink = 0.0f;
			data->time_until_next_blink = compute_random_interval(data->blink_interval_min, data->blink_interval_max);
		}
	} else {
		data->is_blinking_now = false;
		data->timer_blink = 0.0f;
	}

	float target_x = 0.0f;
	float target_y = 0.0f;

	bool is_talking = (data->current_state == AvatarState::TALKING);
	TalkingEffect active_effect = is_talking ? data->talk_effect : data->idle_effect;
	float active_speed = is_talking ? data->effect_speed : data->idle_effect_speed;
	float active_strength = is_talking ? data->effect_strength : data->idle_effect_strength;

	if (is_talking != data->was_talking_effect) {
		data->timer_effect = 0.0f;
		data->was_talking_effect = is_talking;
	}

	if (active_effect != TalkingEffect::NONE) {
		data->timer_effect += seconds * active_speed;

		float amp = data->use_reference_height
			? (active_strength * ((float)data->reference_height / 512.0f))
			: active_strength;

		if (active_effect == TalkingEffect::BOUNCE) {
			target_y = -fabsf(sinf(data->timer_effect * 5.0f)) * amp;
		}
		else if (active_effect == TalkingEffect::SHAKE) {
			target_x = sinf(data->timer_effect * 25.0f) * amp * 0.8f;
			target_y = cosf(data->timer_effect * 20.0f) * amp * 0.8f;
		}
		else if (active_effect == TalkingEffect::OSCILLATING) {
			target_x = sinf(data->timer_effect * 3.0f) * amp;
			target_y = sinf(data->timer_effect * 6.0f) * amp * 0.5f;
		}
	} else {
		data->timer_effect = 0.0f;
	}

	float blend = 1.0f - expf(-18.0f * seconds);
	if (blend > 1.0f) blend = 1.0f;
	data->offset_x += (target_x - data->offset_x) * blend;
	data->offset_y += (target_y - data->offset_y) * blend;
	if (fabsf(data->offset_x - target_x) < 0.05f) data->offset_x = target_x;
	if (fabsf(data->offset_y - target_y) < 0.05f) data->offset_y = target_y;
}

static void flood_tuber_reference_size(struct flood_tuber_data *data, uint32_t *w, uint32_t *h)
{
	uint32_t ref_h = data->reference_height ? data->reference_height : 512;
	uint32_t iw = flood_image_get_width(&data->image_idle);
	uint32_t ih = flood_image_get_height(&data->image_idle);
	float aspect = (iw && ih) ? (float)iw / (float)ih : 1.0f;

	*h = ref_h;
	*w = (uint32_t)lroundf((float)ref_h * aspect);
	if (*w < 1) *w = 1;
}

static void flood_tuber_render(void *data_ptr, gs_effect_t *effect)
{
	struct flood_tuber_data *data = (struct flood_tuber_data *)data_ptr;
	UNUSED_PARAMETER(effect);
	gs_texture_t *tex = flood_image_get_texture(&data->image_idle);

	int act_idx = data->active_action_index;
	if (act_idx < 0 || act_idx >= FLOOD_ACTION_SLOT_COUNT) act_idx = 0;

	if (data->current_state == AvatarState::ACTION && flood_image_get_texture(&data->image_actions[act_idx])) {
		tex = flood_image_get_texture(&data->image_actions[act_idx]);
	}
	else if (data->current_state == AvatarState::TALKING) {
		bool blink = data->is_blinking_now;

		int idx = data->talking_frame_index;
		FloodImage *talk_img = nullptr;
		FloodImage *talk_blink_img = nullptr;

		if (idx == 0) {
			talk_img = &data->image_talking_1;
			talk_blink_img = &data->image_talking_1_blink;
		} else if (idx == 1) {
			talk_img = &data->image_talking_2;
			talk_blink_img = &data->image_talking_2_blink;
		} else {
			talk_img = &data->image_talking_3;
			talk_blink_img = &data->image_talking_3_blink;
		}

		if (!flood_image_get_texture(talk_img) && idx == 2) {
			talk_img = &data->image_talking_2;
			talk_blink_img = &data->image_talking_2_blink;
			idx = 1;
		}
		if (!flood_image_get_texture(talk_img) && idx == 1) {
			talk_img = &data->image_talking_1;
			talk_blink_img = &data->image_talking_1_blink;
		}

		if (blink && talk_blink_img && flood_image_get_texture(talk_blink_img)) {
			tex = flood_image_get_texture(talk_blink_img);
		} else if (talk_img && flood_image_get_texture(talk_img)) {
			tex = flood_image_get_texture(talk_img);
		}

		if (blink && (!talk_blink_img || !flood_image_get_texture(talk_blink_img)) && flood_image_get_texture(&data->image_blink)) {
			tex = flood_image_get_texture(&data->image_blink);
		}
	}
	else {
		if (data->is_blinking_now && flood_image_get_texture(&data->image_blink)) {
			tex = flood_image_get_texture(&data->image_blink);
		} else {
			tex = flood_image_get_texture(&data->image_idle);
		}
	}

	if (tex) {
		if (data->use_reference_height) {
			uint32_t ref_w, ref_h;
			flood_tuber_reference_size(data, &ref_w, &ref_h);

			uint32_t tw = gs_texture_get_width(tex);
			uint32_t th = gs_texture_get_height(tex);
			float scale = (tw && th) ? fminf((float)ref_w / (float)tw, (float)ref_h / (float)th) : 1.0f;
			int draw_w = (int)lroundf((float)tw * scale);
			int draw_h = (int)lroundf((float)th * scale);
			int x = ((int)ref_w - draw_w) / 2;
			int y = ((int)ref_h - draw_h) / 2;

			gs_matrix_push();
			gs_matrix_translate3f(data->offset_x, data->offset_y, 0.0f);
			if (data->mirror) {
				gs_matrix_translate3f((float)ref_w, 0.0f, 0.0f);
				gs_matrix_scale3f(-1.0f, 1.0f, 1.0f);
			}
			obs_source_draw(tex, x, y, (uint32_t)draw_w, (uint32_t)draw_h, false);
			gs_matrix_pop();
		} else {
			gs_matrix_push();
			gs_matrix_translate3f(data->offset_x, data->offset_y, 0.0f);
			if (data->mirror) {
				uint32_t width = gs_texture_get_width(tex);
				gs_matrix_translate3f((float)width, 0.0f, 0.0f);
				gs_matrix_scale3f(-1.0f, 1.0f, 1.0f);
			}
			obs_source_draw(tex, 0, 0, 0, 0, false);
			gs_matrix_pop();
		}
	}
}

static uint32_t flood_tuber_get_width(void *data_ptr)
{
	struct flood_tuber_data *data = (struct flood_tuber_data *)data_ptr;
	if (data->use_reference_height) {
		uint32_t w, h;
		flood_tuber_reference_size(data, &w, &h);
		return w;
	}
	return flood_image_get_width(&data->image_idle);
}

static uint32_t flood_tuber_get_height(void *data_ptr)
{
	struct flood_tuber_data *data = (struct flood_tuber_data *)data_ptr;
	if (data->use_reference_height) {
		uint32_t w, h;
		flood_tuber_reference_size(data, &w, &h);
		return h;
	}
	return flood_image_get_height(&data->image_idle);
}

static const char *flood_tuber_get_name(void *unused)
{
	UNUSED_PARAMETER(unused);
	return "Flood Tuber Avatar";
}

struct obs_source_info flood_tuber_info = {};

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("flood-tuber-mod-es", "en-US")

bool obs_module_load(void)
{
	flood_tuber_info.id = "flood_tuber_source";
	flood_tuber_info.type = OBS_SOURCE_TYPE_INPUT;
	flood_tuber_info.output_flags = OBS_SOURCE_VIDEO;
	flood_tuber_info.get_name = flood_tuber_get_name;
	flood_tuber_info.create = flood_tuber_create;
	flood_tuber_info.destroy = flood_tuber_destroy;
	flood_tuber_info.update = flood_tuber_update;
	flood_tuber_info.video_render = flood_tuber_render;
	flood_tuber_info.video_tick = flood_tuber_tick;
	flood_tuber_info.get_width = flood_tuber_get_width;
	flood_tuber_info.get_height = flood_tuber_get_height;
	flood_tuber_info.get_properties = flood_tuber_properties;
	flood_tuber_info.get_defaults = flood_tuber_defaults;
	flood_tuber_info.icon_type = OBS_ICON_TYPE_AUDIO_INPUT;

	obs_register_source(&flood_tuber_info);
	blog(LOG_INFO, "[Flood-Tuber] v" FLOOD_TUBER_VERSION " loaded.");
	return true;
}

void obs_module_unload(void) {}
