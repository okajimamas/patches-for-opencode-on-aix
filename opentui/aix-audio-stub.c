/*
 * AIX has no audio backend in miniaudio, and the Zig side was translated against miniaudio.h with
 * Linux structure layouts. Rather than mix layouts, every miniaudio call reports "no backend".
 */
#define MA_NO_BACKEND (-203)

int ma_device_stop(void) { return MA_NO_BACKEND; }
void ma_device_uninit(void) {}
int ma_sound_stop(void) { return MA_NO_BACKEND; }
void ma_sound_uninit(void) {}
void ma_sound_group_uninit(void) {}
void ma_engine_uninit(void) {}
int ma_context_uninit(void) { return MA_NO_BACKEND; }
void ma_data_source_uninit(void) {}
void ma_pcm_rb_uninit(void) {}
unsigned long ma_pcm_rb_available_read(void) { return 0; }
void ma_audio_buffer_ref_uninit(void) {}
int ma_engine_read_pcm_frames(void) { return MA_NO_BACKEND; }
unsigned long ma_sound_is_playing(void) { return 0; }
unsigned long ma_sound_at_end(void) { return 0; }
int ma_engine_set_volume(void) { return MA_NO_BACKEND; }
int ma_audio_buffer_ref_init(void) { return MA_NO_BACKEND; }
int ma_sound_init_from_data_source(void) { return MA_NO_BACKEND; }
void ma_sound_set_looping(void) {}
void ma_sound_set_pan(void) {}
void ma_sound_set_volume(void) {}
int ma_sound_start(void) { return MA_NO_BACKEND; }
void ma_decoder_config_init(void) {} /* returns a struct through a caller-owned pointer */
int ma_decoder_init_memory(void) { return MA_NO_BACKEND; }
int ma_data_source_get_data_format(void) { return MA_NO_BACKEND; }
int ma_decoder_uninit(void) { return MA_NO_BACKEND; }
int ma_data_source_get_length_in_pcm_frames(void) { return MA_NO_BACKEND; }
int ma_data_source_seek_to_pcm_frame(void) { return MA_NO_BACKEND; }
int ma_data_source_read_pcm_frames(void) { return MA_NO_BACKEND; }
void ma_device_config_init(void) {} /* returns a struct through a caller-owned pointer */
int ma_device_init(void) { return MA_NO_BACKEND; }
int ma_device_start(void) { return MA_NO_BACKEND; }
void ma_engine_config_init(void) {} /* returns a struct through a caller-owned pointer */
int ma_engine_init(void) { return MA_NO_BACKEND; }
unsigned long ma_engine_get_sample_rate(void) { return 0; }
int ma_sound_group_init(void) { return MA_NO_BACKEND; }
void ma_sound_group_set_volume(void) {}
int ma_context_get_devices(void) { return MA_NO_BACKEND; }
int ma_context_init(void) { return MA_NO_BACKEND; }
int ma_pcm_rb_init(void) { return MA_NO_BACKEND; }
void ma_pcm_rb_set_sample_rate(void) {}
void ma_data_source_config_init(void) {} /* returns a struct through a caller-owned pointer */
int ma_data_source_init(void) { return MA_NO_BACKEND; }
void ma_data_converter_config_init(void) {} /* returns a struct through a caller-owned pointer */
int ma_data_converter_init(void) { return MA_NO_BACKEND; }
int ma_decoder_init(void) { return MA_NO_BACKEND; }
void ma_data_converter_uninit(void) {}
unsigned long ma_pcm_rb_available_write(void) { return 0; }
int ma_pcm_rb_acquire_write(void) { return MA_NO_BACKEND; }
unsigned long ma_data_converter_get_input_latency(void) { return 0; }
int ma_data_converter_process_pcm_frames(void) { return MA_NO_BACKEND; }
int ma_decoder_read_pcm_frames(void) { return MA_NO_BACKEND; }
int ma_pcm_rb_commit_write(void) { return MA_NO_BACKEND; }
void ma_channel_map_init_standard(void) {}
int ma_pcm_rb_acquire_read(void) { return MA_NO_BACKEND; }
int ma_pcm_rb_commit_read(void) { return MA_NO_BACKEND; }
int ma_sound_get_cursor_in_pcm_frames(void) { return MA_NO_BACKEND; }
int ma_sound_seek_to_pcm_frame(void) { return MA_NO_BACKEND; }
int ma_node_attach_output_bus(void) { return MA_NO_BACKEND; }
unsigned long ma_device_get_state(void) { return 0; }
