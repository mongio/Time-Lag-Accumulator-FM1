/* SPDX-License-Identifier: GPL-3.0-only
 * Mariotronics 1.25: MIDI LEARN and the M-VAVE SMK-25 profile (the 8-pad one, "V2" on its label).
 *
 * LEARN (GLO, after MIDI): K1 ON, then move a control on the MIDI keyboard (a CC, a note or the pitch bend) and turn
 * a knob of the FM-1 on any page (or ALGORITHM for the engine), in either order. 16 links, global, kept in a
 * settings record of their own. A learnt CC sets the knob across its range; a learnt note is a button (a choice
 * steps on, a level jumps between its ends) and plays no note; the bend works as a CC. A learnt message comes
 * before everything else, CC IN and the receive channel included.
 *
 * The SMK-25 profile, from GRANA 1.9.5 / NeckarGanga (ng_prof.c). M-VAVE gives no table of the defaults, so its knobs
 * are found as they come: a block of eight CCs from the lowest one seen (turn knob 1 first), absolute or relative
 * told by the values. Profile AUTO acts on a Bluetooth controller whose name has "SMK"; SMK-25 on every input.
 *   keys         notes, as any MIDI
 *   knobs 1-4    the page's four knobs; 5-8 INSTRUMENT level, PLATE Mix, TAPE FDBK, TAPE Send
 *   pads bank A  (channel 10, notes 36-43; pads 5-8 then 1-4 on the SMK-25) SUSTAIN latch, EXT. SIGNAL mute (1.26; REC
 *                and PLAY are on the transport), REVERSE, ERASE (held 1 s), HOLD, ARP, ENGINE <, ENGINE >
 *   pads bank B  (notes 44-51) the pages TAPE, INSTRUMENT, PHRASING, PLATE, ENV, LFO, MATRIX, LEVELS
 *   pitch strip  the bend (PHRASING's range; FRIPP: GUITAR's); mod strip CC 1 vibrato; sustain CC 64 the pedal
 *   transport    MMC, the SMK-25 II's SysEx or its CCs 91-94: PLAY / STOP / REC on the tape, << >> the preset before / after */
static unsigned vbtn_edge, vbtn_rel;            /* buttons pressed from the pads, taken by app_step */
static int v_hold;                              /* the HOLD pad: HOME's long press */
static unsigned smk_erase_t;
static uint16_t smk_abs;
static uint16_t smk_kseen;
static uint8_t smk_sx[8], smk_nsx, smk_base = 0xFF, smk_relc[16], smk_kv[16];   /* 16: KNOB-B's bank is the same eight again */
static void smk_fresh(void) { smk_abs = 0; smk_base = 0xFF; smk_nsx = 0; smk_kseen = 0; }
static int smk_on(unsigned src)
{
  if (btm.profile == 2) return 0;
  if (btm.profile == 1) return 1;
#if !defined(GRANA_WEB) && !defined(DINGHY_HOST)
  return src == 1u && radio_linked() && name_has_smk(btm.name);
#else
  (void)src; return 0;
#endif
}
static int smk_live(void) { return smk_on(1); }

/* a knob set from outside: its range, a value, the notice */
static int remote_lo(int p, int k) { return p == SOUND && k == 2 ? 0 : knob_lo(p, k); }   /* SOUND K3 is the engine here (the knob shows Transp.) */
static int remote_hi(int p, int k)
{
  if (p == SOUND && k == 2) return 4;
  if (p == SOUND && !k && knob[SOUND][2] == 1) return ENO_VOICES - 1;   /* ENO: the voice menu's positions */
  if (p == SPEED && !k && !knob[SPEED][1]) return 3;
  return knob_hi(p, k);
}
static int remote_get(int p, int k) { return p == SOUND && !k && knob[SOUND][2] == 1 ? eno_menu_pos(knob[SOUND][0]) : knob[p][k]; }
static void remote_set(int p, int k, int v)     /* v in knob_lo..remote_hi */
{
  char val[12], line[24], *e;
  v = bound(v, remote_lo(p, k), remote_hi(p, k));
  if (p == SOUND && k == 2) { if (v != knob[SOUND][2]) switch_engine(v); remote_notice("ENGINE", engines[knob[SOUND][2]]); return; }
  if (p == SOUND && !k && knob[SOUND][2] == 1) v = eno_menu[v];
  int was = page;
  page = p;
  if (v != knob[p][k]) set_control(k, v);
  e = text_cat(line, names[p][k]);
  *e++ = ' ';
  text_cat(e, value_text(k, val));
  page = was;
  remote_notice(pages[p], line);
}
static void remote_step_by(int p, int k, int d) { if (d) remote_set(p, k, remote_get(p, k) + d); }
static int remote_page_ok(int p) { return p != MIDI && p != BT && p != LEARN && page_available(p, knob[SOUND][2]); }

