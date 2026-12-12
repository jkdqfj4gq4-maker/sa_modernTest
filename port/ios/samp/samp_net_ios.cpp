#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <math.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "sampdll/net/raknet_client_adapter.h"

static void *g_c = 0;
static int g_started = 0, g_tick = 0, g_step = 0;
static double g_t0 = 0, g_start0 = 0;
static char g_chat[8][256];
static char g_status[200] = "SAMP: starting";
static samp_raknet_join_profile g_jp;
static samp_raknet_rpc_probe_snapshot *g_snap = 0;
extern "C" void samp_ios_crumb(const char *t);
static uint32_t g_ctl_seq = 0, g_cam_seq = 0;
static int g_ctl_new = -1, g_cam_new = 0, g_was_conn = 0;

static double Now()
{
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static void Start()
{
    char host[128] = "94.23.145.137", nick[32] = "IosPlayer";
    int port = 7776;
    const char *home = getenv("HOME");
    char path[512];
    snprintf(path, sizeof(path), "%s/Documents/samp.ini", home ? home : ".");
    FILE *f = fopen(path, "r");
    if (f)
    {
        char line[256];
        while (fgets(line, sizeof(line), f))
        {
            char *e = strchr(line, '=');
            if (!e) continue;
            *e++ = 0;
            char *v = e;
            v[strcspn(v, "\r\n")] = 0;
            while (*v == ' ') v++;
            char *k = line;
            while (*k == ' ') k++;
            if (!strncmp(k, "host", 4)) snprintf(host, sizeof(host), "%s", v);
            else if (!strncmp(k, "port", 4)) port = atoi(v);
            else if (!strncmp(k, "nick", 4)) snprintf(nick, sizeof(nick), "%s", v);
        }
        fclose(f);
    }
    char ip[64];
    snprintf(ip, sizeof(ip), "%s", host);
    addrinfo hints, *res = 0;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    if (getaddrinfo(host, 0, &hints, &res) == 0 && res)
    {
        inet_ntop(AF_INET, &((sockaddr_in *)res->ai_addr)->sin_addr, ip, sizeof(ip));
        freeaddrinfo(res);
    }
    if (samp_raknet_client_create(&g_c) != 0 || !g_c)
    {
        snprintf(g_status, sizeof(g_status), "SAMP: client create failed");
        g_c = 0;
        return;
    }
    samp_raknet_client_set_password(g_c, "");
    samp_raknet_client_connect(g_c, ip, (uint16_t)port, 0, 5);
    memset(&g_jp, 0, sizeof(g_jp));
    snprintf(g_jp.nickname, sizeof(g_jp.nickname), "%s", nick);
    snprintf(g_jp.client_version, sizeof(g_jp.client_version), "0.3.7-R5");
    g_jp.netgame_version = 4057;
    g_jp.mod_byte = 1;
    g_snap = (samp_raknet_rpc_probe_snapshot *)calloc(1, sizeof(*g_snap));
    g_t0 = Now();
    g_start0 = g_t0;
    snprintf(g_status, sizeof(g_status), "SAMP: connecting to %s:%d as %s", ip, port, nick);
}


struct SampRP { int active; int skin; float pos[3]; float rot; int health; int armour; };
static SampRP g_rp[1000];
static int g_rpWeapon[1000], g_rpKeys[1000];
static samp_raknet_remote_aim_sync g_rpAim[1000];
static unsigned char g_rpTag[1000];
static uint32_t g_tagSeq = 0;
static uint32_t g_ev_seq = 0, g_mv_seq = 0, g_pos_seq = 0;
static int g_spawned = 0, g_lp_dirty = 0;
static float g_lp[4];
static float g_tgt[4];
static int g_tgt_on = 0, g_world = 0;
static double g_tgt_until = 0, g_tgt_next = 0;
static void SampSpawnWeapons(const char *why);

// LIFECYCLE (libsamp remote_player_compat_apply_event): generation + reason per remote player
extern "C" void samp_ios_crumb(const char *);
#ifndef SAMP_RAKNET_REMOTE_PLAYER_ACTION_DEATH
#define SAMP_RAKNET_REMOTE_PLAYER_ACTION_DEATH 3u
#endif
static unsigned g_rpGen[1000]; static const char *g_rpWhy[1000]; static int g_rpMiss;

// STEP4 vehicle pool (libsamp vehicle_events ring, remote driver and passenger syncs)
struct SampVeh { int active; int model; float pos[3]; float rot; float health; int c1, c2; float q[4]; int hasQ; float spd[3]; double at; int dirty; };
static SampVeh g_veh[2000];
// STEP_VEH_STATE: server vehicle state; SampGame.inc applies it. -1 = the server has not set it.
struct SampVehState
{
    int engine, lights, doors, interior, paintjob, tyres, trailer, objective;
    unsigned panel, door, light, mask, ages;
    int comp[4], ncomp;
};
static SampVehState g_vs[2000];
// STEP_MOVE_V1: forced movement requests handed to SampGame.inc (kind 0 find-Z, 1 player velocity, 2 remove from vehicle, 3 vehicle velocity)
static float g_fm[4][4];
static int g_fmPend[4];
// STEP_CAM_V1: commands for the game side, in arrival order. kind 1 set camera position (RPC 157), 2 point camera (RPC 158, a = switch style),
// 3 attach to object (a = object), 4 interpolate (a = 1 position / 0 look at, b = ms, f = from[3] to[3]), 5 spectate toggle (a),
// 6 spectate player (a id, b mode), 7 spectate vehicle (a id, b mode), 8 game mode restart, 9 session reset
struct SampCamCmd { int kind, a, b; float f[6]; };
static SampCamCmd g_camQ[1100];
static int g_camQn = 0, g_camQh = 0;
static void SampCamPush(int kind, int a, int b, const float *f, int nf)
{
    if (g_camQn >= 1100) return;
    SampCamCmd &c = g_camQ[g_camQn++];
    memset(&c, 0, sizeof(c));
    c.kind = kind; c.a = a; c.b = b;
    if (f) memcpy(c.f, f, nf * sizeof(float));
}
// libsamp runtime_bridge.c camera_rpc_seq_after
static int SampSeqAfter(uint32_t cand, uint32_t ref)
{
    if (cand == 0u || cand == ref) return 0;
    if (ref == 0u) return 1;
    return (uint32_t)(cand - ref) < 0x80000000u;
}
static char g_vehPlate[2000][33]; // kept per id as libsamp vehicle_number_plates, so a re-create gets it
static unsigned g_vehGen[2000];
static uint32_t g_vehSeq = 0;
static int g_putVeh = -1, g_putSeat = 0;
static double g_putAt = 0;
static int g_rpVeh[1000], g_rpSeat[1000];
static int g_vehMiss = 0;

static void SampProcessVehicles()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    for (;;)
    {
        int best = -1;
        uint32_t bs = 0xffffffffu;
        for (int i = 0; i < (int)SAMP_RAKNET_VEHICLE_EVENT_RING; i++)
        {
            uint32_t q = s->vehicle_events[i].seq;
            if (q > g_vehSeq && q < bs) { bs = q; best = i; }
        }
        if (best < 0) break;
        if (g_vehSeq != 0 && bs > g_vehSeq + 1 && g_vehMiss < 20)
        {
            char mb[64]; g_vehMiss++;
            snprintf(mb, sizeof(mb), "vehicle events MISSED %u", (unsigned)(bs - g_vehSeq - 1));
            samp_ios_crumb(mb);
        }
        g_vehSeq = bs;
        const samp_raknet_vehicle_event &e = s->vehicle_events[best];
        if (e.vehicle_id >= 2000) continue;
        SampVeh &v = g_veh[e.vehicle_id];
        if (e.action == SAMP_RAKNET_VEHICLE_ACTION_CREATE)
        {
            char eb[96]; snprintf(eb, sizeof(eb), "vehicle CREATE v=%d model=%d%s", (int)e.vehicle_id, (int)e.model, v.active ? " (replace)" : "");
            samp_ios_crumb(eb);
            memset(&v, 0, sizeof(v));
            v.active = 1;
            v.model = e.model;
            memcpy(v.pos, e.pos, sizeof(v.pos));
            v.rot = e.rotation;
            v.health = e.health;
            v.c1 = e.color1;
            v.c2 = e.color2;
            {
                SampVehState &st = g_vs[e.vehicle_id];
                memset(&st, 0, sizeof(st));
                st.engine = st.lights = st.doors = st.trailer = -1;
                st.interior = e.interior;
                st.paintjob = e.paintjob;
                st.tyres = e.tyre_damage;
                st.panel = e.panel_damage;
                st.door = e.door_damage;
                st.light = e.light_damage;
            }
            g_vehGen[e.vehicle_id]++;
        }
        else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_DESTROY)
        {
            char eb[48]; snprintf(eb, sizeof(eb), "vehicle DESTROY v=%d", (int)e.vehicle_id); samp_ios_crumb(eb);
            v.active = 0;
            g_vehGen[e.vehicle_id]++;
            for (int k = 0; k < 1000; k++) if (g_rpVeh[k] == (int)e.vehicle_id + 1) g_rpVeh[k] = 0;
        }
        else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_SET_HEALTH && v.active)
        {
            v.health = e.health;
            v.dirty = 1;
        }
        else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_SET_POS && v.active)
        {
            memcpy(v.pos, e.pos, sizeof(v.pos));
            v.hasQ = 0;
            v.dirty = 1;
        }
        else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_SET_Z_ANGLE && v.active)
        {
            v.rot = e.rotation;
            v.hasQ = 0;
            v.dirty = 1;
        }
        else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_PUT_LOCAL_PLAYER)
        {
            char eb[64]; snprintf(eb, sizeof(eb), "vehicle PUT local v=%d seat=%d", (int)e.vehicle_id, (int)e.seat_id); samp_ios_crumb(eb);
            g_putVeh = e.vehicle_id;
            g_putSeat = e.seat_id;
            g_putAt = Now();
        }
        else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_SET_NUMBER_PLATE)
        {
            snprintf(g_vehPlate[e.vehicle_id], sizeof(g_vehPlate[0]), "%.32s", e.number_plate);
        }
        else if (v.active && e.action >= SAMP_RAKNET_VEHICLE_ACTION_ATTACH_TRAILER && e.action <= SAMP_RAKNET_VEHICLE_ACTION_SET_TYRE_STATUS)
        {
            SampVehState &st = g_vs[e.vehicle_id];
            if (e.action == SAMP_RAKNET_VEHICLE_ACTION_ATTACH_TRAILER && e.related_vehicle_id < 2000)
            {
                st.trailer = e.related_vehicle_id;
                st.ages = (unsigned)e.component; // libsamp raknet_client_adapter.cpp decode_attach_trailer_payload packs the two source ages here
                st.mask |= 32;
            }
            else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_DETACH_TRAILER)
            {
                st.trailer = -1;
                st.ages = 0;
                st.mask |= 32;
            }
            else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_SET_PARAMS_EX)
            {
                // libsamp: params 0 engine, 1 lights, 3 doors, each only when 0 or 1
                if (e.params[0] <= 1) { st.engine = e.params[0]; st.mask |= 1; }
                if (e.params[1] <= 1) { st.lights = e.params[1]; st.mask |= 2; }
                if (e.params[3] <= 1) { st.doors = e.params[3]; st.mask |= 4; }
            }
            else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_SET_PARAMS_FOR_PLAYER)
            {
                if (e.params[0] <= 1) st.objective = e.params[0];
                if (e.params[1] <= 1) { st.doors = e.params[1]; st.mask |= 4; }
            }
            else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_REMOVE_COMPONENT && st.ncomp < 4)
            {
                st.comp[st.ncomp++] = e.component;
                st.mask |= 64;
            }
            else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_LINK_INTERIOR)
            {
                st.interior = e.interior;
                st.mask |= 8;
            }
            else if (e.action == SAMP_RAKNET_VEHICLE_ACTION_SET_TYRE_STATUS)
            {
                st.tyres = e.tyre_damage;
                st.mask |= 16;
            }
            char eb[96];
            snprintf(eb, sizeof(eb), "vstate event v=%d action=%d p=%d,%d,%d,%d", (int)e.vehicle_id, (int)e.action,
                     (int)e.params[0], (int)e.params[1], (int)e.params[2], (int)e.params[3]);
            samp_ios_crumb(eb);
        }
    }
}
// STEP5 world: objects, pickups and 3D text labels.
// Translated from libsamp reimpl/src/runtime_bridge.c: object_compat_apply_event, object_compat_begin_move,
// object_compat_tick_move_slot, gta_apply_pickup_event_compat, text_label_compat_apply_event.
#include <algorithm>
#include <cmath>
struct SampObj
{
    int active, hidden, model;
    unsigned gen;
    float pos[3], rot[3], dist;
    int moving, mrot, dirty;
    float mfrom[3], mto[3], mrs[3], mrt[3];
    double mstart, mdur;
};
static SampObj g_obj[SAMP_RAKNET_MAX_OBJECTS];
static unsigned g_objLife[SAMP_RAKNET_MAX_OBJECTS];
static uint32_t g_objSeq = 0;
static int g_objMiss = 0, g_objStale = 0, g_objUnsup = 0, g_objN = 0;

struct SampPick { int active, model, type; float pos[3]; };
static SampPick g_pick[4096];
static unsigned g_pickLife[4096];
static uint32_t g_pickSeq = 0;
static int g_pickMiss = 0, g_pickN = 0;

struct SampLbl
{
    int active, los, pid, vid;
    unsigned color;
    float pos[3], dist;
    char text[SAMP_RAKNET_3D_TEXT_LABEL_TEXT_BYTES];
};
static SampLbl g_lbl[SAMP_RAKNET_MAX_3D_TEXT_LABELS];
static uint32_t g_lblSeq = 0;
static int g_lblMiss = 0, g_lblN = 0;

// events with seq above the last one handled, oldest first (the rings wrap, so slot order is not seq order)
template <class E> static int SampPending(const E *ev, int n, uint32_t last, int *out)
{
    int c = 0;
    for (int i = 0; i < n; i++)
        if (ev[i].seq > last) out[c++] = i;
    std::sort(out, out + c, [ev](int a, int b) { return ev[a].seq < ev[b].seq; });
    return c;
}
static void SampSeqGap(const char *what, uint32_t last, uint32_t first, int *counter)
{
    if (last != 0 && first > last + 1 && *counter < 20)
    {
        char mb[64];
        (*counter)++;
        snprintf(mb, sizeof(mb), "%s events MISSED %u", what, (unsigned)(first - last - 1));
        samp_ios_crumb(mb);
    }
}

// libsamp object_compat_vec_plausible / object_compat_rot_plausible
static bool SampVecOk(const float *v)
{
    return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]) && v[0] > -30000.0f && v[0] < 30000.0f &&
           v[1] > -30000.0f && v[1] < 30000.0f && v[2] > -5000.0f && v[2] < 20000.0f;
}
static bool SampRotOk(const float *r)
{
    return std::isfinite(r[0]) && std::isfinite(r[1]) && std::isfinite(r[2]) && r[0] > -10000.0f && r[0] < 10000.0f &&
           r[1] > -10000.0f && r[1] < 10000.0f && r[2] > -10000.0f && r[2] < 10000.0f;
}

// libsamp object_compat_tick_move_slot: linear interpolation over distance / speed
static void SampObjStep(SampObj &o, double now)
{
    if (!o.moving) return;
    double el = (now - o.mstart) * 1000.0;
    float t = (el < o.mdur) ? (float)(el / o.mdur) : 1.0f;
    if (t < 0.0f) t = 0.0f;
    for (int k = 0; k < 3; k++) o.pos[k] = o.mfrom[k] + (o.mto[k] - o.mfrom[k]) * t;
    if (o.mrot)
        for (int k = 0; k < 3; k++) o.rot[k] = o.mrs[k] + (o.mrt[k] - o.mrs[k]) * t;
    if (t >= 1.0f)
    {
        memcpy(o.pos, o.mto, sizeof(o.pos));
        if (o.mrot) memcpy(o.rot, o.mrt, sizeof(o.rot));
        o.moving = 0;
    }
    o.dirty = 1;
}

