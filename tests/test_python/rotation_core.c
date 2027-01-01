// A minimal libretro core: the first ROM byte is the rotation it asks for.

#include "libretro.h"

#define WIDTH 3
#define HEIGHT 2

static retro_environment_t environ_cb;
static retro_video_refresh_t video_cb;

void retro_set_environment(retro_environment_t cb) { environ_cb = cb; }
void retro_set_video_refresh(retro_video_refresh_t cb) { video_cb = cb; }
void retro_set_audio_sample(retro_audio_sample_t cb) { (void) cb; }
void retro_set_audio_sample_batch(retro_audio_sample_batch_t cb) { (void) cb; }
void retro_set_input_poll(retro_input_poll_t cb) { (void) cb; }
void retro_set_input_state(retro_input_state_t cb) { (void) cb; }
void retro_set_controller_port_device(unsigned port, unsigned device) {
	(void) port;
	(void) device;
}

void retro_init(void) {}
void retro_deinit(void) {}
void retro_reset(void) {}
void retro_unload_game(void) {}
unsigned retro_api_version(void) { return RETRO_API_VERSION; }

void retro_get_system_info(struct retro_system_info* info) {
	info->library_name = "Rotation test";
	info->library_version = "1";
	info->valid_extensions = "zip";
}

void retro_get_system_av_info(struct retro_system_av_info* info) {
	info->geometry.base_width = info->geometry.max_width = WIDTH;
	info->geometry.base_height = info->geometry.max_height = HEIGHT;
	info->timing.fps = 60;
	info->timing.sample_rate = 48000;
}

bool retro_load_game(const struct retro_game_info* game) {
	enum retro_pixel_format format = RETRO_PIXEL_FORMAT_XRGB8888;
	unsigned rotation = *(const unsigned char*) game->data;
	return environ_cb(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT, &format) &&
		   environ_cb(RETRO_ENVIRONMENT_SET_ROTATION, &rotation);
}

void retro_run(void) {
	static const uint32_t frame[WIDTH * HEIGHT] = { 0x000000, 0x010101, 0x020202, 0x030303, 0x040404, 0x050505 };
	video_cb(frame, WIDTH, HEIGHT, WIDTH * sizeof(*frame));
}

size_t retro_serialize_size(void) { return 0; }
bool retro_serialize(void* data, size_t size) {
	(void) data;
	(void) size;
	return true;
}
bool retro_unserialize(const void* data, size_t size) {
	(void) data;
	(void) size;
	return true;
}

void* retro_get_memory_data(unsigned id) {
	(void) id;
	return NULL;
}
size_t retro_get_memory_size(unsigned id) {
	(void) id;
	return 0;
}
void retro_cheat_reset(void) {}
void retro_cheat_set(unsigned index, bool enabled, const char* code) {
	(void) index;
	(void) enabled;
	(void) code;
}
