/* SPDX-License-Identifier: GPL-3.0-only
 * Mariotronics 1.25: MIDI LEARN's table and texts, and the MIDI LEARN and BLE MIDI screens. The logic (what a
 * message does) is in mt_remote.h. */
enum { LEARN_MAX = 16, LT_REC = 200, LT_PLAY, LT_REVERSE };   /* 1.25 b3: transport buttons as LEARN targets */
typedef struct { unsigned char st, num, tgt; } LearnSlot;   /* st: the status (kind and channel), 0 empty; tgt: page*4+knob */
static LearnSlot learn_map[LEARN_MAX];                       /* 48 bytes: a settings record of its own */
static unsigned char learn_on, learn_have, learn_st, learn_num;
static int learn_tgt = -1, learn_changed;
static unsigned learn_t0;
static int learn_count(void) { int n = 0; while (n < LEARN_MAX && learn_map[n].st) n++; return n; }
static char *text_cat(char *d, const char *s) { while (*s) *d++ = *s++; *d = 0; return d; }
static char *msg_text(char *s, unsigned st, unsigned num)    /* "CC 21 CH1", "NOTE C4 CH1", "BEND CH1" */
{
  static const char *const nn[12] = {"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
  unsigned hi = st & 0xF0u;
  char n[8];
  s = text_cat(s, hi == 0xB0u ? "CC " : hi == 0xE0u ? "BEND" : "NOTE ");
  if (hi == 0xB0u) { number(n, (int)num); s = text_cat(s, n); }
  else if (hi != 0xE0u) { s = text_cat(s, nn[num % 12u]); number(n, (int)num / 12 - 1); s = text_cat(s, n); }
  s = text_cat(s, " CH");
  number(n, (int)(st & 15u) + 1);
  return text_cat(s, n);
}
static char *target_text(char *s, int tgt)                    /* "PLATE Mix" */
{
  if (tgt >= LT_REC) return text_cat(s, tgt == LT_REC ? "TAPE REC" : tgt == LT_PLAY ? "TAPE PLAY" : "TAPE REVERSE");
  int p = tgt >> 2, k = tgt & 3;
  if (p == SOUND && k == 2) return text_cat(s, "ENGINE");
  s = text_cat(s, pages[p]);
  *s++ = ' ';
  return text_cat(s, names[p][k]);
}
static char notice_head[24];
static void remote_notice(const char *head, const char *line)  /* the gold and silver lines over the page, 1.4 s */
{
  unsigned i = 0;
  if (head != notice_head) { while (head && head[i] && i < sizeof notice_head - 1u) { notice_head[i] = head[i]; i++; } notice_head[i] = 0; }
  for (i = 0; line && line[i] && i < sizeof notice_line - 1u; i++) notice_line[i] = line[i];
  notice_line[i] = 0;
  program_notice = notice_head; program_notice_time = fm1_ms; notice_own = 1;
}
static int smk_live(void);                                   /* the SMK-25 profile is acting now */
static void learn_view(void)
{
  char a[40], *e;
  int n = learn_count(), slot = bound(knob[LEARN][1], 0, n ? n - 1 : 0);
  lettering(120, 7, "MIDI LEARN", gold, 0);
  if (learn_on) {
    lettering(120, 34, "LISTENING", gold, 0);
    e = text_cat(a, "CONTROL: ");
    if (learn_have) msg_text(e, learn_st, learn_num); else text_cat(e, "MOVE ONE");
    lettering(120, 58, a, learn_have ? gold : silver, 0);
    e = text_cat(a, "KNOB: ");
    if (learn_tgt >= 0) target_text(e, learn_tgt); else text_cat(e, "TURN ONE");
    lettering(120, 80, a, learn_tgt >= 0 ? gold : silver, 0);
  } else {
    e = a;
    if (n) { char t[8]; number(t, n); e = text_cat(a, t); text_cat(e, " OF 16 LEARNED"); }
    else text_cat(a, "NOTHING LEARNED YET");
    lettering(120, 34, a, silver, 0);
    if (n) {
      char t[8]; number(t, slot + 1);
      e = text_cat(text_cat(a, t), "  ");
      msg_text(e, learn_map[slot].st, learn_map[slot].num);
      lettering(120, 58, a, gold, 0);
      e = text_cat(a, "> ");
      target_text(e, learn_map[slot].tgt);
      lettering(120, 80, a, gold, 0);
    } else lettering(120, 64, "K1 ON, THEN MOVE BOTH", metal, 0);
  }
  lettering(120, 104, btm.profile == 2 ? "SMK-25 PROFILE OFF" : smk_live() ? "SMK-25 PROFILE: ACTIVE" :
                      btm.profile == 1 ? "SMK-25 PROFILE: ON" : "SMK-25 PROFILE: AUTO", btm.profile == 2 ? metal : silver, 0);
  lettering(120, 124, learn_on ? "MOVE BOTH, ANY ORDER" : n ? (knob[LEARN][2] ? "OCT+: CLEAR ALL" : "OCT+: CLEAR THIS") : "SEE THE EDITOR'S HELP", metal, 0);
}
static void bt_view(void)
{
  lettering(120, 7, "BLUETOOTH MIDI", gold, 0);
#if !defined(GRANA_WEB) && !defined(DINGHY_HOST)
  char a[40], t[8], *e;
  const char *st = radio_state();
  int linked = radio_linked();
  lettering(120, 34, st, linked ? RGB(90,175,226) : silver, 0);
  a[0] = 0;
  if (scanning && !rescan) { uint8_t idx[BLE_SCAN_N]; number(t, (int)ble_scan_list(&bt_found, idx)); text_cat(text_cat(a, t), " FOUND, 10 S"); }
  else if (btm.ok) text_cat(a, btm.name[0] ? btm.name : "REMEMBERED DEVICE");
  else if (radio_on) text_cat(a, "NO DEVICE YET");
  lettering(120, 58, a, linked ? gold : silver, 0);
  a[0] = 0;
  if (linked) {                                   /* 1.25 b3: the last message too, in hex */
    static const char hx[] = "0123456789ABCDEF";
    e = text_cat(a, smk_live() ? "SMK-25 IN " : "IN "); number(t, (int)bt_in_count); e = text_cat(e, t);
    if (bt_last) for (int i = 0; i < 3; i++) { unsigned v = (bt_last >> (8 + 8 * i)) & 255u; *e++ = ' '; *e++ = hx[v >> 4]; *e++ = hx[v & 15]; *e = 0; }
  }
  else if (radio_on && btm.ok && bt_fail && !scanning) text_cat(a, radio_fail_text());
  else if (radio_on && knob[BT][0] == 2) text_cat(a, "RECONNECTS AT POWER-ON");
  lettering(120, 80, a, metal, 0);
  e = text_cat(a, "K2: ");
  text_cat(e, radio_name(knob[BT][1]));
  if (radio_on) lettering(120, 102, a, silver, 0);
  lettering(120, 124, radio_hint(knob[BT][1]), gold, 0);
#else
  lettering(120, 58, "ON THE FM-1 ONLY", silver, 0);
#endif
}
static void bt_corner(void)                     /* a small rune left of the battery: blue when linked */
{
#if !defined(GRANA_WEB) && !defined(DINGHY_HOST)
  if (!radio_on) return;
  uint16_t c = radio_linked() ? RGB(90,175,226) : metal;
  cv_rect(197, 1, 14, 13, ink);
  cv_line(203, 2, 203, 12, c); cv_line(203, 2, 206, 5, c); cv_line(206, 5, 200, 10, c);
  cv_line(203, 12, 206, 9, c); cv_line(206, 9, 200, 4, c);
#endif
}