static void SampObjApply(const samp_raknet_object_event &e)
{
    if (e.seq == 0 || e.object_id >= SAMP_RAKNET_MAX_OBJECTS) return;
    int id = e.object_id;
    SampObj &o = g_obj[id];
    if (e.action == SAMP_RAKNET_OBJECT_ACTION_CREATE)
    {
        if (e.object_generation != 0 && o.active && o.gen == e.object_generation) return;
        if (e.model < 0 || e.model >= 20000 || !SampVecOk(e.pos) || !SampRotOk(e.rot))
        {
            samp_ios_crumb("object CREATE rejected (model or transform out of range)");
            return;
        }
        memset(&o, 0, sizeof(o));
        o.active = 1;
        o.model = e.model;
        o.gen = e.object_generation;
        memcpy(o.pos, e.pos, sizeof(o.pos));
        memcpy(o.rot, e.rot, sizeof(o.rot));
        o.dist = e.draw_distance;
        o.hidden = e.has_attachment ? 1 : 0;
        g_objLife[id]++;
        g_objN++;
        if (g_objN <= 30 || g_objN % 100 == 0)
        {
            char eb[96];
            snprintf(eb, sizeof(eb), "object CREATE #%d id=%d model=%d%s", g_objN, id, e.model, o.hidden ? " (attached: not shown)" : "");
            samp_ios_crumb(eb);
        }
        return;
    }
    if (e.action == SAMP_RAKNET_OBJECT_ACTION_DESTROY)
    {
        if (e.object_generation != 0 && o.gen != 0 && o.gen != e.object_generation) { g_objStale++; return; }
        if (o.active)
        {
            o.active = 0;
            g_objLife[id]++;
        }
        return;
    }
    if (e.action == SAMP_RAKNET_OBJECT_ACTION_SET_MATERIAL)
    {
        if (g_objUnsup++ == 0) samp_ios_crumb("object materials are not supported (skipped)");
        return;
    }
    if (e.object_generation == 0 || o.gen == 0 || o.gen != e.object_generation) { g_objStale++; return; }
    if (!o.active) return;
    if (e.action == SAMP_RAKNET_OBJECT_ACTION_ATTACH_PLAYER)
    {
        if (!o.hidden)
        {
            o.hidden = 1;
            g_objLife[id]++;
            if (g_objUnsup++ == 0) samp_ios_crumb("object attached to a player: not shown (attachments not supported)");
        }
        return;
    }
    if (e.action == SAMP_RAKNET_OBJECT_ACTION_SET_POS)
    {
        if (!SampVecOk(e.pos)) return;
        o.moving = 0;
        memcpy(o.pos, e.pos, sizeof(o.pos));
        o.dirty = 1;
    }
    else if (e.action == SAMP_RAKNET_OBJECT_ACTION_SET_ROT)
    {
        if (!SampRotOk(e.rot)) return;
        o.mrot = 0;
        memcpy(o.rot, e.rot, sizeof(o.rot));
        o.dirty = 1;
    }
    else if (e.action == SAMP_RAKNET_OBJECT_ACTION_MOVE)
    {
        if (!SampVecOk(e.move_from) || !SampVecOk(e.move_to) || !std::isfinite(e.move_speed) || e.move_speed < 0.0f) return;
        // a rotation of (-1000,-1000,-1000) means "do not rotate" (libsamp object_compat_move_rot_requested)
        int rq = SampRotOk(e.rot) && (fabsf(e.rot[0] + 1000.0f) > 0.01f || fabsf(e.rot[1] + 1000.0f) > 0.01f || fabsf(e.rot[2] + 1000.0f) > 0.01f);
        float dx = e.move_to[0] - e.move_from[0], dy = e.move_to[1] - e.move_from[1], dz = e.move_to[2] - e.move_from[2];
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        double ms = 0.0;
        if (dist > 0.001f && e.move_speed > 0.001f)
        {
            ms = (double)dist / (double)e.move_speed * 1000.0;
            if (ms >= 86400000.0) ms = 86400000.0;
            else if (ms <= 1.0) ms = 1.0;
            else ms = ceil(ms);
        }
        o.mrot = rq;
        memcpy(o.mrs, o.rot, sizeof(o.mrs));
        if (rq) memcpy(o.mrt, e.rot, sizeof(o.mrt));
        if (ms == 0.0)
        {
            memcpy(o.pos, e.move_to, sizeof(o.pos));
            if (rq) memcpy(o.rot, e.rot, sizeof(o.rot));
            o.moving = 0;
        }
        else
        {
            memcpy(o.mfrom, e.move_from, sizeof(o.mfrom));
            memcpy(o.mto, e.move_to, sizeof(o.mto));
            memcpy(o.pos, e.move_from, sizeof(o.pos));
            o.mstart = Now();
            o.mdur = ms;
            o.moving = 1;
        }
        o.dirty = 1;
    }
    else if (e.action == SAMP_RAKNET_OBJECT_ACTION_STOP)
    {
        SampObjStep(o, Now());
        o.moving = 0;
        o.dirty = 1;
    }
}

static void SampPickApply(const samp_raknet_pickup_event &e)
{
    if (e.seq == 0 || e.pickup_id < 0 || e.pickup_id >= 4096) return;
    SampPick &p = g_pick[e.pickup_id];
    if (e.action == SAMP_RAKNET_PICKUP_ACTION_DESTROY)
    {
        p.active = 0;
        g_pickLife[e.pickup_id]++;
        return;
    }
    if (e.action != SAMP_RAKNET_PICKUP_ACTION_CREATE) return;
    if (!SampVecOk(e.pos) || e.model < 0 || e.model >= 20000)
    {
        samp_ios_crumb("pickup CREATE rejected (model or position out of range)");
        return;
    }
    p.active = 1;
    p.model = e.model;
    p.type = e.type;
    memcpy(p.pos, e.pos, sizeof(p.pos));
    g_pickLife[e.pickup_id]++;
    g_pickN++;
    if (g_pickN <= 30 || g_pickN % 100 == 0)
    {
        char pb[96];
        snprintf(pb, sizeof(pb), "pickup CREATE #%d id=%d model=%d type=%d", g_pickN, (int)e.pickup_id, (int)e.model, (int)e.type);
        samp_ios_crumb(pb);
    }
}

static void SampLblApply(const samp_raknet_3d_text_label_event &e)
{
    if (e.seq == 0 || e.label_id >= SAMP_RAKNET_MAX_3D_TEXT_LABELS) return;
    SampLbl &l = g_lbl[e.label_id];
    if (e.action == SAMP_RAKNET_3D_TEXT_LABEL_ACTION_DELETE)
    {
        l.active = 0;
        return;
    }
    if (e.action == SAMP_RAKNET_3D_TEXT_LABEL_ACTION_UPDATE)
    {
        if (!l.active) return;
        l.color = e.color;
        strncpy(l.text, e.text, sizeof(l.text) - 1);
        l.text[sizeof(l.text) - 1] = 0;
        return;
    }
    if (e.action != SAMP_RAKNET_3D_TEXT_LABEL_ACTION_CREATE) return;
    memset(&l, 0, sizeof(l));
    l.active = 1;
    l.color = e.color;
    l.pid = e.attached_player_id;
    l.vid = e.attached_vehicle_id;
    l.los = e.test_los != 0;
    memcpy(l.pos, e.pos, sizeof(l.pos));
    l.dist = e.draw_distance;
    strncpy(l.text, e.text, sizeof(l.text) - 1);
    l.text[sizeof(l.text) - 1] = 0;
    g_lblN++;
    if (g_lblN <= 30 || g_lblN % 100 == 0)
    {
        char lb[96];
        snprintf(lb, sizeof(lb), "label CREATE #%d id=%d dist=%.0f attach=%d/%d", g_lblN, (int)e.label_id, e.draw_distance, (int)e.attached_player_id, (int)e.attached_vehicle_id);
        samp_ios_crumb(lb);
    }
}

static void SampProcessWorld()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    static int idx[1024];
    int n = SampPending(s->object_events, (int)SAMP_RAKNET_OBJECT_EVENT_RING, g_objSeq, idx);
    if (n > 0)
    {
        SampSeqGap("object", g_objSeq, s->object_events[idx[0]].seq, &g_objMiss);
        for (int i = 0; i < n; i++)
        {
            SampObjApply(s->object_events[idx[i]]);
            g_objSeq = s->object_events[idx[i]].seq;
        }
    }
    n = SampPending(s->pickup_events, (int)SAMP_RAKNET_PICKUP_EVENT_RING, g_pickSeq, idx);
    if (n > 0)
    {
        SampSeqGap("pickup", g_pickSeq, s->pickup_events[idx[0]].seq, &g_pickMiss);
        for (int i = 0; i < n; i++)
        {
            SampPickApply(s->pickup_events[idx[i]]);
            g_pickSeq = s->pickup_events[idx[i]].seq;
        }
    }
    n = SampPending(s->text_label_events, (int)SAMP_RAKNET_3D_TEXT_LABEL_EVENT_RING, g_lblSeq, idx);
    if (n > 0)
    {
        SampSeqGap("label", g_lblSeq, s->text_label_events[idx[0]].seq, &g_lblMiss);
        for (int i = 0; i < n; i++)
        {
            SampLblApply(s->text_label_events[idx[i]]);
            g_lblSeq = s->text_label_events[idx[i]].seq;
        }
    }
    double now = Now();
    for (int i = 0; i < (int)SAMP_RAKNET_MAX_OBJECTS; i++)
        if (g_obj[i].moving) SampObjStep(g_obj[i], now);
}

extern "C" int samp_ios_obj(int id, int *model, float *pos, float *rot, float *dist)
{
    if (id < 0 || id >= (int)SAMP_RAKNET_MAX_OBJECTS || !g_obj[id].active || g_obj[id].hidden) return 0;
    SampObj &o = g_obj[id];
    *model = o.model;
    memcpy(pos, o.pos, 12);
    memcpy(rot, o.rot, 12);
    *dist = o.dist;
    return 1;
}
extern "C" unsigned samp_ios_obj_life(int id) { return (id >= 0 && id < (int)SAMP_RAKNET_MAX_OBJECTS) ? g_objLife[id] : 0u; }
extern "C" int samp_ios_obj_dirty(int id)
{
    if (id < 0 || id >= (int)SAMP_RAKNET_MAX_OBJECTS) return 0;
    int d = g_obj[id].dirty;
    g_obj[id].dirty = 0;
    return d;
}
extern "C" int samp_ios_pickup(int id, int *model, int *type, float *pos)
{
    if (id < 0 || id >= 4096 || !g_pick[id].active) return 0;
    *model = g_pick[id].model;
    *type = g_pick[id].type;
    memcpy(pos, g_pick[id].pos, 12);
    return 1;
}
extern "C" unsigned samp_ios_pickup_life(int id) { return (id >= 0 && id < 4096) ? g_pickLife[id] : 0u; }
// libsamp gta_process_pickups_compat: type 14 reports through the "process" send, every other type through the ordinary one
extern "C" void samp_ios_send_pickup(int id, int type)
{
    if (!g_c || id < 0 || id >= 4096) return;
    int rc = (type == 14) ? samp_raknet_client_send_pickup_process_notification(g_c, (int32_t)id) : samp_raknet_client_send_pickup_notification(g_c, (int32_t)id);
    char cb[80];
    snprintf(cb, sizeof(cb), "pickup collected id=%d type=%d rc=%d", id, type, rc);
    samp_ios_crumb(cb);
}
extern "C" int samp_ios_label(int id, unsigned *color, float *pos, float *dist, int *los, int *pid, int *vid, char *text)
{
    if (id < 0 || id >= (int)SAMP_RAKNET_MAX_3D_TEXT_LABELS || !g_lbl[id].active) return 0;
    SampLbl &l = g_lbl[id];
    *color = l.color;
    memcpy(pos, l.pos, 12);
    *dist = l.dist;
    *los = l.los;
    *pid = l.pid;
    *vid = l.vid;
    memcpy(text, l.text, sizeof(l.text));
    return 1;
}
// the local player id, derived the way the on-foot sender below derives it
extern "C" int samp_ios_local_id()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (!s) return -1;
    unsigned me = (s->flags & SAMP_RAKNET_RPC_FLAG_INIT_GAME) ? s->init_local_player_id : (s->auth_local_player_id_valid ? s->auth_local_player_id : 0xFFFFu);
    return me == 0xFFFFu ? -1 : (int)me;
}

