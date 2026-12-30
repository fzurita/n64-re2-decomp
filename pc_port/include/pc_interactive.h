/* pc_interactive.h — Host interactive layer for Resident Evil 2 N64 PC Port.
 *
 * Compiled ONLY under PC_PORT_INTERACTIVE=ON (headless stub & offline builds
 * stay completely independent of SDL3/ImGui).
 */
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize SDL3 video/gamepad/audio subsystems (RT64 owns the single window
 * and single ImGui context; chrome draws inside Inspector::newFrame via
 * pc_interactive_draw_overlay). Returns 1 armed, 0 refused. */
int  pc_interactive_init(void);

/* Poll SDL events, hotplug gamepads, apply fullscreen/resize intents, and
 * latch keyboard + gamepad input snapshot. Returns 1 when quit is requested. */
int  pc_interactive_poll(uint64_t vi_fields, uint32_t gfx_submits);

/* Latest latched live pad state (buttons + octagonal-gated stick). */
void pc_interactive_pad_state(uint16_t *btn, int8_t *sx, int8_t *sy, int *have);

/* 1 while File/Settings -> Pause is active. */
int  pc_interactive_paused(void);

/* Emulation speed multiplier: 1, 2, 4, or 0 (unlimited/turbo). */
int  pc_interactive_speed(void);

/* Direct MusyX DSP audio feed: phys RDRAM addr, byte len, guest rate Hz. */
void pc_interactive_audio_feed(uint32_t dram_phys, uint32_t len, uint32_t rate_hz);

/* Flush queued SDL audio samples (called on savestate load or pause). */
void pc_interactive_audio_clear(void);

/* Rumble Pak control (wired to osMotorInit/Start/Stop).
 * Returns 1 if a gamepad is connected on channel 0, 0 otherwise. */
int  pc_interactive_has_gamepad(int channel);
void pc_interactive_set_rumble(int channel, int on);

/* Pending savestate action from F5/F9 or menu: 0=none, 1=save, 2=load. */
int  pc_interactive_pop_state_action(int *out_slot);
void pc_interactive_notify_state_result(int is_load, int slot, int ok, const char *detail);

/* Clean shutdown of audio stream, gamepad, and saved window geometry. */
void pc_interactive_shutdown(void);

int  pc_interactive_armed(void);
int  pc_interactive_fullscreen(void);
int  pc_interactive_ui_capture(void);
unsigned pc_interactive_overlay_frames(void);

#ifdef __cplusplus
}
#endif
