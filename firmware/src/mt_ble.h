/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 central and MIDI packet queues adapted from VIRGO / GRANA. */
/* 1.25: the remembered Bluetooth controller, Radio AUTO and the LEARN profile: a 28-byte settings record of its own */
typedef struct { unsigned char ok, rand, autoon, profile, addr[6]; char name[16]; unsigned char midi_vel, vel_curve; } BtMem;   /* 1.25 b2: KEYS MIDI Vel (0 DYN) and Curve (0 LINEAR, 1 HARD, 2 SOFT) */
static BtMem btm;
static int btm_changed;
static unsigned bt_in_count, bt_last;           /* MIDI messages from the controller and the last one (the BLE MIDI page) */
static int name_has_smk(const char *n){for(;n[0] && n[1] && n[2];n++)if((n[0]|32)=='s' && (n[1]|32)=='m' && (n[2]|32)=='k')return 1;return 0;}
#if !defined(GRANA_WEB) && !defined(DINGHY_HOST)
#define BLE_DEVICE_NAME "Mariotronics"
#define FELUCCA_BLE_CENTRAL 1
#define RING_PUBLISH_BT() __asm__ volatile("" ::: "memory")
static struct { uint8_t flat; } dualcfg;
#include "ble/ble_stack.c"
#include "ble/ble_vm.c"
#define BTQ 32u                                /* 1.25: 64 -> 32 (RAM for LEARN and the SMK-25) */
static uint32_t bt_in_q[BTQ], bt_out_q[BTQ], bt_out_ms[BTQ];
static volatile uint32_t bti_w, bti_r, bto_w, bto_r;
static volatile uint8_t bt_out_on, bt_lost;
static uint8_t bt_was_conn, bt_up, radio_on, scanning;
static uint32_t scan_at;
static struct ble_scan_tab bt_found;
static const char *bt_status="Radio off";
BLE_API void ble_app_state(void)                /* the BLE interrupts, or the main loop with them held */
{
    uint8_t c = (uint8_t)ble_connected();
    bt_out_on = (uint8_t)ble_midi_ready();
    if (!bt_out_on) bto_r = bto_w;
    if (bt_was_conn && !c) bt_lost = 1;
    bt_was_conn = c;
}
BLE_API int ble_app_midi_peek(uint32_t *pkt, uint32_t *t_ms)
{
    if (bto_r == bto_w) return 0;
    RING_PUBLISH_BT();
    *pkt = bt_out_q[bto_r % BTQ];
    *t_ms = bt_out_ms[bto_r % BTQ];
    return 1;
}
BLE_API void ble_app_midi_pop(void) { RING_PUBLISH_BT(); bto_r++; }
BLE_API void ble_app_bond(const uint8_t rand[8], uint16_t ediv, const uint8_t ltk[16]) { (void)rand, (void)ediv, (void)ltk; }   /* (a computer bonding to GRANA: not kept) */
BLE_API void ble_app_peer_id(const uint8_t irk[16], const uint8_t addr[6], uint8_t addr_rand) { (void)irk, (void)addr, (void)addr_rand; }
BLE_API void ble_app_central_keys(const struct ble_keys *keys) { (void)keys; }
BLE_API void ble_app_midi_in(uint32_t pkt, uint16_t ts, uint16_t last_ts)
{
    uint32_t cin = pkt & 15u, st = (pkt >> 8) & 0xFFu;
    (void)ts, (void)last_ts;
    if (!(cin >= 4u && cin <= 0xEu) && !(cin == 0xFu && (st == 0xF8u || (st >= 0xFAu && st <= 0xFCu)))) return;   /* 1.25: SysEx too (the SMK-25's transport) */
    if (bti_w - bti_r >= BTQ) return;
    bt_in_q[bti_w % BTQ] = pkt;
    RING_PUBLISH_BT();
    bti_w++;
}
static int bt_send(uint32_t st, uint32_t d1, uint32_t d2)   /* the main loop: one message to the controller -> 1 queued */
{
    if (!bt_out_on || bto_w - bto_r >= BTQ - 2u) return 0;
    bt_out_q[bto_w % BTQ] = (st >> 4) | st << 8 | (d1 & 0x7Fu) << 16 | (d2 & 0x7Fu) << 24;
    bt_out_ms[bto_w % BTQ] = fm1_ms;
    RING_PUBLISH_BT();
    bto_w++;
    return 1;
}


