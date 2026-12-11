#pragma once

#include <stdbool.h>
#include <stdint.h>

/* Making a sound: Music Assistant's own API, on its own task.
 *
 * The knob plays through the Bathroom Streamer, whose queue it owns. A
 * collection (an album or a playlist) is handed to Music Assistant whole, with
 * the track to start on, so the rest of it follows without the knob having to
 * ask for each track; what the player then does with it comes back through
 * ui_player_state.
 *
 * Every call here is made from the LVGL thread and returns at once: the uris
 * are resolved by the caller (library.c owns the track cache) and the work is
 * done on the playback task. */

void playback_start(void);  /* once Wi-Fi is up */

/* Play `track_uri` within `coll_uri`, from the start. A different track of
 * what is already playing, or the same one again from a pause, is taken as it
 * comes: the first is a change of track, the second is a resume. */
void playback_play(const char *coll_uri, const char *track_uri);
void playback_pause(void);
/* `after_ms` 0 stops now; above 0 (Music off) fades the player out first. */
void playback_stop_after(int after_ms);
void playback_seek(int seconds);

/* The volume is the player's own (Music Assistant volume_level, 0-100).
 * LVGL thread; the newest level wins and goes out on the playback task. */
void playback_volume(int percent);
/* A level something other than the knob set (the Sonos app, a remote), and the
 * player's level at start-up. LVGL thread; true once per change. */
bool playback_volume_moved(int *percent);
/* Read the level back only while someone can see the arc. */
void playback_volume_follow(bool on);

/* Called on the LVGL thread, often: pushes anything the player has said since
 * the last call into ui_player_state. */
void playback_poll(void);
