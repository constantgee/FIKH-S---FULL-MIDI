/* midi_ext.h — Drop-in extended MIDI CC handler for FM-1 (FIKH-S) */
#ifndef MIDI_EXT_H
#define MIDI_EXT_H

/* -------------------------------------------------------------------------
 * 1. Universal Extended CC Map (match these in Roto-Control)
 * ------------------------------------------------------------------------- */
#define CC_EXT_SEED     44u   /* Continuous: 0–127 */
#define CC_EXT_SCAN     45u   /* Continuous: 0–127 */
#define CC_EXT_ALGO     46u   /* Stepped: 0–21 (split 0–11 & 12–21 in Roto) */

#define CC_EXT_HOLD     47u   /* Button (PLAY): value >= 64 triggers */
#define CC_EXT_FREEZE   48u   /* Button (ARP):  value >= 64 triggers */
#define CC_EXT_DICE     49u   /* Button (REC):  value >= 64 triggers */
#define CC_EXT_RESET    50u   /* Button (SEQ):  value >= 64 resets algo */
#define CC_EXT_OCT_DN   51u   /* Button (OCT-): value >= 64 lowers octave */
#define CC_EXT_OCT_UP   52u   /* Button (OCT+): value >= 64 raises octave */
#define CC_EXT_GLO      53u   /* Button (GLO):  value >= 64 toggles meter */
#define CC_EXT_SNAP     54u   /* Selector:      0–7 loads Snapshot 1–8 */

#define CC_EXT_LAST     54u   /* Used by midi_in() upper bound */

/* -------------------------------------------------------------------------
 * 2. Button Hooks (set to 1 and match the exact call from your app.c)
 * ------------------------------------------------------------------------- */
#define EXT_ENABLE_HOLD     0
#define EXT_ENABLE_FREEZE   0
#define EXT_ENABLE_DICE     0
#define EXT_ENABLE_RESET    0
#define EXT_ENABLE_OCT      0
#define EXT_ENABLE_GLO      0
#define EXT_ENABLE_SNAP     0

/* -------------------------------------------------------------------------
 * 3. Handler — called from cc_queue() in app.c
 *    Returns 1 if handled, 0 to fall through to standard CC 20–43.
 * ------------------------------------------------------------------------- */
static inline int midi_ext_handle(uint32_t n, uint32_t v) {
    switch (n) {

#ifdef P_SEED
        case CC_EXT_SEED:
            param_set(P_SEED, (int)v);
            ui.redraw |= R_HEAD;
            return 1;
#endif

#ifdef P_SCAN
        case CC_EXT_SCAN:
            param_set(P_SCAN, (int)v);
            ui.redraw |= R_HEAD;
            return 1;
#endif

#ifdef FK_NALGO
        case CC_EXT_ALGO:
            if (v < FK_NALGO && (int)v != set.algo)
                algo_set((int)v);
            return 1;
#endif

        /* --- Button Actions (triggered on press / value >= 64) --- */
        case CC_EXT_HOLD:
#if EXT_ENABLE_HOLD
            if (v >= 64u) {
                /* Replace with the exact line inside PLAY button handler */
                /* e.g., fk_hold_toggle(); or hold_set(!hold); */
                ui.redraw |= R_HEAD;
            }
#endif
            return 1;

        case CC_EXT_FREEZE:
#if EXT_ENABLE_FREEZE
            if (v >= 64u) {
                /* Replace with the exact line inside ARP button handler */
                /* e.g., fk_freeze_toggle(); */
                ui.redraw |= R_HEAD;
            }
#endif
            return 1;

        case CC_EXT_DICE:
#if EXT_ENABLE_DICE
            if (v >= 64u) {
                /* Replace with the exact line inside REC button handler */
                /* e.g., dice(); */
                ui.redraw |= R_ALL;
            }
#endif
            return 1;

        case CC_EXT_RESET:
#if EXT_ENABLE_RESET
            if (v >= 64u) {
                /* Replace with the exact line inside long-SEQ handler */
                /* e.g., algo_reset(set.algo); */
                ui.redraw |= R_ALL;
            }
#endif
            return 1;

        case CC_EXT_OCT_DN:
#if EXT_ENABLE_OCT
            if (v >= 64u) {
                /* Replace with the exact line inside OCT- handler */
                ui.redraw |= R_HEAD;
            }
#endif
            return 1;

        case CC_EXT_OCT_UP:
#if EXT_ENABLE_OCT
            if (v >= 64u) {
                /* Replace with the exact line inside OCT+ handler */
                ui.redraw |= R_HEAD;
            }
#endif
            return 1;

        case CC_EXT_GLO:
#if EXT_ENABLE_GLO
            if (v >= 64u) {
                /* Replace with the exact line inside GLO handler */
                ui.redraw |= R_ALL;
            }
#endif
            return 1;

        case CC_EXT_SNAP:
#if EXT_ENABLE_SNAP
            if (v < 8u) {
                /* Replace with snapshot load call for index v (0–7) */
                ui.redraw |= R_ALL;
            }
#endif
            return 1;

        default:
            return 0;
    }
}

#endif /* MIDI_EXT_H */