static int radio_read(void *ctx,uint32_t pos,uint8_t *dst,uint32_t n) {
    (void)ctx; return flash_ok ? st_read(pos,dst,n) : -1;
}
static int radio_power(int on) {
    if (on && !bt_up) {
        struct ble_vm_info vm;
        struct ble_rf_trims trims;
        if (!ble_vm_scan(radio_read,0,&vm,&trims,0,0)) {bt_status="No RF calibration";return 0;}
        uint8_t addr[6];
        uint32_t irq=irq_save();
        fm1_guard_unlock_top();ble_hw_wl82_attach();fm1_guard_lock_top();
        int random=ble_hw_addr(addr);ble_init(addr,random);ble_hw_wl82_start(&trims);
        irq_restore(irq);bt_up=1;
    }
    if (bt_up) {
        fm1_ble_irqs_hold(1);
        if (!on) {ble_ll_scan(0);ble_central_cancel();scanning=0;bti_r=bti_w;bt_lost=1;}
        ble_enable(on);fm1_ble_irqs_hold(!on);   /* 1.20: with the radio off its interrupts stay off (Wi-Fi shares the radio) */
    }
    radio_on=on;bt_status=on?"Radio on":"Radio off";return on;
}
/* 1.25, as GRANA: Device lists the remembered controller (row 0), the BLE-MIDI devices found, SCAN and FORGET; OCT+
   acts on the row. A chosen device is remembered and connected to again by itself (8 s initiating, 2 s pause; after
   every third failure 6 s of scanning for its name, in case its address changed). */