/* LEARN */
static void learn_start(int on)
{
  learn_on = (unsigned char)(on != 0); learn_have = 0; learn_tgt = -1; learn_t0 = fm1_ms;
  knob[LEARN][0] = learn_on;
  if (on) remote_notice("MIDI LEARN", "MOVE A CONTROL, TURN A KNOB");
}
static void learn_try(void)                     /* both halves: kept (the same message again takes the new knob) */
{
  char line[40], *e;
  int i, n = learn_count();
  if (!learn_have || learn_tgt < 0) return;
  for (i = 0; i < n; i++) if (learn_map[i].st == learn_st && learn_map[i].num == learn_num) break;
  if (i == n) {
    if (n >= LEARN_MAX) { learn_start(0); remote_notice("LEARN FULL (16)", "CLEAR ONE ON MIDI LEARN"); return; }
  }
  learn_map[i].st = learn_st; learn_map[i].num = learn_num; learn_map[i].tgt = (unsigned char)learn_tgt;
  learn_changed = 1;
  learn_start(0);
  knob[LEARN][1] = i;
  msg_text(notice_head, learn_st, learn_num);
  e = text_cat(line, "> ");
  target_text(e, learn_map[i].tgt);
  remote_notice(notice_head, line);
}
static void learn_pick(int p, int k)            /* LEARN: the FM-1's half (the knob's value untouched) */
{
  char t[32];
  if (!remote_page_ok(p)) { remote_notice("MIDI LEARN", "NOT ON THIS PAGE"); return; }
  learn_tgt = p * 4 + k; learn_t0 = fm1_ms;
  if (!learn_have) { target_text(t, learn_tgt); remote_notice("KNOB PICKED", t); }
  learn_try();
}
static void learn_pick_button(int t)            /* 1.25 b3 LEARN: REC, PLAY or SEQ (reverse) pressed on the FM-1 */
{
  char tx[32];
  learn_tgt = t; learn_t0 = fm1_ms;
  if (!learn_have) { target_text(tx, t); remote_notice("BUTTON PICKED", tx); }
  learn_try();
}
static unsigned learn_btn_ms[LEARN_MAX] POOLMEM;   /* when a learnt button last went down (a CC that toggles 127/0 counts each change) */
static void learn_clear(void)                   /* OCT+ on MIDI LEARN: Clear THIS or ALL */
{
  int n = learn_count(), i = bound(knob[LEARN][1], 0, n ? n - 1 : 0);
  if (!n) { remote_notice("MIDI LEARN", "NOTHING TO CLEAR"); return; }
  if (knob[LEARN][2]) { for (i = 0; i < LEARN_MAX; i++) learn_map[i].st = 0; remote_notice("MIDI LEARN", "ALL CLEARED"); }
  else {
    for (; i < LEARN_MAX - 1; i++) learn_map[i] = learn_map[i + 1];
    learn_map[LEARN_MAX - 1].st = 0;
    remote_notice("MIDI LEARN", "LINK CLEARED");
  }
  knob[LEARN][1] = bound(knob[LEARN][1], 0, learn_count() ? learn_count() - 1 : 0);
  learn_changed = 1;
}
static int learnt(unsigned st, unsigned a, unsigned b)   /* 1: a message LEARN knows, done */
{
  unsigned hi = st & 0xF0u, ch = st & 15u;
  for (int i = 0; i < LEARN_MAX && learn_map[i].st; i++) {
    const LearnSlot *l = &learn_map[i];
    unsigned lh = l->st & 0xF0u;
    if ((l->st & 15u) != ch) continue;
    if (l->tgt >= LT_REC) {                           /* 1.25 b3: a learnt transport button */
      int down, up, mine = (lh == 0x90u && (hi == 0x90u || hi == 0x80u) && l->num == a) || (lh == 0xB0u && hi == 0xB0u && l->num == a);
      if (!mine) continue;
      if (lh == 0x90u) { down = hi == 0x90u && b; up = !down; }
      else { down = b >= 64u; up = !down; if (up && fm1_ms - learn_btn_ms[i] > 300u) down = 1; }   /* a toggle (127, later 0): each change is a press */
      unsigned bit = l->tgt == LT_REC ? 1u << BTN_REC : 1u << BTN_PLAY;
      if (down) { learn_btn_ms[i] = fm1_ms;
        if (l->tgt == LT_REVERSE) { post(EV_REVERSE, 0, 0); remote_notice("TAPE", "REVERSE"); }
        else { vbtn_edge |= bit; if (up) vbtn_rel |= bit; } }
      else if (up && l->tgt == LT_REC) vbtn_rel |= bit;
      return 1;
    }
    int p = l->tgt >> 2, k = l->tgt & 3;
    if (lh == 0x90u && (hi == 0x90u || hi == 0x80u) && l->num == a) {
      if (hi == 0x90u && b && remote_page_ok(p)) {    /* a button: a choice steps on, a level jumps between its ends */
        int lo = remote_lo(p, k), top = remote_hi(p, k), v = remote_get(p, k);
        remote_set(p, k, top - lo <= 8 ? (v >= top ? lo : v + 1) : (v > lo + (top - lo) / 2 ? lo : top));
      }
      return 1;
    }
    if ((lh == 0xB0u && hi == 0xB0u && l->num == a) || (lh == 0xE0u && hi == 0xE0u)) {
      if (remote_page_ok(p)) {
        int lo = remote_lo(p, k), top = remote_hi(p, k);
        remote_set(p, k, lo + ((int)b * (top - lo) + 63) / 127);
      }
      return 1;
    }
  }
  return 0;
}

