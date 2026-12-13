/*
 * Copyright (C) 2025-2026 justflood (Original Flood Tuber)
 * Copyright (C) 2026 twistedwolfyt00 (Flood Tuber Mod ES - Idle Motion & Multi-Slot Actions)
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

#pragma once

#include <obs-module.h>
#include <util/platform.h>
#include <util/dstr.h>
#include <graphics/image-file.h>
#include <math.h>
#include <vector>
#include <string>
#include "webp-decoder.h"
#include "apng-decoder.h"

#ifndef FLOOD_TUBER_VERSION
#define FLOOD_TUBER_VERSION "0.0.0"
#endif
#define BLOG(level, format, ...) blog(level, "[Flood-Tuber] " format, ##__VA_ARGS__)

#if LIBOBS_API_MAJOR_VER >= 33
typedef gs_image_file_ex_t flood_image_file_t;
#define flood_image_file_init(image, file) gs_image_file_ex_init(image, file, GS_IMAGE_ALPHA_STRAIGHT)
#define flood_image_file_free gs_image_file_ex_free
#define flood_image_file_init_texture gs_image_file_ex_init_texture
#define flood_image_file_tick gs_image_file_ex_tick
#define flood_image_file_update_texture gs_image_file_ex_update_texture
#else
typedef gs_image_file_t flood_image_file_t;
#define flood_image_file_init gs_image_file_init
#define flood_image_file_free gs_image_file_free
#define flood_image_file_init_texture gs_image_file_init_texture
#define flood_image_file_tick gs_image_file_tick
#define flood_image_file_update_texture gs_image_file_update_texture
#endif

enum class AvatarState {
	IDLE,
	TALKING,
	BLINKING,
	ACTION
};

enum class TalkingEffect {
	NONE,
	BOUNCE,
	SHAKE,
	OSCILLATING
};

struct FloodImage {
	enum Type {
		OBS_STANDARD,
		CUSTOM_WEBP,
		CUSTOM_APNG,
		IMAGE_SEQUENCE
	} type;

	flood_image_file_t obs_image;
	std::string source_path;

	WebPDecoder* webp_decoder = nullptr;
	APNGDecoder* apng_decoder = nullptr;

	std::vector<flood_image_file_t> seq_images;
	size_t seq_index = 0;
	float seq_timer = 0.0f;

	uint64_t anim_time_ns = 0;
	float total_duration_sec = 0.0f; // Detected full cycle duration (0 if static)

	FloodImage() {
		type = OBS_STANDARD;
		flood_image_file_init(&obs_image, NULL);
	}
	void Free() {
		if (webp_decoder) {
			delete webp_decoder;
			webp_decoder = nullptr;
		}
		if (apng_decoder) {
			delete apng_decoder;
			apng_decoder = nullptr;
		}
		for (auto& img : seq_images) {
			flood_image_file_free(&img);
		}
		seq_images.clear();
		seq_index = 0;
		seq_timer = 0.0f;
		anim_time_ns = 0;
		total_duration_sec = 0.0f;
		source_path.clear();

		flood_image_file_free(&obs_image);
		type = OBS_STANDARD;
	}
};

#define FLOOD_SLOT_COUNT 10
#define FLOOD_ACTION_SLOT_COUNT 10

struct flood_tuber_data;

struct flood_slot_hotkey {
	struct flood_tuber_data *tuber;
	int index;
	obs_hotkey_id id;
};

struct flood_tuber_data {
	obs_source_t *source;
	obs_weak_source_t *audio_source;
	obs_hotkey_id hotkey_next;
	obs_hotkey_id hotkey_prev;
	struct flood_slot_hotkey slot_hotkeys[FLOOD_SLOT_COUNT];
	char audio_source_name[256];
	uint64_t capture_check_time;

	// -- Image Assets --
	FloodImage image_idle;
	FloodImage image_blink;
	FloodImage image_actions[FLOOD_ACTION_SLOT_COUNT];
	FloodImage image_talking_1;
	FloodImage image_talking_2;
	FloodImage image_talking_3;
	FloodImage image_talking_1_blink;
	FloodImage image_talking_2_blink;
	FloodImage image_talking_3_blink;

	// -- User Configuration --
	float threshold;
	float release_delay;
	int action_slot_count;
	int active_action_index;
	bool action_auto_duration;     // Auto-play full GIF/WebP/APNG/sequence cycle
	float action_seq_frame_time;   // Seconds per frame in image sequence
	float action_interval_min;
	float action_interval_max;
	float action_duration;
	float active_action_target_dur; // Computed duration for the currently playing action
	float blink_interval_min;
	float blink_interval_max;
	float blink_duration;

	// -- Runtime State --
	AvatarState current_state;
	float timer_release_hold;
	float timer_action;
	float timer_blink;
	float timer_talk_anim;
	float time_until_next_action;
	float time_until_next_blink;
	int talking_frame_index;
	bool is_blinking_now;
	volatile float current_db;

	// -- Talking Motion Effects --
	TalkingEffect talk_effect;
	float effect_speed;
	float effect_strength;

	// -- Idle Motion Effects --
	TalkingEffect idle_effect;
	float idle_effect_speed;
	float idle_effect_strength;

	// -- Shared Rendering & Motion State --
	bool mirror;
	float talk_interval;
	float timer_effect;
	bool was_talking_effect;
	float offset_x;
	float offset_y;
	bool use_reference_height;
	uint32_t reference_height;
};