static uint8_t radio_row_reset;                 /* Device back to row 0 (connected to, or forgotten) */
static uint8_t rescan, bt_tries, bt_rescan_at, bt_was_cs, bt_fail;
static uint32_t bt_try_t0, bt_wait_t0;
static unsigned radio_found(uint8_t idx[BLE_SCAN_N]) { return radio_on ? ble_scan_list(&bt_found,idx) : 0; }
static int radio_rows(void) { uint8_t idx[BLE_SCAN_N]; return (int)radio_found(idx)+3; }   /* remembered, found, SCAN, FORGET */
static void radio_scan(int on, int by_name) {
    fm1_ble_irqs_hold(1);
    if (on) { ble_central_cancel(); ble_scan_clear(&bt_found); }
    ble_ll_scan(on);
    fm1_ble_irqs_hold(0);
    scanning=(uint8_t)on; rescan=(uint8_t)(on && by_name); scan_at=fm1_ms;
}
static void radio_drop(void) { fm1_ble_irqs_hold(1); ble_central_cancel(); fm1_ble_irqs_hold(0); }
static const char *radio_action(int row) {     /* OCT+ on BLE MIDI -> what happened (the notice) */
    uint8_t idx[BLE_SCAN_N]; unsigned n=radio_found(idx);
    if (!radio_on) return "TURN THE RADIO ON (K1)";
    if (row<=0) {
        if (!btm.ok) { radio_scan(1,0); return "SCANNING FOR 10 S"; }
        if (ble_midi_ready()) return "ALREADY CONNECTED";
        if (scanning) radio_scan(0,0);
        bt_wait_t0=bt_try_t0=0; bt_tries=0; return "CONNECTING";
    }
    if ((unsigned)row<=n) {
        const struct ble_found *d=&bt_found.e[idx[row-1]];
        for (int i=0;i<6;i++) btm.addr[i]=d->addr[i];
        btm.rand=d->addr_rand; btm.ok=1;
        for (unsigned i=0;i<sizeof btm.name;i++) btm.name[i]=i+1<sizeof btm.name && i<BLE_NAME_MAX?d->name[i]:0;
        btm_changed=1;
        if (scanning) radio_scan(0,0);
        radio_drop();
        bt_wait_t0=bt_try_t0=0; bt_tries=0; bt_fail=0;
        radio_row_reset=1;
        return "CONNECTING";
    }
    if ((unsigned)row==n+1u) { radio_scan(1,0); return "SCANNING FOR 10 S"; }
    if (!btm.ok) return "NOTHING TO FORGET";
    btm.ok=0; btm.name[0]=0; btm_changed=1; bt_tries=0; bt_fail=0;
    if (scanning) radio_scan(0,0);
    radio_drop(); radio_row_reset=1;
    return "DEVICE FORGOTTEN";
}
static const char *radio_name(int row) {       /* the Device knob's row */
    uint8_t idx[BLE_SCAN_N]; unsigned n=radio_found(idx);
    if (row<=0) return btm.ok ? (btm.name[0]?btm.name:"REMEMBERED") : "NONE";
    if ((unsigned)row<=n) { const struct ble_found *d=&bt_found.e[idx[row-1]]; return d->name[0]?d->name:"UNNAMED"; }
    return (unsigned)row==n+1u ? "SCAN" : "FORGET";
}
static const char *radio_hint(int row) {
    uint8_t idx[BLE_SCAN_N]; unsigned n=radio_found(idx);
    if (!radio_on) return "K1: RADIO ON";
    if (row<=0) return !btm.ok ? "OCT+: SCAN" : ble_midi_ready() ? "K2: OTHER DEVICES" : "OCT+: CONNECT NOW";
    return (unsigned)row<=n ? "OCT+: CONNECT" : (unsigned)row==n+1u ? "OCT+: SCAN" : "OCT+: FORGET";
}
static const char *radio_fail_text(void) {
    static const char *const why[]={"","LINK LOST","NO MIDI SERVICE","PAIRING FAILED","REFUSED","GATT ERROR","NEEDS A PASSKEY","KEY REFUSED","NEEDS PAIRING","NOT ANSWERING"};
    return why[bt_fail<10?bt_fail:0];
}
static void radio_poll(void) {
    if (!radio_on) return;
    if (scanning) {
        uint8_t pdu[39];uint16_t rssi;unsigned n;
        while ((n=ble_ll_scan_take(pdu,&rssi))) ble_scan_add(&bt_found,pdu,n,rssi,fm1_ms);
        if (rescan && fm1_ms-scan_at>=6000) {    /* the remembered one by its name: where it is now */
            uint8_t idx[BLE_SCAN_N]; unsigned nf=ble_scan_list(&bt_found,idx);
            radio_scan(0,0);
            for (unsigned i=0;i<nf;i++) {
                const struct ble_found *d=&bt_found.e[idx[i]]; unsigned j=0;
                while (j<BLE_NAME_MAX && d->name[j] && d->name[j]==btm.name[j]) j++;
                if (btm.name[0] && d->name[j]==btm.name[j]) {
                    for (int k=0;k<6;k++) btm.addr[k]=d->addr[k];
                    btm.rand=d->addr_rand; btm_changed=1; break;
                }
            }
            bt_wait_t0=0;
        } else if (!rescan && fm1_ms-scan_at>=10000) radio_scan(0,0);
    }
    if (ble_midi_ready()) { bt_tries=0; bt_fail=0; bt_try_t0=0; bt_was_cs=ble_central_state(); return; }
    if (!btm.ok || scanning) return;
    uint8_t cs=ble_central_state();
    if (cs==BLE_CS_CONNECTING && bt_try_t0 && fm1_ms-bt_try_t0>8000u) {
        radio_drop(); bt_try_t0=0; bt_wait_t0=fm1_ms|1u; bt_fail=9;
    } else if (cs==BLE_CS_IDLE && bt_was_cs!=BLE_CS_IDLE) {   /* an attempt ended without MIDI: why */
        uint8_t f=ble_central_fail(); if (f) bt_fail=f;
        bt_try_t0=0; bt_wait_t0=fm1_ms|1u;
    } else if (cs==BLE_CS_IDLE && bt_tries>=3 && bt_tries%3==0 && bt_tries!=bt_rescan_at && (!bt_wait_t0 || fm1_ms-bt_wait_t0>2000u)) {
        bt_rescan_at=bt_tries; radio_scan(1,1);
    } else if (cs==BLE_CS_IDLE && (!bt_wait_t0 || fm1_ms-bt_wait_t0>2000u)) {
        struct ble_peer peer={0};
        for (int i=0;i<6;i++) peer.addr[i]=btm.addr[i];
        peer.addr_rand=btm.rand;
        fm1_ble_irqs_hold(1); int ok=ble_central_connect(&peer); fm1_ble_irqs_hold(0);
        bt_wait_t0=0;
        if (ok) { bt_try_t0=fm1_ms|1u; if (bt_tries<255) bt_tries++; } else bt_wait_t0=fm1_ms|1u;
    }
    bt_was_cs=ble_central_state();
}
static const char *radio_state(void) {         /* the big word on BLE MIDI */
    if (!radio_on) return bt_status[0]=='N' ? "NO RF CALIBRATION" : "RADIO OFF";
    if (ble_midi_ready()) return "CONNECTED";
    if (scanning) return rescan ? "LOOKING FOR IT" : "SCANNING";
    if (btm.ok) return bt_tries>1 ? "RETRYING" : "CONNECTING";
    return "RADIO ON";
}
static int radio_linked(void) { return radio_on && ble_midi_ready(); }
#endif