static void SampProcessRemote()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    for (;;)
    {
        int best = -1;
        uint32_t bs = 0xffffffffu;
        for (int i = 0; i < 64; i++)
        {
            uint32_t q = s->remote_player_events[i].seq;
            if (q > g_ev_seq && q < bs) { bs = q; best = i; }
        }
        if (best < 0) break;
        if (g_ev_seq != 0 && bs > g_ev_seq + 1 && g_rpMiss < 20)
        {
            char mb[64]; g_rpMiss++;
            snprintf(mb, sizeof(mb), "remote events MISSED %u", (unsigned)(bs - g_ev_seq - 1));
            samp_ios_crumb(mb);
        }
        g_ev_seq = bs;
        const samp_raknet_remote_player_event &e = s->remote_player_events[best];
        if (e.player_id >= 1000) continue;
        SampRP &p = g_rp[e.player_id];
        if (e.action == SAMP_RAKNET_REMOTE_PLAYER_ACTION_ADD)
        {
            { char eb[64]; snprintf(eb, sizeof(eb), "remote ADD p=%d skin=%d%s", (int)e.player_id, (int)e.skin, p.active ? " (replace)" : ""); samp_ios_crumb(eb); }
            g_rpGen[e.player_id]++; g_rpWhy[e.player_id] = NULL;
            g_rpVeh[e.player_id] = 0;
            p.active = 1;
            p.skin = e.skin;
            p.health = 100;  // libsamp remote_player_compat_apply_event: slot->health = 100u on add
            p.armour = 0;    // libsamp: slot->armour = 0u on add
            g_rpWeapon[e.player_id] = 0;
            g_rpKeys[e.player_id] = 0;
            memset(&g_rpAim[e.player_id], 0, sizeof(g_rpAim[0]));
            g_rpTag[e.player_id] = 1;  // libsamp: slot->show_name_tag = 1u on add
            memcpy(p.pos, e.pos, sizeof(p.pos));
            p.rot = e.rotation;
        }
        else if (e.action == SAMP_RAKNET_REMOTE_PLAYER_ACTION_REMOVE)
        {
            { char eb[48]; snprintf(eb, sizeof(eb), "remote REMOVE p=%d", (int)e.player_id); samp_ios_crumb(eb); }
            g_rpGen[e.player_id]++; g_rpWhy[e.player_id] = "server remove"; p.active = 0;
        }
        else if (e.action == SAMP_RAKNET_REMOTE_PLAYER_ACTION_DEATH)
        {
            { char eb[48]; snprintf(eb, sizeof(eb), "remote DEATH p=%d", (int)e.player_id); samp_ios_crumb(eb); }
            g_rpGen[e.player_id]++; g_rpWhy[e.player_id] = "death"; p.active = 0;
        }
    }
    for (;;)
    {
        int best = -1;
        uint32_t bs = 0xffffffffu;
        for (int i = 0; i < 128; i++)
        {
            uint32_t q = s->remote_movement_syncs[i].seq;
            if (q > g_mv_seq && q < bs) { bs = q; best = i; }
        }
        if (best < 0) break;
        g_mv_seq = bs;
        const samp_raknet_remote_movement_sync &m = s->remote_movement_syncs[best];
        if (m.type == SAMP_RAKNET_REMOTE_MOVEMENT_DRIVER)
        {
            const samp_raknet_remote_vehicle_sync &d = m.state.driver;
            if (d.vehicle_id < 2000 && g_veh[d.vehicle_id].active)
            {
                SampVeh &v = g_veh[d.vehicle_id];
                memcpy(v.pos, d.position, sizeof(v.pos));
                memcpy(v.q, d.rotation, sizeof(v.q));
                memcpy(v.spd, d.move_speed, sizeof(v.spd));
                v.hasQ = 1;
                v.health = (float)d.vehicle_health;
                v.at = Now();
                if (d.player_id < 1000)
                {
                    g_rpVeh[d.player_id] = d.vehicle_id + 1;
                    g_rpSeat[d.player_id] = 0;
                    if (g_rp[d.player_id].active)
                    {
                        memcpy(g_rp[d.player_id].pos, d.position, sizeof(d.position));
                        g_rp[d.player_id].health = d.health;  // libsamp: player_slot->health/armour = sync->health/armour (driver)
                        g_rp[d.player_id].armour = d.armour;
                    }
                }
            }
            continue;
        }
        if (m.type == SAMP_RAKNET_REMOTE_MOVEMENT_PASSENGER)
        {
            const samp_raknet_remote_passenger_sync &ps = m.state.passenger;
            if (ps.player_id < 1000 && ps.sync.vehicle_id < 2000 && g_veh[ps.sync.vehicle_id].active && (ps.sync.seat_flags & 0x3F) != 0)
            {
                g_rpVeh[ps.player_id] = ps.sync.vehicle_id + 1;
                g_rpSeat[ps.player_id] = ps.sync.seat_flags & 0x3F;
                if (g_rp[ps.player_id].active)
                {
                    memcpy(g_rp[ps.player_id].pos, ps.sync.position, sizeof(ps.sync.position));
                    g_rp[ps.player_id].health = ps.sync.health;  // libsamp: player_slot->health/armour = sync->health/armour (passenger)
                    g_rp[ps.player_id].armour = ps.sync.armour;
                }
            }
            continue;
        }
        if (m.type != SAMP_RAKNET_REMOTE_MOVEMENT_ONFOOT) continue;
        const samp_raknet_remote_onfoot_sync &f = m.state.onfoot;
        if (f.player_id >= 1000 || !g_rp[f.player_id].active) continue;
        g_rpVeh[f.player_id] = 0;
        memcpy(g_rp[f.player_id].pos, f.position, sizeof(f.position));
        g_rp[f.player_id].rot = f.rotation;
        g_rp[f.player_id].health = f.health;  // libsamp: slot->health = sync->health
        g_rp[f.player_id].armour = f.armour;  // libsamp: slot->armour = sync->armour
        g_rpWeapon[f.player_id] = f.current_weapon;
        g_rpKeys[f.player_id] = f.keys;
    }
    {
        uint32_t tmax = 0;
        for (int i = 0; i < (int)SAMP_RAKNET_NAME_TAG_EVENT_RING; i++) if (s->name_tag_events[i].seq > tmax) tmax = s->name_tag_events[i].seq;
        if (tmax < g_tagSeq) g_tagSeq = 0;
        int tidx[SAMP_RAKNET_NAME_TAG_EVENT_RING];
        int tn = SampPending(s->name_tag_events, (int)SAMP_RAKNET_NAME_TAG_EVENT_RING, g_tagSeq, tidx);
        for (int i = 0; i < tn; i++)
        {
            const samp_raknet_name_tag_event &te = s->name_tag_events[tidx[i]];
            g_tagSeq = te.seq;
            if (te.player_id >= 1000) continue;
            g_rpTag[te.player_id] = te.show ? 1 : 0;
            char tb[64];
            snprintf(tb, sizeof(tb), "name_tag: show seq=%u id=%u show=%u", (unsigned)te.seq, (unsigned)te.player_id, (unsigned)(te.show ? 1 : 0));
            samp_ios_crumb(tb);
        }
    }
    SampProcessVehicles();
    // STEP_CAM_V1: libsamp runtime_bridge.c camera_rpc_compat_queue_from_snapshot / camera_rpc_compat_apply_pending (37674-37785) and client_control (37491-37566)
    {
        static uint32_t evApplied = 0, attS = 0, intS = 0, rsS = 0, spT = 0, spP = 0, spV = 0;
        static int wasUp = 0;
        int up = samp_raknet_client_is_connected(g_c) ? 1 : 0;
        char cb[200];
        if (!up && wasUp)
        {
            evApplied = attS = intS = rsS = spT = spP = spV = 0;
            g_camQn = g_camQh = 0;
            SampCamPush(9, 0, 0, NULL, 0);
            samp_ios_crumb("camera: consumers_reset reason=session_reset");
        }
        wasUp = up;
        if (up)
        {
            uint32_t n = s->camera_event_count;
            if (n > SAMP_RAKNET_CAMERA_EVENT_RING) n = SAMP_RAKNET_CAMERA_EVENT_RING;
            uint32_t base = evApplied;
            for (uint32_t i = 0; i < n; i++)
            {
                const samp_raknet_camera_event *e = &s->camera_events[i];
                if (!SampSeqAfter(e->seq, base)) continue;
                evApplied = e->seq;
                if (g_step < 3) continue; // the class selection camera is applied by samp_ios_class_cam
                const float *p = e->position;
                // libsamp valid_world_position_compat
                bool ok = p[0] - p[0] == 0.0f && p[1] - p[1] == 0.0f && p[2] - p[2] == 0.0f && p[0] > -20000.0f && p[0] < 20000.0f && p[1] > -20000.0f && p[1] < 20000.0f && p[2] > -1000.0f && p[2] < 200000.0f;
                if (!ok)
                {
                    snprintf(cb, sizeof(cb), "camera_rpc: skip_invalid seq=%u rpc=%u pos=(%.3f,%.3f,%.3f)", (unsigned)e->seq, (unsigned)e->rpc_id, (double)p[0], (double)p[1], (double)p[2]);
                    samp_ios_crumb(cb);
                    continue;
                }
                if (e->rpc_id == 157u) SampCamPush(1, 0, 0, p, 3);
                else if (e->rpc_id == 158u) SampCamPush(2, e->look_at_type == 1u ? 1 : 2, 0, p, 3);
                else { snprintf(cb, sizeof(cb), "camera_rpc: skip_unknown seq=%u rpc=%u", (unsigned)e->seq, (unsigned)e->rpc_id); samp_ios_crumb(cb); }
            }
            if (s->game_mode_restart_seq != 0u && s->game_mode_restart_seq != rsS)
            {
                rsS = s->game_mode_restart_seq;
                attS = 0u;
                intS = 0u;
                SampCamPush(8, 0, 0, NULL, 0);
                samp_ios_crumb("camera: game_mode_restart clears attach and interpolate");
            }
            if (s->camera_attach_object_seq != 0u && s->camera_attach_object_seq != attS)
            {
                attS = s->camera_attach_object_seq;
                SampCamPush(3, (int)s->camera_object_id, 0, NULL, 0);
                snprintf(cb, sizeof(cb), "client_control: camera_attach_object seq=%u object=%u", (unsigned)attS, (unsigned)s->camera_object_id);
                samp_ios_crumb(cb);
            }
            if (s->camera_interpolate_seq != 0u && s->camera_interpolate_seq != intS)
            {
                float f6[6];
                intS = s->camera_interpolate_seq;
                memcpy(f6, s->camera_interpolate_from, 12);
                memcpy(f6 + 3, s->camera_interpolate_to, 12);
                SampCamPush(4, s->camera_interpolate_set_pos ? 1 : 0, (int)s->camera_interpolate_time_ms, f6, 6);
                snprintf(cb, sizeof(cb), "client_control: camera_interpolate seq=%u kind=%s from=(%.3f,%.3f,%.3f) to=(%.3f,%.3f,%.3f) duration=%d cut=%u", (unsigned)intS,
                         s->camera_interpolate_set_pos ? "position" : "look_at", (double)f6[0], (double)f6[1], (double)f6[2], (double)f6[3], (double)f6[4], (double)f6[5],
                         (int)s->camera_interpolate_time_ms, (unsigned)s->camera_interpolate_cut);
                samp_ios_crumb(cb);
            }
            if (s->spectate_toggle_seq != 0u && s->spectate_toggle_seq != spT)
            {
                spT = s->spectate_toggle_seq;
                SampCamPush(5, s->spectate_toggle != 0 ? 1 : 0, 0, NULL, 0);
                snprintf(cb, sizeof(cb), "client_control: spectate_toggle seq=%u active=%d", (unsigned)spT, s->spectate_toggle != 0);
                samp_ios_crumb(cb);
            }
            if (s->spectate_player_seq != 0u && s->spectate_player_seq != spP)
            {
                spP = s->spectate_player_seq;
                SampCamPush(6, (int)s->spectate_player_id, (int)s->spectate_player_mode, NULL, 0);
                snprintf(cb, sizeof(cb), "client_control: spectate_player seq=%u id=%u mode=%u", (unsigned)spP, (unsigned)s->spectate_player_id, (unsigned)s->spectate_player_mode);
                samp_ios_crumb(cb);
            }
            if (s->spectate_vehicle_seq != 0u && s->spectate_vehicle_seq != spV)
            {
                spV = s->spectate_vehicle_seq;
                SampCamPush(7, (int)s->spectate_vehicle_id, (int)s->spectate_vehicle_mode, NULL, 0);
                snprintf(cb, sizeof(cb), "client_control: spectate_vehicle seq=%u id=%u mode=%u", (unsigned)spV, (unsigned)s->spectate_vehicle_id, (unsigned)s->spectate_vehicle_mode);
                samp_ios_crumb(cb);
            }
        }
    }
    // STEP_MOVE_V1: libsamp runtime_bridge.c network_prepare (lines 38168-38230), each request applied once per new seq
    if (samp_raknet_client_is_connected(g_c))
    {
        static uint32_t fzS = 0, pvS = 0, rmS = 0, vvS = 0;
        char mb[160];
        if (s->player_pos_find_z_seq != 0u && s->player_pos_find_z_seq != fzS)
        {
            fzS = s->player_pos_find_z_seq;
            memcpy(g_fm[0], s->player_pos_find_z, 12);
            g_fmPend[0] = 1;
            snprintf(mb, sizeof(mb), "move: pos_find_z seq=%u requested=(%.3f,%.3f,%.3f)", (unsigned)fzS, (double)g_fm[0][0], (double)g_fm[0][1], (double)g_fm[0][2]);
            samp_ios_crumb(mb);
        }
        if (s->player_velocity_seq != 0u && s->player_velocity_seq != pvS)
        {
            pvS = s->player_velocity_seq;
            memcpy(g_fm[1], s->player_velocity, 12);
            g_fmPend[1] = 1;
            snprintf(mb, sizeof(mb), "move: player_velocity seq=%u velocity=(%.4f,%.4f,%.4f)", (unsigned)pvS, (double)g_fm[1][0], (double)g_fm[1][1], (double)g_fm[1][2]);
            samp_ios_crumb(mb);
        }
        if (s->remove_player_from_vehicle_seq != 0u && s->remove_player_from_vehicle_seq != rmS)
        {
            rmS = s->remove_player_from_vehicle_seq;
            g_fmPend[2] = 1;
            snprintf(mb, sizeof(mb), "move: remove_player_from_vehicle seq=%u", (unsigned)rmS);
            samp_ios_crumb(mb);
        }
        if (s->vehicle_velocity_seq != 0u && s->vehicle_velocity_seq != vvS)
        {
            vvS = s->vehicle_velocity_seq;
            memcpy(g_fm[3], s->vehicle_velocity, 12);
            g_fm[3][3] = (float)s->vehicle_velocity_turn;
            g_fmPend[3] = 1;
            snprintf(mb, sizeof(mb), "move: vehicle_velocity seq=%u turn=%u velocity=(%.4f,%.4f,%.4f)", (unsigned)vvS, (unsigned)s->vehicle_velocity_turn, (double)g_fm[3][0], (double)g_fm[3][1], (double)g_fm[3][2]);
            samp_ios_crumb(mb);
        }
    }
    if (samp_raknet_client_is_connected(g_c) && s->player_pos_seq != g_pos_seq)
    {
        g_pos_seq = s->player_pos_seq;
        memcpy(g_lp, s->player_pos, 12);
        g_lp[3] = s->player_facing_angle;
        g_lp_dirty = 1;
    }
    // IGNORED_LOG_V1: libsamp snapshot values the port does not read; logged so samp_crumb.log shows what the server sent and we dropped
    {
        static uint32_t sWb, sVw, sGr, sTm, sCo, sSn, sSt, sWs, sWl, sSk, sDr;
        char ib[200];
        if (s->world_bounds_seq != sWb) { sWb = s->world_bounds_seq; snprintf(ib, sizeof(ib), "ignored: world_bounds seq=%u x=%.3f..%.3f y=%.3f..%.3f", (unsigned)sWb, (double)s->world_bounds[1], (double)s->world_bounds[0], (double)s->world_bounds[3], (double)s->world_bounds[2]); samp_ios_crumb(ib); }
        if (s->virtual_world_seq != sVw) { sVw = s->virtual_world_seq; snprintf(ib, sizeof(ib), "ignored: virtual_world seq=%u world=%d", (unsigned)sVw, (int)s->virtual_world); samp_ios_crumb(ib); }
        if (s->gravity_seq != sGr) { sGr = s->gravity_seq; snprintf(ib, sizeof(ib), "ignored: gravity seq=%u gravity=%.5f", (unsigned)sGr, (double)s->gravity); samp_ios_crumb(ib); }
        if (s->player_team_seq != sTm) { sTm = s->player_team_seq; snprintf(ib, sizeof(ib), "ignored: player_team seq=%u player=%u team=%u", (unsigned)sTm, (unsigned)s->player_team_player_id, (unsigned)s->player_team); samp_ios_crumb(ib); }
        if (s->player_color_seq != sCo) { sCo = s->player_color_seq; snprintf(ib, sizeof(ib), "ignored: player_color seq=%u player=%u color=0x%08x", (unsigned)sCo, (unsigned)s->player_color_player_id, (unsigned)s->player_color); samp_ios_crumb(ib); }
        if (s->play_sound_seq != sSn) { sSn = s->play_sound_seq; snprintf(ib, sizeof(ib), "ignored: play_sound seq=%u", (unsigned)sSn); samp_ios_crumb(ib); }
        if (s->stunt_bonus_seq != sSt) { sSt = s->stunt_bonus_seq; snprintf(ib, sizeof(ib), "ignored: stunt_bonus seq=%u enabled=%u", (unsigned)sSt, (unsigned)s->stunt_bonus_enabled); samp_ios_crumb(ib); }
        if (s->widescreen_seq != sWs) { sWs = s->widescreen_seq; snprintf(ib, sizeof(ib), "ignored: widescreen seq=%u enabled=%u", (unsigned)sWs, (unsigned)s->widescreen_enabled); samp_ios_crumb(ib); }
        if (s->player_wanted_level_seq != sWl) { sWl = s->player_wanted_level_seq; snprintf(ib, sizeof(ib), "ignored: wanted_level seq=%u level=%u", (unsigned)sWl, (unsigned)s->player_wanted_level); samp_ios_crumb(ib); }
        if (s->player_skill_seq != sSk) { sSk = s->player_skill_seq; snprintf(ib, sizeof(ib), "ignored: player_skill seq=%u player=%u skill=%u level=%u", (unsigned)sSk, (unsigned)s->player_skill_player_id, (unsigned)s->player_skill, (unsigned)s->player_skill_level); samp_ios_crumb(ib); }
        if (s->player_drunk_seq != sDr) { sDr = s->player_drunk_seq; snprintf(ib, sizeof(ib), "ignored: player_drunk seq=%u level=%u", (unsigned)sDr, (unsigned)s->player_drunk_level); samp_ios_crumb(ib); }
    }
    if (!g_spawned && g_step >= 3)
    {
        g_spawned = 1;
        SampSpawnWeapons("first_spawn");
        memcpy(g_lp, s->spawn_pos, 12);
        g_lp[2] += 1.0f;
        g_lp[3] = s->spawn_rotation;
        g_lp_dirty = 1;
    }
}

static int g_dlg_id = -1, g_dlg_pending = 0; static int g_dlg_wait = 0, g_dlg_retry = 0; extern "C" void IOSDialogShow(int, int, const char *, const char *, const char *, const char *); extern "C" int IOSDialogTake(int *, int *, int *, char *, int); static volatile int g_ui_cmd = 0;
struct SampTd
{
    float x, y, lw, lh, tw, th;
    unsigned lc, bc, bg;
    unsigned char flags, shadow, outline, style, act, sel;
    char text[256];
};
static SampTd g_td[4096];
static unsigned g_tdSeq = 0;
static void SampTextdraws()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    unsigned top = g_tdSeq;
    for (unsigned i = 0; i < s->textdraw_event_count && i < SAMP_RAKNET_TEXTDRAW_EVENT_RING; i++)
    {
        const samp_raknet_textdraw_event *e = &s->textdraw_events[i];
        if (e->seq <= g_tdSeq || e->textdraw_id >= 4096) continue;
        if (e->seq > top) top = e->seq;
        SampTd *d = &g_td[e->textdraw_id];
        if (e->action == SAMP_RAKNET_TEXTDRAW_ACTION_SHOW)
        {
            const samp_raknet_textdraw_transmit &t = e->transmit;
            d->x = t.x; d->y = t.y; d->lw = t.line_width; d->lh = t.line_height;
            d->tw = t.letter_width; d->th = t.letter_height;
            d->lc = t.letter_color; d->bc = t.box_color; d->bg = t.background_color;
            d->flags = t.flags; d->shadow = t.shadow; d->outline = t.outline; d->style = t.style;
            snprintf(d->text, sizeof(d->text), "%s", e->text);
            d->act = 1;
            d->sel = t.selectable;
        }
        else if (e->action == SAMP_RAKNET_TEXTDRAW_ACTION_HIDE)
            d->act = 0;
        else if (e->action == SAMP_RAKNET_TEXTDRAW_ACTION_EDIT && d->act)
            snprintf(d->text, sizeof(d->text), "%s", e->text);
    }
    g_tdSeq = top;
}
static volatile int g_tdTapPending = 0;
static float g_tdTap[4];
extern "C" void samp_ios_td_tap(float x, float y, float w, float h)
{
    g_tdTap[0] = x; g_tdTap[1] = y; g_tdTap[2] = w; g_tdTap[3] = h;
    g_tdTapPending = 1;
}
extern "C" int samp_ios_td_tap_take(float *x, float *y, float *w, float *h)
{
    if (!g_tdTapPending) return 0;
    *x = g_tdTap[0]; *y = g_tdTap[1]; *w = g_tdTap[2]; *h = g_tdTap[3];
    g_tdTapPending = 0;
    return 1;
}
extern "C" int samp_ios_td_select(void)
{
    // libsamp runtime_bridge.c: (snapshot->flags & SAMP_RAKNET_RPC_FLAG_TEXTDRAW_SELECT) && snapshot->textdraw_select_active
    return g_snap && (g_snap->flags & SAMP_RAKNET_RPC_FLAG_TEXTDRAW_SELECT) && g_snap->textdraw_select_active;
}
extern "C" int samp_ios_td_click(unsigned id)
{
    if (!g_c || !samp_raknet_client_is_connected(g_c)) return -1;
    return samp_raknet_client_send_textdraw_click(g_c, (uint16_t)id);
}
extern "C" int samp_ios_td(int i, SampTd *o)
{
    if (i < 0 || i >= 4096 || !g_td[i].act) return 0;
    *o = g_td[i];
    return 1;
}