/* the SMK-25 */
static void smk_button(unsigned what)           /* 1 play, 2 stop, 3 record, 4 back, 5 forward */
{
  switch (what) {
  case 1: if (transport == STOP) { vbtn_edge |= 1u << BTN_PLAY; remote_notice("TAPE", "PLAY"); } break;
  case 2: if (transport != STOP) { vbtn_edge |= 1u << BTN_PLAY; remote_notice("TAPE", "STOP"); } break;
  case 3: vbtn_edge |= 1u << BTN_REC; vbtn_rel |= 1u << BTN_REC; remote_notice("TAPE", "REC"); break;
  case 4: case 5: recall_program(bound(program + (what == 5 ? 1 : -1), 0, PROGRAM_COUNT - 1)); break;
  default: break;
  }
}
static void smk_sysex_byte(unsigned b)
{
  if (b == 0xF0u) smk_nsx = 0;
  if (smk_nsx < sizeof smk_sx) smk_sx[smk_nsx++] = (uint8_t)b;
  if (b != 0xF7u) return;
  if (smk_nsx >= 6u && smk_sx[1] == 0x7Fu && smk_sx[3] == 0x06u) {   /* MMC: 02 play, 01 stop, 06 record, 05 rewind, 04 forward */
    unsigned c = smk_sx[4];
    smk_button(c == 2u || c == 3u ? 1u : c == 1u || c == 9u ? 2u : c == 6u ? 3u : c == 5u ? 4u : c == 4u ? 5u : 0u);
  } else if (smk_nsx >= 6u && smk_sx[1] == 0x35u && smk_sx[2] == 0x59u && smk_sx[5]) {   /* the SMK-25 II's buttons */
    unsigned id = smk_sx[4];
    smk_button(id == 0x5Eu ? 1u : id == 0x5Du ? 2u : id == 0x5Fu ? 3u : id == 0x5Bu ? 4u : id == 0x5Cu ? 5u : 0u);
  }
  smk_nsx = 0;
}
static void smk_sysex_pkt(unsigned pkt)         /* a USB-MIDI style SysEx packet from Bluetooth: cin 4-7 */
{
  unsigned cin = pkt & 15u, nb = cin == 4u || cin == 7u ? 3u : cin == 6u ? 2u : 1u;
  if (!smk_on(1)) return;
  for (unsigned k = 0; k < nb; k++) smk_sysex_byte((pkt >> (8u + 8u * k)) & 0xFFu);
}
static const unsigned char smk_knob_target[4][2] = {{AMP,3}, {PLATE,0}, {HOME,1}, {HOME,2}};   /* INSTR level, PLATE Mix, TAPE FDBK, Send */
static const unsigned char smk_pages[8] = {HOME, SOUND, ART, PLATE, ENV, LFO, MATRIX, LEVELS};
static void smk_knob(unsigned i, int d, unsigned v, int rel)
{
  unsigned j = i & 7u;
  int p = j < 4u ? page : smk_knob_target[j - 4u][0], k = j < 4u ? (int)j : smk_knob_target[j - 4u][1];
  if (j < 4u && (naming || !remote_page_ok(p))) { remote_notice("SMK-25", "KNOBS 1-4: OPEN A SOUND PAGE"); return; }
  if (j < 4u) { int tp, tk; mirror(p, k, &tp, &tk); p = tp; k = tk; }   /* 1.25 b2: INSTRUMENT Transp., LOOP, LEVELS */
  if (!rel) {                                   /* absolute 0..127: the turn since the last value, the ends the ends */
    if (!(smk_kseen >> i & 1u)) { smk_kseen |= (uint16_t)(1u << i); smk_kv[i] = (uint8_t)v; return; }
    d = (int)v - (int)smk_kv[i];
    smk_kv[i] = (uint8_t)v;
    int lo = remote_lo(p, k), top = remote_hi(p, k);
    if (v == 0u || v == 127u) { remote_set(p, k, v ? top : lo); return; }
    if (!d) return;
    int st = d * (top - lo) / 127;
    d = st ? st : d > 0 ? 1 : -1;
  }
  remote_step_by(p, k, d);
}
static void smk_pad(unsigned n, int down)       /* 0..15 */
{
  if (n == 3u) {                                /* ERASE: held 1 s */
    if (down) { smk_erase_t = fm1_ms | 1u; remote_notice("ERASE", "HOLD THE PAD 1 S"); }
    else smk_erase_t = 0;
    return;
  }
  if (!down) return;
  switch (n) {
  /* 1.26: REC and PLAY are the SMK-25's own transport buttons now. Pad 5 (bottom left) latches the piano's
   * sustain (as CC 64 held down), pad 6 mutes and unmutes the external signal (EXT. SIGNAL) */
  case 0: pedal_cc = !pedal_cc; remote_notice("SUSTAIN", pedal_cc ? "ON" : "OFF"); break;
  case 1: ext_mute = !ext_mute; remote_notice("EXT. SIGNAL", ext_mute ? "MUTED" : "ON"); break;
  case 2: post(EV_REVERSE, 0, 0); remote_notice("TAPE", "REVERSE"); break;
  case 4: v_hold = 1; break;
  case 5:
    if (!page_available(ARP, knob[SOUND][2])) { remote_notice("ARP", "NOT IN THIS ENGINE"); break; }
    { static unsigned char arp_last = 1;
      if (knob[ARP][0]) { arp_last = (unsigned char)knob[ARP][0]; remote_set(ARP, 0, 0); }
      else remote_set(ARP, 0, arp_last); }
    break;
  case 6: case 7: remote_set(SOUND, 2, knob[SOUND][2] + (n == 7u ? 1 : -1)); break;
  default:
    if (n >= 8u && n < 16u) {
      int p = smk_pages[n - 8u];
      if (p == MATRIX && !page_available(MATRIX, knob[SOUND][2])) p = LFO2;   /* FRIPP's modulation page */
      naming = 0; page = p; intro = 0;
    }
    break;
  }
}
static int smk_in(unsigned st, unsigned a, unsigned b)   /* 1: the profile took it */
{
  unsigned hi = st & 0xF0u;
  if ((st & 15u) == 9u && (hi == 0x90u || hi == 0x80u) && a >= 36u && a <= 51u) {   /* the pads (8, two banks) */
    smk_pad(a - 36u, hi == 0x90u && b);
    return 1;
  }
  if (hi == 0xB0u && a >= 91u && a <= 94u) {     /* 1.25 b5: the SMK-25's transport as CCs (seen by Mario: STOP = CC 93),
                                                   the same numbers as its SysEx: 91 <<, 92 >>, 93 STOP, 94 PLAY; REC comes as SysEx */
    /* 1.25 b6: Mario's SMK-25 sends B0 5E 00 / B0 5D 00 (value 0) for each press. A press is 127, or a 0 that is not
     * the release of a 127 sent within the last second (a momentary 127/0 button acts once, a 0-only button every time) */
    static unsigned char tv[4]; static unsigned tt[4];
    unsigned j = a - 91u, press = b >= 64u || !(tv[j] >= 64u && fm1_ms - tt[j] < 1000u);
    tv[j] = (unsigned char)b; tt[j] = fm1_ms;
    if (press) smk_button(a == 94u ? 1u : a == 93u ? 2u : a == 91u ? 4u : 5u);
    return 1;
  }
  if (hi == 0xB0u && a >= 2u && a < 120u && a != 7u && a != 10u && a != 11u && a != 64u) {
    /* 1.25 b4: a button (PLAY, STOP... send 127 and 0) never sets where the knobs start: in b3 STOP, a few CCs
     * below the knobs, became knob 1 and PLAY knob 2, and the real knobs fell outside the block */
    int button = b == 0u || b == 127u;
    if (!button && (smk_base == 0xFFu || (a < smk_base && smk_base - a < 16u))) { smk_base = (uint8_t)a; smk_kseen = 0; smk_abs = 0; }
    if (smk_base == 0xFFu || a < smk_base || a >= smk_base + 16u) {
      if (button && b) { char t[24]; msg_text(t, st, a); remote_notice("SMK-25 BUTTON", t); }   /* tell its number */
      return button;                            /* taken: an unknown button changes nothing */
    }
    unsigned i = a - smk_base;
    int rel, d = 0;
    /* absolute, or an encoder's steps: the last values all near 0 / 127 or near 64. A knob known absolute (a value
     * outside those bands seen) stays so while its values change: an absolute knob never sends the same value twice */
    if (smk_abs >> i & 1u && b != smk_kv[i]) smk_relc[i] = 0;
    else if ((b >= 1u && b <= 3u) || (b >= 125u && b <= 127u)) smk_relc[i] = (uint8_t)(smk_relc[i] < 4u ? smk_relc[i] + 1u : 4u) | (smk_relc[i] & 0x80u);
    else if (b >= 61u && b <= 67u && b != 64u) smk_relc[i] = (uint8_t)((smk_relc[i] & 0x80u ? (smk_relc[i] & 0x7Fu) : 0u) < 4u ? ((smk_relc[i] & 0x7Fu) + 1u) | 0x80u : 0x84u);
    else smk_relc[i] = 0;
    rel = (smk_relc[i] & 0x7Fu) >= 3u;
    if (rel) smk_abs &= (uint16_t)~(1u << i);
    else if (!(smk_relc[i] & 0x7Fu) && b > 3u && b < 125u && (b < 61u || b > 67u)) smk_abs |= (uint16_t)(1u << i);
    if (rel) d = smk_relc[i] & 0x80u ? (int)b - 64 : b < 64u ? (int)b : (int)b - 128;
    if (rel || !(smk_relc[i] & 0x7Fu)) smk_knob(i, d, b, rel);
    else smk_kv[i] = (uint8_t)b;
    if (rel) smk_kv[i] = (uint8_t)b;
    return 1;
  }
  return 0;                                     /* keys, strips, pedal: as any MIDI */
}
static int remote_midi(unsigned src, unsigned st, unsigned a, unsigned b)   /* 1: LEARN or the profile took it */
{
  unsigned hi = st & 0xF0u;
  if (learn_on && ((hi == 0xB0u && a < 120u) || (hi == 0x90u && b) || hi == 0xE0u)) {   /* LEARN: the controller's half */
    learn_st = (unsigned char)st; learn_num = (unsigned char)(hi == 0xE0u ? 0u : a); learn_have = 1; learn_t0 = fm1_ms;
    if (learn_tgt < 0) { char t[24]; msg_text(t, st, learn_num); remote_notice("HEARD", t); }
    learn_try();
    return 1;
  }
  if (learn_on && (hi == 0x80u || hi == 0x90u)) return 1;
  if (learnt(st, a, b)) return 1;
  return smk_on(src) && smk_in(st, a, b);
}
static void remote_step(void)                   /* app_step: LEARN's time out, the ERASE pad */
{
  if (learn_on && fm1_ms - learn_t0 > 30000u) { learn_start(0); remote_notice("MIDI LEARN", "TIMED OUT"); }
  if (smk_erase_t && fm1_ms - smk_erase_t >= 1000u) { smk_erase_t = 0; post(EV_CLEAR_REC, 0, 0); remote_notice("ERASE", "ALL ERASED"); }
  { static int was; int now = smk_live(); if (now != was) { was = now; smk_fresh(); } }
}
