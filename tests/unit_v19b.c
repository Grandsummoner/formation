/* Formation host unit test, v1.9: the LANES and DRIFT engines. cc -DDINGHY_HOST -Ifirmware/src -Ifirmware/gen tests/unit_v19b.c */
#define main host_main_unused
#include "../firmware/src/formation.c"
#undef main
static int fails = 0;
#define CHECK(c, msg) do { if (!(c)) { printf("FAIL: %s\n", msg); fails++; } else printf("ok   %s\n", msg); } while (0)
static int32_t blk[64][2 * HALF_FRAMES];
static int32_t peak(uint32_t blocks)
{
    uint32_t b, i; int32_t p = 0;
    for (b = 0; b < blocks; b++) { memset(blk[b], 0, sizeof blk[b]); app_audio(blk[b], HALF_FRAMES); for (i = 0; i < 2u * HALF_FRAMES; i++) { int32_t v = blk[b][i] < 0 ? -blk[b][i] : blk[b][i]; if (v > p) p = v; } }
    return p;
}
static void fresh(uint32_t m)
{
    glob.model = MODEL_FORMATION; preset_init(&cur); lanes_init(&lanes_cur); drift_init(&drift_cur);
    mute_mask = 0; gen_pend = 0; auto_roll = 0; running = 0; held_n = 0; pend_slot = -1; chain_on = 0; lane_hold = lane_tch = 0;
    memset(dr_hits, 0, sizeof dr_hits); memset(poff, 0, sizeof poff); memset(sl, 0, sizeof sl); memset(drm, 0, sizeof drm);
    model_switch(m); mstep = 0xFFFFFFFFu; lanes_reset(); hit_n = 0;
}
static void steps(uint32_t n) { uint32_t i; for (i = 0; i < n; i++) do_step(); }
static uint32_t popcount_acid(void) { uint32_t i, n = 0; for (i = 0; i < 16u; i++) n += (drift_cur.acid[i] >> 6) & 1u; return n; }
static uint32_t popcount_dm(uint32_t v) { return (uint32_t)__builtin_popcount(drift_cur.dm[v][0] | (drift_cur.dm[v][1] << 8)); }