// STEP5 game text. libsamp runtime_bridge.c game_text_compat_{apply_event,show_slot,clear_all,clear_slot,active,update_from_snapshot}.
// Every accepted show clears all styles first (one global lifetime, libsamp STATIC_037 samp.dll+0xA0CE0), a hide event, empty text or a zero
// time clears, the time is 3000 ms when under 250 ms and capped at 30000 ms, and a slot expires when its time is up.
struct SampGT { int active; uint32_t seq; int style; double expire; char text[SAMP_RAKNET_GAMETEXT_TEXT_BYTES]; };
static SampGT g_gt[SAMP_RAKNET_GAMETEXT_MAX_STYLES];
static uint32_t g_gtEvSeq = 0, g_gtSeq = 0;
static int g_gtMiss = 0;
static void SampGTClearSlot(int style, uint32_t seq, const char *why)
{
    char b[160];
    if (style < 0 || style >= (int)SAMP_RAKNET_GAMETEXT_MAX_STYLES)
    {
        snprintf(b, sizeof(b), "game_text: ignore_hide seq=%u invalid_style=%d reason=%s", (unsigned)seq, style, why);
        samp_ios_crumb(b);
        return;
    }
    memset(&g_gt[style], 0, sizeof(g_gt[style]));
    snprintf(b, sizeof(b), "game_text: hide seq=%u style=%d reason=%s", (unsigned)seq, style, why);
    samp_ios_crumb(b);
}
static void SampGTClearAll(uint32_t seq, const char *why)
{
    char b[160];
    int cleared = 0;
    for (int i = 0; i < (int)SAMP_RAKNET_GAMETEXT_MAX_STYLES; i++)
        if (g_gt[i].active) cleared++;
    memset(g_gt, 0, sizeof(g_gt));
    g_gtSeq = seq;
    snprintf(b, sizeof(b), "game_text: clear_all seq=%u cleared=%d reason=%s", (unsigned)seq, cleared, why);
    samp_ios_crumb(b);
}
static unsigned SampGTDisplayMs(int32_t ms)
{
    if (ms <= 0) return 0;
    unsigned d = (unsigned)ms;
    if (d < 250u) d = 3000u;
    if (d > 30000u) d = 30000u;
    return d;
}
static void SampGTShow(int style, uint32_t seq, int32_t timeMs, const char *text)
{
    char b[400];
    if (style < 0 || style >= (int)SAMP_RAKNET_GAMETEXT_MAX_STYLES)
    {
        snprintf(b, sizeof(b), "game_text: ignore_show seq=%u invalid_style=%d", (unsigned)seq, style);
        samp_ios_crumb(b);
        return;
    }
    if (!text || !text[0]) { SampGTClearAll(seq, "empty_text"); return; }
    unsigned ms = SampGTDisplayMs(timeMs);
    if (!ms) { SampGTClearAll(seq, "zero_time"); return; }
    SampGTClearAll(seq, "replace_before_show");
    SampGT *g = &g_gt[style];
    g->active = 1;
    g->seq = seq;
    g->style = style;
    g->expire = Now() + ms * 0.001;
    snprintf(g->text, sizeof(g->text), "%s", text);
    snprintf(b, sizeof(b), "game_text: show seq=%u style=%d time=%u text='%.200s'", (unsigned)seq, style, ms, g->text);
    samp_ios_crumb(b);
}
static void SampGameText()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    uint32_t tmax = 0;
    for (int i = 0; i < (int)SAMP_RAKNET_GAMETEXT_EVENT_RING; i++)
        if (s->game_text_events[i].seq > tmax) tmax = s->game_text_events[i].seq;
    if (tmax < g_gtEvSeq) g_gtEvSeq = 0;
    int idx[SAMP_RAKNET_GAMETEXT_EVENT_RING];
    int n = SampPending(s->game_text_events, (int)SAMP_RAKNET_GAMETEXT_EVENT_RING, g_gtEvSeq, idx);
    if (n > 0)
    {
        SampSeqGap("game_text", g_gtEvSeq, s->game_text_events[idx[0]].seq, &g_gtMiss);
        for (int i = 0; i < n; i++)
        {
            const samp_raknet_game_text_event &e = s->game_text_events[idx[i]];
            g_gtEvSeq = e.seq;
            if (e.action == SAMP_RAKNET_GAMETEXT_ACTION_HIDE) SampGTClearAll(e.seq, "event_hide");
            else if (e.action == SAMP_RAKNET_GAMETEXT_ACTION_SHOW) SampGTShow(e.style, e.seq, e.time_ms, e.text);
            else
            {
                char b[120];
                snprintf(b, sizeof(b), "game_text: ignore_event seq=%u action=%u style=%d", (unsigned)e.seq, (unsigned)e.action, (int)e.style);
                samp_ios_crumb(b);
            }
        }
        return;
    }
    // libsamp legacy snapshot path: used only when no newer ring event arrived
    if (s->game_text_seq == 0 || s->game_text_seq == g_gtSeq) return;
    if (!s->game_text[0] || s->game_text_time_ms <= 0) { SampGTClearAll(s->game_text_seq, "legacy_snapshot_hide"); return; }
    SampGTShow((int)s->game_text_style, s->game_text_seq, s->game_text_time_ms, s->game_text);
}
// libsamp game_text_compat_active: a slot whose time is up is cleared when it is next looked at
extern "C" int samp_ios_gametext(int style, char *text, int cap, unsigned *seq)
{
    if (style < 0 || style >= (int)SAMP_RAKNET_GAMETEXT_MAX_STYLES) return 0;
    SampGT *g = &g_gt[style];
    if (!g->active) return 0;
    if (Now() >= g->expire) { SampGTClearSlot(style, g->seq, "expired"); return 0; }
    snprintf(text, cap, "%s", g->text);
    *seq = g->seq;
    return 1;
}
extern "C" void samp_ios_crumb(const char *);
// STEP5c map icons. libsamp: raknet_client_adapter.cpp decode_set_map_icon_payload (RPC 56) and decode_remove_map_icon_payload (RPC 144);
// runtime_bridge.c map_icon_compat_apply_event / map_icon_compat_update_from_snapshot / map_icon_compat_reset.
struct SampMi { int active, icon, style; unsigned color; float pos[3]; };
static SampMi g_mi[SAMP_RAKNET_MAP_ICON_MAX];
static unsigned g_miLife[SAMP_RAKNET_MAP_ICON_MAX];
static uint32_t g_miSeq = 0;
static int g_miMiss = 0, g_miLogged = 0;
// libsamp map_icon_compat_disable_slot: the slot is cleared and the engine side removes its blip when it sees the life counter change
static void SampMiDisable(int i, const char *why)
{
    if (!g_mi[i].active) return;
    memset(&g_mi[i], 0, sizeof(g_mi[i]));
    g_miLife[i]++;
    char b[96];
    snprintf(b, sizeof(b), "map_icon: disable index=%d reason=%s", i, why);
    samp_ios_crumb(b);
}
static void SampMiApply(const samp_raknet_map_icon_event &e)
{
    char b[200];
    if (e.seq == 0 || e.index >= SAMP_RAKNET_MAP_ICON_MAX) return;
    const int i = (int)e.index;
    if (e.action == SAMP_RAKNET_MAP_ICON_ACTION_REMOVE)
    {
        snprintf(b, sizeof(b), "map_icon: remove seq=%u index=%d was_active=%d", (unsigned)e.seq, i, g_mi[i].active);
        samp_ios_crumb(b);
        SampMiDisable(i, "rpc_remove");
        return;
    }
    if (e.action != SAMP_RAKNET_MAP_ICON_ACTION_SET || !SampVecOk(e.pos))
    {
        snprintf(b, sizeof(b), "map_icon: ignore seq=%u index=%d action=%u reason=invalid", (unsigned)e.seq, i, (unsigned)e.action);
        samp_ios_crumb(b);
        return;
    }
    SampMiDisable(i, "replace");
    // libsamp runtime_bridge.c SAMP_MAP_ICON_STYLE_GLOBAL_CHECKPOINT is 3; a style above it follows the style 0 path
    const int style = e.style <= 3u ? (int)e.style : 0;
    g_mi[i].active = 1;
    g_mi[i].icon = (int)e.icon;
    g_mi[i].style = style;
    g_mi[i].color = (unsigned)e.color;
    memcpy(g_mi[i].pos, e.pos, sizeof(g_mi[i].pos));
    if (!g_miLogged)
    {
        g_miLogged = 1;
        snprintf(b, sizeof(b), "map_icon: bridge active first_seq=%u slots=%u", (unsigned)e.seq, (unsigned)SAMP_RAKNET_MAP_ICON_MAX);
        samp_ios_crumb(b);
    }
    snprintf(b, sizeof(b), "map_icon: set seq=%u index=%d icon=%d color=0x%08x style=%d effective_style=%d pos=(%.3f,%.3f,%.3f)",
             (unsigned)e.seq, i, (int)e.icon, (unsigned)e.color, (int)e.style, style, (double)e.pos[0], (double)e.pos[1], (double)e.pos[2]);
    samp_ios_crumb(b);
}
static uint32_t SampMiRingMax()
{
    uint32_t tmax = 0;
    for (int i = 0; i < (int)SAMP_RAKNET_MAP_ICON_EVENT_RING; i++)
        if (g_snap->map_icon_events[i].seq > tmax) tmax = g_snap->map_icon_events[i].seq;
    return tmax;
}
static void SampMapIcons()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (SampMiRingMax() < g_miSeq) g_miSeq = 0;
    int idx[SAMP_RAKNET_MAP_ICON_EVENT_RING];
    int n = SampPending(s->map_icon_events, (int)SAMP_RAKNET_MAP_ICON_EVENT_RING, g_miSeq, idx);
    if (n <= 0) return;
    SampSeqGap("map_icon", g_miSeq, s->map_icon_events[idx[0]].seq, &g_miMiss);
    for (int i = 0; i < n; i++)
    {
        SampMiApply(s->map_icon_events[idx[i]]);
        g_miSeq = s->map_icon_events[idx[i]].seq;
    }
}
// libsamp map_icon_compat_reset (called on network_disconnect): every slot is disabled. Events already in the ring count as handled,
// so a later snapshot does not bring the icons back.
static void SampMapIconReset(const char *why)
{
    int n = 0;
    for (int i = 0; i < (int)SAMP_RAKNET_MAP_ICON_MAX; i++)
        if (g_mi[i].active) { SampMiDisable(i, why); n++; }
    g_miSeq = SampMiRingMax();
    g_miLogged = 0;
    char b[96];
    snprintf(b, sizeof(b), "map_icon: reset slots=%u cleared=%d reason=%s", (unsigned)SAMP_RAKNET_MAP_ICON_MAX, n, why);
    samp_ios_crumb(b);
}
extern "C" int samp_ios_mapicon(int i, int *icon, int *style, unsigned *color, float *pos)
{
    if (i < 0 || i >= (int)SAMP_RAKNET_MAP_ICON_MAX || !g_mi[i].active) return 0;
    *icon = g_mi[i].icon;
    *style = g_mi[i].style;
    *color = g_mi[i].color;
    memcpy(pos, g_mi[i].pos, 12);
    return 1;
}
extern "C" unsigned samp_ios_mapicon_life(int i) { return (i >= 0 && i < (int)SAMP_RAKNET_MAP_ICON_MAX) ? g_miLife[i] : 0u; }
// STEP6b gang zones. libsamp: raknet_client_adapter.cpp decode_gang_zone_payload (RPC 108 create, 120 destroy, 121 flash, 85 stop flash) and
// queue_gang_zone_event; runtime_bridge.c gang_zone_compat_{bounds_plausible,store_bounds,apply_event,resync_from_snapshot,update_from_snapshot,reset}
// and gang_zone_compat_draw_callback (one shared 500 ms phase for every zone).
struct SampGz { int active; uint32_t revision; float b[4]; unsigned base, alt; };
static SampGz g_gz[SAMP_RAKNET_MAX_GANG_ZONES];
static uint32_t g_gzSeq = 0;
static int g_gzSynced = 0, g_gzLogged = 0;
static bool SampGzOk(const float *v)
{
    for (int i = 0; i < 4; i++)
        if (!std::isfinite(v[i]) || std::fabs(v[i]) > 100000.0f) return false;
    return true;
}
// libsamp gang_zone_compat_store_bounds: wire {minX, minY, maxX, maxY} is held as {minX, maxY, maxX, minY} = left, top, right, bottom
static void SampGzStore(float *d, const float *w)
{
    d[0] = w[0];
    d[1] = w[3];
    d[2] = w[2];
    d[3] = w[1];
}
static void SampGzApply(const samp_raknet_gang_zone_event &e)
{
    char b[220];
    if (e.seq == 0 || e.zone_id >= SAMP_RAKNET_MAX_GANG_ZONES) return;
    SampGz *z = &g_gz[e.zone_id];
    switch (e.action)
    {
    case SAMP_RAKNET_GANG_ZONE_ACTION_CREATE:
        if (!SampGzOk(e.bounds))
        {
            snprintf(b, sizeof(b), "gang_zone: ignore seq=%u zone=%u action=create reason=invalid_bounds", (unsigned)e.seq, (unsigned)e.zone_id);
            samp_ios_crumb(b);
            return;
        }
        z->revision = e.seq;
        SampGzStore(z->b, e.bounds);
        z->base = (unsigned)e.color;
        z->alt = (unsigned)e.color;
        z->active = 1;
        snprintf(b, sizeof(b), "gang_zone: create seq=%u zone=%u color=0x%08x bounds=(%.3f,%.3f,%.3f,%.3f)", (unsigned)e.seq, (unsigned)e.zone_id, (unsigned)e.color,
                 (double)e.bounds[0], (double)e.bounds[1], (double)e.bounds[2], (double)e.bounds[3]);
        samp_ios_crumb(b);
        break;
    case SAMP_RAKNET_GANG_ZONE_ACTION_DESTROY:
        memset(z, 0, sizeof(*z));
        snprintf(b, sizeof(b), "gang_zone: destroy seq=%u zone=%u", (unsigned)e.seq, (unsigned)e.zone_id);
        samp_ios_crumb(b);
        break;
    case SAMP_RAKNET_GANG_ZONE_ACTION_FLASH:
        if (z->active)
        {
            z->revision = e.seq;
            z->alt = (unsigned)e.color;
        }
        snprintf(b, sizeof(b), "gang_zone: flash seq=%u zone=%u color=0x%08x active=%d", (unsigned)e.seq, (unsigned)e.zone_id, (unsigned)e.color, z->active);
        samp_ios_crumb(b);
        break;
    case SAMP_RAKNET_GANG_ZONE_ACTION_STOP_FLASH:
        if (z->active)
        {
            z->revision = e.seq;
            z->alt = z->base;
        }
        snprintf(b, sizeof(b), "gang_zone: stop_flash seq=%u zone=%u active=%d", (unsigned)e.seq, (unsigned)e.zone_id, z->active);
        samp_ios_crumb(b);
        break;
    default:
        snprintf(b, sizeof(b), "gang_zone: ignore seq=%u zone=%u action=%u reason=unknown_action", (unsigned)e.seq, (unsigned)e.zone_id, (unsigned)e.action);
        samp_ios_crumb(b);
        break;
    }
    if (!g_gzLogged)
    {
        g_gzLogged = 1;
        snprintf(b, sizeof(b), "gang_zone: bridge active first_seq=%u slots=%u", (unsigned)e.seq, (unsigned)SAMP_RAKNET_MAX_GANG_ZONES);
        samp_ios_crumb(b);
    }
}
// libsamp gang_zone_compat_resync_from_snapshot: the adapter's 1024 slot state replaces every slot
static void SampGzResync(const char *why)
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    uint32_t active = 0, invalid = 0;
    memset(g_gz, 0, sizeof(g_gz));
    for (uint32_t i = 0; i < SAMP_RAKNET_MAX_GANG_ZONES; i++)
    {
        const samp_raknet_gang_zone_state *st = &s->gang_zone_states[i];
        if (st->active == 0) continue;
        if (!SampGzOk(st->bounds)) { invalid++; continue; }
        g_gz[i].revision = st->revision;
        SampGzStore(g_gz[i].b, st->bounds);
        g_gz[i].base = (unsigned)st->base_color;
        g_gz[i].alt = (unsigned)st->alternate_color;
        g_gz[i].active = 1;
        active++;
    }
    g_gzSeq = s->gang_zone_state_seq;
    g_gzSynced = 1;
    char b[200];
    snprintf(b, sizeof(b), "gang_zone: authoritative_resync reason=%s state_seq=%u active=%u invalid=%u slots=%u", why, (unsigned)s->gang_zone_state_seq, (unsigned)active,
             (unsigned)invalid, (unsigned)SAMP_RAKNET_MAX_GANG_ZONES);
    samp_ios_crumb(b);
}
// libsamp gang_zone_compat_update_from_snapshot. The first snapshot, a rewound sequence, a gap in the event ring or a ring that does not reach
// the state sequence all resync from the adapter state. Events are taken in sequence order (libsamp walks the ring in index order).
static void SampGangZones()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (!g_gzSynced) { SampGzResync("first_snapshot"); return; }
    if (s->gang_zone_state_seq == g_gzSeq) return;
    if (s->gang_zone_state_seq < g_gzSeq) { SampGzResync("sequence_rewind"); return; }
    int idx[SAMP_RAKNET_GANG_ZONE_EVENT_RING];
    int n = SampPending(s->gang_zone_events, (int)SAMP_RAKNET_GANG_ZONE_EVENT_RING, g_gzSeq, idx);
    uint32_t expected = g_gzSeq + 1;
    for (int i = 0; i < n; i++)
    {
        const samp_raknet_gang_zone_event &e = s->gang_zone_events[idx[i]];
        if (e.seq != expected) { SampGzResync("event_ring_gap"); return; }
        SampGzApply(e);
        expected++;
    }
    if (expected - 1 != s->gang_zone_state_seq) { SampGzResync("event_ring_tail_gap"); return; }
    g_gzSeq = s->gang_zone_state_seq;
}
// libsamp gang_zone_compat_reset (network_disconnect): every slot is cleared. libsamp then resyncs from the adapter state on the next snapshot,
// which would bring the old zones back; here the state sequence counts as handled, as the map icon reset does, so they stay gone.
static void SampGangZoneReset(const char *why)
{
    int n = 0;
    for (int i = 0; i < (int)SAMP_RAKNET_MAX_GANG_ZONES; i++)
        if (g_gz[i].active) n++;
    memset(g_gz, 0, sizeof(g_gz));
    g_gzSeq = g_snap ? g_snap->gang_zone_state_seq : 0;
    g_gzSynced = 1;
    g_gzLogged = 0;
    char b[120];
    snprintf(b, sizeof(b), "gang_zone: reset slots=%u cleared=%d reason=%s", (unsigned)SAMP_RAKNET_MAX_GANG_ZONES, n, why);
    samp_ios_crumb(b);
}
extern "C" int samp_ios_gangzone(int i, float *b, unsigned *base, unsigned *alt)
{
    if (i < 0 || i >= (int)SAMP_RAKNET_MAX_GANG_ZONES || !g_gz[i].active) return 0;
    memcpy(b, g_gz[i].b, sizeof(g_gz[i].b));
    *base = g_gz[i].base;
    *alt = g_gz[i].alt;
    return 1;
}
// libsamp gang_zone_compat_draw_callback: one flash phase for all zones, flipped when 500 ms (SAMP_GANG_ZONE_FLASH_INTERVAL_MS) have passed
extern "C" int samp_ios_gangzone_phase()
{
    static double last = -1.0e9;
    static int alt = 0;
    double now = Now();
    if (now - last >= 0.5)
    {
        alt = !alt;
        last = now;
    }
    return alt;
}
// STEP5d checkpoints. libsamp: raknet_client_adapter.cpp RPC 107 (set), 37 (disable), 38 (set race), 39 (disable race), each of which bumps
// checkpoint_event_seq and stores checkpoint_event_type 1..4; runtime_bridge.c apply_multiplayer_session_bridge_compat applies only the
// newest event, by checkpoint_event_seq, with gta_set_race_checkpoint_compat / gta_disable_race_checkpoint_compat.
static uint32_t g_cpEvSeq = 0;
static int g_cpOn = 0, g_rcpOn = 0, g_rcpType = 0;
static float g_cpPos[3], g_cpSize = 0.0f, g_rcpPos[3], g_rcpNext[3], g_rcpSize = 0.0f;
static unsigned g_cpLife = 0, g_rcpLife = 0;
static void SampCheckpoints()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    const uint32_t seq = s->checkpoint_event_seq;
    if (seq == 0) { g_cpEvSeq = 0; return; }   // libsamp zeroes mp_session_applied_checkpoint_event_seq on a reset
    if (seq == g_cpEvSeq) return;
    char b[220];
    int applied = 0;
    switch (s->checkpoint_event_type)
    {
    case 1:
        memcpy(g_cpPos, s->checkpoint_pos, sizeof(g_cpPos));
        g_cpSize = s->checkpoint_size;
        g_cpOn = 1;
        g_cpLife++;
        applied = 1;
        snprintf(b, sizeof(b), "checkpoint: set seq=%u pos=(%.3f,%.3f,%.3f) size=%.3f", (unsigned)seq, (double)g_cpPos[0], (double)g_cpPos[1], (double)g_cpPos[2], (double)g_cpSize);
        samp_ios_crumb(b);
        break;
    case 2:
        g_cpOn = 0;
        g_cpLife++;
        applied = 1;
        snprintf(b, sizeof(b), "checkpoint: disable seq=%u", (unsigned)seq);
        samp_ios_crumb(b);
        break;
    case 3:
        // libsamp gta_set_race_checkpoint_compat: type above 4 or a size of 0 or less is refused and the old race checkpoint stays
        if (s->race_checkpoint_type <= 4u && s->race_checkpoint_size > 0.0f)
        {
            g_rcpType = (int)s->race_checkpoint_type;
            memcpy(g_rcpPos, s->race_checkpoint_pos, sizeof(g_rcpPos));
            memcpy(g_rcpNext, s->race_checkpoint_next, sizeof(g_rcpNext));
            g_rcpSize = s->race_checkpoint_size;
            g_rcpOn = 1;
            g_rcpLife++;
            applied = 1;
            snprintf(b, sizeof(b), "checkpoint: race_set seq=%u type=%d pos=(%.3f,%.3f,%.3f) next=(%.3f,%.3f,%.3f) size=%.3f", (unsigned)seq, g_rcpType,
                     (double)g_rcpPos[0], (double)g_rcpPos[1], (double)g_rcpPos[2], (double)g_rcpNext[0], (double)g_rcpNext[1], (double)g_rcpNext[2], (double)g_rcpSize);
            samp_ios_crumb(b);
        }
        break;
    case 4:
        g_rcpOn = 0;
        g_rcpLife++;
        applied = 1;
        snprintf(b, sizeof(b), "checkpoint: race_disable seq=%u", (unsigned)seq);
        samp_ios_crumb(b);
        break;
    default:
        break;
    }
    snprintf(b, sizeof(b), "checkpoint: event seq=%u previous=%u type=%u applied=%d", (unsigned)seq, (unsigned)g_cpEvSeq, (unsigned)s->checkpoint_event_type, applied);
    samp_ios_crumb(b);
    g_cpEvSeq = seq;
}
extern "C" int samp_ios_checkpoint(float *pos, float *size)
{
    if (!g_cpOn) return 0;
    memcpy(pos, g_cpPos, 12);
    *size = g_cpSize;
    return 1;
}
extern "C" unsigned samp_ios_checkpoint_life() { return g_cpLife; }
extern "C" int samp_ios_race_checkpoint(int *type, float *pos, float *next, float *size)
{
    if (!g_rcpOn) return 0;
    *type = g_rcpType;
    memcpy(pos, g_rcpPos, 12);
    memcpy(next, g_rcpNext, 12);
    *size = g_rcpSize;
    return 1;
}
extern "C" unsigned samp_ios_race_checkpoint_life() { return g_rcpLife; }
// STEP6 weapons / health / armour receive and combat send.
// libsamp: runtime_bridge.c raknet_player_{health,armour,armed_weapon,given_weapon}_seq + reset_player_weapons_seq handling,
// bullet sync (SAMP_BULLET_SYNC_COOLDOWN_MS 150), local_weapon_damage_compat, samp_raknet_client_send_{bullet_sync,give_take_damage,death_notification,respawn_notification}
struct SampWOp { int kind, a, b; };
static SampWOp g_wq[64];
static int g_wqh = 0, g_wqt = 0;
static uint32_t g_wHealthSeq = 0, g_wArmourSeq = 0, g_wArmedSeq = 0, g_wResetSeq = 0, g_wGivenSeq = 0;
static void SampWPush(int k, int a, int b)
{
    int n = (g_wqt + 1) % 64;
    if (n == g_wqh) return;
    g_wq[g_wqt].kind = k; g_wq[g_wqt].a = a; g_wq[g_wqt].b = b;
    g_wqt = n;
}
// STEP7-1 weather, world time and clock (net side). libsamp: raknet_client_adapter.cpp RPC 152 (weather, 1 byte), RPC 94 (world time, hour byte < 24),
// RPC 29 (set time ex, hour byte < 24 and minute byte < 60) and RPC 30 (toggle clock, 1 byte). runtime_bridge.c init_game_apply sets weather = init_weather and,
// when init_world_time < 24, hour = init_world_time and minute = 0; apply_network_time_weather_compat applies them. libsamp's clock starts OFF with the time
// held (raknet_clock_enabled = 0, raknet_hold_time = 1 in its reset) until the server sends ToggleClock, and ToggleClock sets hold = !enabled.
// This file has no engine headers, so it only works out what the server wants; Main.cpp's SampApplyTimeWeather applies it to the engine.
static int g_twInit = 0;
static unsigned g_twWeather = 0, g_twHour = 0, g_twMin = 0, g_twClock = 0;
static int g_twTimeOk = 0;
static void SampTimeWeatherReset(const char *why)
{
    g_twInit = 0;
    char b[100];
    snprintf(b, sizeof(b), "time_weather: reset reason=%s", why);
    samp_ios_crumb(b);
}
static void SampTimeWeather()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (!(s->flags & SAMP_RAKNET_RPC_FLAG_INIT_GAME))
    {
        g_twInit = 0;
        return;
    }
    // the adapter's flags are sticky: once an RPC has been seen its value wins over the InitGame value
    g_twWeather = (s->flags & SAMP_RAKNET_RPC_FLAG_WEATHER) ? (unsigned)s->weather : (unsigned)s->init_weather;
    g_twTimeOk = 0;
    if ((s->flags & (SAMP_RAKNET_RPC_FLAG_WORLD_TIME | SAMP_RAKNET_RPC_FLAG_SET_TIME_EX)) && s->world_time_hour < 24u && s->world_time_minute < 60u)
    {
        g_twHour = s->world_time_hour;
        g_twMin = s->world_time_minute;
        g_twTimeOk = 1;
    }
    else if (s->init_world_time < 24u)
    {
        g_twHour = s->init_world_time;
        g_twMin = 0u;
        g_twTimeOk = 1;
    }
    g_twClock = ((s->flags & SAMP_RAKNET_RPC_FLAG_TOGGLE_CLOCK) && s->clock_enabled != 0u) ? 1u : 0u;
    if (!g_twInit)
    {
        g_twInit = 1;
        char b[200];
        snprintf(b, sizeof(b), "time_weather: init weather=%u time=%u:%02u time_valid=%d clock=%u hold=%u init_world_time=%u", g_twWeather, g_twHour, g_twMin,
                 g_twTimeOk, g_twClock, g_twClock ? 0u : 1u, (unsigned)s->init_world_time);
        samp_ios_crumb(b);
    }
}
// 0 while the server's InitGame has not arrived (or after a reset), else 1 with what the server wants
extern "C" int samp_ios_timeweather(unsigned *weather, int *timeOk, unsigned *hour, unsigned *minute, unsigned *clockOn)
{
    if (!g_twInit) return 0;
    *weather = g_twWeather;
    *timeOk = g_twTimeOk;
    *hour = g_twHour;
    *minute = g_twMin;
    *clockOn = g_twClock;
    return 1;
}
// STEP7-2 skin, fighting style, team and colour (net side). libsamp raknet_client_adapter.cpp: RPC 153 = uint32 player id + int32 skin (the adapter drops skins outside
// 0..311 and skin 74 before it bumps player_skin_seq), RPC 89 = uint16 player id + uint8 style (valid 4,5,6,7,15,16, also checked before player_fighting_style_seq
// is bumped), RPC 69 team and RPC 72 colour arrive as player-pool events (TEAM keeps the team in event.reason, COLOR in event.color). runtime_bridge.c applies a skin
// through gta_local_set_skin_compat (local) or gta_remote_player_set_skin_compat (remote, only when the slot is active), the fighting style through GTA opcode 07FE
// with 6 moves, and keeps team and colour in the scoreboard slot. This file has no engine headers: the local skin and the fighting styles are handed to Main.cpp
// (SampApplyLocalLook, SampApplyFightStyle); a remote skin bumps the existing remote-ped generation so the ped is rebuilt with the new skin.
static unsigned g_lkPool = 0, g_lkSkin = 0, g_lkFight = 0, g_skLocalSeq = 0;
static int g_skLocal = -1, g_fsLocal = 0;
static unsigned char g_fsStyle[1000];
static void SampLookReset(const char *why)
{
    // what the snapshot still holds from the old session counts as seen, so it is not replayed; the adapter zeroes its sequences when it starts a new session
    // (libsamp raknet_client_adapter.cpp reset, lines 1304-1408), and the code in SampLook then picks up the new session's values
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    g_lkPool = s->player_pool_event_count ? s->player_pool_events[s->player_pool_event_count - 1].seq : 0;
    g_lkSkin = s->player_skin_seq; g_lkFight = s->player_fighting_style_seq; g_skLocal = -1; g_fsLocal = 0;
    memset(g_fsStyle, 0, sizeof(g_fsStyle));
    char b[100];
    snprintf(b, sizeof(b), "look: reset reason=%s", why);
    samp_ios_crumb(b);
}
static void SampLook()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (!samp_raknet_client_is_connected(g_c)) return;
    unsigned me = (s->flags & SAMP_RAKNET_RPC_FLAG_INIT_GAME) ? s->init_local_player_id : (s->auth_local_player_id_valid ? s->auth_local_player_id : 0xFFFFu);
    char b[200];
    // team and colour (player-pool events, oldest first like SampUi). Colour is applied by SampUi through g_colors (name tags and chat); this only logs it.
    if (s->player_pool_event_count && s->player_pool_events[s->player_pool_event_count - 1].seq < g_lkPool) g_lkPool = 0;
    for (uint32_t i = 0; i < s->player_pool_event_count && i < SAMP_RAKNET_PLAYER_POOL_EVENT_RING; i++)
    {
        const samp_raknet_player_pool_event &e = s->player_pool_events[i];
        if (e.seq <= g_lkPool) continue;
        g_lkPool = e.seq;
        if (e.player_id >= 1000) continue;
        if (e.action == SAMP_RAKNET_PLAYER_POOL_ACTION_TEAM)
        {
            snprintf(b, sizeof(b), "team: id=%u team=%u (stored by libsamp for the scoreboard only, no visible effect)", (unsigned)e.player_id, (unsigned)e.reason);
            samp_ios_crumb(b);
        }
        else if (e.action == SAMP_RAKNET_PLAYER_POOL_ACTION_COLOR)
        {
            snprintf(b, sizeof(b), "color: id=%u color=0x%08x applied to name tag and chat colour", (unsigned)e.player_id, (unsigned)e.color);
            samp_ios_crumb(b);
        }
        else if (e.action == SAMP_RAKNET_PLAYER_POOL_ACTION_QUIT)
            g_fsStyle[e.player_id] = 0;  // a player who quit has no style any more (our choice; libsamp only clears the scoreboard slot here)
    }
    // skin
    if (s->player_skin_seq == 0u) g_lkSkin = 0;
    else if (s->player_skin_seq != g_lkSkin)
    {
        g_lkSkin = s->player_skin_seq;
        unsigned t = s->player_skin_player_id;
        int skin = (int)s->player_skin;
        if (t == me)
        {
            g_skLocal = skin;
            g_skLocalSeq++;
            snprintf(b, sizeof(b), "skin: local skin=%d seq=%u queued for the engine", skin, (unsigned)s->player_skin_seq);
            samp_ios_crumb(b);
        }
        else if (t < 1000 && g_rp[t].active)
        {
            g_rp[t].skin = skin;
            g_rpGen[t]++;
            g_rpWhy[t] = NULL;
            snprintf(b, sizeof(b), "skin: remote id=%u skin=%d seq=%u ped rebuild queued", t, skin, (unsigned)s->player_skin_seq);
            samp_ios_crumb(b);
        }
        else
        {
            snprintf(b, sizeof(b), "skin: ignored id=%u skin=%d seq=%u (remote player not present, as libsamp)", t, skin, (unsigned)s->player_skin_seq);
            samp_ios_crumb(b);
        }
    }
    // class selection and spawn skin (libsamp runtime_bridge.c 46211-46290 and 46342 / 46430 apply spawn_skin; limits 0..311 and not 74)
    {
        static unsigned clsSeq = 0u, spwSeq = 0u;
        if (s->spawn_info_seq == 0u || s->spawn_info_seq < clsSeq || s->spawn_info_seq < spwSeq) { clsSeq = 0u; spwSeq = 0u; }
        bool haveInfo = (s->flags & SAMP_RAKNET_RPC_FLAG_SPAWN_INFO) != 0u && s->spawn_info_seq != 0u;
        const char *phase = NULL;
        unsigned *seen = NULL;
        if (haveInfo && g_step < 3 && s->request_class_outcome == 1 && s->spawn_info_seq != clsSeq) { phase = "class_selection"; seen = &clsSeq; }
        else if (haveInfo && g_step >= 3 && s->spawn_info_seq != spwSeq) { phase = "spawn"; seen = &spwSeq; }
        if (phase)
        {
            *seen = s->spawn_info_seq;
            int cs = (int)s->spawn_skin;
            if (cs < 0 || cs > 311 || cs == 74)
                snprintf(b, sizeof(b), "class_skin: rejected phase=%s skin=%d seq=%u (libsamp limit 0..311, not 74)", phase, cs, (unsigned)s->spawn_info_seq);
            else
            {
                g_skLocal = cs;
                g_skLocalSeq++;
                snprintf(b, sizeof(b), "class_skin_queued: phase=%s skin=%d seq=%u", phase, cs, (unsigned)s->spawn_info_seq);
            }
            samp_ios_crumb(b);
        }
    }
    // fighting style
    if (s->player_fighting_style_seq == 0u) g_lkFight = 0;
    else if (s->player_fighting_style_seq != g_lkFight)
    {
        g_lkFight = s->player_fighting_style_seq;
        unsigned t = s->player_fighting_style_player_id;
        int st = (int)s->player_fighting_style;
        if (t == me) g_fsLocal = st;
        else if (t < 1000) g_fsStyle[t] = (unsigned char)st;
        snprintf(b, sizeof(b), "fighting_style: recv id=%u style=%d seq=%u local=%d", t, st, (unsigned)s->player_fighting_style_seq, t == me ? 1 : 0);
        samp_ios_crumb(b);
    }
}
// 0 when the server has not sent a skin for the local player, else 1 with the skin and a sequence that grows with each new one
extern "C" int samp_ios_local_skin(int *skin, unsigned *seq)
{
    if (g_skLocal < 0) return 0;
    *skin = g_skLocal;
    *seq = g_skLocalSeq;
    return 1;
}
// fighting style for a remote player id, or for the local player with id -1; 0 = none sent
extern "C" int samp_ios_fight_style(int id)
{
    if (id == -1) return g_fsLocal;
    if (id < 0 || id >= 1000) return 0;
    return g_fsStyle[id];
}
// STEP7-4 animations, clear animations and special action (net side). libsamp raknet_client_adapter.cpp: RPC 86 decode_apply_animation_payload (uint16 player, uint8 lib len + lib,
// uint8 name len + name, float delta (finite, > 0, <= 100), bool loop / lock_x / lock_y / freeze, int32 time; the adapter has already checked all of it), RPC 87 = uint16 player (clear
// animations), RPC 88 = uint8 special action. runtime_bridge.c applies animations only to a streamed actor (mp_session_apply_animation_compat, "drop_apply_animation ...
// reason=actor_not_streamed"), and a special action only to the local player: 10 HANDSUP, 11 USECELLPHONE, 2 JETPACK and 0 NONE; every other value stays "safe_subset_pending=1" in libsamp.
// This file has no engine headers, so it only queues what the server wants; Main.cpp's SampApplyAnim applies it. kind 1 = apply animation, 2 = clear animations, 3 = special action.
// who = -1 for the local player, else the remote player id. The adapter keeps one slot per RPC, so two animations that arrive between two ticks collapse into the newest, as in libsamp.
struct SampAnimOp { int kind, who, fl, tms; float delta; char lib[64], name[64]; };
static SampAnimOp g_aq[16];
static int g_aqh = 0, g_aqt = 0;
static uint32_t g_a4Apply = 0, g_a4Clear = 0, g_a4Special = 0;
static const char *SampAnimPush(const SampAnimOp &o)
{
    int n = (g_aqt + 1) % 16;
    if (n == g_aqh) return "DROPPED (queue full)";
    g_aq[g_aqt] = o;
    g_aqt = n;
    return "queued";
}
static void SampAnimReset(const char *why)
{
    // what the snapshot still holds from the old session counts as seen; the adapter zeroes these sequences when it starts a new session
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    g_a4Apply = s->apply_animation_seq; g_a4Clear = s->clear_animations_seq; g_a4Special = s->special_action_seq;
    g_aqh = g_aqt = 0;
    char b[100];
    snprintf(b, sizeof(b), "anim: reset reason=%s", why);
    samp_ios_crumb(b);
}
static void SampAnim()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (!samp_raknet_client_is_connected(g_c)) return;
    unsigned me = (s->flags & SAMP_RAKNET_RPC_FLAG_INIT_GAME) ? s->init_local_player_id : (s->auth_local_player_id_valid ? s->auth_local_player_id : 0xFFFFu);
    char b[220];
    if (s->apply_animation_seq == 0u) g_a4Apply = 0;
    else if (s->apply_animation_seq != g_a4Apply)
    {
        g_a4Apply = s->apply_animation_seq;
        unsigned t = s->apply_animation_player_id;
        if (t == me || (t < 1000 && g_rp[t].active))
        {
            SampAnimOp o;
            memset(&o, 0, sizeof(o));
            o.kind = 1; o.who = t == me ? -1 : (int)t;
            o.delta = s->apply_animation_delta;
            o.fl = (s->apply_animation_loop ? 1 : 0) | (s->apply_animation_lock_x ? 2 : 0) | (s->apply_animation_lock_y ? 4 : 0) | (s->apply_animation_freeze ? 8 : 0);
            o.tms = (int)s->apply_animation_time;
            memcpy(o.lib, s->apply_animation_lib, sizeof(o.lib) - 1);
            memcpy(o.name, s->apply_animation_name, sizeof(o.name) - 1);
            const char *q = SampAnimPush(o);
            snprintf(b, sizeof(b), "anim: apply recv id=%u lib='%s' name='%s' delta=%.3f flags=%d/%d/%d/%d time=%d seq=%u local=%d %s", t, o.lib, o.name, (double)o.delta, o.fl & 1, (o.fl >> 1) & 1, (o.fl >> 2) & 1, (o.fl >> 3) & 1, o.tms, (unsigned)s->apply_animation_seq, t == me ? 1 : 0, q);
        }
        else
            snprintf(b, sizeof(b), "anim: apply dropped id=%u lib='%s' name='%s' seq=%u (remote player not present, as libsamp actor_not_streamed)", t, s->apply_animation_lib, s->apply_animation_name, (unsigned)s->apply_animation_seq);
        samp_ios_crumb(b);
    }
    if (s->clear_animations_seq == 0u) g_a4Clear = 0;
    else if (s->clear_animations_seq != g_a4Clear)
    {
        g_a4Clear = s->clear_animations_seq;
        unsigned t = s->clear_animations_player_id;
        if (t == me || (t < 1000 && g_rp[t].active))
        {
            SampAnimOp o;
            memset(&o, 0, sizeof(o));
            o.kind = 2; o.who = t == me ? -1 : (int)t;
            const char *q = SampAnimPush(o);
            snprintf(b, sizeof(b), "anim: clear recv id=%u seq=%u local=%d %s", t, (unsigned)s->clear_animations_seq, t == me ? 1 : 0, q);
        }
        else
            snprintf(b, sizeof(b), "anim: clear dropped id=%u seq=%u (remote player not present)", t, (unsigned)s->clear_animations_seq);
        samp_ios_crumb(b);
    }
    if (s->special_action_seq == 0u) g_a4Special = 0;
    else if (s->special_action_seq != g_a4Special)
    {
        g_a4Special = s->special_action_seq;
        int a = (int)s->special_action;
        if (a == 0 || a == 2 || a == 10 || a == 11)
        {
            SampAnimOp o;
            memset(&o, 0, sizeof(o));
            o.kind = 3; o.who = -1; o.tms = a;
            const char *q = SampAnimPush(o);
            snprintf(b, sizeof(b), "special_action: recv action=%d seq=%u %s", a, (unsigned)s->special_action_seq, q);
        }
        else
            snprintf(b, sizeof(b), "special_action: recv action=%d seq=%u not applied (libsamp itself leaves it at safe_subset_pending=1)", a, (unsigned)s->special_action_seq);
        samp_ios_crumb(b);
    }
}
// the oldest queued operation: 0 when there is none. It stays queued until the engine side pops it, so an animation block that is still loading holds the queue in order.
extern "C" int samp_ios_anim_peek(int *kind, int *who, char *lib, char *name, float *delta, int *fl, int *tms)
{
    if (g_aqh == g_aqt) return 0;
    const SampAnimOp &o = g_aq[g_aqh];
    *kind = o.kind; *who = o.who; *delta = o.delta; *fl = o.fl; *tms = o.tms;
    memcpy(lib, o.lib, sizeof(o.lib)); lib[63] = 0;
    memcpy(name, o.name, sizeof(o.name)); name[63] = 0;
    return 1;
}
extern "C" void samp_ios_anim_pop() { if (g_aqh != g_aqt) g_aqh = (g_aqh + 1) % 16; }
// STEP7-3 ammo, money and spawn weapons (net side). libsamp raknet_client_adapter.cpp: RPC 145 = uint8 weapon + uint16 ammo (weapon > 46 is dropped before
// player_ammo_seq is bumped), RPC 18 = int32 amount into give_money_events (ring of SAMP_RAKNET_GIVE_MONEY_EVENT_RING), RPC 20 = reset money (reset_player_money_seq),
// SetSpawnInfo weapons in spawn_weapons[3] / spawn_weapon_ammo[3]. runtime_bridge.c network_prepare applies a new give-money event for every ring entry whose seq is
// above the last applied one and, when none matched, the plain give_player_money value once (opcode 0x0109); ammo through gta_local_set_weapon_ammo_compat, which only
// writes a slot that already holds that weapon; reset money adds minus the current money; spawn finalize gives spawn_weapons[2], [1], [0] in that order when
// weapon > 0 and ammo != 0, with ammo 9999 when the stored ammo is negative. Everything goes through the weapon queue of STEP6 (SampWPush, applied by
// SampWeaponApply in Main.cpp): kind 6 = set ammo (weapon, ammo), 7 = give money (amount), 8 = reset money.
static uint32_t g_w3Ammo = 0, g_w3Give = 0, g_w3ResetMoney = 0;
static void SampSpawnWeapons(const char *why)
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (!s || s->spawn_info_seq == 0u) return;
    char b[160];
    int n = 0;
    for (int i = 2; i >= 0; --i)
    {
        int32_t w = s->spawn_weapons[i], am = s->spawn_weapon_ammo[i];
        if (w > 0 && w <= 46 && am != 0)
        {
            SampWPush(1, (int)w, am > 0 ? (int)am : 9999);
            n++;
            snprintf(b, sizeof(b), "spawn_weapons: %s slot=%d weapon=%d ammo=%d queued", why, i, (int)w, am > 0 ? (int)am : 9999);
            samp_ios_crumb(b);
        }
    }
    snprintf(b, sizeof(b), "spawn_weapons: %s seq=%u queued=%d (weapons %d/%d/%d ammo %d/%d/%d)", why, (unsigned)s->spawn_info_seq, n, (int)s->spawn_weapons[0],
             (int)s->spawn_weapons[1], (int)s->spawn_weapons[2], (int)s->spawn_weapon_ammo[0], (int)s->spawn_weapon_ammo[1], (int)s->spawn_weapon_ammo[2]);
    samp_ios_crumb(b);
}
static void SampMoneyAmmoReset(const char *why)
{
    // what the snapshot still holds from the old session counts as seen; the adapter zeroes these sequences when it starts a new session
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    g_w3Ammo = s->player_ammo_seq; g_w3Give = s->give_player_money_seq; g_w3ResetMoney = s->reset_player_money_seq;
    char b[100];
    snprintf(b, sizeof(b), "money_ammo: reset reason=%s", why);
    samp_ios_crumb(b);
}
static void SampMoneyAmmo()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (!samp_raknet_client_is_connected(g_c)) return;
    char b[160];
    if (s->player_ammo_seq == 0u) g_w3Ammo = 0;
    else if (s->player_ammo_seq != g_w3Ammo)
    {
        g_w3Ammo = s->player_ammo_seq;
        SampWPush(6, (int)s->player_ammo_weapon, (int)s->player_ammo);
        snprintf(b, sizeof(b), "ammo: recv weapon=%u ammo=%u seq=%u queued", (unsigned)s->player_ammo_weapon, (unsigned)s->player_ammo, (unsigned)s->player_ammo_seq);
        samp_ios_crumb(b);
    }
    if (s->reset_player_money_seq == 0u) g_w3ResetMoney = 0;
    else if (s->reset_player_money_seq != g_w3ResetMoney)
    {
        g_w3ResetMoney = s->reset_player_money_seq;
        SampWPush(8, 0, 0);
        snprintf(b, sizeof(b), "money: reset recv seq=%u queued", (unsigned)s->reset_player_money_seq);
        samp_ios_crumb(b);
    }
    if (s->give_player_money_seq == 0u) g_w3Give = 0;
    else if (s->give_player_money_seq != g_w3Give)
    {
        uint32_t n = s->give_money_event_count;
        if (n > SAMP_RAKNET_GIVE_MONEY_EVENT_RING) n = SAMP_RAKNET_GIVE_MONEY_EVENT_RING;
        uint32_t latest = g_w3Give;
        for (uint32_t i = 0; i < n; i++)
        {
            const samp_raknet_give_money_event &e = s->give_money_events[i];
            if (e.seq > g_w3Give && e.seq <= s->give_player_money_seq)
            {
                SampWPush(7, (int)e.amount, 0);
                latest = e.seq;
                snprintf(b, sizeof(b), "money: give recv seq=%u amount=%d queued", (unsigned)e.seq, (int)e.amount);
                samp_ios_crumb(b);
            }
        }
        if (latest == g_w3Give)
        {
            SampWPush(7, (int)s->give_player_money, 0);
            latest = s->give_player_money_seq;
            snprintf(b, sizeof(b), "money: give recv fallback seq=%u amount=%d queued", (unsigned)s->give_player_money_seq, (int)s->give_player_money);
            samp_ios_crumb(b);
        }
        g_w3Give = latest;
    }
}
static void SampWeapons()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (s->reset_player_weapons_seq && s->reset_player_weapons_seq != g_wResetSeq)
    {
        g_wResetSeq = s->reset_player_weapons_seq;
        SampWPush(3, 0, 0);
    }
    for (;;)
    {
        const samp_raknet_given_weapon_event *best = 0;
        unsigned n = s->given_weapon_event_count < SAMP_RAKNET_GIVE_WEAPON_EVENT_RING ? s->given_weapon_event_count : SAMP_RAKNET_GIVE_WEAPON_EVENT_RING;
        for (unsigned i = 0; i < n; i++)
        {
            const samp_raknet_given_weapon_event *e = &s->given_weapon_events[i];
            if (e->seq > g_wGivenSeq && (!best || e->seq < best->seq)) best = e;
        }
        if (!best) break;
        g_wGivenSeq = best->seq;
        SampWPush(1, (int)best->weapon, (int)best->ammo);
    }
    if (s->player_armed_weapon_seq && s->player_armed_weapon_seq != g_wArmedSeq)
    {
        g_wArmedSeq = s->player_armed_weapon_seq;
        SampWPush(2, (int)s->player_armed_weapon, 0);
    }
    if (s->player_health_seq && s->player_health_seq != g_wHealthSeq)
    {
        g_wHealthSeq = s->player_health_seq;
        SampWPush(4, (int)(s->player_health + 0.5f), 0);
    }
    if (s->player_armour_seq && s->player_armour_seq != g_wArmourSeq)
    {
        g_wArmourSeq = s->player_armour_seq;
        SampWPush(5, (int)(s->player_armour + 0.5f), 0);
    }
}
extern "C" int samp_ios_weapon_take(int *k, int *a, int *b)
{
    if (g_wqh == g_wqt) return 0;
    *k = g_wq[g_wqh].kind; *a = g_wq[g_wqh].a; *b = g_wq[g_wqh].b;
    g_wqh = (g_wqh + 1) % 64;
    return 1;
}
static int g_lsHealth = 100, g_lsArmour = 0, g_lsWeapon = 0, g_lsKeys = 0;
extern "C" void samp_ios_set_local_state(int health, int armour, int weapon, int keys)
{
    g_lsHealth = health < 0 ? 0 : (health > 255 ? 255 : health);
    g_lsArmour = armour < 0 ? 0 : (armour > 255 ? 255 : armour);
    g_lsWeapon = weapon < 0 ? 0 : (weapon > 255 ? 255 : weapon);
    g_lsKeys = keys;
}
// libsamp local_weapon_damage_compat
static float SampWeaponDamage(int w)
{
    switch (w)
    {
    case 22: case 23: return 8.25f;
    case 24: return 46.2f;
    case 25: case 26: case 27: return 25.0f;
    case 28: case 29: case 32: return 6.6f;
    case 30: case 31: return 9.9f;
    case 33: case 34: return 25.0f;
    default: return 5.0f;
    }
}
extern "C" void samp_ios_send_impact(int weapon, int hitType, int hitId, const float *origin, const float *hit, const float *offset)
{
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c)) return;
    samp_raknet_bullet_sync b;
    memset(&b, 0, sizeof(b));
    b.hit_type = (uint8_t)hitType;
    b.hit_id = (uint16_t)hitId;
    b.weapon_id = (uint8_t)weapon;
    memcpy(b.origin, origin, 12);
    memcpy(b.hit_position, hit, 12);
    memcpy(b.offset, offset, 12);
    int r = samp_raknet_client_send_bullet_sync(g_c, &b);
    char cb[96];
    snprintf(cb, sizeof(cb), "bullet impact w=%d type=%d id=%d r=%d", weapon, hitType, hitId, r);
    samp_ios_crumb(cb);
}
extern "C" void samp_ios_send_damage(int target, float damage, int weapon, int bodypart)
{
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c)) return;
    int r = samp_raknet_client_send_give_take_damage(g_c, 0, (uint16_t)target, damage, (uint32_t)weapon, (uint32_t)bodypart);
    char cb[112];
    snprintf(cb, sizeof(cb), "give damage target=%d damage=%.3f w=%d bodypart=%d r=%d", target, (double)damage, weapon, bodypart, r);
    samp_ios_crumb(cb);
}
extern "C" void samp_ios_send_death(int reason, int killer)
{
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c)) return;
    int r = samp_raknet_client_send_death_notification(g_c, (uint8_t)reason, (uint16_t)killer);
    char cb[80];
    snprintf(cb, sizeof(cb), "death sent reason=%d killer=%d r=%d", reason, killer, r);
    samp_ios_crumb(cb);
}
// 0 = idle, 1 = spawn position queued, 2 = position handed to the engine, RPC due
// (libsamp: local_respawn_pending APPLY -> RPC, runtime_bridge.c)
static int g_respPend = 0;
static void SampSendRespawnNow()
{
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c)) return;
    int r = samp_raknet_client_send_respawn_notification(g_c);
    char cb[64];
    snprintf(cb, sizeof(cb), "respawn sent r=%d", r);
    samp_ios_crumb(cb);
}
extern "C" int samp_ios_spawn_point(float *out)
{
    if (!g_snap || g_snap->spawn_info_seq == 0) return 0;
    memcpy(out, g_snap->spawn_pos, 12);
    out[3] = g_snap->spawn_rotation;
    return 1;
}
extern "C" void samp_ios_send_respawn()
{
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c)) return;
    if (g_snap && g_snap->spawn_info_seq != 0)
    {
        // libsamp reuses the stored SpawnInfo on respawn; the RPC follows once it is applied
        memcpy(g_lp, g_snap->spawn_pos, 12);
        g_lp[2] += 1.0f;
        g_lp[3] = g_snap->spawn_rotation;
        g_lp_dirty = 1;
        g_respPend = 1;
        SampSpawnWeapons("respawn");
        samp_ios_crumb("respawn: spawn_pos queued, RPC after apply");
        return;
    }
    SampSendRespawnNow();
}
static volatile int g_wcycle = 0;
extern "C" void samp_ios_weapon_cycle(int dir) { g_wcycle = dir; }
extern "C" int samp_ios_weapon_cycle_take() { int d = g_wcycle; g_wcycle = 0; return d; }
// STEP3UI dialog lifecycle: libsamp runtime_bridge.c dialog_compat_update_from_snapshot / dialog_compat_submit
extern "C" void IOSDialogHide();
static double g_dlg_at = 0;
static int g_dlgState = 0; // 0 none, 1 waiting to show, 2 on screen, 3 answered
static unsigned g_dlgSig = 0;
static unsigned SampHash(unsigned h, const char *p)
{
    for (; *p; p++) h = (h ^ (unsigned char)*p) * 16777619u;
    return (h ^ 31u) * 16777619u;
}
static void SampDialog()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    int active = samp_raknet_client_is_connected(g_c) && (s->flags & SAMP_RAKNET_RPC_FLAG_DIALOG) && s->last_dialog_id != 0xFFFFu;
    if (!active)
    {
        if (g_dlgState == 2) { IOSDialogHide(); samp_ios_crumb("dialog hidden by server"); }
        g_dlgState = 0;
        return;
    }
    unsigned sig = 2166136261u ^ (s->last_dialog_id | ((unsigned)s->last_dialog_style << 16));
    sig = SampHash(SampHash(SampHash(SampHash(sig, s->dialog_title), s->dialog_info), s->dialog_button1), s->dialog_button2);
    if (g_dlgState == 0 || sig != g_dlgSig)
    {
        g_dlg_at = g_dlgState == 0 ? Now() + 0.7 : 0;
        g_dlgState = 1;
        g_dlgSig = sig;
        g_dlg_id = (int)s->last_dialog_id;
    }
    if (g_dlgState == 1 && Now() >= g_dlg_at)
    {
        int st = (int)s->last_dialog_style;
        if (st > 5) return;
        IOSDialogShow(g_dlg_id, st, s->dialog_title, s->dialog_info, s->dialog_button1, s->dialog_button2);
        g_dlgState = 2;
        char cb[64]; snprintf(cb, sizeof(cb), "dialog show id=%d style=%d", g_dlg_id, st); samp_ios_crumb(cb);
        return;
    }
    if (g_dlgState == 2)
    {
        int di = 0, db = 0, dt = -1;
        char dn[256];
        if (!IOSDialogTake(&di, &db, &dt, dn, 256) || di != g_dlg_id) return;
        int rc = samp_raknet_client_queue_dialog_response(g_c, (uint16_t)di, (uint8_t)db, (int16_t)dt, dn);
        g_dlgState = 3;
        char cb[80]; snprintf(cb, sizeof(cb), "dialog answer id=%d button=%d item=%d rc=%d", di, db, dt, rc); samp_ios_crumb(cb);
    }
}

