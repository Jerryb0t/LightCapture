#ifndef LC_FEEDBACK_H
#define LC_FEEDBACK_H
/* Called on the UI thread. No sounds or keyboard hooks are started implicitly. */
enum LcSound {LC_SHUTTER,LC_COPY,LC_PASTE};
void lc_sound_play(enum LcSound sound);
void lc_sound_stop(void);
#endif