int main(void)
{
    uint32_t i, s;
    CHECK(sizeof(lane_t) == 31 && sizeof(lanes_t) == 234 && sizeof(drift_t) == 144, "the layouts: a lane 31 B, LANES 234 B, DRIFT 144 B");
    /* ---- LANES */
    fresh(MODEL_LANES);
    steps(16);
    CHECK(dr_hits[DR_KICK] == 4 && dr_hits[DR_BRUSH] == 2 && dr_hits[DR_HAT] == 4 && dr_hits[DR_OPEN] == 1 && dr_hits[DR_TOM] == 0, "LANES: a bar of the default lanes: 4 kicks, 2 brushes, 4 hats, 1 open hat");
    CHECK(hit_n == 6 + 2 + 4 + 2 + 4 + 1, "(and the lead's 6 and the bass's 2 notes)");
    fresh(MODEL_LANES); lanes_cur.l[2].len = 3; steps(12);
    CHECK(dr_hits[DR_KICK] == 4, "a lane of 3 steps with its first step on sounds every third step");
    fresh(MODEL_LANES); lanes_cur.l[2].rate = 1; steps(16);
    CHECK(dr_hits[DR_KICK] == 2, "RATE 1/8: a lane steps every second step (steps 0 and 8 of the pattern fall on 0 and 4 .. here 2 kicks)");
    fresh(MODEL_LANES); lanes_cur.l[2].rate = 0; steps(16);
    CHECK(dr_hits[DR_KICK] == 1, "RATE 1/4: one step in four");
    fresh(MODEL_LANES); lanes_cur.l[2].rot = 2; steps(1);
    CHECK(dr_hits[DR_KICK] == 0, "SHIFT starts a lane further in");
    fresh(MODEL_LANES); mute_mask = 1u << 2; steps(16);
    CHECK(dr_hits[DR_KICK] == 0 && dr_hits[DR_HAT] == 4, "a muted lane is silent; the others go on");
    fresh(MODEL_LANES); lanes_cur.l[2].prob = 0; steps(16);
    CHECK(dr_hits[DR_KICK] == 0, "CHANCE 0 never sounds");
    fresh(MODEL_LANES); lanes_cur.l[2].prob = 128; lanes_cur.l[2].len = 16; for (i = 0; i < 16u; i++) lanes_cur.l[2].st[i] = 90; steps(16 * 20);
    CHECK(dr_hits[DR_KICK] > 100 && dr_hits[DR_KICK] < 220, "CHANCE 50% sounds about half the steps");
    fresh(MODEL_LANES); cur.density = 40; steps(16 * 8);
    CHECK(dr_hits[DR_KICK] < 4u * 8u * 6u / 10u && dr_hits[DR_KICK] > 0, "DENSITY below the middle thins the lanes");
    fresh(MODEL_LANES); lanes_cur.l[2].ch = 5; steps(1);
    { int found = 0; for (i = 0; i < 32u; i++) if (poff[i].on && poff[i].sc == 2u && poff[i].note == DR_GM[DR_KICK] && poff[i].ch == 5u) found = 1;
      CHECK(found, "a drum lane's note goes out on that lane's own MIDI channel"); }
    fresh(MODEL_LANES); lanes_cur.l[0].ch = 7; steps(1);
    { int found = 0; for (i = 0; i < 32u; i++) if (poff[i].on && poff[i].sc == 3u && poff[i].ch == 7u) found = 1;
      CHECK(found, "a melody lane's note goes out on its channel and is scheduled to end"); }
    fresh(MODEL_LANES); lanes_cur.l[0].tgt = 7; steps(1);
    { int found = 0; for (i = 0; i < 32u; i++) if (poff[i].on && poff[i].sc == 4u) found = 1; CHECK(found, "a MIDI-only lane sends and sounds nothing itself"); }
    fresh(MODEL_LANES); lanes_cur.l[0].tgt = 2; lanes_cur.l[0].st[0] = 90; steps(1);
    CHECK(dr_hits[DR_TOM] == 1, "a lane can play any one drum voice (TOM)");
    /* pitch: degree offset */
    fresh(MODEL_LANES); lane_set_off(&lanes_cur.l[1], 3, 5); lane_set_off(&lanes_cur.l[1], 4, -3);
    CHECK(lane_off(&lanes_cur.l[1], 3) == 5 && lane_off(&lanes_cur.l[1], 4) == -3 && lane_off(&lanes_cur.l[1], 2) == 0, "a step's degree is kept in a nibble (-8 .. +7)");
    lane_set_off(&lanes_cur.l[1], 3, 99); CHECK(lane_off(&lanes_cur.l[1], 3) == 7, "(and clamped)");
    /* step keys */
    fresh(MODEL_LANES); lanes_cur.sel = 4; lane_step_toggle(0);
    CHECK((lanes_cur.l[4].st[0] & 127) == 90 && lanes_cur.l[2].st[0] == 90, "a step key toggles a step of the lane picked");
    lane_hold = 1u << 6; lane_knob(0, 3); CHECK(lanes_cur.l[4].st[6] == 58 && (lane_tch >> 6 & 1), "a step held and knob 1 turned: its velocity (and the tap will not toggle)");
    lane_knob(1, 1); CHECK(lane_off(&lanes_cur.l[4], 6) == 1, "knob 2: its pitch");
    /* roll and clear */
    lane_roll(0); { uint32_t n = 0; for (i = 0; i < 16u; i++) n += lanes_cur.l[0].st[i] != 0; CHECK(n > 0 && n < 16, "a random lane has some steps, not all"); }
    lane_clear(0); { uint32_t n = 0; for (i = 0; i < 16u; i++) n += lanes_cur.l[0].st[i] != 0; CHECK(n == 0 && lane_off(&lanes_cur.l[0], 3) == 0, "a cleared lane is empty"); }
    /* sound */
    fresh(MODEL_LANES); running = 1; steps(1); i = (uint32_t)peak(8);
    CHECK(i > 200, "LANES makes sound (the lead and the kick on the first step)");

    /* ---- DRIFT */
    fresh(MODEL_DRIFT); steps(16);
    CHECK(dr_hits[DR_KICK] == 4 && dr_hits[DR_BRUSH] == 2 && dr_hits[DR_HAT] == 4 && dr_hits[DR_OPEN] == 1, "DRIFT: the first pattern, a bar: 4 kicks, 2 brushes, 4 hats, 1 open hat");
    CHECK(hit_n == popcount_acid(), "(and one acid note for each step that has one)");
    for (s = 0; s < 6u; s++) {                          /* every style makes drums */
        uint32_t v, tot = 0;
        fresh(MODEL_DRIFT); drift_cur.gsty = (uint8_t)s; drums_gen();
        for (v = 0; v < 5u; v++) tot += popcount_dm(v);
        CHECK(tot > 3 && tot < 70, "a generated pattern has hits, not a wall of them (each style)");
    }
    fresh(MODEL_DRIFT); drift_cur.gden = 0; { uint32_t t0 = 0, t1 = 0, v, k; for (k = 0; k < 20u; k++) { drums_gen(); for (v = 0; v < 5u; v++) t0 += popcount_dm(v); }
      drift_cur.gden = 255; for (k = 0; k < 20u; k++) { drums_gen(); for (v = 0; v < 5u; v++) t1 += popcount_dm(v); }
      CHECK(t1 > t0 * 2, "HITS: more hits with the dial up"); }
    fresh(MODEL_DRIFT); { uint32_t n0 = 0, n1 = 0, k; drift_cur.aden = 0; for (k = 0; k < 30u; k++) { acid_gen(); n0 += popcount_acid(); } drift_cur.aden = 255; for (k = 0; k < 30u; k++) { acid_gen(); n1 += popcount_acid(); }
      CHECK(n1 > n0 + 100 && drift_cur.acid[0] & 0x40, "NOTES: more notes with the dial up, and the line always begins with one"); }
    fresh(MODEL_DRIFT); { uint32_t k, bad = 0; drift_cur.arng = 0; for (k = 0; k < 50u; k++) { acid_gen(); for (i = 0; i < 16u; i++) if (drift_cur.acid[i] & 0x40) { int32_t dg = (int32_t)(drift_cur.acid[i] & 15) - 8; if (dg < -3 || dg > 3) bad++; } }
      CHECK(!bad, "RANGE at the lowest keeps the line within 3 degrees of the root"); }
    fresh(MODEL_DRIFT); drift_cur.aped = 255; acid_gen(); { uint32_t bad = 0; for (i = 0; i < 16u; i++) if ((drift_cur.acid[i] & 0x40) && (drift_cur.acid[i] & 15) != 8) bad++; CHECK(!bad, "PEDAL at the top: every note on the root"); }
    /* generate, lock, undo, commit */
    fresh(MODEL_DRIFT); { uint8_t a0[16], d0[20]; memcpy(a0, drift_cur.acid, 16); memcpy(d0, drift_cur.dm, 20);
      gen_request(3); 
      CHECK(memcmp(a0, drift_cur.acid, 16) != 0 || memcmp(d0, drift_cur.dm, 20) != 0, "standing still, a new pattern comes at once");
      CHECK(memcmp(drift_cur.ua, a0, 16) == 0 && memcmp(drift_cur.um, d0, 20) == 0, "(the one before is kept)");
      gen_request(32); CHECK(memcmp(drift_cur.acid, a0, 16) == 0 && memcmp(drift_cur.dm, d0, 20) == 0, "UNDO brings it back");
      drift_cur.lock = 1; memcpy(a0, drift_cur.acid, 16); for (i = 0; i < 20u; i++) drift_apply(5); CHECK(memcmp(a0, drift_cur.acid, 16) == 0, "LOCK ACID: new line and change leave it alone");
      drift_cur.lock = 2; memcpy(d0, drift_cur.dm, 20); for (i = 0; i < 20u; i++) drift_apply(10); CHECK(memcmp(d0, drift_cur.dm, 20) == 0, "LOCK DRUMS: the same for the drums");
    }
    fresh(MODEL_DRIFT); running = 1; gen_request(1);
    CHECK(gen_pend == 1, "playing, a request waits for the bar");
    { uint8_t a0[16]; memcpy(a0, drift_cur.acid, 16); steps(1); CHECK(memcmp(a0, drift_cur.acid, 16) != 0 || gen_pend == 0, "(and happens on its first step)"); }
    fresh(MODEL_DRIFT); { uint8_t a0[16]; memcpy(a0, drift_cur.acid, 16); running = 1; auto_roll = 1; steps(16 * 4); CHECK(memcmp(a0, drift_cur.acid, 16) != 0, "AUTO ROLL changes the pattern every fourth bar"); }
    fresh(MODEL_DRIFT); drift_commit();
    CHECK(lanes_cur.l[0].tgt == 0 && lanes_cur.l[2].tgt == DR_BRUSH + 1 && lanes_cur.l[1].tgt == DR_KICK + 1 && lanes_cur.l[5].tgt == DR_OPEN + 1, "COMMIT: acid in lane 1, the five drums in lanes 2 to 6");
    { uint32_t k = 0, a = 0; for (i = 0; i < 16u; i++) { k += lanes_cur.l[1].st[i] != 0; a += lanes_cur.l[0].st[i] != 0; } CHECK(k == popcount_dm(0) && a == popcount_acid(), "(with the same steps)"); }
    for (i = 0; i < 16u; i++) if (drift_cur.acid[i] & 0x40) { CHECK(lane_off(&lanes_cur.l[0], i) == (int32_t)(drift_cur.acid[i] & 15) - 8, "(and the same pitches)"); break; }
    /* a committed DRIFT plays the same in LANES */
    fresh(MODEL_DRIFT); drift_commit(); model_switch(MODEL_LANES); steps(16);
    CHECK(dr_hits[DR_KICK] == popcount_dm(0) && dr_hits[DR_HAT] == popcount_dm(3), "LANES plays what DRIFT committed");
    /* switching */
    fresh(MODEL_FORMATION); cur.density = 31; model_switch(MODEL_DRIFT); cur.swing = 12; model_switch(MODEL_LANES); model_switch(MODEL_FORMATION);
    CHECK(cur.density == 31 && drift_cur.c.swing == 12, "switching keeps each model's own state");
    fresh(MODEL_LANES); running = 1; steps(3); model_switch(MODEL_DRIFT); steps(1); CHECK(lane_pos[0] <= 3 && mstep == 0, "a switch starts the new model on its bar");
    fresh(MODEL_DRIFT); running = 1; steps(1); i = (uint32_t)peak(8); CHECK(i > 200, "DRIFT makes sound");
    printf(fails ? "FAILED\n" : "ALL OK\n");
    return fails ? 1 : 0;
}