// STEP_MENU_V1 libsamp runtime_bridge.c menu_compat_update_from_snapshot (6976-7017), menu_compat_submit (7045-7075), menu_compat_quit (7077-7095).
// The panel is shown when the server's menu is active and valid (menu id < SAMP_RAKNET_MAX_MENUS) and is rebuilt when the menu event seq or the menu id changes;
// Select sends samp_raknet_client_send_menu_select(row), Cancel sends samp_raknet_client_send_menu_quit(). The adapter clears the active menu itself after a
// successful send (raknet_client_adapter.cpp 8463-8515), so the panel is dropped on result 0 and rebuilt on any other result, as libsamp's overlay stays active.
extern "C" void IOSMenuShow(int, const char *, int, int, const char *, const char *, int, const char *, const unsigned char *);
extern "C" void IOSMenuHide();
extern "C" int IOSMenuTake(int *, int *);
static int g_menuOn = 0, g_menuId = -1;
static uint32_t g_menuSeq = 0;
static void SampMenu()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    int up = samp_raknet_client_is_connected(g_c) ? 1 : 0;
    bool active = up && s->menu_active && s->menu.valid && s->menu.menu_id < SAMP_RAKNET_MAX_MENUS;
    char cb[200];
    if (!active)
    {
        if (g_menuOn)
        {
            IOSMenuHide();
            g_menuOn = 0;
            snprintf(cb, sizeof(cb), "menu_overlay: hidden event_seq=%u action=%u menu=%u", (unsigned)s->menu_event_seq, (unsigned)s->menu_event_action, (unsigned)s->menu_event_id);
            samp_ios_crumb(cb);
        }
        if (up) g_menuSeq = s->menu_event_seq;
        return;
    }
    const samp_raknet_menu_state &m = s->menu;
    if (!g_menuOn || g_menuSeq != s->menu_event_seq || g_menuId != (int)m.menu_id)
    {
        int rows = (int)m.column_item_count[0];
        if ((int)m.column_item_count[1] > rows) rows = (int)m.column_item_count[1];
        if (rows > (int)SAMP_RAKNET_MENU_MAX_ITEMS) rows = (int)SAMP_RAKNET_MENU_MAX_ITEMS;
        char cells[12 * 2 * 32];
        memset(cells, 0, sizeof(cells));
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < 2; c++) memcpy(cells + (r * 2 + c) * 32, m.items[c][r], 32);
        IOSMenuShow((int)m.menu_id, m.title, m.columns == 2u ? 2 : 1, m.interaction_enabled ? 1 : 0, m.column_header[0], m.column_header[1], rows, cells, m.row_enabled);
        g_menuOn = 1;
        g_menuId = (int)m.menu_id;
        snprintf(cb, sizeof(cb), "menu_overlay: active event_seq=%u menu=%u columns=%u rows=%u/%u interaction=%u title='%s'", (unsigned)s->menu_event_seq, (unsigned)m.menu_id,
                 (unsigned)m.columns, (unsigned)m.column_item_count[0], (unsigned)m.column_item_count[1], (unsigned)m.interaction_enabled, m.title);
        samp_ios_crumb(cb);
    }
    g_menuSeq = s->menu_event_seq;
    int act = 0, row = -1;
    if (g_menuOn && IOSMenuTake(&act, &row))
    {
        int rc;
        if (act == 1)
        {
            rc = samp_raknet_client_send_menu_select(g_c, (uint8_t)row);
            snprintf(cb, sizeof(cb), "menu_overlay: select menu=%u row=%d result=%d", (unsigned)m.menu_id, row, rc);
        }
        else
        {
            rc = samp_raknet_client_send_menu_quit(g_c);
            snprintf(cb, sizeof(cb), "menu_overlay: quit menu=%u result=%d", (unsigned)m.menu_id, rc);
        }
        samp_ios_crumb(cb);
        g_menuOn = 0;
    }
}

extern "C" int samp_ios_remote_weapon(int id, int *weapon, int *keys, unsigned *aimSeq, int *zws, float *front, float *cam)
{
    if (id < 0 || id >= 1000 || !g_rp[id].active || !g_snap) return 0;
    for (int i = 0; i < (int)SAMP_RAKNET_REMOTE_PLAYER_SYNC_RING; i++)
    {
        const samp_raknet_remote_aim_sync &a = g_snap->remote_aim_syncs[i];
        if (a.player_id == id && a.seq > g_rpAim[id].seq) g_rpAim[id] = a;
    }
    *weapon = g_rpWeapon[id];
    *keys = g_rpKeys[id];
    *aimSeq = g_rpAim[id].seq;
    *zws = g_rpAim[id].zoom_weapon_state;
    memcpy(front, g_rpAim[id].camera_front, 12);
    memcpy(cam, g_rpAim[id].camera_position, 12);
    return 1;
}
extern "C" int samp_ios_remote(int id, float *pos, float *rot, int *skin)
{
    if (id < 0 || id >= 1000 || !g_rp[id].active) return 0;
    memcpy(pos, g_rp[id].pos, 12);
    *rot = g_rp[id].rot;
    *skin = g_rp[id].skin;
    return 1;
}
extern "C" unsigned samp_ios_remote_gen(int id) { return (id >= 0 && id < 1000) ? g_rpGen[id] : 0u; }
extern "C" int samp_ios_remote_health(int id) { return (id >= 0 && id < 1000) ? g_rp[id].health : 0; }
extern "C" const char *samp_ios_remote_why(int id) { return (id >= 0 && id < 1000 && g_rpWhy[id]) ? g_rpWhy[id] : "unknown"; }

extern "C" int samp_ios_veh(int id, int *model, float *pos, float *rot, float *health, int *c1, int *c2, float *q, int *driven, float *spd)
{
    if (id < 0 || id >= 2000 || !g_veh[id].active) return 0;
    SampVeh &v = g_veh[id];
    *model = v.model;
    memcpy(pos, v.pos, 12);
    *rot = v.rot;
    *health = v.health;
    *c1 = v.c1;
    *c2 = v.c2;
    memcpy(q, v.q, 16);
    *driven = (v.hasQ && Now() - v.at < 0.5) ? 1 : 0;
    memcpy(spd, v.spd, 12);
    return 1;
}
extern "C" const char *samp_ios_veh_plate(int id) { return (id >= 0 && id < 2000) ? g_vehPlate[id] : ""; }
// out: engine, lights, doors, interior, paintjob, tyres, trailer, objective, panel, door, light, mask, ncomp, comp[4]
extern "C" void samp_ios_veh_state(int id, int *out)
{
    SampVehState &s = g_vs[id];
    const int v[17] = { s.engine, s.lights, s.doors, s.interior, s.paintjob, s.tyres, s.trailer, s.objective, (int)s.panel, (int)s.door,
                        (int)s.light, (int)s.mask, s.ncomp, s.comp[0], s.comp[1], s.comp[2], s.comp[3] };
    memcpy(out, v, sizeof(v));
    s.mask = 0;
    s.ncomp = 0;
}
extern "C" unsigned samp_ios_veh_gen(int id) { return (id >= 0 && id < 2000) ? g_vehGen[id] : 0u; }
extern "C" int samp_ios_camq_take(int *kind, int *a, int *b, float *f)
{
    if (g_camQh >= g_camQn) { g_camQh = g_camQn = 0; return 0; }
    const SampCamCmd &c = g_camQ[g_camQh++];
    *kind = c.kind; *a = c.a; *b = c.b;
    memcpy(f, c.f, sizeof(c.f));
    return 1;
}
// libsamp client_spectator_sync_compat (45548-45590): every 200 ms, camera position plus the analog axes and the fire key only
extern "C" void samp_ios_send_spectator(float x, float y, float z, int lr, int ud)
{
    static double last = 0;
    static unsigned n = 0;
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c)) return;
    double t = Now();
    if (last != 0 && t - last < 0.2) return;
    samp_raknet_spectator_sync o;
    memset(&o, 0, sizeof(o));
    o.left_right_keys = (uint16_t)(int16_t)lr;
    o.up_down_keys = (uint16_t)(int16_t)ud;
    o.keys = (uint16_t)(g_lsKeys & 4);
    o.position[0] = x; o.position[1] = y; o.position[2] = z;
    if (samp_raknet_client_send_spectator_sync(g_c, &o) == 0)
    {
        last = t;
        if (n++ % 25 == 0)
        {
            char cb[120];
            snprintf(cb, sizeof(cb), "spectator_sync: #%u camera_pos=(%.3f,%.3f,%.3f)", n, (double)x, (double)y, (double)z);
            samp_ios_crumb(cb);
        }
    }
}
extern "C" unsigned samp_ios_veh_ages(int id) { return (id >= 0 && id < 2000) ? g_vs[id].ages : 0u; }
extern "C" int samp_ios_forced_take(int kind, float *out)
{
    if (kind < 0 || kind > 3 || !g_fmPend[kind]) return 0;
    g_fmPend[kind] = 0;
    memcpy(out, g_fm[kind], 16);
    return 1;
}
extern "C" int samp_ios_veh_dirty(int id)
{
    if (id < 0 || id >= 2000) return 0;
    int d = g_veh[id].dirty;
    g_veh[id].dirty = 0;
    return d;
}
extern "C" int samp_ios_remote_veh(int pid, int *vid, int *seat)
{
    if (pid < 0 || pid >= 1000 || !g_rpVeh[pid]) return 0;
    *vid = g_rpVeh[pid] - 1;
    *seat = g_rpSeat[pid];
    return 1;
}
extern "C" int samp_ios_put_peek(int *vid, int *seat)
{
    if (g_putVeh < 0) return 0;
    if (Now() - g_putAt > 10.0) { g_putVeh = -1; return 0; }
    *vid = g_putVeh;
    *seat = g_putSeat;
    return 1;
}
extern "C" void samp_ios_put_done() { g_putVeh = -1; }
extern "C" void samp_ios_send_enter(int vid, int passenger)
{
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c) || vid < 0 || vid >= 2000) return;
    int rc = samp_raknet_client_send_enter_vehicle(g_c, (uint16_t)vid, (uint8_t)passenger);
    char cb[64]; snprintf(cb, sizeof(cb), "send enter v=%d pass=%d rc=%d", vid, passenger, rc); samp_ios_crumb(cb);
}
extern "C" void samp_ios_send_exit(int vid)
{
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c) || vid < 0 || vid >= 2000) return;
    int rc = samp_raknet_client_send_exit_vehicle(g_c, (uint16_t)vid);
    char cb[64]; snprintf(cb, sizeof(cb), "send exit v=%d rc=%d", vid, rc); samp_ios_crumb(cb);
}
static unsigned g_outOnfoot = 0, g_outIncar = 0, g_outPass = 0, g_outFail = 0;
static void SampOutFail(const char *kind, int r)
{
    g_outFail++;
    if (g_outFail <= 20 || (g_outFail % 100) == 0)
    {
        char cb[112];
        snprintf(cb, sizeof(cb), "sync send FAILED kind=%s r=%d total_failed=%u", kind, r, g_outFail);
        samp_ios_crumb(cb);
    }
}
extern "C" void samp_ios_send_incar(int vid, const float *q, const float *pos, const float *spd, float vhealth, int keys, int lr, int ud)
{
    static double last = 0;
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c) || vid < 0 || vid >= 2000) return;
    double t = Now();
    if (t - last < 0.033) return;
    last = t;
    samp_raknet_incar_sync o;
    memset(&o, 0, sizeof(o));
    o.vehicle_id = (uint16_t)vid;
    o.left_right_keys = (uint16_t)(int16_t)lr;
    o.up_down_keys = (uint16_t)(int16_t)ud;
    o.keys = (uint16_t)keys;
    memcpy(o.quaternion, q, 16);
    memcpy(o.position, pos, 12);
    memcpy(o.move_speed, spd, 12);
    o.vehicle_health = vhealth;
    o.player_health = (uint8_t)g_lsHealth;
    o.player_armour = (uint8_t)g_lsArmour;
    { int r_ = samp_raknet_client_send_incar_sync(g_c, &o); if (r_ == 0) g_outIncar++; else SampOutFail("incar", r_); }
}
extern "C" void samp_ios_send_passenger(int vid, int seat, const float *pos, int keys, int lr, int ud)
{
    static double last = 0;
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c) || vid < 0 || vid >= 2000 || seat < 1 || seat > 7) return;
    double t = Now();
    if (t - last < 0.033) return;
    last = t;
    samp_raknet_passenger_sync o;
    memset(&o, 0, sizeof(o));
    o.vehicle_id = (uint16_t)vid;
    o.seat_flags = (uint8_t)(seat & 0x3F);
    o.left_right_keys = (uint16_t)(int16_t)lr;
    o.up_down_keys = (uint16_t)(int16_t)ud;
    o.keys = (uint16_t)keys;
    memcpy(o.position, pos, 12);
    o.health = (uint8_t)g_lsHealth;
    o.armour = (uint8_t)g_lsArmour;
    { int r_ = samp_raknet_client_send_passenger_sync(g_c, &o); if (r_ == 0) g_outPass++; else SampOutFail("passenger", r_); }
}

static unsigned g_outAim = 0;
// libsamp send_aim_sync_compat: skipped while a respawn is pending; interval = server send rate index 4 (10..1000 ms), else 100 ms
extern "C" int samp_ios_aim_due()
{
    static double last = 0;
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c) || g_respPend != 0) return 0;
    double ms = 100.0;
    if (g_snap) { int rr = g_snap->init_send_rates[4]; if (rr >= 10 && rr <= 1000) ms = (double)rr; }
    double t = Now();
    if (last != 0 && (t - last) * 1000.0 < ms) return 0;
    last = t;
    return 1;
}
extern "C" void samp_ios_send_aim(int mode, const float *front, const float *pos, float aimZ, int zws, int weapon, int src)
{
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c)) return;
    samp_raknet_aim_sync o;
    memset(&o, 0, sizeof(o));
    o.camera_mode = (uint8_t)mode;
    memcpy(o.camera_front, front, 12);
    memcpy(o.camera_position, pos, 12);
    o.aim_z = aimZ;
    o.zoom_weapon_state = (uint8_t)zws;
    o.aspect_ratio = 0; // libsamp send_aim_sync_compat sends 0 (sender encoding not grounded in libsamp)
    int r_ = samp_raknet_client_send_aim_sync(g_c, &o);
    if (r_ == 0) g_outAim++; else SampOutFail("aim", r_);
    if (r_ == 0 && (g_outAim == 1 || (g_outAim % 40) == 0))
    {
        char cb[240];
        snprintf(cb, sizeof(cb), "aim_sync: send #%u mode=%d source=%d front=(%.5f,%.5f,%.5f) pos=(%.3f,%.3f,%.3f) aim_z=%.5f zoom_state=0x%02x weapon=%d aspect=0",
                 g_outAim, mode, src, (double)front[0], (double)front[1], (double)front[2],
                 (double)pos[0], (double)pos[1], (double)pos[2], (double)aimZ, (unsigned)zws, weapon);
        samp_ios_crumb(cb);
    }
}
// libsamp: samp_raknet_client_send_give_take_damage(client, 0, target, SAMP_LOCAL_DAMAGE_FIST_AMOUNT 5.0, weapon, SAMP_LOCAL_DAMAGE_BODYPART_TORSO 3)
extern "C" int samp_ios_send_melee(int target, float distance, int weapon)
{
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c) || target < 0 || target >= 1000) return -1;
    int r_ = samp_raknet_client_send_give_take_damage(g_c, 0, (uint16_t)target, 5.0f, (uint32_t)weapon, 3u);
    char cb[160];
    snprintf(cb, sizeof(cb), "local_damage: give target=%d distance=%.3f weapon=%d damage=5.000 bodypart=3 result=%d", target, (double)distance, weapon, r_);
    samp_ios_crumb(cb);
    return r_;
}
extern "C" int samp_ios_local_set(float *out)
{
    if (g_respPend == 2) { g_respPend = 0; SampSendRespawnNow(); }
    if (g_lp_dirty)
    {
        memcpy(g_tgt, g_lp, 16);
        g_tgt_on = 1;
        g_tgt_until = Now() + 20.0;
        g_tgt_next = 0;
        g_lp_dirty = 0;
    }
    if (!g_tgt_on) return 0;
    if (Now() > g_tgt_until) { g_tgt_on = 0; if (g_respPend == 1) g_respPend = 2; return 0; }
    if (Now() < g_tgt_next) return 0;
    g_tgt_next = Now() + 0.4;
    memcpy(out, g_tgt, 16);
    if (g_respPend == 1) g_respPend = 2;
    return 1;
}

static volatile int g_keyN = 0;
extern "C" void samp_ios_crumb(const char *);
extern "C" void samp_ios_target_reached() { g_tgt_on = 0; }
extern "C" void samp_ios_set_world(int w) { g_world = w; }

static float g_ofSpeed[3];
static int g_ofJet = 0;
static int g_ofAnimIdx = 0, g_ofAnimFlags = 0; // ONFOOT_ANIM_V1
extern "C" void samp_ios_set_onfoot_anim(int idx, int flags) { g_ofAnimIdx = idx; g_ofAnimFlags = flags; }
extern "C" void samp_ios_set_onfoot_motion(float x, float y, float z, int jet)
{
    g_ofSpeed[0] = x; g_ofSpeed[1] = y; g_ofSpeed[2] = z; g_ofJet = jet;
}
extern "C" void samp_ios_send_onfoot(float x, float y, float z, float h, int lr, int ud)
{
    static double last = 0;
    if (!g_c || g_step < 3 || !samp_raknet_client_is_connected(g_c)) return;
    double t = Now();
    // ONFOOT_INTERVAL_V1: libsamp local_sync_interval_ms_compat(0, 250)
    double ms = 250.0;
    if (g_snap) { int rr = g_snap->init_send_rates[0]; if (rr >= 10 && rr <= 1000) ms = (double)rr; }
    { static double lastMs = -1.0; if (ms != lastMs) { lastMs = ms; char ib[64]; snprintf(ib, sizeof(ib), "onfoot_interval: %.0f ms", ms); samp_ios_crumb(ib); } }
    if (last != 0 && (t - last) * 1000.0 < ms) return;
    if (g_respPend != 0) return;  // libsamp: no sync while respawn pending
    last = t;
    samp_raknet_onfoot_sync o;
    memset(&o, 0, sizeof(o));
    o.left_right_keys = (uint16_t)(int16_t)lr;
    o.up_down_keys = (uint16_t)(int16_t)ud;
    o.position[0] = x;
    o.position[1] = y;
    o.position[2] = z;
    o.surfing_vehicle_id = 0xFFFFu;  // libsamp: not surfing (0 = vehicle 0)
    { static int once = 0; if (!once) { once = 1; samp_ios_crumb("onfoot_fix: surf=65535"); } }
    o.quaternion[0] = cosf(h * -0.5f);  // ONFOOT_QUAT_V1: libsamp runtime_bridge.c:40054
    o.quaternion[3] = sinf(h * -0.5f);
    o.health = (uint8_t)g_lsHealth;
    o.armour = (uint8_t)g_lsArmour;
    o.current_weapon = (uint8_t)g_lsWeapon;
    o.keys = (uint16_t)g_lsKeys;
    memcpy(o.move_speed, g_ofSpeed, sizeof(o.move_speed));
    o.special_action = g_ofJet ? 2 : 0;  // libsamp SAMP_SPECIAL_ACTION_USEJETPACK
    o.current_animation_id = (int16_t)g_ofAnimIdx;  // ONFOOT_ANIM_V1 libsamp runtime_bridge.c:45728
    o.animation_flags = (int16_t)g_ofAnimFlags;
    { static int lastA = -1; if (g_ofAnimIdx != lastA) { lastA = g_ofAnimIdx; char ab[64]; snprintf(ab, sizeof(ab), "onfoot_anim: idx=%d flags=0x%x", g_ofAnimIdx, (unsigned)(uint16_t)g_ofAnimFlags); samp_ios_crumb(ab); } }
    if (g_ui_cmd == 9) { g_ui_cmd = 0; g_keyN = 6; samp_ios_crumb("key N sending"); }
    if (g_keyN > 0) { o.current_weapon = (uint8_t)((o.current_weapon & 0x3F) | (2 << 6)); g_keyN--; }
    { int r_ = samp_raknet_client_send_onfoot_sync(g_c, &o); if (r_ == 0) g_outOnfoot++; else SampOutFail("onfoot", r_); }
}

// STEP3UI chat + killfeed
extern "C" void IOSHudEnsure();
extern "C" int IOSHudTakeInput(char *, int);
static char g_names[1000][32];
static unsigned g_colors[1000];
// libsamp remote_player_compat_draw_name_tags_d3dx_overlay: label name(id) or player(id), player colour (white when none), health, armour
extern "C" int samp_ios_tag_info(int id, char *name, int cap, unsigned *color, int *health, int *armour)
{
    if (id < 0 || id >= 1000 || !g_rp[id].active || !g_rpTag[id]) return 0;
    if (g_names[id][0]) snprintf(name, cap, "%s(%d)", g_names[id], id); else snprintf(name, cap, "player(%d)", id);
    *color = g_colors[id] ? g_colors[id] : 0xFFFFFFFFu;
    *health = g_rp[id].health;
    *armour = g_rp[id].armour;
    return 1;
}
// libsamp remote_player_compat_name_tags_enabled: InitGame applied; draw distance from InitGame, 70 when not positive
extern "C" int samp_ios_tags_cfg(float *dist)
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    if (!s || !(s->flags & SAMP_RAKNET_RPC_FLAG_INIT_GAME)) return 0;
    float d = s->init_name_tag_draw_distance;
    *dist = (d == d && d > 0.0f && d < 3.0e38f) ? d : 70.0f;
    return 1;
}
static uint32_t g_msgSeq = 0, g_poolSeq = 0, g_killSeq = 0;
// STEP_NATIVE_CHAT: storage only; SampGame.inc draws it. Written and read on the game thread.
// libsamp chat_compat_add_colored_line: control chars become spaces, a repeat of the last line (same colour) is dropped.
// 10 lines = SAMP_CHAT_COMPAT_DEFAULT_PAGE_SIZE
#define SAMP_CHAT_PAGE 10
static char g_hist[SAMP_CHAT_PAGE][256];
static unsigned g_histRgb[SAMP_CHAT_PAGE];
static int g_histN = 0;
static void SampChatAdd(unsigned rgb, const char *text)
{
    char line[256];
    snprintf(line, sizeof(line), "%s", text);
    for (char *p = line; *p; p++)
        if ((unsigned char)*p < ' ') *p = ' ';
    if (!line[0]) return;
    if (g_histN && g_histRgb[g_histN - 1] == rgb && !strcmp(g_hist[g_histN - 1], line)) return;
    if (g_histN == SAMP_CHAT_PAGE)
    {
        memmove(g_hist, g_hist + 1, sizeof(g_hist[0]) * (SAMP_CHAT_PAGE - 1));
        memmove(g_histRgb, g_histRgb + 1, sizeof(g_histRgb[0]) * (SAMP_CHAT_PAGE - 1));
        g_histN--;
    }
    memcpy(g_hist[g_histN], line, sizeof(line));
    g_histRgb[g_histN++] = rgb;
}
extern "C" int samp_ios_chat_count() { return g_histN; }
extern "C" const char *samp_ios_chat_get(int i, unsigned *rgb)
{
    if (i < 0 || i >= g_histN) return "";
    *rgb = g_histRgb[i];
    return g_hist[i];
}

// libsamp death_window_compat_push_event: fixed slots, always shift up, newest in the last slot
static samp_raknet_death_window_event g_kills[SAMP_RAKNET_DEATH_WINDOW_MAX_ENTRIES];
static unsigned char g_killOn[SAMP_RAKNET_DEATH_WINDOW_MAX_ENTRIES];

static void SampGap(const char *what, uint32_t last, uint32_t seq)
{
    static int n = 0;
    if (seq <= last + 1 || n >= 30) return;
    n++;
    char cb[64]; snprintf(cb, sizeof(cb), "%s events MISSED %u", what, (unsigned)(seq - last - 1)); samp_ios_crumb(cb);
}

// libsamp death_window_compat_player_name / _player_color: name, else World or Player<id>; colour, else 0xE5E5E5
static void SampDeathName(unsigned id, char *out, int cap, unsigned *rgb)
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    unsigned me = 0xFFFFu;
    if (s && (s->flags & SAMP_RAKNET_RPC_FLAG_INIT_GAME)) me = s->init_local_player_id;
    else if (s && s->auth_local_player_id_valid) me = s->auth_local_player_id;
    *rgb = id < 1000 && g_colors[id] ? (g_colors[id] >> 8) & 0xFFFFFFu : 0xE5E5E5u;
    if (id == 0xFFFFu) snprintf(out, cap, "World");
    else if (id == me) snprintf(out, cap, "%s", g_jp.nickname);
    else if (id < 1000 && g_names[id][0]) snprintf(out, cap, "%s", g_names[id]);
    else snprintf(out, cap, "Player%u", id);
}
extern "C" int samp_ios_death_slots() { return (int)SAMP_RAKNET_DEATH_WINDOW_MAX_ENTRIES; }
extern "C" int samp_ios_death_get(int i, char *killer, unsigned *killerRgb, char *killee, unsigned *killeeRgb, int cap, int *reason, int *hasKiller)
{
    if (i < 0 || i >= (int)SAMP_RAKNET_DEATH_WINDOW_MAX_ENTRIES || !g_killOn[i]) return 0;
    const samp_raknet_death_window_event &e = g_kills[i];
    SampDeathName(e.killer_id, killer, cap, killerRgb);
    SampDeathName(e.killee_id, killee, cap, killeeRgb);
    *reason = e.reason;
    *hasKiller = e.killer_id != 0xFFFFu && e.killer_id != e.killee_id;
    return 1;
}

static void SampUi()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    int conn = samp_raknet_client_is_connected(g_c) ? 1 : 0;
    static int wasConn = 0;
    if (wasConn && !conn)
    {
        memset(g_names, 0, sizeof(g_names));
        memset(g_colors, 0, sizeof(g_colors));
        memset(g_killOn, 0, sizeof(g_killOn));
        memset(g_vehPlate, 0, sizeof(g_vehPlate));
        SampChatAdd(0xECECECu, "{FF6060}Disconnected from server.");
    }
    wasConn = conn;
    static double nextEnsure = 0;
    if (Now() > nextEnsure) { nextEnsure = Now() + 1.0; IOSHudEnsure(); }

    // player pool first, so chat and killfeed names are current. The snapshot copies each ring oldest first.
    if (s->player_pool_event_count && s->player_pool_events[s->player_pool_event_count - 1].seq < g_poolSeq) g_poolSeq = 0;
    for (uint32_t i = 0; i < s->player_pool_event_count && i < SAMP_RAKNET_PLAYER_POOL_EVENT_RING; i++)
    {
        const samp_raknet_player_pool_event &e = s->player_pool_events[i];
        if (e.seq <= g_poolSeq) continue;
        SampGap("player pool", g_poolSeq, e.seq);
        g_poolSeq = e.seq;
        if (e.player_id >= 1000) continue;
        if (e.action == SAMP_RAKNET_PLAYER_POOL_ACTION_JOIN || e.action == SAMP_RAKNET_PLAYER_POOL_ACTION_RENAME)
            snprintf(g_names[e.player_id], sizeof(g_names[0]), "%.31s", e.name);
        if (e.action == SAMP_RAKNET_PLAYER_POOL_ACTION_JOIN || e.action == SAMP_RAKNET_PLAYER_POOL_ACTION_COLOR)
            g_colors[e.player_id] = e.color;
    }

    // chat: libsamp chat_compat_samp_color_to_argb, new lines picked by seq
    if (s->client_message_count && s->client_messages[s->client_message_count - 1].seq < g_msgSeq) g_msgSeq = 0;
    for (uint32_t i = 0; i < s->client_message_count && i < SAMP_RAKNET_CLIENT_MESSAGE_RING; i++)
    {
        const samp_raknet_client_message_probe &m = s->client_messages[i];
        if (m.seq <= g_msgSeq || !m.text[0]) continue;
        SampGap("chat", g_msgSeq, m.seq);
        g_msgSeq = m.seq;
        // libsamp chat_compat_samp_color_to_argb: RGB is color >> 8
        SampChatAdd((unsigned)((m.color >> 8) & 0xFFFFFFu), m.text);
    }

    // killfeed: libsamp death_window_compat_push_event
    if (s->death_window_event_count && s->death_window_events[s->death_window_event_count - 1].seq < g_killSeq) g_killSeq = 0;
    for (uint32_t i = 0; i < s->death_window_event_count && i < SAMP_RAKNET_DEATH_WINDOW_EVENT_RING; i++)
    {
        const samp_raknet_death_window_event &e = s->death_window_events[i];
        if (e.seq <= g_killSeq) continue;
        g_killSeq = e.seq;
        if (e.action == SAMP_RAKNET_DEATH_WINDOW_ACTION_CLEAR) { memset(g_killOn, 0, sizeof(g_killOn)); continue; }
        if (e.action != SAMP_RAKNET_DEATH_WINDOW_ACTION_ADD || e.killee_id == 0xFFFFu) continue;
        const int last = (int)SAMP_RAKNET_DEATH_WINDOW_MAX_ENTRIES - 1;
        memmove(g_kills, g_kills + 1, sizeof(g_kills[0]) * last);
        memmove(g_killOn, g_killOn + 1, (size_t)last);
        g_kills[last] = e;
        g_killOn[last] = 1;
    }

    // input: libsamp chat_input_submit_compat. The text is not written to crumbs (it may hold a password).
    char in[129];
    if (IOSHudTakeInput(in, sizeof(in)))
    {
        int rc = -1, cmd = in[0] == '/';
        if (!conn) SampChatAdd(0xECECECu, "{FF6060}Chat not connected.");
        else
        {
            if (!strncasecmp(in, "/rcon", 5) && (in[5] == ' ' || !in[5]))
                rc = samp_raknet_client_send_rcon_command(g_c, in[5] ? in + 6 : "");
            else if (cmd)
                rc = samp_raknet_client_send_server_command(g_c, in);
            else
                rc = samp_raknet_client_send_chat(g_c, in);
            if (rc != 0) SampChatAdd(0xECECECu, "{FF6060}Chat send failed.");
        }
        char cb[48]; snprintf(cb, sizeof(cb), "chat send command=%d rc=%d", cmd, rc); samp_ios_crumb(cb);
    }
}

extern "C" void samp_ios_tick()
{
    if (!g_started)
    {
        g_started = 1;
        Start();
    }
    if (!g_c) return;
    static double sumAt = 0.0;
    static unsigned sO = 0, sI = 0, sP = 0, sF = 0;
    if (Now() - sumAt >= 5.0)
    {
        if (g_outOnfoot != sO || g_outIncar != sI || g_outPass != sP || g_outFail != sF)
        {
            char cb[176];
            snprintf(cb, sizeof(cb), "sync out last 5s: onfoot=%u incar=%u passenger=%u failed=%u total_failed=%u connected=%d",
                     g_outOnfoot - sO, g_outIncar - sI, g_outPass - sP, g_outFail - sF, g_outFail, samp_raknet_client_is_connected(g_c) ? 1 : 0);
            samp_ios_crumb(cb);
            sO = g_outOnfoot; sI = g_outIncar; sP = g_outPass; sF = g_outFail;
        }
        sumAt = Now();
    }
    int conn = 0, joined = 0, last = 0;
    samp_raknet_client_drain_packets_autojoin(g_c, 64, &g_jp, &conn, &joined, &last);
    if (!g_world && Now() - g_start0 < 15.0) g_t0 = Now();
    double t = Now() - g_t0;
    if (g_step == 0 && t > 4.0) { samp_raknet_client_request_class_delta(g_c, 0); g_step = 1; }
    static int spawnAsked = 0;
    if (g_step == 1 && g_ui_cmd) { int uc = g_ui_cmd; g_ui_cmd = 0; if (uc == 1) samp_raknet_client_request_class_delta(g_c, -1); else if (uc == 2) samp_raknet_client_request_class_delta(g_c, 1); else if (uc == 3) { int rc = samp_raknet_client_request_spawn(g_c); if (rc == 0) spawnAsked = 1; char cb[48]; snprintf(cb, sizeof(cb), "spawn request rc=%d", rc); samp_ios_crumb(cb); } }
    if (g_snap && samp_raknet_client_get_rpc_probe_snapshot(g_c, g_snap) == 0)
    {
        if (g_step == 1 && spawnAsked && (g_snap->flags & SAMP_RAKNET_RPC_FLAG_REQUEST_SPAWN_REPLY) && (g_snap->request_spawn_outcome == 1 || g_snap->request_spawn_outcome == 2))
        {
            spawnAsked = 0;
            g_step = 3;
            samp_raknet_client_send_spawn_notification(g_c);
            samp_ios_crumb("spawn allowed by server");
        }
        SampProcessRemote();
        SampProcessWorld();
        SampGameText();
        SampMapIcons();
        SampCheckpoints();
        SampGangZones();
        SampDialog();
        SampMenu();
        SampUi();
        SampTextdraws();
        SampWeapons();
        SampTimeWeather();
        SampLook();
        SampMoneyAmmo();
        SampAnim();
        if (samp_raknet_client_is_connected(g_c) && g_snap->player_controllable_seq != g_ctl_seq)
        {
            g_ctl_seq = g_snap->player_controllable_seq;
            g_ctl_new = g_snap->player_controllable ? 1 : 0;
        }
        if (samp_raknet_client_is_connected(g_c) && g_snap->camera_behind_seq != g_cam_seq)
        {
            g_cam_seq = g_snap->camera_behind_seq;
            g_cam_new = 1;
        }
        int cn = samp_raknet_client_is_connected(g_c) ? 1 : 0;
        if (cn != g_was_conn)
        {
            g_was_conn = cn;
            samp_ios_crumb(cn ? "net connected (logon kick off)" : "net DISCONNECTED");
            if (!cn) SampMapIconReset("network_disconnect");
            if (!cn) SampGangZoneReset("network_disconnect");
            if (!cn) SampTimeWeatherReset("network_disconnect");
            if (!cn) SampLookReset("network_disconnect");
            if (!cn) SampMoneyAmmoReset("network_disconnect");
            if (!cn) SampAnimReset("network_disconnect");
        }
    for (int i = 0; i < 8; i++) snprintf(g_chat[i], sizeof(g_chat[i]), "%s", g_snap->client_messages[i].text);
        snprintf(g_status, sizeof(g_status), "SAMP %s  connected=%d joined=%d  %s", g_snap->init_hostname,
                 samp_raknet_client_is_connected(g_c), joined, g_step >= 3 ? "spawned" : (g_step == 1 ? "L1 R1 = class, X = spawn" : "joining"));
    }
}

extern "C" const char *samp_ios_status() { return g_status; }
extern "C" const char *samp_ios_chat_line(int i) { return (i >= 0 && i < 8) ? g_chat[i] : ""; }
extern "C" int samp_ios_class_cam(float *pos, float *look)
{
    static uint32_t a = 0, b = 0;
    if (!g_snap || g_step >= 3 || !g_snap->camera_pos_seq || !g_snap->camera_look_at_seq) return 0;
    if (g_snap->camera_pos_seq == a && g_snap->camera_look_at_seq == b) return 0;
    a = g_snap->camera_pos_seq;
    b = g_snap->camera_look_at_seq;
    memcpy(pos, g_snap->camera_pos, 12);
    memcpy(look, g_snap->camera_look_at, 12);
    return 1;
}
extern "C" int samp_ios_class_lock(unsigned *infoSeq)
{
    *infoSeq = 0u;
    if (!g_snap || g_step >= 3 || g_snap->request_class_outcome != 1 || !samp_raknet_client_is_connected(g_c)) return 0;
    if (g_snap->flags & SAMP_RAKNET_RPC_FLAG_SPAWN_INFO) *infoSeq = g_snap->spawn_info_seq;
    return 1;
}
extern "C" int samp_ios_ctl_take() { int v = g_ctl_new; g_ctl_new = -1; return v; }
extern "C" int samp_ios_cam_take() { int v = g_cam_new; g_cam_new = 0; return v; }
extern "C" int samp_ios_tire_popping() { return g_snap ? (int)g_snap->init_tire_popping : 0; }
extern "C" int samp_ios_spawned() { return g_step >= 3; } extern "C" void samp_ios_ui_cmd(int c) { g_ui_cmd = c; }

// INTERIOR_V1: libsamp snapshot->interior (RPC 156 ScrSetPlayerInterior); -1 = server never sent one
extern "C" int samp_ios_interior()
{
    const samp_raknet_rpc_probe_snapshot *s = g_snap;
    return (s && (s->flags & SAMP_RAKNET_RPC_FLAG_INTERIOR)) ? (int)s->interior : -1;
}
