
#include <time.h>
#include "Camera.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
extern "C" const char *samp_ios_status();
extern "C" const char *samp_ios_chat_line(int i);
extern "C" void samp_ios_tick();

extern "C" int samp_ios_remote(int id, float *pos, float *rot, int *skin);
extern "C" int samp_ios_remote_weapon(int id, int *weapon, int *keys, unsigned *aimSeq, int *zws, float *front, float *cam);
#include "../Task/TaskAttack.h"
#include "../Task/TaskCar.h" // PORT-ONLY DRIVEBY_V1 CAR_DRIVE_GANG_DRIVEBY_* macros (TaskCar.h:52-53)
extern "C" int samp_ios_remote_health(int id);
extern "C" int samp_ios_remote_armour(int id); // LS:18179 ADAPT:samp_net_ios.cpp:775 g_rp[].armour
extern "C" unsigned samp_ios_remote_onfoot(int id, float *move_speed); // LS:20664,20676
extern "C" int samp_ios_remote_special(int id); // PORT-ONLY RSPECIAL_V1
extern "C" unsigned samp_ios_remote_jump(int id); // PORT-ONLY RJUMP_V1
extern "C" int samp_ios_tag_info(int id, char *name, int cap, unsigned *color, int *health, int *armour);
extern "C" int samp_ios_tags_cfg(float *dist);
extern "C" unsigned samp_ios_remote_gen(int id); extern "C" const char *samp_ios_remote_why(int id);
#include "../Collision/ColStore.h"
#include "../Buildings/IplStore.h"
#include "Fire.h"
#include "references.h"
#include "../Control/entryexits.h"
#include "../Animation/AnimBlendAssociation.h" // ONFOOT_ANIM_V1
#include "../Animation/RpAnimBlend.h" // ONFOOT_ANIM_V1
#include "controllerconfig.h" // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:331
#include "ModelIds.h" // PORT-ONLY BUILDFIX_V1 ENGINE:src/Game/Core/ModelIds.h:64
#include "../Buildings/Building.h" // PORT-ONLY BUILDFIX_V1 ENGINE:src/Game/Templates/Pool.h:27
#include "Dummy.h" // PORT-ONLY BUILDFIX_V1 ENGINE:src/Game/Templates/Pool.h:27
extern "C" int samp_ios_local_set(float *out);
extern "C" int samp_ios_facing_take(float *angle); // LS:46651 FACING_V1
extern "C" void samp_ios_target_reached();
extern "C" void samp_ios_set_world(int w);
extern "C" void samp_ios_set_onfoot_motion(float x, float y, float z, int jet);
extern "C" void samp_ios_set_onfoot_anim(int idx, int flags); // ONFOOT_ANIM_V1
extern "C" void samp_ios_set_onfoot_duck(int duck); // PORT-ONLY ONFOOT_DUCK_V1 ENGINE:src/Game/Peds/Ped.h:bIsDucking OMP:omp_player.inc:217
extern "C" void samp_ios_set_onfoot_action(int action); // PORT-ONLY ONFOOT_SPECIAL_V1 ENGINE:src/Game/Task/TaskAnims.h:445,src/Game/Task/TaskBasic.h:1293
extern "C" void samp_ios_send_onfoot(float x, float y, float z, float h, int lr, int ud);
extern "C" void samp_ios_set_walk(int down); // PORT-ONLY WALK_V1 ENGINE:src/Game/Core/Pad.h:361 OMP:omp_player.inc:373
extern "C" void samp_ios_set_footkeys(int keys); // PORT-ONLY KEYS_V1 ENGINE:src/Game/Core/Pad.h:454 OMP:omp_player.inc:361-372
extern "C" int samp_ios_ctl_take();
extern "C" int samp_ios_class_lock(unsigned *infoSeq);
extern "C" int samp_ios_cam_take();
extern "C" int samp_ios_class_cam(float *pos, float *look);
extern "C" int samp_ios_spawned(); extern "C" void samp_ios_ui_cmd(int c);
extern "C" int samp_ios_interior(); // INTERIOR_V1
extern "C" void samp_ios_report_interior(int area); // PORT-ONLY INTRPT_V1
extern "C" void samp_ios_report_veh_damage(int vid, unsigned panel, unsigned door, unsigned light, unsigned tyre); // PORT-ONLY VEHDMG_V1
extern "C" int samp_ios_interior_target(float *xy); // LS:45919
extern "C" void IOSLoadingHide();

struct SampTd
{
    float x, y, lw, lh, tw, th;
    unsigned lc, bc, bg;
    unsigned char flags, shadow, outline, style, act, sel;
    char text[256];
};
extern "C" int samp_ios_td(int i, SampTd *o);
extern "C" int samp_ios_td_select(void);
extern "C" int samp_ios_td_click(unsigned id);
extern "C" int samp_ios_td_tap_take(float *x, float *y, float *w, float *h);
extern "C" int samp_ios_gametext(int style, char *text, int cap, unsigned *seq);
extern "C" int samp_ios_weapon_take(int *k, int *a, int *b);
extern "C" void samp_ios_set_local_state(int health, int armour, int weapon, int keys);
extern "C" int samp_ios_aim_due();
extern "C" int samp_ios_send_melee(int target, float distance, int weapon);
extern "C" void samp_ios_send_aim(int mode, const float *front, const float *pos, float aimZ, int zws, int weapon, int src);
extern "C" void samp_ios_send_impact(int weapon, int hitType, int hitId, const float *origin, const float *hit, const float *offset);
extern "C" void samp_ios_send_damage(int target, float damage, int weapon, int bodypart);
extern "C" void samp_ios_send_death(int reason, int killer);
extern "C" void samp_ios_send_respawn();
extern "C" int samp_ios_spawn_point(float *out);
extern "C" int samp_ios_spawnfin_take(float *out); // PORT-ONLY SPAWNFIN ENGINE:samp_net_ios.cpp:960
#include "../Control/restart.h"
extern "C" int samp_ios_weapon_cycle_take();

static CPed *g_sampPed[1000];

extern "C" int samp_ios_veh(int id, int *model, float *pos, float *rot, float *health, int *c1, int *c2, float *q, int *driven, float *spd);
extern "C" unsigned samp_ios_veh_gen(int id);
extern "C" int samp_ios_veh_dirty(int id);
extern "C" int samp_ios_veh_hdirty(int id); // LS:10190,10837-10838 PORT-ONLY VEHHP_V1 ENGINE:n/a
extern "C" void samp_ios_veh_keys(int id, int *lr, int *keys); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
extern "C" void samp_ios_veh_sync(int id, unsigned *seq, int *siren); // PORT-ONLY VEH_LATCH LS:19468,19599
extern "C" int samp_ios_veh_lead_ms(int id); // PORT-ONLY VEHLEAD_V2 ENGINE:n/a
extern "C" float samp_ios_veh_age(int id); // PORT-ONLY VEHPLAY_V1
#include "../../../port/ios/samp/samp_veh_playback.h" // PORT-ONLY VEHPLAY_V1
extern "C" int samp_ios_ping_lead_ms(int pid); // PORT-ONLY PINGLEAD_V1 ENGINE:src/Game/Core/Timer.h:112
extern "C" int samp_ios_remote_veh(int pid, int *vid, int *seat);
extern "C" int samp_ios_remote_driveby(int pid); // PORT-ONLY DRIVEBY_V2
extern "C" int samp_ios_tire_popping();
extern "C" int samp_ios_put_peek(int *vid, int *seat);
extern "C" void samp_ios_put_done();
extern "C" int samp_ios_send_enter(int vid, int passenger); // LS:44991 returns send_result (libsamp 44991), -1 when nothing was sent (LS:44922)
extern "C" int samp_ios_send_exit(int vid); // LS:45032
extern "C" void samp_ios_send_incar(int vid, const float *q, const float *pos, const float *spd, float vhealth, int keys, int lr, int ud);
extern "C" void samp_ios_set_incar_right(float x, float y); // LS:40070-40071 INCAR_QUAT_V1
extern "C" void samp_ios_send_passenger(int vid, int seat, const float *pos, int keys, int lr, int ud, int driveby); // PORT-ONLY DRIVEBY_V1
extern "C" int samp_ios_obj(int id, int *model, float *pos, float *rot, float *dist);
extern "C" unsigned samp_ios_obj_life(int id);
extern "C" int samp_ios_obj_dirty(int id);
extern "C" int samp_ios_pickup(int id, int *model, int *type, float *pos);
extern "C" unsigned samp_ios_pickup_life(int id);
extern "C" int samp_ios_mapicon(int i, int *icon, int *style, unsigned *color, float *pos);
extern "C" unsigned samp_ios_mapicon_life(int i);
extern "C" int samp_ios_checkpoint(float *pos, float *size);
extern "C" unsigned samp_ios_checkpoint_life();
extern "C" int samp_ios_race_checkpoint(int *type, float *pos, float *next, float *size);
extern "C" unsigned samp_ios_race_checkpoint_life();
extern "C" int samp_ios_send_pickup(int id, int type); // LS:36954-36958
extern "C" int samp_ios_label(int id, unsigned *color, float *pos, float *dist, int *los, int *pid, int *vid, char *text);
extern "C" int samp_ios_local_id();
extern "C" int samp_ios_same_team(int pid); // PORT-ONLY TEAM_V1
static CVehicle *g_sampVeh[2000];
static unsigned g_sampVehGen[2000];
// STEP_MOVE_V1
static double g_sampVehBorn[2000]; // SampMono when the engine vehicle for a SAMP id was made (libsamp slot->activated_tick)
static int g_sampSrvEject = 0;     // a server-forced leave is under way, so the passenger exit RPC is not echoed
extern "C" unsigned samp_ios_veh_ages(int id);
extern "C" int samp_ios_forced_take(int kind, float *out);
// STEP_CAM_V1
static int g_spec = 0; // libsamp client_spectate_active
extern "C" int samp_ios_camq_take(int *kind, int *a, int *b, float *f);
extern "C" void samp_ios_send_spectator(float x, float y, float z, int lr, int ud, int fire); // LS:45582
static int g_sampN = 0;
static char g_sampDbg[200] = "";
static char g_sampReq[400];
static const int g_sampNoPeds = 0;
static const char *volatile g_sampPhaseName = "none";
static void SampBbPhaseHook(const char *t);
static void SampPhase(const char *t)
{
    g_sampPhaseName = t;
    SampBbPhaseHook(t);
    static FILE *pf = NULL;
    static unsigned n = 0;
    if (!pf) pf = fopen("samp_phase.log", "w");
    if (!pf) return;
    n++;
    rewind(pf);
    fprintf(pf, "%u %-24s", n, t); fputc(10, pf);
    fflush(pf);
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <exception>
#if __has_include(<execinfo.h>)
#include <execinfo.h>
#define SAMP_HAVE_BACKTRACE 1
#endif
#ifndef SAMP_RUN
#define SAMP_RUN "local"
#endif
static double SampMono()
{
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}
static volatile double g_sampTickMono = 0.0, g_sampDrawMono = 0.0;
static pthread_t g_sampMainThread;
static char g_crumbRing[32][176];
static unsigned g_crumbRingN = 0;
static void SampLogRotate()
{
    static const char *names[] = { "samp_crumb.log", "samp_net_trace.log", "samp_rak_why.log", "samp_crash.log" };
    for (int i = 0; i < 4; i++)
    {
        struct stat st;
        if (::stat(names[i], &st) == 0 && st.st_size > 8 * 1024 * 1024)
        {
            char old[64];
            snprintf(old, sizeof(old), "%s.old", names[i]);
            ::remove(old);
            ::rename(names[i], old);
        }
    }
}
static void SampSessionHeader(double absMs)
{
    FILE *f = fopen("samp_crumb.log", "a");
    if (!f) return;
    time_t wall = time(NULL);
    struct tm lt;
    char ts[48] = "unknown";
    if (localtime_r(&wall, &lt)) strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", &lt);
    fputc(10, f);
    fprintf(f, "=== SESSION START wall=%s run=%s compiled=%s %s crumb_zero_abs_ms=%.0f ===", ts, SAMP_RUN, __DATE__, __TIME__, absMs);
    fputc(10, f);
    fclose(f);
}
static double g_sampTeleHoldUntil = 0.0;  // libsamp vehicle_create_hold_until_tick: no remote vehicle creation until then
static double SampClock()
{
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    static double t0 = -1.0;
    double now = ts.tv_sec + ts.tv_nsec * 1e-9;
    if (t0 < 0.0)
    {
        t0 = now;
        SampLogRotate();
        FILE *bf = fopen("samp_rak_why.log", "a");
        if (bf) { fprintf(bf, "%.0f abs_ms  crumb clock zero", now * 1000.0); fputc(10, bf); fclose(bf); }
        SampSessionHeader(now * 1000.0);
    }
    return now - t0;
}
static void SampCrumb(const char *t)
{
    double ms = SampClock() * 1000.0;
    unsigned slot = __atomic_fetch_add(&g_crumbRingN, 1u, __ATOMIC_RELAXED) % 32u;
    snprintf(g_crumbRing[slot], sizeof(g_crumbRing[slot]), "%8.0f ms  %s", ms, t);
    FILE *f = fopen("samp_crumb.log", "a");
    if (f) { fprintf(f, "%8.0f ms  ", ms); fputs(t, f); fputc(10, f); fflush(f); fclose(f); }
}
// V1e: freeze is at CVehicleModelInfo::SetClump + 56 (the new CVehicleStructure, pool of NUM_VEHICLE_STRUCTURES).
// m_nFreeIndex is protected and CPool::GetFreeIndex has no definition, so it is read through a member pointer
// named via a derived class. Nothing is constructed and no layout changes.
typedef CPool<CVehicleModelInfo::CVehicleStructure, CVehicleModelInfo::CVehicleStructure> SampVehStructPool;
struct SampVehStructPoolPeek : SampVehStructPool
{
    static int32 FreeIndex(SampVehStructPool *p) { return p->*(&SampVehStructPoolPeek::m_nFreeIndex); }
};
static void SampLogVehPool(const char *tag, int v, int model)
{
    char b[128];
    SampVehStructPool *p = CVehicleModelInfo::CVehicleStructure::m_pInfoPool;
    if (!p)
    {
        snprintf(b, sizeof(b), "vehpool %s v=%d m=%d pool=NULL", tag, v, model);
        SampCrumb(b);
        return;
    }
    int32 size = p->GetSize();
    int32 fi = SampVehStructPoolPeek::FreeIndex(p);
    if (size < 0 || size > NUM_VEHICLE_STRUCTURES)
    {
        snprintf(b, sizeof(b), "vehpool %s v=%d m=%d size=%d free_index=%d (size out of range, count skipped)", tag, v, model, (int)size, (int)fi);
        SampCrumb(b);
        return;
    }
    int32 nFree = p->GetNoOfFreeSpaces();
    snprintf(b, sizeof(b), "vehpool %s v=%d m=%d size=%d free_index=%d free=%d used=%d", tag, v, model, (int)size, (int)fi, (int)nFree, (int)(size - nFree));
    SampCrumb(b);
}
static void SampCrashLine(int fd, const char *s)
{
    ssize_t r = ::write(fd, s, strlen(s));
    char nl = 10;
    r = ::write(fd, &nl, 1);
    (void)r;
}
#if defined(__APPLE__) && defined(__arm64__)
#include <sys/ucontext.h>
#define SAMP_HAVE_UCTX 1
#endif
// V1e: the interrupted thread's own registers from the signal context (backtrace() alone loses the pc of a leaf callee),
// then a bounded frame-pointer walk; every address is symbolised into the same log
static void SampLogContext(int fd, void *ctx)
{
#if defined(SAMP_HAVE_UCTX) && defined(SAMP_HAVE_BACKTRACE)
    ucontext_t *uc = (ucontext_t *)ctx;
    if (!uc || !uc->uc_mcontext) return;
    auto &ss = uc->uc_mcontext->__ss;
    uintptr_t pc = (uintptr_t)__darwin_arm_thread_state64_get_pc(ss);
    uintptr_t lr = (uintptr_t)__darwin_arm_thread_state64_get_lr(ss);
    uintptr_t fp = (uintptr_t)__darwin_arm_thread_state64_get_fp(ss);
    uintptr_t sp = (uintptr_t)__darwin_arm_thread_state64_get_sp(ss);
    char b[160];
    snprintf(b, sizeof(b), "interrupted: pc=%p lr=%p fp=%p sp=%p", (void *)pc, (void *)lr, (void *)fp, (void *)sp);
    SampCrashLine(fd, b);
    void *addrs[16];
    int n = 0;
    addrs[n++] = (void *)pc;
    addrs[n++] = (void *)lr;
    for (int k = 0; k < 12 && fp && !(fp & 15) && fp >= sp && fp < sp + 0x200000; k++)
    {
        uintptr_t *f = (uintptr_t *)fp;
        addrs[n++] = (void *)f[1];
        if (f[0] <= fp) break;
        fp = f[0];
    }
    SampCrashLine(fd, "interrupted pc, lr, then the frame-pointer chain:");
    backtrace_symbols_fd(addrs, n, fd);
#else
    (void)fd; (void)ctx;
#endif
}
#include "SampBlackBox.inc"
// V0 freeze watchdog: the main loop stamps g_sampTickMono (SampNetTick) and g_sampDrawMono (SampNetDraw). A thread checks them twice a
// second; when either is older than 4 s it writes a FREEZE crumb with the last phase and signals the main thread (SIGUSR2), whose handler
// writes its backtrace to samp_crash.log, so a hang leaves the same kind of evidence a crash does.
static void SampFreezeHandler(int sig, siginfo_t *si, void *ctx)
{
    (void)sig; (void)si;
    int fd = ::open("samp_crash.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) return;
    SampCrashLine(fd, "=== FREEZE: backtrace of the main thread (the watchdog saw no tick or draw for 4 s) ===");
    SampLogContext(fd, ctx);
    SampBbCrashExtra(fd, ctx, false);
#ifdef SAMP_HAVE_BACKTRACE
    void *bt[64];
    int nb = backtrace(bt, 64);
    backtrace_symbols_fd(bt, nb, fd);
#else
    SampCrashLine(fd, "backtrace unavailable: no execinfo.h in this SDK");
#endif
    ::close(fd);
}
static void *SampWatchdog(void *)
{
    int reported = 0;
    for (;;)
    {
        usleep(500000);
        double now = SampMono();
        SampBbWatchdogGap(now);
        double st = now - g_sampTickMono, sd = now - g_sampDrawMono;
        double worst = st > sd ? st : sd;
        if (worst > 4.0 && !reported)
        {
            reported = 1;
            char fb[200];
            snprintf(fb, sizeof(fb), "FREEZE: no tick for %.1f s, no draw for %.1f s, last phase=%s (backtrace in samp_crash.log)", st, sd, g_sampPhaseName);
            SampCrumb(fb);
            SampBbFreezeReport(worst);
            pthread_kill(g_sampMainThread, SIGUSR2);
        }
        else if (worst < 1.0 && reported)
        {
            reported = 0;
            SampCrumb("FREEZE over: ticks and draws are back");
        }
        if (reported) SampBbFreezeLater(worst);
    }
    return NULL;
}
static void SampCrashHandler(int sig, siginfo_t *si, void *ctx)
{
    static volatile int inCrash = 0;
    if (inCrash) _exit(128 + sig);
    inCrash = 1;
    int fd = ::open("samp_crash.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd >= 0)
    {
        char b[240];
        snprintf(b, sizeof(b), "=== CRASH signal=%d code=%d fault_addr=%p wall=%ld run=%s compiled=%s %s ===",
                 sig, si ? si->si_code : -1, si ? si->si_addr : (void *)0, (long)time(NULL), SAMP_RUN, __DATE__, __TIME__);
        SampCrashLine(fd, b);
        SampCrashLine(fd, "last crumbs, oldest first:");
        unsigned n = g_crumbRingN;
        for (unsigned k = (n > 32u ? n - 32u : 0u); k < n; k++)
            if (g_crumbRing[k % 32u][0]) SampCrashLine(fd, g_crumbRing[k % 32u]);
        SampLogContext(fd, ctx);
        SampBbCrashExtra(fd, ctx, true);
        SampCrashLine(fd, "backtrace:");
#ifdef SAMP_HAVE_BACKTRACE
        void *bt[64];
        int nb = backtrace(bt, 64);
        backtrace_symbols_fd(bt, nb, fd);
#else
        SampCrashLine(fd, "backtrace unavailable: no execinfo.h in this SDK");
#endif
        ::close(fd);
    }
    fflush(NULL);
    signal(sig, SIG_DFL);
    raise(sig);
}
static void SampTerminateHandler()
{
    SampCrumb("std::terminate called (the game builds without exceptions, so no what() text)");
    abort();
}
static void SampInstallCrashHandler()
{
    static bool done = false;
    if (done) return;
    done = true;
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = SampCrashHandler;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    static const int sigs[] = { SIGSEGV, SIGBUS, SIGILL, SIGABRT, SIGFPE, SIGTRAP };
    for (size_t i = 0; i < sizeof(sigs) / sizeof(sigs[0]); i++) sigaction(sigs[i], &sa, NULL);
    std::set_terminate(SampTerminateHandler);
    g_sampMainThread = pthread_self();
    SampBbInstallAltStack();
    g_sampTickMono = g_sampDrawMono = SampMono();
    struct sigaction fz;
    memset(&fz, 0, sizeof(fz));
    fz.sa_sigaction = SampFreezeHandler;
    fz.sa_flags = SA_SIGINFO | SA_RESTART;
    sigemptyset(&fz.sa_mask);
    sigaction(SIGUSR2, &fz, NULL);
    pthread_t wt;
    if (pthread_create(&wt, NULL, SampWatchdog, NULL) == 0) pthread_detach(wt);
    SampCrumb("crash handler installed (crash log: samp_crash.log)");
    SampBbStartup();
}
extern "C" void samp_ios_crumb(const char *t) { SampCrumb(t); }

static bool SampPedAlive(CPed *ped, int model)
{
    CPedPool &pool = CPools::GetPedPool();
    int i = pool.GetSize();
    while (i--)
        if (pool.GetSlot(i) == ped) return ped->GetModelIndex() == model;
    return false;
}

// STEP4 vehicles. Orientation maths are libsamp's gta_entity_write_quaternion_compat (wire w,x,y,z to right/forward/up)
// and its exact inverse for sending (the round trip was checked numerically).
static bool SampVehAlive(CVehicle *v, int model)
{
    CVehiclePool &pool = CPools::GetVehiclePool();
    int i = pool.GetSize();
    while (i--)
        if (pool.GetSlot(i) == v) return v->GetModelIndex() == model;
    return false;
}
static void SampVehSetQuat(CVehicle *v, const float q[4])
{
    float n = sqrtf(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    if (!(n > 0.001f)) return;
    float w = q[0] / n, x = q[1] / n, y = q[2] / n, z = q[3] / n;
    CMatrix &m = v->GetMatrix();
    CVector &r = m.GetRight();
    CVector &f = m.GetForward();
    CVector &u = m.GetUp();
    r.x = 1.0f - 2.0f * (z * z + y * y); r.y = 2.0f * (x * y - z * w); r.z = 2.0f * (x * z + y * w);
    f.x = 2.0f * (x * y + z * w); f.y = 1.0f - 2.0f * (z * z + x * x); f.z = 2.0f * (y * z - x * w);
    u.x = 2.0f * (x * z - y * w); u.y = 2.0f * (y * z + x * w); u.z = 1.0f - 2.0f * (y * y + x * x);
}
static void SampVehGetQuat(CVehicle *v, float q[4])
{
    CMatrix &m = v->GetMatrix();
    const CVector &r = m.GetRight();
    const CVector &f = m.GetForward();
    const CVector &u = m.GetUp();
    float tr = r.x + f.y + u.z;
    float w, x, y, z, s;
    if (tr > 0.0f)
    {
        s = sqrtf(tr + 1.0f) * 2.0f;
        w = s * 0.25f; x = (u.y - f.z) / s; y = (r.z - u.x) / s; z = (f.x - r.y) / s;
    }
    else if (r.x > f.y && r.x > u.z)
    {
        s = sqrtf(1.0f + r.x - f.y - u.z) * 2.0f;
        x = s * 0.25f; w = (u.y - f.z) / s; y = (r.y + f.x) / s; z = (r.z + u.x) / s;
    }
    else if (f.y > u.z)
    {
        s = sqrtf(1.0f + f.y - r.x - u.z) * 2.0f;
        y = s * 0.25f; w = (r.z - u.x) / s; x = (r.y + f.x) / s; z = (f.z + u.y) / s;
    }
    else
    {
        s = sqrtf(1.0f + u.z - r.x - f.y) * 2.0f;
        z = s * 0.25f; w = (f.x - r.y) / s; x = (r.z + u.x) / s; y = (f.z + u.y) / s;
    }
    float n = sqrtf(w * w + x * x + y * y + z * z);
    if (!(n > 0.0f)) { q[0] = 1.0f; q[1] = q[2] = q[3] = 0.0f; return; }
    w /= n; x /= n; y /= n; z /= n;
    if (w < 0.0f) { w = -w; x = -x; y = -y; z = -z; }
    q[0] = w; q[1] = x; q[2] = y; q[3] = z;
}
static inline int samp_gta_quaternion_normalize_wxyz( // LS:gta_quaternion_compat.h:8 TRAILERQUAT_V1
    const float input[4], float output[4]) { // LS:gta_quaternion_compat.h:9
  float length_sq = 0.0f; // LS:gta_quaternion_compat.h:10
  float inverse_length = 0.0f; // LS:gta_quaternion_compat.h:11
  unsigned int i = 0u; // LS:gta_quaternion_compat.h:12
  if (input == NULL || output == NULL) { // LS:gta_quaternion_compat.h:14
    return 0; // LS:gta_quaternion_compat.h:15
  } // LS:gta_quaternion_compat.h:16
  for (i = 0u; i < 4u; ++i) { // LS:gta_quaternion_compat.h:17
    if (!__builtin_isfinite(input[i])) { // LS:gta_quaternion_compat.h:18 (isfinite spelled as the port does, SampGame.inc:1392)
      return 0; // LS:gta_quaternion_compat.h:19
    } // LS:gta_quaternion_compat.h:20
    length_sq += input[i] * input[i]; // LS:gta_quaternion_compat.h:21
  } // LS:gta_quaternion_compat.h:22
  if (!__builtin_isfinite(length_sq) || length_sq <= 0.000001f) { // LS:gta_quaternion_compat.h:23
    return 0; // LS:gta_quaternion_compat.h:24
  } // LS:gta_quaternion_compat.h:25
  inverse_length = 1.0f / sqrtf(length_sq); // LS:gta_quaternion_compat.h:26
  for (i = 0u; i < 4u; ++i) { // LS:gta_quaternion_compat.h:27
    output[i] = input[i] * inverse_length; // LS:gta_quaternion_compat.h:28
  } // LS:gta_quaternion_compat.h:29
  return 1; // LS:gta_quaternion_compat.h:30
} // LS:gta_quaternion_compat.h:31
static inline int samp_gta_matrix_quaternion_xyzw_to_wire_wxyz( // LS:gta_quaternion_compat.h:41
    const float gta_xyzw[4], float wire_wxyz[4]) { // LS:gta_quaternion_compat.h:42
  float converted[4]; // LS:gta_quaternion_compat.h:43
  if (gta_xyzw == NULL || wire_wxyz == NULL) { // LS:gta_quaternion_compat.h:45
    return 0; // LS:gta_quaternion_compat.h:46
  } // LS:gta_quaternion_compat.h:47
  converted[0] = gta_xyzw[3]; // LS:gta_quaternion_compat.h:48
  converted[1] = -gta_xyzw[0]; // LS:gta_quaternion_compat.h:49
  converted[2] = -gta_xyzw[1]; // LS:gta_quaternion_compat.h:50
  converted[3] = -gta_xyzw[2]; // LS:gta_quaternion_compat.h:51
  if (!samp_gta_quaternion_normalize_wxyz(converted, wire_wxyz)) { // LS:gta_quaternion_compat.h:52
    return 0; // LS:gta_quaternion_compat.h:53
  } // LS:gta_quaternion_compat.h:54
  if (wire_wxyz[0] < 0.0f) { // LS:gta_quaternion_compat.h:55
    wire_wxyz[0] = -wire_wxyz[0]; // LS:gta_quaternion_compat.h:56
    wire_wxyz[1] = -wire_wxyz[1]; // LS:gta_quaternion_compat.h:57
    wire_wxyz[2] = -wire_wxyz[2]; // LS:gta_quaternion_compat.h:58
    wire_wxyz[3] = -wire_wxyz[3]; // LS:gta_quaternion_compat.h:59
  } // LS:gta_quaternion_compat.h:60
  return 1; // LS:gta_quaternion_compat.h:61
} // LS:gta_quaternion_compat.h:62
static int gta_entity_read_full_quaternion_compat(CVehicle *entity, float quaternion[4]) { // LS:40094 ADAPT:entity is CVehicle * (uintptr_t 40094); fallback_angle_rad 40096 dropped, slot->rotation 45347 MISSING
  uintptr_t matrix = 0u; // LS:40100
  float gta_quaternion[4] = {0.0f, 0.0f, 0.0f, 1.0f}; // LS:40101
  if (quaternion == NULL) { // LS:40103
    return 0; // LS:40104
  } // LS:40105
  if (entity != NULL) { // LS:40106 ADAPT:Placeable.h:60 null test replaces range 0x10000u-0x80000000u (40106) and readability (40107-40108), SKIPPED Windows
    matrix = (uintptr_t)entity->m_pMat; // LS:40109 ADAPT:Placeable.h:60 m_pMat at 0x14 = SAMP_PED_OFFSET_MATRIX 499 (memcpy 40109-40110)
  } // LS:40111
  if (matrix != 0u) { // LS:40112 ADAPT:Placeable.h:60 null test replaces range (40112), readability 40113 and code pointer 40114, SKIPPED Windows
    CQuaternion engine_quaternion; // LS:40124 ADAPT:Quaternion.h:15-19 object replaces set_from_matrix 40097-40099 (x,y,z,w members)
    engine_quaternion.Set(*(const RwMatrix *)matrix); // LS:40124 ADAPT:Quaternion.cpp:93-136 CQuaternion::Set(const RwMatrix &), CMatrix layout Matrix.cpp:506-509
    gta_quaternion[0] = engine_quaternion.x; // LS:40124 ADAPT:Quaternion.h:16 (libsamp comment 40119: stores x,y,z,w)
    gta_quaternion[1] = engine_quaternion.y; // LS:40124 ADAPT:Quaternion.h:17
    gta_quaternion[2] = engine_quaternion.z; // LS:40124 ADAPT:Quaternion.h:18
    gta_quaternion[3] = engine_quaternion.w; // LS:40124 ADAPT:Quaternion.h:19
    if (samp_gta_matrix_quaternion_xyzw_to_wire_wxyz( // LS:40125
            gta_quaternion, quaternion)) { // LS:40126
      return 1; // LS:40127
    } // LS:40128
  } // LS:40129
  return 0; // LS:40133 (yaw fallback 40131-40132 MISSING, uncopied as approved)
} // LS:40134
static void SampPedDetach(CPed *&ped)
{
    CVehicle *v = ped->m_pMyVehicle;
    if (v)
    {
        if (v->pDriver == ped) v->RemoveDriver(true);
        else v->RemovePassenger(ped);
    }
    CWorld::Remove(ped);
    delete ped;
    ped = NULL;
}
static void SampVehFree(CVehicle *v)
{
    for (int k = 0; k < 1000; k++)
        if (g_sampPed[k] && g_sampPed[k]->m_pMyVehicle == v) SampPedDetach(g_sampPed[k]);
    CWorld::Remove(v);
    CWorld::RemoveReferencesToDeletedObject(v);
    delete v;
}
static void SampWarpPedIn(CPed *ped, CVehicle *tv, int seat)
{
    ped->GetPedIntelligence()->FlushImmediately(false);
    if (seat == 0)
    {
        CTaskSimpleCarSetPedInAsDriver task(tv, NULL);
        task.SetIsWarpingPedIntoCar();
        task.ProcessPed(ped);
    }
    else
    {
        int door = CCarEnterExit::ComputeTargetDoorToEnterAsPassenger(*tv, seat - 1);
        CTaskSimpleCarSetPedInAsPassenger task(tv, door, NULL);
        task.SetIsWarpingPedIntoCar();
        task.ProcessPed(ped);
    }
}
// V1c diagnostic: StartFire+300 is the return address after CEntity::CleanUpOldReference (build 197 disassembly), called on
// pNewFire->m_pEntityOnFire of the free slot GetNextFreeFire returned. This logs slots that hold an entity pointer.
static void SampFireWatch()
{
    static void *seenEnt[MAX_NUM_FIRES];
    static int seenAct[MAX_NUM_FIRES];
    static int refBucket = -1;
    for (int i = 0; i < MAX_NUM_FIRES; i++)
    {
        CFire &f = gFireManager.m_Fires[i];
        int act = f.m_bActive ? 1 : 0;
        if (!act && (f.m_pEntityOnFire || f.m_pEntityStartedFire))
        {
            char cb[200];
            snprintf(cb, sizeof(cb), "fire slot=%d cleared inactive slot: ent=%p started=%p", i,
                     (void *)f.m_pEntityOnFire, (void *)f.m_pEntityStartedFire);
            f.m_pEntityOnFire = NULL;
            f.m_pEntityStartedFire = NULL;
            SampCrumb(cb);
        }
        void *ent = (void *)f.m_pEntityOnFire;
        if (ent == seenEnt[i] && act == seenAct[i]) continue;
        bool interesting = ent != NULL || seenEnt[i] != NULL;
        seenEnt[i] = ent;
        seenAct[i] = act;
        if (!interesting) continue;
        int veh = -1;
        for (int k = 0; k < 2000; k++)
            if (ent && (void *)g_sampVeh[k] == ent) { veh = k; break; }
        char fb[220];
        snprintf(fb, sizeof(fb), "fire slot=%d active=%d script=%d ent=%p veh=%d started=%p fx=%p%s", i, act,
                 (int)f.m_bCreatedByScript, ent, veh, (void *)f.m_pEntityStartedFire, (void *)f.m_fxSysPtr,
                 (!act && ent) ? " STALE-ENT-IN-FREE-SLOT" : "");
        SampCrumb(fb);
    }
    int freeRefs = 0;
    for (CReference *r = CReferences::pEmptyList; r && freeRefs <= NUM_REFERENCES; r = r->pNext) freeRefs++;
    int bucket = freeRefs < 200 ? freeRefs / 20 : 99;
    if (bucket != refBucket)
    {
        refBucket = bucket;
        if (bucket != 99)
        {
            char rb[96];
            snprintf(rb, sizeof(rb), "refs free=%d of %d", freeRefs, NUM_REFERENCES);
            SampCrumb(rb);
        }
    }
}
// V1e: a vehicle model asked for with STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED keeps its CVehicleStructure for
// good. Once no live SA-MP vehicle uses the model, the two flags are cleared so the streamer can unload it
// (CStreaming::SetModelIsDeletable and SetMissionDoesntRequireModel, streaming.cpp:2685 and 2705)
static void SampVehModelRelease(int model, const int *vModel)
{
    if (model < 400 || model > 611) return;
    for (int j = 0; j < 2000; j++)
        if (g_sampVeh[j] && vModel[j] == model) return;
    CStreaming::SetModelIsDeletable(model);
    CStreaming::SetMissionDoesntRequireModel(model);
}
// no free CVehicleStructure: CVehicleModelInfo::SetClump would hang (samp_crash_1.log, SetClump + 56)
static bool SampVehPoolFull()
{
    SampVehStructPool *p = CVehicleModelInfo::CVehicleStructure::m_pInfoPool;
    if (!p) return false;
    int32 size = p->GetSize();
    if (size <= 0 || size > NUM_VEHICLE_STRUCTURES) return false;
    return p->GetNoOfFreeSpaces() == 0;
}
// V2a: radar blip per remote player. Copied from Knogle/libsamp reimpl/src/runtime_bridge.c
// remote_player_compat_update_marker (lines 20835-20870): script 0x0187 ADD_BLIP_FOR_CHAR on the player's ped, then
// 0x0165 CHANGE_BLIP_COLOUR with the player's colour (remote_player_compat_marker_color, 15958; the colour goes through
// radar_compat_color_code_to_rgba, 3999, unchanged for a packed RGBA) and 0x018B CHANGE_BLIP_DISPLAY with
// SAMP_REMOTE_PLAYER_MARKER_DISPLAY = SAMP_BLIP_DISPLAY_BLIPONLY = 2 (1089-1090). The engine's own cases for those
// scripts are script2.cpp 456 (ADD_BLIP_FOR_CHAR: SetEntityBlip(BLIPTYPE_CHAR, handle, 1, BLIPDISPLAY_BOTH) then
// ChangeBlipScale(BLIP_SCALE_SCRIPT)), 211 and 490. The ped's destructor clears the blip (Ped.cpp:447).
// libsamp shows the marker only for a known, visible player, so this runs for a ped that exists and has tag info.
static void SampPedMarker(int i, CPed *ped)
{
    static bool on[1000];
    static int blip[1000], pedH[1000];
    static unsigned col[1000];
    if (on[i] && (!ped || CRadar::GetActualBlipArrayIndex(blip[i]) == -1))
    {
        if (ped) { /* blip was cleared elsewhere: nothing left to clear */ }
        else CRadar::ClearBlipForEntity(BLIPTYPE_CHAR, pedH[i]);
        on[i] = false;
    }
    if (!ped) return;
    int h = CPools::GetPedPool().GetIndex(ped);
    if (on[i] && pedH[i] != h)
    {
        CRadar::ClearBlipForEntity(BLIPTYPE_CHAR, pedH[i]);
        on[i] = false;
    }
    char label[48];
    unsigned color = 0xFFFFFFFFu;
    int hp = 0, ar = 0;
    if (!samp_ios_tag_info(i, label, sizeof(label), &color, &hp, &ar))
    {
        if (on[i]) { CRadar::ClearBlipForEntity(BLIPTYPE_CHAR, pedH[i]); on[i] = false; }
        return;
    }
    bool fresh = false;
    if (!on[i])
    {
        int b = CRadar::SetEntityBlip(BLIPTYPE_CHAR, h, 1, BLIPDISPLAY_BOTH, NULL);
        if (b == -1)
        {
            static int failN = 0;
            if (failN++ < 10) SampCrumb("radar: player blip create_failed (no free radar trace)");
            return;
        }
        CRadar::ChangeBlipScale(b, BLIP_SCALE_SCRIPT);
        blip[i] = b;
        pedH[i] = h;
        on[i] = true;
        fresh = true;
    }
    if (fresh || col[i] != color)
    {
        CRadar::ChangeBlipColour(blip[i], (UInt32)color);
        CRadar::ChangeBlipDisplay(blip[i], BLIPDISPLAY_BLIPONLY);
        col[i] = color;
        char cb[80];
        snprintf(cb, sizeof(cb), "radar: player blip p=%d blip=%d color=0x%08x", i, blip[i], color);
        SampCrumb(cb);
    }
}
extern "C" int samp_ios_far_marker(int id, float *pos, unsigned *color); // PORT-ONLY FARMARK
static void SampFarMarker(int i, bool loaded) // PORT-ONLY FARMARK
{ // PORT-ONLY FARMARK
    static bool on[1000]; // PORT-ONLY FARMARK
    static int blip[1000]; // PORT-ONLY FARMARK
    static CVector at[1000]; // PORT-ONLY FARMARK
    static unsigned col[1000]; // PORT-ONLY FARMARK
    float pos[3]; // PORT-ONLY FARMARK
    unsigned color = 0; // PORT-ONLY FARMARK
    bool want = !loaded && samp_ios_far_marker(i, pos, &color); // PORT-ONLY FARMARK
    if (on[i] && CRadar::GetActualBlipArrayIndex(blip[i]) == -1) on[i] = false; // PORT-ONLY FARMARK
    if (on[i] && (!want || at[i].x != pos[0] || at[i].y != pos[1] || at[i].z != pos[2] || col[i] != color)) // PORT-ONLY FARMARK
    { // PORT-ONLY FARMARK
        CRadar::ClearBlip(blip[i]); // PORT-ONLY FARMARK
        on[i] = false; // PORT-ONLY FARMARK
    } // PORT-ONLY FARMARK
    if (!want || on[i]) return; // PORT-ONLY FARMARK
    at[i] = CVector(pos[0], pos[1], pos[2]); // PORT-ONLY FARMARK
    int b = CRadar::SetCoordBlip(BLIPTYPE_COORDS, at[i], BLIP_COLOUR_DESTINATION, BLIPDISPLAY_BLIPONLY, NULL); // PORT-ONLY FARMARK
    if (b == -1) return; // PORT-ONLY FARMARK
    CRadar::ChangeBlipColour(b, (color & 0xFF) == 0 ? BLIP_COLOUR_WHITE : (UInt32)color); // PORT-ONLY FARMARK_WHITE_T ENGINE:src/Game/FrontEnd/Radar.cpp:836-842,1139-1142 src/Game/FrontEnd/Radar.h:127
    CRadar::ChangeBlipScale(b, BLIP_SCALE_SCRIPT); // PORT-ONLY FARMARK
    blip[i] = b; // PORT-ONLY FARMARK
    col[i] = color; // PORT-ONLY FARMARK
    on[i] = true; // PORT-ONLY FARMARK
    static int logN = 0; // PORT-ONLY FARMARK
    if (logN++ < 20) { char cb[96]; snprintf(cb, sizeof(cb), "radar: far blip p=%d x=%.0f y=%.0f color=0x%08x", i, pos[0], pos[1], color); SampCrumb(cb); } // PORT-ONLY FARMARK
} // PORT-ONLY FARMARK
// STEP_VEH_STATE: libsamp vehicle_compat_apply_script_event and _apply_created_state, as engine calls.
// Departs from libsamp in one place (the user's choice): doors locked only runs FREEZE_CAR_POSITION (0x0519) as libsamp does,
// and lights 1 forces them on (libsamp hands 1 to FORCE_CAR_LIGHTS, where 1 means off).
extern "C" void samp_ios_veh_state(int id, int *out);
extern "C" const char *samp_ios_veh_plate(int id);

static void SampVehTyres(CVehicle *v, int mask)
{
    if (v->GetVehicleType() == VEHICLE_TYPE_CAR)
    {
        CAutomobile *a = (CAutomobile *)v;
        for (int i = 0; i < 4; i++) a->Damage.m_Wheel[3 - i] = (uint8)((mask >> i) & 1);
    }
    else if (v->GetVehicleType() == VEHICLE_TYPE_BIKE)
    {
        CBike *b = (CBike *)v;
        for (int i = 0; i < 2; i++) b->m_nWheelStatus[1 - i] = (uint8)((mask >> i) & 1);
    }
}

static void SampVehDamage(CVehicle *v, unsigned panel, unsigned door, unsigned light)
{
    if (v->GetVehicleType() != VEHICLE_TYPE_CAR) return;
    if (!panel && !door && !light) return;  // a freshly made car is already whole
    CAutomobile *a = (CAutomobile *)v;
    a->Damage.m_Panels = panel;
    for (int i = 0; i < 4; i++) a->Damage.m_Door[i] = (uint8)(door >> (i * 8));
    a->Damage.m_Lights = light;
    a->SetupDamageAfterLoad();
}

static void SampVehStates()
{
    static CVehicle *seen[2000];
    static unsigned seenGen[2000];
    static int want[2000], linked[2000], objective[2000], blip[2000];
    static unsigned linkedGen[2000];
    static CVector blipPos[2000];
    for (int i = 0; i < 2000; i++)
    {
        CVehicle *v = g_sampVeh[i];
        bool fresh = v && (seen[i] != v || seenGen[i] != g_sampVehGen[i]);
        if (!v)
        {
            if (seen[i] && objective[i]) { CRadar::ClearBlip(blip[i]); }
            seen[i] = NULL;
            objective[i] = 0;
            continue;
        }
        int s[17];
        samp_ios_veh_state(i, s);
        int mask = s[11];
        if (fresh)
        {
            seen[i] = v;
            seenGen[i] = g_sampVehGen[i];
            want[i] = s[6];
            linked[i] = -1;
            if (s[3]) mask |= 8;
            mask |= 1 | 2 | 4 | 16;
            SampVehDamage(v, (unsigned)s[8], (unsigned)s[9], (unsigned)s[10]);
        }
        if ((mask & 1) && s[0] >= 0) v->SetEngineOn(s[0] != 0);
        if ((mask & 2) && s[1] >= 0) v->OverrideLights = s[1] ? FORCE_CAR_LIGHTS_ON : FORCE_CAR_LIGHTS_OFF;
        if ((mask & 4) && s[2] >= 0) { // LS:10745 ADAPT:SampGame.inc:760 gate (port predicate: samp_net_ios.cpp:260,265)
            if (s[2]) { // LS:10746 ADAPT:script7.cpp:797
                v->m_nPhysicalFlags.bInfiniteMass = true; // LS:10746 ADAPT:script7.cpp:799
                v->m_nPhysicalFlags.bInfiniteMassFixed = true; // LS:10746 ADAPT:script7.cpp:800
                v->m_nPhysicalFlags.bCoorsFrozenByScript = true; // LS:10746 ADAPT:script7.cpp:801
                v->SkipPhysics(); // LS:10746 ADAPT:script7.cpp:802
                v->SetMoveSpeed(0.0f, 0.0f, 0.0f); // LS:10746 ADAPT:script7.cpp:803
                v->SetTurnSpeed(0.0f, 0.0f, 0.0f); // LS:10746 ADAPT:script7.cpp:804
            } else { // LS:10746 ADAPT:script7.cpp:806
                v->m_nPhysicalFlags.bInfiniteMass = false; // LS:10746 ADAPT:script7.cpp:808
                v->m_nPhysicalFlags.bInfiniteMassFixed = false; // LS:10746 ADAPT:script7.cpp:809
                v->m_nPhysicalFlags.bCoorsFrozenByScript = false; // LS:10746 ADAPT:script7.cpp:810
            } } // LS:10747 ADAPT:script7.cpp:811
        if (mask & 8) v->SetAreaCode(s[3]);
        if (mask & 16) SampVehTyres(v, s[5]);
        if (mask & 64)
            for (int c = 0; c < s[12] && c < 4; c++)
            {
                int id = s[13 + c];
                if (id >= 1000 && id <= 1193 && CModelInfo::GetModelInfo(id)) v->RemoveVehicleUpgrade(id);
            }
        // trailer: wait until both cars exist, attach once
        if (mask & 32)
        {
            if (linked[i] >= 0 && g_sampVeh[linked[i]] && linkedGen[i] == g_sampVehGen[linked[i]])
                g_sampVeh[linked[i]]->BreakTowLink();
            linked[i] = -1;
            want[i] = s[6];
        }
        int t = want[i];
        if (linked[i] >= 0 && (!g_sampVeh[linked[i]] || linkedGen[i] != g_sampVehGen[linked[i]])) linked[i] = -1;
        bool attachWait = false;
        if (t >= 0 && t != i && linked[i] != t && g_sampVeh[t])
        {
            unsigned ag = samp_ios_veh_ages(i);
            double nw = SampMono();
            attachWait = (nw - g_sampVehBorn[i]) * 1000.0 < (double)(ag & 0xFFFFu) || (nw - g_sampVehBorn[t]) * 1000.0 < (double)(ag >> 16);
            static int deferLogged[2000];
            if (attachWait && !deferLogged[i])
            {
                deferLogged[i] = 1;
                char db[96]; snprintf(db, sizeof(db), "vstate trailer v=%d trailer=%d deferred required_age_ms=(%u,%u)", i, t, ag & 0xFFFFu, ag >> 16); SampCrumb(db);
            }
            if (!attachWait) deferLogged[i] = 0;
        }
        if (!attachWait && t >= 0 && t != i && linked[i] != t && g_sampVeh[t] && g_sampVeh[t]->SetTowLink(v, true))
        {
            linked[i] = t;
            linkedGen[i] = g_sampVehGen[t];
            char cb[64]; snprintf(cb, sizeof(cb), "vstate trailer v=%d trailer=%d attached", i, t); SampCrumb(cb);
        }
        // objective arrow: libsamp keeps a coordinate blip (colour 500, scale 2) on the vehicle, remade when it moves 1 m
        CVector p = v->GetPosition();
        float dx = p.x - blipPos[i].x, dy = p.y - blipPos[i].y, dz = p.z - blipPos[i].z;
        bool moved = dx * dx + dy * dy + dz * dz > 1.0f;
        if (objective[i] && (s[7] != 1 || moved)) { CRadar::ClearBlip(blip[i]); objective[i] = 0; }
        if (s[7] == 1 && !objective[i])
        {
            blip[i] = CRadar::SetCoordBlip(BLIPTYPE_COORDS, p, 500, BLIPDISPLAY_BLIPONLY, NULL);
            CRadar::ChangeBlipColour(blip[i], 500);
            CRadar::ChangeBlipScale(blip[i], 2);
            blipPos[i] = p;
            objective[i] = 1;
        }
    }
}

#define SAMP_REMOTE_VEHICLE_POSITION_EPSILON 0.05f // LS:remote_vehicle_playback_compat.h:8
#define SAMP_REMOTE_VEHICLE_POSITION_SNAP_XY 8.0f // LS:remote_vehicle_playback_compat.h:9
#define SAMP_REMOTE_VEHICLE_POSITION_SNAP_Z 0.5f // LS:remote_vehicle_playback_compat.h:10
#define SAMP_REMOTE_VEHICLE_POSITION_SNAP_Z_AIR_WATER 2.0f // LS:remote_vehicle_playback_compat.h:11
#define SAMP_REMOTE_VEHICLE_POSITION_CORRECTION 0.06f // LS:remote_vehicle_playback_compat.h:12
#define SAMP_REMOTE_VEHICLE_CORRECTED_SPEED_EPSILON 0.01f // LS:remote_vehicle_playback_compat.h:13
typedef enum samp_remote_vehicle_position_decision_compat { // LS:remote_vehicle_playback_compat.h:20
  SAMP_REMOTE_VEHICLE_DECISION_INVALID = 0, // LS:remote_vehicle_playback_compat.h:21
  SAMP_REMOTE_VEHICLE_DECISION_NOOP, // LS:remote_vehicle_playback_compat.h:22
  SAMP_REMOTE_VEHICLE_DECISION_CORRECT, // LS:remote_vehicle_playback_compat.h:23
  SAMP_REMOTE_VEHICLE_DECISION_SNAP // LS:remote_vehicle_playback_compat.h:24
} samp_remote_vehicle_position_decision_compat; // LS:remote_vehicle_playback_compat.h:25
typedef enum samp_remote_vehicle_position_mode_compat { // LS:19267
  SAMP_REMOTE_VEHICLE_POSITION_FAILED = 0, // LS:19268
  SAMP_REMOTE_VEHICLE_POSITION_NOT_ADDED, // LS:19269
  SAMP_REMOTE_VEHICLE_POSITION_NOOP, // LS:19270
  SAMP_REMOTE_VEHICLE_POSITION_CORRECT, // LS:19271
  SAMP_REMOTE_VEHICLE_POSITION_SNAP, // LS:19272
  SAMP_REMOTE_VEHICLE_POSITION_TRAIN // LS:19273
} samp_remote_vehicle_position_mode_compat; // LS:19274
static inline samp_remote_vehicle_position_decision_compat // LS:remote_vehicle_playback_compat.h:95
samp_remote_vehicle_position_decision_r5( // LS:remote_vehicle_playback_compat.h:96
    const float current_position[3], const float target_position[3], // LS:remote_vehicle_playback_compat.h:97
    const float target_speed[3], float snap_z, float delta_out[3], // LS:remote_vehicle_playback_compat.h:98
    float corrected_speed_out[3], int *write_corrected_speed_out) { // LS:remote_vehicle_playback_compat.h:99
  unsigned int i = 0u; // LS:remote_vehicle_playback_compat.h:100
  int write_corrected_speed = 0; // LS:remote_vehicle_playback_compat.h:101
  if (current_position == NULL || target_position == NULL || // LS:remote_vehicle_playback_compat.h:103
      target_speed == NULL || delta_out == NULL || // LS:remote_vehicle_playback_compat.h:104
      corrected_speed_out == NULL || // LS:remote_vehicle_playback_compat.h:105
      write_corrected_speed_out == NULL || !isfinite(snap_z) || // LS:remote_vehicle_playback_compat.h:106
      snap_z <= 0.0f) { // LS:remote_vehicle_playback_compat.h:107
    return SAMP_REMOTE_VEHICLE_DECISION_INVALID; // LS:remote_vehicle_playback_compat.h:108
  } // LS:remote_vehicle_playback_compat.h:109
  for (i = 0u; i < 3u; ++i) { // LS:remote_vehicle_playback_compat.h:110
    if (!isfinite(current_position[i]) || // LS:remote_vehicle_playback_compat.h:111
        !isfinite(target_position[i]) || !isfinite(target_speed[i])) { // LS:remote_vehicle_playback_compat.h:112
      return SAMP_REMOTE_VEHICLE_DECISION_INVALID; // LS:remote_vehicle_playback_compat.h:113
    } // LS:remote_vehicle_playback_compat.h:114
    delta_out[i] = target_position[i] - current_position[i]; // LS:remote_vehicle_playback_compat.h:115
  } // LS:remote_vehicle_playback_compat.h:116
  memcpy(corrected_speed_out, target_speed, // LS:remote_vehicle_playback_compat.h:117
         sizeof(float) * 3u); // LS:remote_vehicle_playback_compat.h:118
  *write_corrected_speed_out = 0; // LS:remote_vehicle_playback_compat.h:119
  if (fabsf(delta_out[0]) <= SAMP_REMOTE_VEHICLE_POSITION_EPSILON && // LS:remote_vehicle_playback_compat.h:121
      fabsf(delta_out[1]) <= SAMP_REMOTE_VEHICLE_POSITION_EPSILON && // LS:remote_vehicle_playback_compat.h:122
      fabsf(delta_out[2]) <= SAMP_REMOTE_VEHICLE_POSITION_EPSILON) { // LS:remote_vehicle_playback_compat.h:123
    return SAMP_REMOTE_VEHICLE_DECISION_NOOP; // LS:remote_vehicle_playback_compat.h:124
  } // LS:remote_vehicle_playback_compat.h:125
  if (fabsf(delta_out[0]) > SAMP_REMOTE_VEHICLE_POSITION_SNAP_XY || // LS:remote_vehicle_playback_compat.h:126
      fabsf(delta_out[1]) > SAMP_REMOTE_VEHICLE_POSITION_SNAP_XY || // LS:remote_vehicle_playback_compat.h:127
      fabsf(delta_out[2]) > snap_z) { // LS:remote_vehicle_playback_compat.h:128
    return SAMP_REMOTE_VEHICLE_DECISION_SNAP; // LS:remote_vehicle_playback_compat.h:129
  } // LS:remote_vehicle_playback_compat.h:130
  for (i = 0u; i < 3u; ++i) { // LS:remote_vehicle_playback_compat.h:132
    if (fabsf(delta_out[i]) > SAMP_REMOTE_VEHICLE_POSITION_EPSILON) { // LS:remote_vehicle_playback_compat.h:133
      corrected_speed_out[i] += // LS:remote_vehicle_playback_compat.h:134
          delta_out[i] * SAMP_REMOTE_VEHICLE_POSITION_CORRECTION; // LS:remote_vehicle_playback_compat.h:135
    } // LS:remote_vehicle_playback_compat.h:136
    if (fabsf(corrected_speed_out[i]) > // LS:remote_vehicle_playback_compat.h:137
        SAMP_REMOTE_VEHICLE_CORRECTED_SPEED_EPSILON) { // LS:remote_vehicle_playback_compat.h:138
      write_corrected_speed = 1; // LS:remote_vehicle_playback_compat.h:139
    } // LS:remote_vehicle_playback_compat.h:140
  } // LS:remote_vehicle_playback_compat.h:141
  *write_corrected_speed_out = write_corrected_speed; // LS:remote_vehicle_playback_compat.h:142
  return SAMP_REMOTE_VEHICLE_DECISION_CORRECT; // LS:remote_vehicle_playback_compat.h:143
} // LS:remote_vehicle_playback_compat.h:144
static int SampVehWriteMoveSpeed(CVehicle *entity, const float speed[3]) { // LS:39889 ADAPT:src/Game/Core/Physical.h:82
  if (speed == NULL || entity == NULL || // LS:39890 ADAPT:src/Game/Core/Physical.h:82
      !isfinite(speed[0]) || !isfinite(speed[1]) || !isfinite(speed[2])) { // LS:39891
    return 0; // LS:39894
  } // LS:39895
  entity->m_vecMoveSpeed = CVector(speed[0], speed[1], speed[2]); // LS:39897 ADAPT:src/Game/Core/Physical.h:82
  return 1; // LS:39898
} // LS:39899
static int SampVehReadPosition(CVehicle *entity, float *x, float *y, float *z) { // LS:39862 ADAPT:src/Game/Core/Placeable.h:171
  if (x == NULL || y == NULL || z == NULL || entity == NULL) { // LS:39865 ADAPT:src/Game/Core/Placeable.h:171
    return 0; // LS:39866
  } // LS:39867
  const CVector &matrixPos = entity->GetPosition(); // LS:39883-39885 ADAPT:src/Game/Core/Placeable.h:171
  *x = matrixPos.x; // LS:39883
  *y = matrixPos.y; // LS:39884
  *z = matrixPos.z; // LS:39885
  return isfinite(*x) && isfinite(*y) && isfinite(*z); // LS:39886
} // LS:39887
static int SampVehWritePositionPreserveSpeed(CVehicle *entity, const float position[3]) { // LS:39676-39677 ADAPT:src/Game/Core/Placeable.h:116
  if (position == NULL || entity == NULL || !isfinite(position[0]) || !isfinite(position[1]) || // LS:39680-39681 ADAPT:src/Game/Core/Placeable.h:116
      !isfinite(position[2])) { // LS:39682
    return 0; // LS:39685
  } // LS:39686
  CMatrix &matrix = entity->GetMatrix(); // LS:39687-39688 ADAPT:src/Game/Core/Placeable.h:116
  matrix.tx = position[0]; // LS:39703-39704 ADAPT:src/Game/Core/Placeable.h:160
  matrix.ty = position[1]; // LS:39703-39704 ADAPT:src/Game/Core/Placeable.h:161
  matrix.tz = position[2]; // LS:39703-39704 ADAPT:src/Game/Core/Placeable.h:162
  return 1; // LS:39705
} // LS:39706
static float SampRemoteVehicleSnapZ(CVehicle *vehicle) { // LS:19357
  if (vehicle->GetVehicleType() == VEHICLE_TYPE_HELI || // LS:19360-19363 ADAPT:src/Game/Vehicles/Vehicle.h:633
      vehicle->GetVehicleType() == VEHICLE_TYPE_BOAT || // LS:19361-19363 ADAPT:src/Game/Vehicles/Vehicle.h:633
      vehicle->GetVehicleType() == VEHICLE_TYPE_PLANE) { // LS:19362-19363 ADAPT:src/Game/Vehicles/Vehicle.h:633
    return SAMP_REMOTE_VEHICLE_POSITION_SNAP_Z_AIR_WATER; // LS:19364
  } // LS:19365
  return SAMP_REMOTE_VEHICLE_POSITION_SNAP_Z; // LS:19366
} // LS:19367
static int SampRemoteVehicleIsTrain(CVehicle *vehicle) { // LS:19330-19331
  uint16_t model = 0u; // LS:19332
  model = (uint16_t)vehicle->GetModelIndex(); // LS:19318-19320 ADAPT:src/Game/Core/Entity.h:183
  return model == 449u || model == 537u || model == 538u; // LS:19337
} // LS:19338
static samp_remote_vehicle_position_mode_compat // LS:19369
SampRemoteVehiclePositionR5( // LS:19370
    CVehicle *vehicle, const float target_position[3], // LS:19371
    const float target_speed[3], float delta_out[3]) { // LS:19372
  float current_position[3] = {0.0f, 0.0f, 0.0f}; // LS:19373
  float corrected_speed[3] = {0.0f, 0.0f, 0.0f}; // LS:19374
  float snap_z = 0.0f; // LS:19375
  int should_write_correction = 0; // LS:19376
  samp_remote_vehicle_position_decision_compat decision = // LS:19377
      SAMP_REMOTE_VEHICLE_DECISION_INVALID; // LS:19378
  if (target_position == NULL || target_speed == NULL || // LS:19380
      delta_out == NULL || // LS:19381
      !SampVehWriteMoveSpeed(vehicle, target_speed) || // LS:19382 ADAPT:SampGame.inc:SampVehWriteMoveSpeed
      !SampVehReadPosition( // LS:19383 ADAPT:SampGame.inc:SampVehReadPosition
          vehicle, &current_position[0], &current_position[1], // LS:19384
          &current_position[2])) { // LS:19385
    return SAMP_REMOTE_VEHICLE_POSITION_FAILED; // LS:19386
  } // LS:19387
  snap_z = SampRemoteVehicleSnapZ(vehicle); // LS:19388 ADAPT:SampGame.inc:SampRemoteVehicleSnapZ
  decision = samp_remote_vehicle_position_decision_r5( // LS:19389
      current_position, target_position, target_speed, snap_z, delta_out, // LS:19390
      corrected_speed, &should_write_correction); // LS:19391
  if (decision == SAMP_REMOTE_VEHICLE_DECISION_INVALID) { // LS:19392
    return SAMP_REMOTE_VEHICLE_POSITION_FAILED; // LS:19393
  } // LS:19394
  if (decision == SAMP_REMOTE_VEHICLE_DECISION_NOOP) { // LS:19408
    return SAMP_REMOTE_VEHICLE_POSITION_NOOP; // LS:19409
  } // LS:19410
  const float wide_xy = SAMP_REMOTE_VEHICLE_POSITION_SNAP_XY + 10.0f * sqrtf(target_speed[0] * target_speed[0] + target_speed[1] * target_speed[1]); // PORT-ONLY VEHSMOOTH_V1 ENGINE:port/ios/samp/SampGame.inc:SampVehWritePositionPreserveSpeed
  if (decision == SAMP_REMOTE_VEHICLE_DECISION_SNAP && fabsf(delta_out[0]) <= wide_xy && fabsf(delta_out[1]) <= wide_xy && fabsf(delta_out[2]) <= 3.0f) { // PORT-ONLY VEHSMOOTH_V1 ENGINE:port/ios/samp/SampGame.inc:SampVehWritePositionPreserveSpeed
    const float blended[3] = {current_position[0] + delta_out[0] * 0.25f, current_position[1] + delta_out[1] * 0.25f, current_position[2] + delta_out[2] * 0.25f}; // PORT-ONLY VEHSMOOTH_V1 ENGINE:port/ios/samp/SampGame.inc:SampVehWritePositionPreserveSpeed
    return SampVehWritePositionPreserveSpeed(vehicle, blended) ? SAMP_REMOTE_VEHICLE_POSITION_CORRECT : SAMP_REMOTE_VEHICLE_POSITION_FAILED; // PORT-ONLY VEHSMOOTH_V1 ENGINE:port/ios/samp/SampGame.inc:SampVehWritePositionPreserveSpeed
  } // PORT-ONLY VEHSMOOTH_V1 ENGINE:port/ios/samp/SampGame.inc:SampVehWritePositionPreserveSpeed
  if (decision == SAMP_REMOTE_VEHICLE_DECISION_SNAP) { // LS:19412
    if (!SampVehWritePositionPreserveSpeed( // LS:19413 ADAPT:SampGame.inc:SampVehWritePositionPreserveSpeed
            vehicle, target_position) || // LS:19414
        !SampVehWriteMoveSpeed(vehicle, target_speed)) { // LS:19415
      return SAMP_REMOTE_VEHICLE_POSITION_FAILED; // LS:19416
    } // LS:19417
    return SAMP_REMOTE_VEHICLE_POSITION_SNAP; // LS:19418
  } // LS:19419
  if (should_write_correction && // LS:19421
      !SampVehWriteMoveSpeed(vehicle, corrected_speed)) { // LS:19422
    return SAMP_REMOTE_VEHICLE_POSITION_FAILED; // LS:19423
  } // LS:19424
  return SAMP_REMOTE_VEHICLE_POSITION_CORRECT; // LS:19425
} // LS:19426
#define SAMP_PORT_VEH_LEAD_TICKS 6.0f // PORT-ONLY VEHLEAD ENGINE:src/Game/Core/Physical.cpp:407
#define SAMP_REMOTE_VEHICLE_TURN_SPEED_LIMIT 0.02f // LS:remote_vehicle_playback_compat.h:14
#define SAMP_REMOTE_VEHICLE_QUATERNION_SLERP 0.75f // LS:remote_vehicle_playback_compat.h:15
static inline int samp_gta_quaternion_slerp_wxyz( // LS:gta_quaternion_compat.h:70
    const float current[4], const float target[4], float amount, // LS:gta_quaternion_compat.h:71
    float output[4]) { // LS:gta_quaternion_compat.h:72
  float normalized_current[4]; // LS:gta_quaternion_compat.h:73
  float normalized_target[4]; // LS:gta_quaternion_compat.h:74
  float adjusted_target[4]; // LS:gta_quaternion_compat.h:75
  float dot = 0.0f; // LS:gta_quaternion_compat.h:76
  float theta = 0.0f; // LS:gta_quaternion_compat.h:77
  float sin_theta = 0.0f; // LS:gta_quaternion_compat.h:78
  float current_weight = 0.0f; // LS:gta_quaternion_compat.h:79
  float target_weight = 0.0f; // LS:gta_quaternion_compat.h:80
  unsigned int i = 0u; // LS:gta_quaternion_compat.h:81
  if (!isfinite(amount) || amount < 0.0f || amount > 1.0f || // LS:gta_quaternion_compat.h:83
      !samp_gta_quaternion_normalize_wxyz( // LS:gta_quaternion_compat.h:84
          current, normalized_current) || // LS:gta_quaternion_compat.h:85
      !samp_gta_quaternion_normalize_wxyz( // LS:gta_quaternion_compat.h:86
          target, normalized_target)) { // LS:gta_quaternion_compat.h:87
    return 0; // LS:gta_quaternion_compat.h:88
  } // LS:gta_quaternion_compat.h:89
  for (i = 0u; i < 4u; ++i) { // LS:gta_quaternion_compat.h:90
    dot += normalized_current[i] * normalized_target[i]; // LS:gta_quaternion_compat.h:91
  } // LS:gta_quaternion_compat.h:92
  if (dot < 0.0f) { // LS:gta_quaternion_compat.h:93
    dot = -dot; // LS:gta_quaternion_compat.h:94
    for (i = 0u; i < 4u; ++i) { // LS:gta_quaternion_compat.h:95
      adjusted_target[i] = -normalized_target[i]; // LS:gta_quaternion_compat.h:96
    } // LS:gta_quaternion_compat.h:97
  } else { // LS:gta_quaternion_compat.h:98
    memcpy(adjusted_target, normalized_target, sizeof(adjusted_target)); // LS:gta_quaternion_compat.h:99
  } // LS:gta_quaternion_compat.h:100
  if (dot > 1.0f) { // LS:gta_quaternion_compat.h:101
    dot = 1.0f; // LS:gta_quaternion_compat.h:102
  } // LS:gta_quaternion_compat.h:103
  if (dot > 0.9995f) { // LS:gta_quaternion_compat.h:105
    for (i = 0u; i < 4u; ++i) { // LS:gta_quaternion_compat.h:106
      output[i] = normalized_current[i] + // LS:gta_quaternion_compat.h:107
                  amount * (adjusted_target[i] - normalized_current[i]); // LS:gta_quaternion_compat.h:108
    } // LS:gta_quaternion_compat.h:109
    return samp_gta_quaternion_normalize_wxyz(output, output); // LS:gta_quaternion_compat.h:110
  } // LS:gta_quaternion_compat.h:111
  theta = acosf(dot); // LS:gta_quaternion_compat.h:113
  sin_theta = sinf(theta); // LS:gta_quaternion_compat.h:114
  if (!isfinite(theta) || !isfinite(sin_theta) || // LS:gta_quaternion_compat.h:115
      fabsf(sin_theta) <= 0.000001f) { // LS:gta_quaternion_compat.h:116
    return 0; // LS:gta_quaternion_compat.h:117
  } // LS:gta_quaternion_compat.h:118
  current_weight = sinf((1.0f - amount) * theta) / sin_theta; // LS:gta_quaternion_compat.h:119
  target_weight = sinf(amount * theta) / sin_theta; // LS:gta_quaternion_compat.h:120
  for (i = 0u; i < 4u; ++i) { // LS:gta_quaternion_compat.h:121
    output[i] = current_weight * normalized_current[i] + // LS:gta_quaternion_compat.h:122
                target_weight * adjusted_target[i]; // LS:gta_quaternion_compat.h:123
  } // LS:gta_quaternion_compat.h:124
  return samp_gta_quaternion_normalize_wxyz(output, output); // LS:gta_quaternion_compat.h:125
} // LS:gta_quaternion_compat.h:126
static int remote_vehicle_slerp_quaternion_compat( // LS:19299
    const float current[4], const float target[4], float amount, // LS:19300
    float output[4]) { // LS:19301
  return samp_gta_quaternion_slerp_wxyz( // LS:19302
      current, target, amount, output); // LS:19303
} // LS:19304
static int SampVehWriteTurnSpeed(CVehicle *entity, const float speed[3]) { // LS:39901-39902 ADAPT:src/Game/Core/Physical.h:85
  if (speed == NULL || entity == NULL || // LS:39903 ADAPT:src/Game/Core/Physical.h:85 null test replaces range 39903 and writability 39905-39907 (Windows)
      !isfinite(speed[0]) || !isfinite(speed[1]) || !isfinite(speed[2])) { // LS:39904
    return 0; // LS:39908
  } // LS:39909
  entity->m_vecTurnSpeed = CVector(speed[0], speed[1], speed[2]); // LS:39910-39911 ADAPT:src/Game/Core/Physical.h:85
  return 1; // LS:39912
} // LS:39913
static int SampVehReadTurnSpeed(CVehicle *entity, float out_speed[3]) { // LS:40152-40153 ADAPT:src/Game/Core/Physical.h:85
  if (out_speed == NULL || entity == NULL) { // LS:40154 ADAPT:src/Game/Core/Physical.h:85 null test replaces range 40154 and readability 40155-40157 (Windows)
    return 0; // LS:40158
  } // LS:40159
  out_speed[0] = entity->m_vecTurnSpeed.x; // LS:40161-40162 ADAPT:src/Game/Core/Physical.h:85
  out_speed[1] = entity->m_vecTurnSpeed.y; // LS:40161-40162 ADAPT:src/Game/Core/Physical.h:85
  out_speed[2] = entity->m_vecTurnSpeed.z; // LS:40161-40162 ADAPT:src/Game/Core/Physical.h:85
  if (!isfinite(out_speed[0]) || !isfinite(out_speed[1]) || // LS:40163
      !isfinite(out_speed[2])) { // LS:40164
    out_speed[0] = 0.0f; // LS:40165
    out_speed[1] = 0.0f; // LS:40166
    out_speed[2] = 0.0f; // LS:40167
    return 0; // LS:40168
  } // LS:40169
  return 1; // LS:40170
} // LS:40171
static int SampVehWriteQuaternion(CVehicle *entity, const float quaternion[4]) { // LS:39956-39957 ADAPT:entity is CVehicle * (uintptr_t 39957)
  float q[4]; // LS:39959
  float right[3]; // LS:39960
  float forward[3]; // LS:39961
  float up[3]; // LS:39962
  float length_sq = 0.0f; // LS:39963
  float inverse_length = 0.0f; // LS:39964
  float w = 0.0f; // LS:39965
  float x = 0.0f; // LS:39966
  float y = 0.0f; // LS:39967
  float z = 0.0f; // LS:39968
  unsigned int i = 0u; // LS:39969
  if (quaternion == NULL || entity == NULL) { // LS:39971 ADAPT:null test replaces range 39971 and readability 39972-39973 (Windows)
    return 0; // LS:39974
  } // LS:39975
  for (i = 0u; i < 4u; ++i) { // LS:39976
    if (!isfinite(quaternion[i])) { // LS:39977
      return 0; // LS:39978
    } // LS:39979
    length_sq += quaternion[i] * quaternion[i]; // LS:39980
  } // LS:39981
  if (length_sq < 0.000001f) { // LS:39982
    return 0; // LS:39983
  } // LS:39984
  inverse_length = 1.0f / sqrtf(length_sq); // LS:39985
  for (i = 0u; i < 4u; ++i) { // LS:39986
    q[i] = quaternion[i] * inverse_length; // LS:39987
  } // LS:39988
  w = q[0]; // LS:39989
  x = q[1]; // LS:39990
  y = q[2]; // LS:39991
  z = q[3]; // LS:39992
  right[0] = 1.0f - 2.0f * (z * z + y * y); // LS:40001
  right[1] = 2.0f * (x * y - z * w); // LS:40002
  right[2] = 2.0f * (x * z + y * w); // LS:40003
  forward[0] = 2.0f * (x * y + z * w); // LS:40004
  forward[1] = 1.0f - 2.0f * (z * z + x * x); // LS:40005
  forward[2] = 2.0f * (y * z - x * w); // LS:40006
  up[0] = 2.0f * (x * z - y * w); // LS:40007
  up[1] = 2.0f * (y * z + x * w); // LS:40008
  up[2] = 1.0f - 2.0f * (y * y + x * x); // LS:40009
  CMatrix &matrix = entity->GetMatrix(); // LS:40011-40012 ADAPT:src/Game/Core/Placeable.h:116 (replaces uintptr_t matrix 39958, range and writability checks 40013-40021 SKIPPED Windows)
  CVector &mright = matrix.GetRight(); // LS:40023 ADAPT:src/Game/Core/Placeable.h:116 (same accessors as SampGame.inc:429)
  CVector &mforward = matrix.GetForward(); // LS:40024 ADAPT:src/Game/Core/Placeable.h:116
  CVector &mup = matrix.GetUp(); // LS:40026 ADAPT:src/Game/Core/Placeable.h:116
  mright.x = right[0]; mright.y = right[1]; mright.z = right[2]; // LS:40023 ADAPT:src/Game/Core/Placeable.h:116 memcpy of right (SAMP_MATRIX_OFFSET_RIGHT)
  mforward.x = forward[0]; mforward.y = forward[1]; mforward.z = forward[2]; // LS:40024-40025 ADAPT:src/Game/Core/Placeable.h:116 memcpy of forward
  mup.x = up[0]; mup.y = up[1]; mup.z = up[2]; // LS:40026 ADAPT:src/Game/Core/Placeable.h:116 memcpy of up
  return 1; // LS:40027
} // LS:40028
extern "C" int samp_ios_unocc_take(int vid, float *out); // LS:20022 ADAPT:samp_net_ios.cpp:2271
static void vehicle_compat_apply_unoccupied_sync(CVehicle *vehicle, const float *ev) // LS:20021-20022 ADAPT:ev = roll, rotation, position, move, turn
{ // LS:20022
    const float *roll = ev, *rotation = ev + 3, *position = ev + 6, *move_speed = ev + 9, *turn_speed = ev + 12; // LS:20048 ADAPT:packed copy
    float delta[3], corrected_speed[3]; // LS:20036-20037
    if (vehicle->GetVehicleType() != VEHICLE_TYPE_BIKE && vehicle->GetVehicleType() != VEHICLE_TYPE_BOAT && vehicle->GetVehicleType() != VEHICLE_TYPE_TRAIN && vehicle->GetVehicleType() != VEHICLE_TYPE_BMX) { // LS:20147-20151 ADAPT:src/Game/Vehicles/Vehicle.h:633
        CVehicle *tractor32 = vehicle->m_pTowingVehicle; // LS:20152-20153 ADAPT:src/Game/Vehicles/Vehicle.h:388
        for (int k = 0; tractor32 && k < 2000; k++) // LS:20156-20158 ADAPT:g_sampVeh is the vehicle pool
            if (g_sampVeh[k] == tractor32) return; // LS:20159
    } // LS:20161
    float current[3]; // LS:20033
    if (!SampVehReadPosition(vehicle, &current[0], &current[1], &current[2])) return; // LS:20162-20164 ADAPT:SampGame.inc:SampVehReadPosition
    for (unsigned i = 0u; i < 3u; ++i) delta[i] = position[i] - current[i]; // LS:20166-20168
    if (fabsf(delta[0]) <= 0.1f && fabsf(delta[1]) <= 0.1f && fabsf(delta[2]) <= 0.1f) return; // LS:20169-20193
    CMatrix &matrix = vehicle->GetMatrix(); // LS:39932 ADAPT:src/Game/Core/Placeable.h:116
    matrix.GetRight() = CVector(roll[0], roll[1], roll[2]); // LS:39952-39953 ADAPT:src/Game/Core/Placeable.h:116
    matrix.GetForward() = CVector(rotation[0], rotation[1], rotation[2]); // LS:39954-39955 ADAPT:src/Game/Core/Placeable.h:116
    if (fabsf(delta[0]) > 8.0f || fabsf(delta[1]) > 8.0f || fabsf(delta[2]) > 3.0f) { // LS:20199-20200
        SampVehWritePositionPreserveSpeed(vehicle, position); // LS:20202-20203 ADAPT:39667-39672 writes position, speed is overwritten next line
        SampVehWriteMoveSpeed(vehicle, move_speed); // LS:20204-20205
    } else { // LS:20206
        memcpy(corrected_speed, move_speed, sizeof(corrected_speed)); // LS:20207
        for (unsigned i = 0u; i < 3u; ++i) { // LS:20208
            if (fabsf(delta[i]) > 0.05f) { // LS:20209
                corrected_speed[i] += delta[i] * 0.06f; // LS:20210
            } // LS:20211
        } // LS:20212
        SampVehWriteMoveSpeed(vehicle, corrected_speed); // LS:20213-20214
    } // LS:20222
    vehicle->m_vecTurnSpeed = CVector(turn_speed[0], turn_speed[1], turn_speed[2]); // LS:20223-20224 ADAPT:src/Game/Core/Physical.h:85
    vehicle->UpdateRwFrame(); // LS:20225-20226 ADAPT:src/Game/Core/Entity.h:237
} // LS:20262
static void SampVehicles(CPed *me)
{
    // SAMP cars use STATUS_PLAYER_REMOTE; the engine's ProcessAI then calls CRemote::TakeRemoteControlledCarFromPlayer, which reads
    // CWorld::Players[PlayerInFocus].pRemoteVehicle (NULL here). Game.cpp:272 and script.cpp:375 reset these, so set them every frame.
    CVehicle::bDisableRemoteDetonation = true;
    CVehicle::bDisableRemoteDetonationOnContact = true;
    static int vModel[2000];
    static double vReq[2000];
    static int vBad[2000];
    static int wasDriven[2000];
    static unsigned lastVehSeq[2000]; // PORT-ONLY VEH_LATCH ENGINE:src/Game/Core/Physical.cpp:399
    static SampVehPlay vplay[2000]; // PORT-ONLY VEHPLAY_V1
    static int wreckSeen[2000];
    static float hpSeen[2000];
    static int invState[2000]; // libsamp invulnerable_state: 0 = unset (-1 there), 1 = applied 0, 2 = applied 1
    int made = 0;
    for (int i = 0; i < 2000; i++)
    {
        int model = 0, c1 = 0, c2 = 0, driven = 0;
        float pos[3], rot = 0.0f, health = 1000.0f, q[4], spd[3];
        int on = samp_ios_veh(i, &model, pos, &rot, &health, &c1, &c2, q, &driven, spd);
        CVehicle *v = g_sampVeh[i];
        if (!on && !v) continue;
        if (v && !SampVehAlive(v, vModel[i]))
        {
            SampCrumb("veh was gone");
            g_sampVeh[i] = v = NULL;
            SampVehModelRelease(vModel[i], vModel);
        }
        if (v && (!on || g_sampVehGen[i] != samp_ios_veh_gen(i)))
        {
            if (me->m_nPedFlags.bInVehicle && me->m_pMyVehicle == v) continue; // PORT-ONLY VEHGHOST_V1 ENGINE:src/Game/Task/TaskCarAccessories.cpp:CTaskSimpleCarSetPedOut (m_pMyVehicle stays set on foot)
            { char rb[48]; snprintf(rb, sizeof(rb), "veh remove v=%d", i); SampCrumb(rb); }
            SampVehFree(v);
            g_sampVeh[i] = v = NULL;
            SampVehModelRelease(vModel[i], vModel);
            wasDriven[i] = 0;
        }
        if (v)
        {
            bool wr = v->GetStatus() == STATUS_WRECKED;
            float hp = v->m_nHealth;
            if (wr != (wreckSeen[i] != 0))
            {
                wreckSeen[i] = wr ? 1 : 0;
                char wb[220];
                snprintf(wb, sizeof(wb), "veh %s v=%d m=%d status=%d local_health=%.1f server_health=%.1f server_on=%d driven=%d",
                         wr ? "WRECKED" : "wreck cleared", i, vModel[i], (int)v->GetStatus(), (double)hp, (double)health, on, driven);
                SampCrumb(wb);
            }
            if (hp < hpSeen[i] - 50.0f || hp > hpSeen[i] + 50.0f)
            {
                char hb[160];
                snprintf(hb, sizeof(hb), "veh health v=%d local=%.1f was=%.1f server=%.1f", i, (double)hp, (double)hpSeen[i], (double)health);
                SampCrumb(hb);
                hpSeen[i] = hp;
            }
            // libsamp vehicle_compat_set_invulnerable: every streamed vehicle is proof unless the local player drives it
            int inv = v->pDriver == me ? 0 : 1;
            if (invState[i] != inv + 1)
            {
                int tireVulnerable = (inv == 0 && samp_ios_tire_popping() != 0) ? 1 : 0;
                v->m_nPhysicalFlags.bNotDamagedByBullets = inv != 0;
                v->m_nPhysicalFlags.bNotDamagedByFlames = inv != 0;
                v->m_nPhysicalFlags.bIgnoresExplosions = inv != 0;
                v->m_nPhysicalFlags.bNotDamagedByCollisions = inv != 0;
                v->m_nPhysicalFlags.bNotDamagedByMelee = inv != 0;
                v->m_nVehicleFlags.bTyresDontBurst = tireVulnerable == 0;
                v->m_nVehicleFlags.bTyresDontBurst = false; // PORT-ONLY TYREPOP_V1 ENGINE:Weapon.cpp:1249-1251 bullets on a wheel call BurstTyre, which only refuses when this flag is set (Automobile.cpp:6597)
                invState[i] = inv + 1;
                char nb[140];
                snprintf(nb, sizeof(nb), "veh invulnerable v=%d value=%d tire_vulnerable=%d", i, inv, tireVulnerable);
                SampCrumb(nb);
            }
            if (v->pDriver == me && (v->GetVehicleType() == VEHICLE_TYPE_CAR || v->GetVehicleType() == VEHICLE_TYPE_BIKE)) // PORT-ONLY VEHDMG_V1
            { // PORT-ONLY VEHDMG_V1
                static unsigned dmgLast[2000][4]; // PORT-ONLY VEHDMG_V1
                static bool dmgSet[2000]; // PORT-ONLY VEHDMG_V1
                unsigned dp = 0u, dd = 0u, dl = 0u, dt = 0u; // PORT-ONLY VEHDMG_V1
                if (v->GetVehicleType() == VEHICLE_TYPE_CAR) // PORT-ONLY VEHDMG_V1
                { // PORT-ONLY VEHDMG_V1
                    CAutomobile *da = (CAutomobile *)v; // PORT-ONLY VEHDMG_V1
                    dp = da->Damage.m_Panels; // PORT-ONLY VEHDMG_V1
                    for (int k = 0; k < 4; k++) dd |= (unsigned)da->Damage.m_Door[k] << (k * 8); // PORT-ONLY VEHDMG_V1
                    dl = da->Damage.m_Lights; // PORT-ONLY VEHDMG_V1
                    for (int k = 0; k < 4; k++) if (da->Damage.m_Wheel[3 - k] == DT_WHEEL_BURST) dt |= 1u << k; // PORT-ONLY VEHDMG_V1
                } // PORT-ONLY VEHDMG_V1
                else // PORT-ONLY VEHDMG_V1
                { // PORT-ONLY VEHDMG_V1
                    CBike *db = (CBike *)v; // PORT-ONLY VEHDMG_V1
                    for (int k = 0; k < 2; k++) if (db->m_nWheelStatus[1 - k] == DT_WHEEL_BURST) dt |= 1u << k; // PORT-ONLY VEHDMG_V1
                } // PORT-ONLY VEHDMG_V1
                if (!dmgSet[i] || dmgLast[i][0] != dp || dmgLast[i][1] != dd || dmgLast[i][2] != dl || dmgLast[i][3] != dt) // PORT-ONLY VEHDMG_V1
                { // PORT-ONLY VEHDMG_V1
                    dmgSet[i] = true; dmgLast[i][0] = dp; dmgLast[i][1] = dd; dmgLast[i][2] = dl; dmgLast[i][3] = dt; // PORT-ONLY VEHDMG_V1
                    samp_ios_report_veh_damage(i, dp, dd, dl, dt); // PORT-ONLY VEHDMG_V1
                } // PORT-ONLY VEHDMG_V1
            } // PORT-ONLY VEHDMG_V1
        }
        if (v) // PORT-ONLY VEHGMX_V1
        { // PORT-ONLY VEHGMX_V1
            static int hidden[2000]; // PORT-ONLY VEHGMX_V1
            int key = v->IsInCurrentArea() ? 0 : ((int)v->GetAreaCode() << 8 | (int)CGame::currArea) + 1; // PORT-ONLY VEHGMX_V1
            if (key != hidden[i]) // PORT-ONLY VEHGMX_V1
            { // PORT-ONLY VEHGMX_V1
                hidden[i] = key; // PORT-ONLY VEHGMX_V1
                if (key) { char ab[96]; snprintf(ab, sizeof(ab), "veh hidden: v=%d area=%d cur=%d server=%d", i, (int)v->GetAreaCode(), (int)CGame::currArea, samp_ios_interior()); SampCrumb(ab); } // PORT-ONLY VEHGMX_V1
            } // PORT-ONLY VEHGMX_V1
        } // PORT-ONLY VEHGMX_V1
        if (on && !v)
        {
            if (made || vBad[i] == model) continue;
            if (model < 400 || model > 611) { vBad[i] = model; continue; }
            if (!CStreaming::HasModelLoaded(model))
            {
                double now = SampClock();
                if (now - vReq[i] > 1.0)
                {
                    vReq[i] = now;
                    CBaseModelInfo *vmi = CModelInfo::GetModelInfo(model);
                    if (vmi && vmi->GetModelType() == MI_TYPE_VEHICLE && CStreaming::IsObjectInCdImage(model))
                    {
                        char cb[64]; snprintf(cb, sizeof(cb), "veh model request v=%d m=%d", i, model); SampCrumb(cb);
                        if (SampVehPoolFull())
                        {
                            static double fullAt = -10.0;
                            if (now - fullAt > 1.0) { fullAt = now; SampLogVehPool("pool full, request skipped", i, model); }
                            continue;
                        }
                        SampLogVehPool("req", i, model);
                        CStreaming::RequestModel(model, STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED);
                    }
                    else { vBad[i] = model; SampCrumb("veh model not streamable"); }
                }
                continue;
            }
            if (SampClock() < g_sampTeleHoldUntil) continue;  // libsamp SAMP_VEHICLE_COMPAT_POST_TELEPORT_HOLD_MS
            const char *plate = samp_ios_veh_plate(i);
            if (plate[0])
            {
                char text[9];
                int n = (int)strlen(plate);
                for (int c = 0; c < 8; c++) text[c] = (c < n && plate[c] != '_') ? plate[c] : ' ';
                text[8] = 0;
                ((CVehicleModelInfo *)CModelInfo::GetModelInfo(model))->SetCustomCarPlateText(text);
            }
            v = CCarCtrl::CreateCarForScript(model, CVector(pos[0], pos[1], pos[2]), false);
            if (!v) continue;
            made = 1;
            vModel[i] = model;
            g_sampVeh[i] = v;
            g_sampVehGen[i] = samp_ios_veh_gen(i);
            g_sampVehBorn[i] = SampMono();
            v->SetPosition(CVector(pos[0], pos[1], pos[2]));
            v->SetHeading(rot * 0.0174533f);
            {
                int st[17];
                samp_ios_veh_state(i, st);
                if (st[4] >= 1 && st[4] <= 4 && v->GetVehicleType() == VEHICLE_TYPE_CAR) v->SetRemap(st[4] - 1);
            }
            v->m_colour1 = (uint8)c1;
            v->m_colour2 = (uint8)c2;
            v->m_nHealth = health;
            hpSeen[i] = health;
            wreckSeen[i] = 0;
            invState[i] = 0;
            v->m_nVehicleFlags.bIsLocked = false;
            v->m_eDoorLockState = (eCarLockState)0u; // LS:10077 ADAPT:src/Game/Vehicles/Vehicle.h:402
            v->nBodyDirtLevel = 0.0f; // LS:10078-10079 ADAPT:src/Game/Vehicles/Vehicle.h:383
            { char cb[64]; snprintf(cb, sizeof(cb), "veh created v=%d m=%d", i, model); SampCrumb(cb); }
            SampLogVehPool("created", i, model);
            continue;
        }
        if (v && v->pDriver != me) // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
        { // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
            bool colOk = CColStore::HasCollisionLoaded(v->GetPosition(), v->GetAreaCode()) && CIplStore::HaveIplsLoaded(v->GetPosition(), v->GetAreaCode()); // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
            if (!colOk && !driven && !v->m_nFlags.bIsStaticWaitingForCollision) // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
            { // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
                v->m_nFlags.bIsStaticWaitingForCollision = true; // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
                v->RemoveFromMovingList(); // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
                v->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f); // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
                char wb[64]; snprintf(wb, sizeof(wb), "veh wait col v=%d", i); SampCrumb(wb); // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
            } // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
            else if ((colOk || driven) && v->m_nFlags.bIsStaticWaitingForCollision) // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
            { // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
                v->m_nFlags.bIsStaticWaitingForCollision = false; // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
                if (!v->GetIsStatic()) v->AddToMovingList(); // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
                char wb[64]; snprintf(wb, sizeof(wb), "veh col ready v=%d z=%.1f", i, v->GetPosition().z); SampCrumb(wb); // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
            } // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
        } // PORT-ONLY VEHWAIT ENGINE:src/Game/Control/script.cpp:1657
        if (on && v && samp_ios_veh_hdirty(i)) v->m_nHealth = health; // LS:10190,10837-10838 PORT-ONLY VEHHP_V1 ENGINE:n/a
        if (on && v && v->pDriver != me) // PORT-ONLY PASSENGER_V3
        {
            if (samp_ios_veh_dirty(i))
            {
                v->SetPosition(CVector(pos[0], pos[1], pos[2]));
                v->SetHeading(rot * 0.0174533f);
                v->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                v->m_nHealth = health;
            }
            float unocc[15]; // LS:20023 ADAPT:packed copy
            if (samp_ios_unocc_take(i, unocc)) vehicle_compat_apply_unoccupied_sync(v, unocc); // LS:22099-22100
            if (driven)
            {
                if (!wasDriven[i]) { wasDriven[i] = 1; vplay[i].valid = 0; v->SetStatus(STATUS_PLAYER_REMOTE); SampCrumb("veh remote driven"); } // PORT-ONLY VEHPLAY_V1: history restarts
                if (v->GetStatus() == STATUS_PHYSICS && (v->GetBaseVehicleType() == VEHICLE_TYPE_CAR || v->GetBaseVehicleType() == VEHICLE_TYPE_BIKE) && v->GetVehicleType() != VEHICLE_TYPE_HELI && v->GetVehicleType() != VEHICLE_TYPE_PLANE) // PORT-ONLY VEHSTATUS_V2 ENGINE:src/Game/Task/TaskCarAccessories.cpp:1682-1687
                { // PORT-ONLY VEHSTATUS_V1 ENGINE:src/Game/Task/TaskCarAccessories.cpp:1682-1687
                    v->SetStatus(STATUS_PLAYER_REMOTE); // PORT-ONLY VEHSTATUS_V1 ENGINE:src/Game/Task/TaskCarAccessories.cpp:1682-1687
                    char sb[48]; snprintf(sb, sizeof(sb), "veh status reclaim v=%d", i); SampCrumb(sb); // PORT-ONLY VEHSTATUS_V1 ENGINE:src/Game/Task/TaskCarAccessories.cpp:1682-1687
                } // PORT-ONLY VEHSTATUS_V1 ENGINE:src/Game/Task/TaskCarAccessories.cpp:1682-1687
                unsigned vseq = 0u; int vsiren = 0; samp_ios_veh_sync(i, &vseq, &vsiren); // PORT-ONLY VEH_LATCH LS:19468,19599
                const bool train = SampRemoteVehicleIsTrain(v); // PORT-ONLY VEHPLAY_V1
                if (vseq != lastVehSeq[i] || (!train && !vplay[i].valid)) // PORT-ONLY VEH_LATCH ENGINE:src/Game/Core/Physical.cpp:399 PORT-ONLY VEHPLAY_V1
                { // PORT-ONLY VEH_LATCH ENGINE:src/Game/Core/Physical.cpp:399
                    lastVehSeq[i] = vseq; // PORT-ONLY VEH_LATCH ENGINE:src/Game/Core/Physical.cpp:399
                    if (train) { // LS:19573 ADAPT:SampGame.inc:SampRemoteVehicleIsTrain
                        SampVehWritePositionPreserveSpeed(v, pos); // LS:19575-19576
                        SampVehWriteMoveSpeed(v, spd); // LS:19577-19578
                    } else { // LS:19581
                        float lead = SAMP_PORT_VEH_LEAD_TICKS * 0.02f; // PORT-ONLY VEHPLAY_V1
                        { int lm = samp_ios_veh_lead_ms(i); if (lm >= 0) lead = (float)lm / 1000.0f; } // PORT-ONLY VEHPLAY_V1
                        samp_vp_packet(&vplay[i], pos, spd, q, SampClock() - samp_ios_veh_age(i), lead); // PORT-ONLY VEHPLAY_V1
                    } // LS:19584
                    v->m_nHealth = health; // LS:19585 ADAPT:src/Game/Vehicles/Vehicle.h:m_nHealth
                    v->m_nVehicleFlags.bSirenOrAlarm = (vsiren & 1u) != 0; // LS:19597-19601 ADAPT:src/Game/Vehicles/Vehicle.h:327,341
                } // PORT-ONLY VEH_LATCH ENGINE:src/Game/Core/Physical.cpp:399
                if (!train && vplay[i].valid) // PORT-ONLY VEHPLAY_V1
                { // PORT-ONLY VEHPLAY_V1
                    float tp[3], tv[3], tq[4], cur[3], op[3], ov[3]; // PORT-ONLY VEHPLAY_V1
                    const float horizon = samp_vp_target(&vplay[i], SampClock(), tp, tv, tq); // PORT-ONLY VEHPLAY_V1
                    if (SampVehReadPosition(v, &cur[0], &cur[1], &cur[2])) // PORT-ONLY VEHPLAY_V1
                    { // PORT-ONLY VEHPLAY_V1
                        const int snap = samp_vp_reconcile(cur, tp, tv, CTimer::GetTimeStep(), op, ov); // PORT-ONLY VEHPLAY_V1
                        SampVehWritePositionPreserveSpeed(v, op); // PORT-ONLY VEHPLAY_V1
                        SampVehWriteMoveSpeed(v, ov); // PORT-ONLY VEHPLAY_V1
                        memcpy(q, tq, sizeof(tq)); // the slerp below follows the predicted heading // PORT-ONLY VEHPLAY_V1
                        static double logAt = 0.0; // PORT-ONLY VEHPLAY_V1
                        const float ex = tp[0] - cur[0], ey = tp[1] - cur[1], ez = tp[2] - cur[2]; // PORT-ONLY VEHPLAY_V1
                        const CVector mp = me->GetPosition(); // PORT-ONLY VEHPLAY_V1
                        const float nx = cur[0] - mp.x, ny = cur[1] - mp.y; // PORT-ONLY VEHPLAY_V1
                        if (snap || (nx * nx + ny * ny < 10000.0f && SampClock() - logAt >= 1.0)) // PORT-ONLY VEHPLAY_V1
                        { // PORT-ONLY VEHPLAY_V1
                            logAt = SampClock(); // PORT-ONLY VEHPLAY_V1
                            const float cx = ov[0] - tv[0], cy = ov[1] - tv[1], cz = ov[2] - tv[2]; // PORT-ONLY VEHPLAY_V1
                            char b[160]; snprintf(b, sizeof(b), "vehplay: v=%d age=%d h=%d lead=%d err=%.2f corr=%.3f turn=%.2f snap=%d", i, (int)(samp_ios_veh_age(i) * 1000.0f), (int)(horizon * 1000.0f), (int)(vplay[i].lead * 1000.0f), (double)sqrtf(ex * ex + ey * ey + ez * ez), (double)sqrtf(cx * cx + cy * cy + cz * cz), (double)vplay[i].turn, snap); SampCrumb(b); // PORT-ONLY VEHPLAY_V1
                        } // PORT-ONLY VEHPLAY_V1
                    } // PORT-ONLY VEHPLAY_V1
                } // PORT-ONLY VEHPLAY_V1
                float turn_speed[3] = {0.0f, 0.0f, 0.0f}; // LS:20732
                float current_quaternion[4] = {1.0f, 0.0f, 0.0f, 0.0f}; // LS:20733
                float next_quaternion[4] = {1.0f, 0.0f, 0.0f, 0.0f}; // LS:20734
                unsigned int component = 0u; // LS:20736
                if (!SampRemoteVehicleIsTrain(v) && // LS:20771 ADAPT:SampGame.inc:SampRemoteVehicleIsTrain (vehicle_slot arg 20771 dropped)
                    SampVehReadTurnSpeed(v, turn_speed)) { // LS:20772 ADAPT:SampGame.inc:SampVehReadTurnSpeed
                  for (component = 0u; component < 3u; ++component) { // LS:20773
                    if (turn_speed[component] > // LS:20774
                        SAMP_REMOTE_VEHICLE_TURN_SPEED_LIMIT) { // LS:20775
                      turn_speed[component] = SAMP_REMOTE_VEHICLE_TURN_SPEED_LIMIT; // LS:20776
                    } else if (turn_speed[component] < // LS:20777
                               -SAMP_REMOTE_VEHICLE_TURN_SPEED_LIMIT) { // LS:20778
                      turn_speed[component] = -SAMP_REMOTE_VEHICLE_TURN_SPEED_LIMIT; // LS:20779
                    } // LS:20780
                  } // LS:20781
                  if (SampVehWriteTurnSpeed(v, turn_speed) && // LS:20782 ADAPT:SampGame.inc:SampVehWriteTurnSpeed
                      gta_entity_read_full_quaternion_compat(v, current_quaternion) && // LS:20783-20784 ADAPT:SampGame.inc:gta_entity_read_full_quaternion_compat (3rd arg 0.0f 20784 dropped, port has no fallback param)
                      remote_vehicle_slerp_quaternion_compat( // LS:20785
                          current_quaternion, q, // LS:20786 ADAPT:q is the packet quaternion from samp_ios_veh (slot->vehicle_target_quaternion)
                          SAMP_REMOTE_VEHICLE_QUATERNION_SLERP, next_quaternion) && // LS:20787
                      SampVehWriteQuaternion(v, next_quaternion)) { // LS:20788 ADAPT:SampGame.inc:SampVehWriteQuaternion
                  } // LS:20810 (body 20789-20809 trace SKIPPED)
                } // LS:20811
                if (v->pDriver && !SampRemoteVehicleIsTrain(v) && v->GetVehicleType() != VEHICLE_TYPE_HELI && v->GetVehicleType() != VEHICLE_TYPE_PLANE && v->GetVehicleType() != VEHICLE_TYPE_BOAT) // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                { // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    int klr = 0, kk = 0; samp_ios_veh_keys(i, &klr, &kk); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    float fwd = ((kk & 8) ? 1.0f : 0.0f) - ((kk & 32) ? 1.0f : 0.0f); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    float along = DotProduct(v->m_vecMoveSpeed, v->GetMatrix().GetForward()); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    float gas = fwd, brake = 0.0f; // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    if (along >= 0.01f && fwd < 0.0f) { gas = 0.0f; brake = -fwd; } // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    else if (along <= -0.01f && fwd > 0.0f) { gas = 0.0f; brake = fwd; } // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    float steer = -klr / 128.0f; steer = steer > 1.0f ? 1.0f : (steer < -1.0f ? -1.0f : steer); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    v->SetGasPedal(gas); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    v->SetBrakePedal(brake); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    v->SetSteerAngle((steer >= 0.0f ? steer * steer : -(steer * steer)) * DEGTORAD(v->pHandling->fSteeringLock)); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                    v->SetIsHandbrakeOn((kk & 128) != 0); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                } // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                if (me->m_pGroundPhysical == v) // PORT-ONLY SURF ENGINE:src/Game/Peds/Ped.cpp:1429
                { // PORT-ONLY SURF ENGINE:src/Game/Peds/Ped.cpp:1429
                    me->m_vecMoveSpeed.x = v->GetSpeed(me->m_vecGroundOffset).x; // PORT-ONLY SURF ENGINE:src/Game/Peds/Ped.cpp:1450,1453
                    me->m_vecMoveSpeed.y = v->GetSpeed(me->m_vecGroundOffset).y; // PORT-ONLY SURF ENGINE:src/Game/Peds/Ped.cpp:1450,1454
                } // PORT-ONLY SURF ENGINE:src/Game/Peds/Ped.cpp:1429
                v->UpdateRwFrame();
            }
            else if (wasDriven[i])
            {
                wasDriven[i] = 0;
                v->SetStatus(STATUS_ABANDONED);
                v->SetGasPedal(0.0f); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                v->SetBrakePedal(0.0f); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
                v->SetSteerAngle(0.0f); // PORT-ONLY VEHKEYS ENGINE:src/Game/Vehicles/Automobile.cpp:6021
            }
        }
    }
    SampVehStates();
}
static void SampPedVehicle(int i, CPed *&ped)
{
    int vid = -1, seat = 0;
    CVehicle *tv = NULL;
    if (samp_ios_remote_veh(i, &vid, &seat) && vid >= 0 && vid < 2000) tv = g_sampVeh[vid];
    if (!tv)
    {
        if (ped->m_nPedFlags.bInVehicle && ped->m_pMyVehicle)
        {
            SampCrumb("remote ped left vehicle (rebuild)");
            SampPedDetach(ped);
        }
        return;
    }
    if (ped->m_nPedFlags.bInVehicle && ped->m_pMyVehicle == tv) return;
    if (ped->m_nPedFlags.bInVehicle && ped->m_pMyVehicle)
    {
        SampCrumb("remote ped changed vehicle (rebuild)");
        SampPedDetach(ped);
        return;
    }
    if (seat == 0 ? tv->pDriver != NULL : (seat - 1 >= MAX_PASSENGERS || tv->pPassengers[seat - 1] != NULL)) return;
    SampWarpPedIn(ped, tv, seat);
    { char cb[64]; snprintf(cb, sizeof(cb), "remote ped in vehicle p=%d v=%d seat=%d", i, vid, seat); SampCrumb(cb); }
}
// STEP5 world. Objects: CObject::Create(model, false) then place and CWorld::Add, as COMMAND_CREATE_OBJECT does;
// delete as COMMAND_DELETE_OBJECT does. Pickups: CPickups::GenerateNewOne as COMMAND_CREATE_PICKUP does, and
// CPickups::IsPickUpPickedUp as COMMAND_HAS_PICKUP_BEEN_COLLECTED does (libsamp gta_process_pickups_compat polls it the same way).
static CObject *g_sampObj[2000];
static int g_sampObjH[2000];
static int g_sampObjBadModel[2000];
static unsigned g_sampObjLife[2000];
static double g_sampObjReq[2000];
static int g_sampObjLive = 0;
static bool g_sampPickOn[4096];
static int g_sampPickH[4096];
static int g_sampPickBadModel[4096];
static unsigned g_sampPickLife[4096];
static double g_sampPickReq[4096], g_sampPickNext[4096];

// 0 = this model can never be used, 1 = loaded, 2 = asked for, try again later (never blocks)
static int SampModelReady(int model, double *req, bool object)
{
    if (model < 0 || model >= NUM_MODEL_INFOS) return 0;
    CBaseModelInfo *mi = CModelInfo::GetModelInfo(model);
    if (!mi) return 0;
    if (object && (mi->GetModelType() == MI_TYPE_VEHICLE || mi->GetModelType() == MI_TYPE_PED || mi->GetModelType() == MI_TYPE_NONE)) return 0;
    if (CStreaming::HasModelLoaded(model)) return 1;
    if (!CStreaming::IsObjectInCdImage(model)) return 0;
    double now = SampClock();
    if (now - *req > 1.0)
    {
        *req = now;
        CStreaming::RequestModel(model, STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED);
    }
    return 2;
}
static void SampObjFree(int i)
{
    CObject *o = g_sampObj[i];
    g_sampObj[i] = NULL;
    g_sampObjLive--;
    CWorld::Remove(o);
    CWorld::RemoveReferencesToDeletedObject(o);
    delete o;
}
// rotation in degrees, as COMMAND_SET_OBJECT_ROTATION takes it (libsamp passes the event's rotation straight to that command)
static void SampObjPlace(CObject *o, const float *pos, const float *rot, bool inWorld)
{
    if (inWorld) CWorld::Remove(o);
    o->AllocateMatrix();
    o->SetOrientation(rot[0] * 0.0174533f, rot[1] * 0.0174533f, rot[2] * 0.0174533f);
    o->SetPosition(CVector(pos[0], pos[1], pos[2]));
    o->UpdateRwMatrix();
    o->UpdateRwFrame();
    CWorld::Add(o);
}
static void SampWorldObjects(CPed *me)
{
    CVector mp = me->GetPosition();
    int made = 0;
    static int failN = 0, badN = 0;
    for (int i = 0; i < 2000; i++)
    {
        int model = 0;
        float pos[3], rot[3], dist = 0.0f;
        int on = samp_ios_obj(i, &model, pos, rot, &dist);
        CObject *o = g_sampObj[i];
        if (!on && !o) continue;
        if (o && CPools::GetObjectPool().GetAt(g_sampObjH[i]) != o)
        {
            SampCrumb("obj was gone");
            g_sampObj[i] = o = NULL;
            g_sampObjLive--;
        }
        if (o && (!on || g_sampObjLife[i] != samp_ios_obj_life(i)))
        {
            SampObjFree(i);
            o = NULL;
        }
        if (!on) continue;
        // The game's object pool holds NUM_OBJECTS (350) and a server can make 2000, so objects exist only near the
        // player: made inside max(300, draw distance), dropped 60 m beyond that, at most 200 alive at once.
        float rad = dist > 300.0f ? dist : 300.0f;
        float dx = pos[0] - mp.x, dy = pos[1] - mp.y;
        float d2 = dx * dx + dy * dy;
        if (o)
        {
            if (d2 > (rad + 60.0f) * (rad + 60.0f))
            {
                SampObjFree(i);
                continue;
            }
            if (samp_ios_obj_dirty(i)) SampObjPlace(o, pos, rot, true);
            continue;
        }
        if (d2 > rad * rad || made >= 4 || g_sampObjLive >= 200 || g_sampObjBadModel[i] == model + 1) continue;
        int r = SampModelReady(model, &g_sampObjReq[i], true);
        if (r == 0)
        {
            g_sampObjBadModel[i] = model + 1;
            if (badN++ < 10) { char cb[64]; snprintf(cb, sizeof(cb), "obj model not usable id=%d m=%d", i, model); SampCrumb(cb); }
            continue;
        }
        if (r == 2) continue;
        o = CObject::Create(model, false);
        if (!o)
        {
            if (failN++ < 10) SampCrumb("obj create failed (object pool full)");
            continue;
        }
        o->ObjectCreatedBy = MISSION_OBJECT;
        SampObjPlace(o, pos, rot, false);
        samp_ios_obj_dirty(i);
        g_sampObj[i] = o;
        g_sampObjH[i] = CPools::GetObjectPool().GetIndex(o);
        g_sampObjLife[i] = samp_ios_obj_life(i);
        g_sampObjLive++;
        made++;
        if (g_sampObjLive <= 20) { char cb[64]; snprintf(cb, sizeof(cb), "obj created id=%d m=%d live=%d", i, model, g_sampObjLive); SampCrumb(cb); }
    }
}
static void SampWorldPickups()
{
    double now = SampClock();
    int made = 0;
    static int failN = 0;
    for (int i = 0; i < 4096; i++)
    {
        int model = 0, type = 0;
        float pos[3];
        int on = samp_ios_pickup(i, &model, &type, pos);
        if (model == 19197) model = 1318; // INTERIOR_V2
        if (!on && !g_sampPickOn[i]) continue;
        if (g_sampPickOn[i] && (!on || g_sampPickLife[i] != samp_ios_pickup_life(i)))
        {
            CPickups::RemovePickUp(g_sampPickH[i]);
            g_sampPickOn[i] = false;
            g_sampPickNext[i] = 0.0; // LS:36827
        }
        if (!on) continue;
        if (!g_sampPickOn[i])
        {
            if (made >= 8 || g_sampPickBadModel[i] == model + 1 || now < g_sampPickNext[i]) continue;
            int r = SampModelReady(model, &g_sampPickReq[i], false);
            if (r == 0)
            {
                g_sampPickBadModel[i] = model + 1;
                { char cb[64]; snprintf(cb, sizeof(cb), "pickup model not usable id=%d m=%d", i, model); SampCrumb(cb); }
                continue;
            }
            if (r == 2) continue;
            float pz = pos[2]; // PICKUP_V1: libsamp 36842 opcode 0213, engine handler script3.cpp:205-206
            if (pz <= SCRIPT_FIND_GROUND_Z) pz = CWorld::FindGroundZForCoord(pos[0], pos[1]) + 0.5f;
            int h = CPickups::GenerateNewOne(CVector(pos[0], pos[1], pz), (UInt32)model, (UInt8)type, 0, 0, false, NULL);
            if (h == -1)
            {
                g_sampPickNext[i] = now + 1.0;
                if (failN++ < 10) SampCrumb("pickup create failed (no free slot)");
                continue;
            }
            g_sampPickOn[i] = true;
            g_sampPickH[i] = h;
            g_sampPickLife[i] = samp_ios_pickup_life(i);
            g_sampPickNext[i] = 0.0;
            made++;
            continue;
        }
        // touched: libsamp sends the notification when this poll fires, then waits 250 ms before it may send again
        // PICKSHOP_V1: type 1 = PICKUP_IN_SHOP has no collect case in CPickup::Update (pickups.cpp 762-918), so IsPickUpPickedUp never fires.
        // Same touch test as pickups.cpp 618-626 (on foot, alive, |dz| < 2, dxy^2 < 1.8); libsamp's ordinary send guard is 1500 ms (runtime_bridge.c:36903).
        bool shopTouch = false;
        if (type == PICKUP_IN_SHOP)
        {
            CPed *pp = FindPlayerPed();
            if (pp && !FindPlayerVehicle() && pp->IsAlive())
            {
                float dx = pp->GetPosition().x - pos[0], dy = pp->GetPosition().y - pos[1], dz = pp->GetPosition().z - pos[2];
                shopTouch = fabsf(dz) < 2.0f && dx * dx + dy * dy < 1.8f;
            }
        }
        if (samp_ios_spawned() && shopTouch && now >= g_sampPickNext[i]) // PICKUP_V1: libsamp 36919-36923
        {
            if (samp_ios_send_pickup(i, type) == 0) g_sampPickNext[i] = now + 1.5; // LS:36901-36903
        }
        else if (samp_ios_spawned() && type != PICKUP_IN_SHOP && now >= g_sampPickNext[i] && CPickups::IsPickUpPickedUp(g_sampPickH[i]))
        {
            if (samp_ios_send_pickup(i, type) == 0) g_sampPickNext[i] = now + 0.25; // LS:36959-36960
        }
    }
}
// STEP5c map icons. libsamp map_icon_compat_apply_event creates the marker with the script command map_icon_compat_create_opcode picks
// (0x04CE style 0 and above 3, 0x02A8 style 1, 0x0570 style 2, 0x02A7 style 3) and removes it with COMMAND_REMOVE_BLIP (0x0164); icon 0 then gets
// COMMAND_CHANGE_BLIP_COLOUR (0x0165) with the wire colour and COMMAND_CHANGE_BLIP_SCALE (0x0168), scale 2 below 1004 and 3 otherwise.
// The CRadar calls here are the ones those script cases make (script7.cpp 312 and 1181, script3.cpp 615-660, script2.cpp 207-236).
static bool g_sampMiOn[100];
static int g_sampMiH[100];
static unsigned g_sampMiLife[100];
static unsigned g_sampMiTryLife[100];
static double g_sampMiNext[100];
static void SampWorldMapIcons()
{
    double now = SampClock();
    static int failN = 0;
    for (int i = 0; i < 100; i++)
    {
        int icon = 0, style = 0;
        unsigned color = 0;
        float pos[3];
        int on = samp_ios_mapicon(i, &icon, &style, &color, pos);
        if (!on && !g_sampMiOn[i]) continue;
        if (g_sampMiOn[i] && (!on || g_sampMiLife[i] != samp_ios_mapicon_life(i)))
        {
            CRadar::ClearBlip(g_sampMiH[i]);
            g_sampMiOn[i] = false;
            char cb[96];
            snprintf(cb, sizeof(cb), "map_icon: engine remove index=%d marker=%d", i, g_sampMiH[i]);
            SampCrumb(cb);
        }
        if (!on) continue;
        if (g_sampMiOn[i]) continue;
        unsigned life = samp_ios_mapicon_life(i);
        if (now < g_sampMiNext[i] && g_sampMiTryLife[i] == life) continue;
        float z = pos[2];
        if (z <= SCRIPT_FIND_GROUND_Z) z = CWorld::FindGroundZForCoord(pos[0], pos[1]);
        CVector v(pos[0], pos[1], z);
        int h = -1;
        unsigned op = 0x04CE;
        if (style == 1) { op = 0x02A8; h = CRadar::SetCoordBlip(BLIPTYPE_COORDS, v, BLIP_COLOUR_RED_ALT, BLIPDISPLAY_BOTH, NULL); }
        else if (style == 2) { op = 0x0570; h = CRadar::SetShortRangeCoordBlip(BLIPTYPE_CONTACT, v, 2, BLIPDISPLAY_BOTH, NULL); }
        else if (style == 3) { op = 0x02A7; h = CRadar::SetCoordBlip(BLIPTYPE_CONTACT, v, BLIP_COLOUR_BLUE, BLIPDISPLAY_BOTH, NULL); }
        else h = CRadar::SetShortRangeCoordBlip(BLIPTYPE_COORDS, v, BLIP_COLOUR_RED_ALT, BLIPDISPLAY_BOTH, NULL);
        if (h == -1)
        {
            g_sampMiNext[i] = now + 1.0;
            g_sampMiTryLife[i] = life;
            if (failN++ < 10)
            {
                char cb[120];
                snprintf(cb, sizeof(cb), "map_icon: create_failed index=%d icon=%d style=%d opcode=0x%04x (no free radar trace)", i, icon, style, op);
                SampCrumb(cb);
            }
            continue;
        }
        CRadar::SetBlipSprite(h, icon);
        if (icon == 0)
        {
            CRadar::ChangeBlipColour(h, (UInt32)color);
            CRadar::ChangeBlipScale(h, color < 1004u ? 2 : 3);
        }
        g_sampMiOn[i] = true;
        g_sampMiH[i] = h;
        g_sampMiLife[i] = life;
        g_sampMiNext[i] = 0.0;
        char cb[200];
        snprintf(cb, sizeof(cb), "map_icon: engine create index=%d marker=%d opcode=0x%04x icon=%d style=%d color=0x%08x pos=(%.3f,%.3f,%.3f)",
                 i, h, op, icon, style, color, (double)pos[0], (double)pos[1], (double)z);
        SampCrumb(cb);
    }
}
// STEP5d checkpoints. libsamp gta_process_checkpoints_compat, every frame while a plain checkpoint is on: opcode 0x00FE
// (COMMAND_LOCATE_CHAR_ANY_MEANS_3D) with the size as all three half-extents and the highlight flag 1, then, if there is no marker yet,
// opcode 0x04CE (COMMAND_ADD_SHORT_RANGE_SPRITE_BLIP_FOR_COORD) with icon 0. With that flag LocateCharCommand (script5.cpp) calls
// CTheScripts::HighlightImportantArea(id, x - w, y - d, x + w, y + d, z) each frame, and that call is what draws the area, so it is made directly.
// Race checkpoint: gta_set_race_checkpoint_compat creates it with 0x06D5 (COMMAND_CREATE_CHECKPOINT, script9.cpp: CTheScripts::AddScriptCheckpoint),
// removes it with 0x06D6 (RemoveScriptCheckpoint), and uses the same 0x04CE blip. The checkpoint type goes through unchanged.
static int g_sampCpArea = 0;
static bool g_sampCpAreaOn = false, g_sampCpBlipOn = false;
static int g_sampCpBlip = 0;
static unsigned g_sampCpLife = 0, g_sampCpSeen = 0;
static double g_sampCpNext = 0.0;
static bool g_sampRcpOn = false, g_sampRcpBlipOn = false;
static int g_sampRcpH = 0, g_sampRcpBlip = 0;
static unsigned g_sampRcpLife = 0, g_sampRcpSeen = 0;
static double g_sampRcpNext = 0.0, g_sampRcpBlipNext = 0.0;
// the 0x04CE script case: a ground height search at or below SCRIPT_FIND_GROUND_Z, a short range coord blip, then the sprite
static int SampCpMakeBlip(const float *pos)
{
    float z = pos[2];
    if (z <= SCRIPT_FIND_GROUND_Z) z = CWorld::FindGroundZForCoord(pos[0], pos[1]);
    int h = CRadar::SetShortRangeCoordBlip(BLIPTYPE_COORDS, CVector(pos[0], pos[1], z), BLIP_COLOUR_RED_ALT, BLIPDISPLAY_BOTH, NULL);
    if (h != -1) CRadar::SetBlipSprite(h, 0);
    return h;
}
static void SampWorldCheckpoints()
{
    double now = SampClock();
    static int failN = 0;
    char cb[200];

    float pos[3], size = 0.0f;
    int on = samp_ios_checkpoint(pos, &size);
    unsigned life = samp_ios_checkpoint_life();
    if (life != g_sampCpSeen) { g_sampCpSeen = life; g_sampCpNext = 0.0; }
    if (g_sampCpBlipOn && (!on || g_sampCpLife != life))
    {
        CRadar::ClearBlip(g_sampCpBlip);
        g_sampCpBlipOn = false;
        snprintf(cb, sizeof(cb), "checkpoint: engine blip remove marker=%d", g_sampCpBlip);
        SampCrumb(cb);
    }
    if (on)
    {
        CTheScripts::HighlightImportantArea((u_native)&g_sampCpArea, pos[0] - size, pos[1] - size, pos[0] + size, pos[1] + size, pos[2]);
        if (!g_sampCpAreaOn)
        {
            g_sampCpAreaOn = true;
            snprintf(cb, sizeof(cb), "checkpoint: engine area on pos=(%.3f,%.3f,%.3f) size=%.3f", (double)pos[0], (double)pos[1], (double)pos[2], (double)size);
            SampCrumb(cb);
        }
        if (!g_sampCpBlipOn && now >= g_sampCpNext)
        {
            int h = SampCpMakeBlip(pos);
            if (h == -1)
            {
                g_sampCpNext = now + 1.0;
                if (failN++ < 10) SampCrumb("checkpoint: blip create_failed opcode=0x04ce (no free radar trace)");
            }
            else
            {
                g_sampCpBlipOn = true;
                g_sampCpBlip = h;
                g_sampCpLife = life;
                snprintf(cb, sizeof(cb), "checkpoint: engine blip create marker=%d opcode=0x04ce", h);
                SampCrumb(cb);
            }
        }
    }
    else if (g_sampCpAreaOn)
    {
        g_sampCpAreaOn = false;
        SampCrumb("checkpoint: engine area off");
    }

    int type = 0;
    float rp[3], rn[3], rs = 0.0f;
    int ron = samp_ios_race_checkpoint(&type, rp, rn, &rs);
    unsigned rlife = samp_ios_race_checkpoint_life();
    if (rlife != g_sampRcpSeen) { g_sampRcpSeen = rlife; g_sampRcpNext = 0.0; g_sampRcpBlipNext = 0.0; }
    if (g_sampRcpOn && (!ron || g_sampRcpLife != rlife))
    {
        if (g_sampRcpBlipOn)
        {
            CRadar::ClearBlip(g_sampRcpBlip);
            g_sampRcpBlipOn = false;
        }
        CTheScripts::RemoveScriptCheckpoint(g_sampRcpH);
        g_sampRcpOn = false;
        snprintf(cb, sizeof(cb), "checkpoint: engine race remove handle=%d opcode=0x06d6", g_sampRcpH);
        SampCrumb(cb);
    }
    if (ron && !g_sampRcpOn && now >= g_sampRcpNext)
    {
        int h = 0;
        // AddScriptCheckpoint writes past its array when every slot is used, so a full array is refused here
        if (CTheScripts::NumberOfScriptCheckpoints < NUM_SCRIPT_CHECKPOINTS)
            h = CTheScripts::AddScriptCheckpoint(rp[0], rp[1], rp[2], rn[0], rn[1], rn[2], rs, type);
        if (h == 0 || h == -1)
        {
            g_sampRcpNext = now + 1.0;
            if (failN++ < 10) SampCrumb("checkpoint: race create_failed opcode=0x06d5 (no free script checkpoint)");
        }
        else
        {
            g_sampRcpOn = true;
            g_sampRcpH = h;
            g_sampRcpLife = rlife;
            snprintf(cb, sizeof(cb), "checkpoint: engine race create handle=%d opcode=0x06d5 type=%d pos=(%.3f,%.3f,%.3f) next=(%.3f,%.3f,%.3f) size=%.3f", h, type,
                     (double)rp[0], (double)rp[1], (double)rp[2], (double)rn[0], (double)rn[1], (double)rn[2], (double)rs);
            SampCrumb(cb);
        }
    }
    if (g_sampRcpOn && !g_sampRcpBlipOn && now >= g_sampRcpBlipNext)
    {
        int h = SampCpMakeBlip(rp);
        if (h == -1)
        {
            g_sampRcpBlipNext = now + 1.0;
            if (failN++ < 10) SampCrumb("checkpoint: race blip create_failed opcode=0x04ce (no free radar trace)");
        }
        else
        {
            g_sampRcpBlipOn = true;
            g_sampRcpBlip = h;
            snprintf(cb, sizeof(cb), "checkpoint: engine race blip create marker=%d opcode=0x04ce", h);
            SampCrumb(cb);
        }
    }
}
static void SampWorld(CPed *me)
{
    if (!samp_ios_spawned()) return;
    SampWorldObjects(me);
    SampWorldPickups();
    SampWorldMapIcons();
    SampWorldCheckpoints();
}
static int SampVehIdOf(CVehicle *v)
{
    for (int i = 0; i < 2000; i++)
        if (g_sampVeh[i] == v) return i;
    return -1;
}
// ONFOOT_ANIM_V1: libsamp runtime_bridge.c:41860-42075 (group 54 player, 0 default, 33 melee; unmapped = 0 = not sent)
static int SampAnimIndex(int grp, int id)
{
    static const short T[][3] = {
        {54,0,1268},{54,1,1233},{54,2,1248},{54,3,1191},{54,5,1271},{54,6,1236},{54,7,1237},
        {0,0,1259},{0,1,1226},{0,2,1248},{0,3,1191},{0,5,1271},{0,6,1236},{0,7,1237},
        {0,19,1207},{0,20,1209},{0,32,1177},{0,33,1179},{0,34,1175},{0,35,1180},{0,36,1152},{0,37,1181},
        {0,38,1182},{0,39,1153},{0,40,1176},{0,41,1148},{0,42,1149},{0,43,1147},{0,44,1150},{0,45,1146},
        {0,46,1145},{0,47,1137},
        {33,214,1138},{33,215,1139},{33,216,1140},{33,217,1142},{33,218,1143},{33,219,1172},{33,220,1173},
        {33,221,1174},{33,222,1141},{33,223,1144}
    };
    for (unsigned i = 0; i < sizeof(T) / sizeof(T[0]); i++)
        if (T[i][0] == grp && T[i][1] == id) return T[i][2];
    return 0;
}
#include "samp_anim_names.inc" // PORT-ONLY ANIMNAMES_V1
static void SampOnfootAnim(CPed *me)
{
    int bestIdx = 0, bestFlags = 0, scanned = 0, found = 0;
    float bestScore = -1.0f;
    RpClump *clump = (RpClump *)me->m_pRwObject;
    CAnimBlendAssociation *a = clump ? RpAnimBlendClumpGetFirstAssociation(clump) : NULL;
    while (a && scanned < 24)
    {
        scanned++;
        unsigned fl = 0; // ONFOOT_ANIM_V2: private fields -> public accessors
        for (int b = 0; b < 16; b++) if (a->IsFlagSet(1u << b)) fl |= (1u << b);
        float blend = a->GetBlendAmount();
        if (blend > 0.001f && !(fl & 0x8000u) && ((fl & 0x1u) || (fl & 0x10u))) // PORT-ONLY ANIMNAMES_V1 (server anims have anim id -1)
        {
            int idx = SampAnimIndexFromHierarchy(a->GetAnimHierarchy()); // PORT-ONLY ANIMNAMES_V1
            if (idx > 0)
            {
                float score = blend + ((fl & 0x10u) ? 0.125f : 0.0f);
                if (!found || score > bestScore) { bestIdx = idx; bestFlags = (int)(short)fl; bestScore = score; found = 1; }
            }
        }
        CAnimBlendAssociation *nx = RpAnimBlendGetNextAssociation(a); // LS:42059 ANIM_V3 next link
        if (nx == a) break; // LS:42060-42061 next_link == link (assoc = link - 4, so same test)
        a = nx; // LS:42063
    }
    samp_ios_set_onfoot_anim(found ? bestIdx : 0, found ? bestFlags : 0);
}

// SURF_V1: libsamp runtime_bridge.c:45592 local_vehicle_surfing_sync_compat
extern "C" void samp_ios_set_surf(int vid, const float *off);
extern "C" void samp_ios_set_onfoot_qmatrix(int v); // LS:45701 ONFOOT_DIAG_V1
static bool g_sampPinned = false; // PORT-ONLY STICKSPD_V2 ENGINE:n/a
static CVehicle *g_sampPinVeh = NULL; // PORT-ONLY STICKGATE_V1
static bool SampSurfAllowed(int id, CVehicle *v, const CVector &pp) // the SampSurf gates (libsamp 45612-45633) // PORT-ONLY STICKGATE_V1
{ // PORT-ONLY STICKGATE_V1
    if (id <= 0) return false; // PORT-ONLY STICKGATE_V1
    bool occ = v->pDriver != NULL; // PORT-ONLY STICKGATE_V1
    for (int i = 0; i < 8 && !occ; i++) occ = v->pPassengers[i] != NULL; // PORT-ONLY STICKGATE_V1
    CVector vp = v->GetPosition(); // PORT-ONLY STICKGATE_V1
    float dx = pp.x - vp.x, dy = pp.y - vp.y, dz = pp.z - vp.z; // PORT-ONLY STICKGATE_V1
    float d2 = dx * dx + dy * dy + dz * dz; // PORT-ONLY STICKGATE_V1
    return occ && __builtin_isfinite(d2) && d2 < 5.0f * 5.0f; // PORT-ONLY STICKGATE_V1
} // PORT-ONLY STICKGATE_V1
static void SampStick(CPed *me, CPad *pad) // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
{ // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    g_sampPinned = false; // PORT-ONLY STICKSPD_V2 ENGINE:n/a
    static int id = -1; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    static float lx, ly, lz; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    static CVector last; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    bool input = pad->NewState.LeftStickX || pad->NewState.LeftStickY || pad->NewState.ButtonSquare; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    CVector p = me->GetPosition(); // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    if (id >= 0 && (!g_sampVeh[id] || me->m_nPedFlags.bInVehicle || g_sampVeh[id]->GetMatrix().GetUp().z < 0.5f || (p - last).Magnitude() > 3.0f)) id = -1; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    CEntity *e = me->m_pGroundPhysical; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    int gid = (e && !me->m_nPedFlags.bInVehicle) ? SampVehIdOf((CVehicle *)e) : -1; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    if (input || id < 0) // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    { // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
        id = gid; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
        if (id < 0 || !g_sampVeh[id]) { id = -1; return; } // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
        if (!SampSurfAllowed(id, g_sampVeh[id], p)) { id = -1; return; } // PORT-ONLY STICKGATE_V1
        CVehicle *v = g_sampVeh[id]; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
        CVector d = p - v->GetPosition(); // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
        lx = DotProduct(d, v->GetMatrix().GetRight()); // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
        ly = DotProduct(d, v->GetMatrix().GetForward()); // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
        lz = DotProduct(d, v->GetMatrix().GetUp()); // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
        last = p; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
        return; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    } // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    CVehicle *v = g_sampVeh[id]; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    if (!SampSurfAllowed(id, v, p)) { char b[64]; snprintf(b, sizeof(b), "stick: release vehicle=%d (no surf)", id); SampCrumb(b); id = -1; return; } // PORT-ONLY STICKGATE_V1
    CVector n = v->GetPosition() + v->GetMatrix().GetRight() * lx + v->GetMatrix().GetForward() * ly + v->GetMatrix().GetUp() * lz; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    if (!me->m_pMat) return; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    me->m_pMat->tx = n.x; me->m_pMat->ty = n.y; me->m_pMat->tz = n.z; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    g_sampPinned = true; // PORT-ONLY STICKSPD_V2 ENGINE:n/a
    g_sampPinVeh = v; // PORT-ONLY STICKGATE_V1
    me->m_vecMoveSpeed = v->m_vecMoveSpeed; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102 PORT-ONLY STICKSPD_V2 (revert of STICKSPD_V1)
    last = n; // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
} // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
extern "C" int samp_ios_take_vehshot(int *shooter, int *vid, int *weapon, float *off); // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
static void SampVehShots(CPed *me) // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
{ // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
    int pid = 0, vid = 0, w = 0; float o[3]; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
    for (int n = 0; n < 32 && samp_ios_take_vehshot(&pid, &vid, &w, o); n++) // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
    { // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        if (vid < 0 || vid >= 2000 || pid < 0 || pid >= 1000 || w < 22 || w > 38) continue; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        CVehicle *v = g_sampVeh[vid]; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        if (!v || v->pDriver != me) continue; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        if (!__builtin_isfinite(o[0]) || !__builtin_isfinite(o[1]) || !__builtin_isfinite(o[2]) || fabsf(o[0]) > 20.0f || fabsf(o[1]) > 20.0f || fabsf(o[2]) > 20.0f) continue; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        CWeaponInfo *wi = CWeaponInfo::GetWeaponInfo((eWeaponType)w, WEAPONSKILL_STD); // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        if (!wi) continue; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        CMatrix &m = v->GetMatrix(); // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        CVector at = v->GetPosition() + m.GetRight() * o[0] + m.GetForward() * o[1] + m.GetUp() * o[2]; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        int piece = -1; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        CVehicleModelInfo *mi = (CVehicleModelInfo *)CModelInfo::GetModelInfo(v->m_nModelIndex); // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        if (v->GetVehicleType() == VEHICLE_TYPE_CAR) // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        { // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
            static const int pc[4] = { COLPOINT_PIECETYPE_FRONTLEFTWHEEL, COLPOINT_PIECETYPE_REARLEFTWHEEL, COLPOINT_PIECETYPE_FRONTRIGHTWHEEL, COLPOINT_PIECETYPE_REARRIGHTWHEEL }; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
            for (int k = 0; k < 4; k++) // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
            { // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
                CVector wp; mi->GetWheelPosn(k, wp, false); // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
                float r = mi->GetWheelScale(k == 0 || k == 2) * 0.6f; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
                float dy = o[1] - wp.y, dz = o[2] - wp.z; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
                if (o[0] * wp.x > 0.0f && dy * dy + dz * dz < r * r) piece = pc[k]; // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
            } // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        } // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        if (piece >= 0) v->BurstTyre((uint8)piece, true); // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        else v->InflictDamage(g_sampPed[pid], (eWeaponType)w, (float)wi->GetWeaponDamage(), at); // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
        char b[96]; snprintf(b, sizeof(b), "vehshot: from=%d v=%d w=%d piece=%d health=%.1f", pid, vid, w, piece, (double)v->m_nHealth); SampCrumb(b); // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
    } // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
} // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
static void SampSurf(CPed *me, const CVector &pp)
{
    static int last = -2;
    float off[3] = { 0.0f, 0.0f, 0.0f };
    int vid = -1;
    CEntity *e = me->m_pGroundPhysical; // LS:45604-45611 SURF_V3 ped+0x568 (526); Ped.h:364 names 0x568 m_pGroundPhysical, m_pEntityStandingOn is 0x584
    if (g_sampPinned) e = g_sampPinVeh; // PORT-ONLY STICKGATE_V1
    int id = e ? SampVehIdOf((CVehicle *)e) : -1;
    if (id > 0 && SampSurfAllowed(id, (CVehicle *)e, pp)) // LS:45612-45633 PORT-ONLY STICKGATE_V1
    {
        CVector vp = ((CVehicle *)e)->GetPosition();
        off[0] = pp.x - vp.x; off[1] = pp.y - vp.y; off[2] = pp.z - vp.z;
        vid = id;
    }
    if (vid != last)
    {
        last = vid;
        char b[48];
        snprintf(b, sizeof(b), "surf: vehicle=%d", vid);
        SampCrumb(b);
    }
    samp_ios_set_surf(vid, off);
}
// TRAILER_V1: libsamp runtime_bridge.c:45328 send_trailer_sync_compat, after the towing car's packet
extern "C" int samp_ios_trailer_of(int vid);
extern "C" void samp_ios_set_trailer(int t);
extern "C" int samp_ios_trailer_due();
extern "C" void samp_ios_send_trailer(int vid, const float *pos, const float *q, const float *spd, const float *turn);
// UNOCC_V1: libsamp runtime_bridge.c:44880 first network-player passenger of a driverless, non-train vehicle
extern "C" void samp_ios_send_unoccupied(int vid, int seat, const float *roll, const float *rot, const float *pos, const float *spd, const float *turn, float health);
static void SampUnoccupied(CPed *me, CVehicle *v, int vid)
{
    if (vid < 0 || v->pDriver != NULL) return;
    // UNOCC_V2: train check is in samp_ios_send_unoccupied (libsamp 45196 reads slot->model)
    int seat = 0;
    for (int i = 0; i < 8; i++)
    {
        CPed *o = v->pPassengers[i];
        if (!o) continue;
        bool net = o == me; // ped_is_network_player_compat: local or remote player ped
        for (int k = 0; k < 1000 && !net; k++) net = g_sampPed[k] == o;
        if (!net) net = o->m_nPedType == 0; // libsamp 44877
        if (!net) continue;
        if (o == me) seat = i + 1;
        break;
    }
    if (!seat) return;
    CMatrix &mx = v->GetMatrix();
    const CVector &r = mx.GetRight();
    const CVector &f = mx.GetForward();
    CVector a = v->GetPosition();
    float roll[3] = { r.x, r.y, r.z };
    float rot[3] = { f.x, f.y, f.z };
    float pos[3] = { a.x, a.y, a.z };
    float spd[3] = { v->m_vecMoveSpeed.x, v->m_vecMoveSpeed.y, v->m_vecMoveSpeed.z };
    float turn[3] = { v->m_vecTurnSpeed.x, v->m_vecTurnSpeed.y, v->m_vecTurnSpeed.z };
    samp_ios_send_unoccupied(vid, seat, roll, rot, pos, spd, turn, v->m_nHealth);
}
static void SampUnoccupiedPush(CPed *me) // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
{ // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    static int pushVid = -1; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    static unsigned until = 0u; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    CVehicle *mine = me->m_pMyVehicle; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    if (!mine || mine->pDriver != me) return; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    unsigned now = CTimer::GetTimeInMilliseconds(); // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    for (int i = 1; i < 2000; i++) { // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
        CVehicle *v = g_sampVeh[i]; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
        if (!v || v == mine || v->GetDamageEntity() != mine || v->GetDamageImpulseMagnitude() <= 0.0f) continue; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
        pushVid = i; until = now + 3000u; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    } // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    if (pushVid < 0 || now >= until) return; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    CVehicle *v = g_sampVeh[pushVid]; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    if (!v || v->pDriver) return; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    for (int k = 0; k < 8; k++) if (v->pPassengers[k]) return; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    CMatrix &mx = v->GetMatrix(); // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    const CVector &r = mx.GetRight(); // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    const CVector &f = mx.GetForward(); // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    CVector a = v->GetPosition(); // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    float roll[3] = { r.x, r.y, r.z }; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    float rot[3] = { f.x, f.y, f.z }; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    float pos[3] = { a.x, a.y, a.z }; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    float spd[3] = { v->m_vecMoveSpeed.x, v->m_vecMoveSpeed.y, v->m_vecMoveSpeed.z }; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    float turn[3] = { v->m_vecTurnSpeed.x, v->m_vecTurnSpeed.y, v->m_vecTurnSpeed.z }; // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    samp_ios_send_unoccupied(pushVid, 0, roll, rot, pos, spd, turn, v->m_nHealth); // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
} // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
extern "C" void samp_ios_exit_sync_pos(int vid, const float *pos, float rotDeg); // PORT-ONLY EXITSYNC_V1
static void SampExitSync(CPed *me) // PORT-ONLY EXITSYNC_V1
{ // PORT-ONLY EXITSYNC_V1
    static int vid = -1; // PORT-ONLY EXITSYNC_V1
    static unsigned restSince = 0u; // PORT-ONLY EXITSYNC_V1
    CVehicle *mine = me->m_nPedFlags.bInVehicle ? me->m_pMyVehicle : NULL; // PORT-ONLY EXITSYNC_V1
    if (mine) // PORT-ONLY EXITSYNC_V1
    { // PORT-ONLY EXITSYNC_V1
        vid = -1; // PORT-ONLY EXITSYNC_V1
        restSince = 0u; // PORT-ONLY EXITSYNC_V1
        if (mine->pDriver != me) return; // PORT-ONLY EXITSYNC_V1
        for (int i = 1; i < 2000; i++) if (g_sampVeh[i] == mine) { vid = i; break; } // PORT-ONLY EXITSYNC_V1
        return; // PORT-ONLY EXITSYNC_V1
    } // PORT-ONLY EXITSYNC_V1
    if (vid < 0) return; // PORT-ONLY EXITSYNC_V1
    CVehicle *v = g_sampVeh[vid]; // PORT-ONLY EXITSYNC_V1
    bool taken = !v || v->pDriver; // PORT-ONLY EXITSYNC_V1
    for (int k = 0; !taken && k < 8; k++) if (v->pPassengers[k]) taken = true; // PORT-ONLY EXITSYNC_V1
    if (taken) { vid = -1; return; } // PORT-ONLY EXITSYNC_V1
    unsigned now = CTimer::GetTimeInMilliseconds(); // PORT-ONLY EXITSYNC_V1
    if (v->m_vecMoveSpeed.x * v->m_vecMoveSpeed.x + v->m_vecMoveSpeed.y * v->m_vecMoveSpeed.y + v->m_vecMoveSpeed.z * v->m_vecMoveSpeed.z > 0.0001f) restSince = 0u; // PORT-ONLY EXITSYNC_V1
    else if (!restSince) restSince = now; // PORT-ONLY EXITSYNC_V1
    else if (now - restSince > 3000u) { vid = -1; return; } // PORT-ONLY EXITSYNC_V1
    CMatrix &mx = v->GetMatrix(); // PORT-ONLY EXITSYNC_V1
    CVector r = mx.GetRight(), f = mx.GetForward(), a = v->GetPosition(); // PORT-ONLY EXITSYNC_V1
    float fl = sqrtf(f.x * f.x + f.y * f.y + f.z * f.z); // PORT-ONLY EXITSYNC_V1
    if (fl < 0.5f) return; // PORT-ONLY EXITSYNC_V1
    f.x /= fl; f.y /= fl; f.z /= fl; // PORT-ONLY EXITSYNC_V1
    float d = r.x * f.x + r.y * f.y + r.z * f.z; // PORT-ONLY EXITSYNC_V1
    r.x -= f.x * d; r.y -= f.y * d; r.z -= f.z * d; // PORT-ONLY EXITSYNC_V1
    float rl = sqrtf(r.x * r.x + r.y * r.y + r.z * r.z); // PORT-ONLY EXITSYNC_V1
    if (rl < 0.5f) return; // PORT-ONLY EXITSYNC_V1
    float roll[3] = { r.x / rl, r.y / rl, r.z / rl }; // PORT-ONLY EXITSYNC_V1
    float rot[3] = { f.x, f.y, f.z }; // PORT-ONLY EXITSYNC_V1
    float pos[3] = { a.x, a.y, a.z }; // PORT-ONLY EXITSYNC_V1
    float spd[3] = { v->m_vecMoveSpeed.x, v->m_vecMoveSpeed.y, v->m_vecMoveSpeed.z }; // PORT-ONLY EXITSYNC_V1
    float turn[3] = { v->m_vecTurnSpeed.x, v->m_vecTurnSpeed.y, v->m_vecTurnSpeed.z }; // PORT-ONLY EXITSYNC_V1
    for (int k = 0; k < 3; k++) turn[k] = turn[k] > 1.0f ? 1.0f : (turn[k] < -1.0f ? -1.0f : turn[k]); // PORT-ONLY EXITSYNC_V1
    samp_ios_exit_sync_pos(vid, pos, atan2f(-f.x, f.y) * 57.29578f); // PORT-ONLY EXITSYNC_V1
    samp_ios_send_unoccupied(vid, 0, roll, rot, pos, spd, turn, v->m_nHealth); // PORT-ONLY EXITSYNC_V1
} // PORT-ONLY EXITSYNC_V1
static int SampLocalPassengerEntry(CPed *me); // LS:3442
static void local_passenger_transition_compat(CPed *ped); // LS:3443
static void SampDriverEnterExit(CPed *me); // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:SampGame.inc:1554
struct SampRemoveEv { int model; float position[3]; float radius; }; // LS:39709 ADAPT:src/Game/Core/Entity.h:183
template <class P> static uint32_t gta_remove_building_pool_compat(P &pool, const SampRemoveEv *event) // LS:39708-39709 ADAPT:src/Game/Templates/Pool.h:207
{ // LS:39709
    uint32_t removed = 0u; // LS:39714
    for (int i = 0; i < pool.GetSize(); ++i) { // LS:39731 ADAPT:src/Game/Templates/Pool.h:207
        CEntity *entity = pool.GetSlot(i); // LS:39732 ADAPT:src/Game/Templates/Pool.h:207
        float dx, dy, dz; // LS:39737
        if (!entity) continue; // LS:39739 ADAPT:src/Game/Templates/Pool.h:207
        if (entity->GetAreaCode() == 1) continue; // LS:39740-39741 ADAPT:src/Game/Core/Entity.h:65 +0x2F; only the own mark 1 is skipped
        if (event->model != -1 && (int)entity->GetModelIndex() != event->model) continue; // LS:39743 ADAPT:src/Game/Core/Entity.h:183
        const CVector pos = entity->GetPosition(); // LS:39744 ADAPT:src/Game/Core/Placeable.h:63
        dx = pos.x - event->position[0]; dy = pos.y - event->position[1]; dz = pos.z - event->position[2]; // LS:39745
        if (sqrtf(dx * dx + dy * dy + dz * dz) > event->radius) continue; // LS:39746
        { // LS:39747
            float lowered = pos.z - 2000.0f; // LS:39749
            entity->SetPosition(pos.x, pos.y, lowered); // LS:39751,39757 ADAPT:src/Game/Core/Placeable.h:157
            entity->SetAreaCode(1); // LS:39750,39752 ADAPT:src/Game/Core/Entity.h:65 +0x2F
            ++removed; // LS:39759
        } // LS:39760
    } // LS:39761
    return removed; // LS:39762
} // LS:39763
static uint32_t gta_remove_building_event_compat(const SampRemoveEv *event) // LS:39765
{ // LS:39765
    uint32_t removed = 0u; // LS:39766
    if (event == NULL || !__builtin_isfinite(event->radius) || event->radius < 0.0f) return 0u; // LS:39767
    removed += gta_remove_building_pool_compat(CPools::GetBuildingPool(), event); // LS:39770 ADAPT:src/Game/Core/Pools.h:166
    removed += gta_remove_building_pool_compat(CPools::GetDummyPool(), event); // LS:39771 ADAPT:src/Game/Core/Pools.h:168
    removed += gta_remove_building_pool_compat(CPools::GetObjectPool(), event); // LS:39772 ADAPT:src/Game/Core/Pools.h:167
    return removed; // LS:39773
} // LS:39774
static void SampOpenArea69() // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
{ // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
    static unsigned last_scan_tick = 0u; // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
    unsigned now = CTimer::GetTimeInMilliseconds(); // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
    CObject::bArea51SamSiteDisabled = true; // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
    if (last_scan_tick != 0u && now - last_scan_tick < 750u) return; // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
    last_scan_tick = now; // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
    static const int doors[] = { MODEL_A51_BLASTDOORR, MODEL_A51_INTDOOR, MODEL_A51_BLASTDOORL, MODEL_A51_LABDOOR, MODEL_A51_JETDOOR, MODEL_A51_VENTCOVERB }; // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
    for (int i = 0; i < 6; i++) { // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
        SampRemoveEv ev = { doors[i], { 200.0f, 1900.0f, 17.0f }, 600.0f }; // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
        gta_remove_building_event_compat(&ev); // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
    } // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
} // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
static bool SampGunModel(int m) { return m == MODEL_HUNTER || m == MODEL_SEASPAR || m == MODEL_RCBARON || m == MODEL_RUSTLER; } // PORT-ONLY VEHGUNR1_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6336
static bool SampRocketModel(int m) { return m == MODEL_HUNTER || m == MODEL_HYDRA; } // PORT-ONLY VEHROCKET_V1
static void SampLocalSend(CPed *me, CPad *pad, const CVector &pp)
{
    static int lastVid = -1, lastPass = 0, enterVid = -1;
    if (g_spec)
    {
        // libsamp: while spectating, client_spectator_sync_compat is sent instead of the on-foot, vehicle, aim and bullet syncs
        CVector sc = TheCamera.GetPosition();
        samp_ios_send_spectator(sc.x, sc.y, sc.z, pad->NewState.LeftStickX, pad->NewState.LeftStickY, pad->GetWeapon((CPlayerPed *)me) > 0 ? 1 : 0); // LS:40301-40303
        return;
    }
    CVehicle *cv = me->m_nPedFlags.bInVehicle ? me->m_pMyVehicle : NULL;
    int pv = -1, ps = 0;
    if (samp_ios_put_peek(&pv, &ps))
    {
        if (cv) samp_ios_put_done();
        else if (pv >= 0 && pv < 2000 && g_sampVeh[pv])
        {
            SampWarpPedIn(me, g_sampVeh[pv], ps);
            samp_ios_put_done();
            SampCrumb("local player put in vehicle");
        }
    }
    cv = me->m_nPedFlags.bInVehicle ? me->m_pMyVehicle : NULL;
    int pe = SampLocalPassengerEntry(me); // LS:46672 PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538
    if (pe >= 0) enterVid = pe; // PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538-1548 (revert of PASSENGER_V2)
    local_passenger_transition_compat(me); // LS:46673
    SampDriverEnterExit(me); // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:SampGame.inc:1579
    int vid = cv ? SampVehIdOf(cv) : -1;
    if (!cv)
    {
        CTask *pe = me->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER); // PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538-1548 (revert of PASSENGER_V2)
        if (pe) // PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538-1548 (revert of PASSENGER_V2)
        { // PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538-1548 (revert of PASSENGER_V2)
            CVehicle *tv = ((CTaskComplexEnterCar *)pe)->GetTargetVehicle(); // PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538-1548 (revert of PASSENGER_V2)
            int ev = tv ? SampVehIdOf(tv) : -1; // PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538-1548 (revert of PASSENGER_V2)
            if (ev >= 0 && ev != enterVid) { enterVid = ev; samp_ios_send_enter(ev, 1); } // PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538-1548 (revert of PASSENGER_V2)
        } // PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538-1548 (revert of PASSENGER_V2)
        else enterVid = -1; // PORT-ONLY PASSENGER_V4 ENGINE:git a47ebf261^:SampGame.inc:1538-1548 (revert of PASSENGER_V2)
        if (lastVid >= 0)
        {
            g_sampSrvEject = 0;
            lastVid = -1;
        }
    }
    if (vid < 0)
    {
        samp_ios_set_onfoot_duck(me->m_nPedFlags.bIsDucking ? 1 : 0); // PORT-ONLY ONFOOT_DUCK_V1 ENGINE:src/Game/Peds/Ped.h:bIsDucking OMP:omp_player.inc:217
        samp_ios_set_onfoot_action(me->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_SIMPLE_HANDS_UP) ? 10 : (me->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_USE_MOBILE_PHONE) ? 11 : 0)); // PORT-ONLY ONFOOT_SPECIAL_V1 ENGINE:src/Game/Task/TaskAnims.h:445,src/Game/Task/TaskBasic.h:1293
        samp_ios_set_onfoot_motion(g_sampPinned ? 0.0f : me->m_vecMoveSpeed.x, g_sampPinned ? 0.0f : me->m_vecMoveSpeed.y, g_sampPinned ? 0.0f : me->m_vecMoveSpeed.z, (!me->m_nPedFlags.bInVehicle && me->GetPedIntelligence()->GetTaskJetPack()) ? 1 : 0); // LS:18325 JETPACK_V1 (flag 0x100 at ped+1132 = bInVehicle, Ped.h:317,160) PORT-ONLY STICKSPD_V2 ENGINE:n/a (sent speed 0 while pinned)
        SampOnfootAnim(me); // ONFOOT_ANIM_V1
        { // SYNCTRACE_V1: what the server is sent for 3 s after a setpos (diagnostic only; no behaviour change)
            static double trAt = 0.0;
            double tn = SampClock();
            if (tn < g_sampTeleHoldUntil + 1.5 && tn - trAt >= 0.1)
            {
                trAt = tn;
                char tb[200];
                snprintf(tb, sizeof(tb), "onfoot_trace: pos=(%.2f,%.2f,%.2f) spd=(%.3f,%.3f,%.3f) stand=%d air=%d frozen=%d area=%d lr=%d ud=%d",
                         pp.x, pp.y, pp.z, me->m_vecMoveSpeed.x, me->m_vecMoveSpeed.y, me->m_vecMoveSpeed.z,
                         (int)me->m_nPedFlags.bIsStanding, (int)me->m_nPedFlags.bIsInTheAir, (int)me->m_nPhysicalFlags.bCoorsFrozenByScript,
                         (int)CGame::currArea, (int)pad->NewState.LeftStickX, (int)pad->NewState.LeftStickY);
                SampCrumb(tb);
            }
        }
        float qh = me->m_fDesiredHeading; // ONFOOT_QUAT_V1: libsamp runtime_bridge.c:40054; LS:45688-45689 angle_rad read from ped+1372 (Ped.h:356) ONFOOT_V1
        int qm = 0; // LS:45658 quaternion_from_matrix
        {
            const CVector &qr = me->GetMatrix().GetRight();
            float ql = qr.x * qr.x + qr.y * qr.y;
            if (__builtin_isfinite(qr.x) && __builtin_isfinite(qr.y) && ql > 0.000001f) { qh = atan2f(qr.y, qr.x); qm = 1; } // LS:40072-40074 read_from_matrix = 1
            if (!__builtin_isfinite(qh)) qh = 0.0f;
        }
        samp_ios_set_onfoot_qmatrix(qm); // LS:45701
        SampSurf(me, pp);
        samp_ios_send_onfoot(pp.x, pp.y, pp.z, qh, pad->NewState.LeftStickX, pad->NewState.LeftStickY);
        return;
    }
    lastVid = vid;
    int keys = 0;
    if (pad->GetAccelerate() > 0) keys |= 8;
    if (pad->GetBrake() > 0) keys |= 32;
    if (pad->GetHandBrake() > 0) keys |= 128;
    if (pad->GetWeapon((CPlayerPed *)me)) keys |= 1; // LS:40319 ADAPT:TaskAttack.cpp CTaskSimpleGangDriveBy::ProcessPed pPad->GetWeapon FIREKEY_V1
    if (cv->pDriver == me && pad->GetCarGunFired() && CWeaponInfo::GetWeaponInfo(me->GetWeapon()->m_eWeaponType, WEAPONSKILL_STD)->m_nWeaponSlot == WEAPONSLOT_TYPE_SMG) keys |= 1; // PORT-ONLY FAIR_V1 ENGINE:src/Game/Weapons/Weapon.cpp DoDriveByShootings fires on GetCarGunFired
    if (cv->pDriver == me && SampGunModel(cv->GetModelIndex()) && (pad->GetCarGunFired() == 2 || (!pad->DisablePlayerControls && pad->NewState.RightShoulder1))) keys |= 4; // PORT-ONLY VEHGUNR1_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6336
    if (cv->pDriver == me && SampRocketModel(cv->GetModelIndex())) keys = (keys & ~1) | (pad->GetCarGunFired() == (cv->GetModelIndex() == MODEL_HYDRA ? 2 : 1) ? 1 : 0); // PORT-ONLY VEHROCKET_V1
    if (pad->GetHorn()) keys |= 2; // LS:40333 ADAPT:src/Game/Core/Pad.h:396 KEYS_V1 ENGINE:src/Game/Core/Pad.h:396
    if (pad->GetExitVehicle()) keys |= 16; // PORT-ONLY KEYS_V1 ENGINE:src/Game/Core/Pad.h:404 OMP:omp_player.inc:361-372
    if (pad->GetLookRight()) keys |= 64; // PORT-ONLY KEYS_V1 ENGINE:src/Game/Core/Pad.h:392 OMP:omp_player.inc:361-372
    if (pad->GetLookLeft()) keys |= 256; // PORT-ONLY KEYS_V1 ENGINE:src/Game/Core/Pad.h:391 OMP:omp_player.inc:361-372
    if (pad->NewState.ShockButtonR) keys |= 512; // PORT-ONLY KEY2 ENGINE:src/Game/Core/Pad.h:428 OMP:omp_player.inc:371
    if (cv->pDriver == me)
    {
        lastPass = 0;
        float q[4];
        if (!gta_entity_read_full_quaternion_compat(cv, q)) SampVehGetQuat(cv, q); // PORT-ONLY INCARQUAT_V1 ENGINE:port/ios/samp/SampGame.inc:516
        { const CVector &qr = cv->GetMatrix().GetRight(); samp_ios_set_incar_right(qr.x, qr.y); } // LS:40070-40071 INCAR_QUAT_V1 matrix right x,y
        CVector vp = cv->GetPosition();
        float vpos[3] = { vp.x, vp.y, vp.z };
        float vspd[3] = { cv->m_vecMoveSpeed.x, cv->m_vecMoveSpeed.y, cv->m_vecMoveSpeed.z };
        { int tt = samp_ios_trailer_of(vid); samp_ios_set_trailer((tt > 0 && g_sampVeh[tt]) ? tt : 0); }
        int ud = pad->GetSteeringUpDown(); // PORT-ONLY INCARUD_V1 ENGINE:src/Game/Core/Pad.cpp:523
        { static int lastUd = 0; int d = ud < 0 ? -1 : (ud > 0 ? 1 : 0); if (d != lastUd) { lastUd = d; char ub[48]; snprintf(ub, sizeof(ub), "incar_ud: %d", ud); SampCrumb(ub); } } // PORT-ONLY INCARUD_V1
        samp_ios_send_incar(vid, q, vpos, vspd, cv->m_nHealth, keys, pad->NewState.LeftStickX, ud); // PORT-ONLY INCARUD_V1
        int td = samp_ios_trailer_due();
        if (td > 0 && td < 2000 && g_sampVeh[td])
        {
            CVehicle *tr = g_sampVeh[td];
            float tq[4] = {0.0f, 0.0f, 0.0f, 0.0f}; // LS:45345 memset(&sync, 0, sizeof(sync)) zeroes sync.quaternion before the read
            gta_entity_read_full_quaternion_compat(tr, tq); // LS:45360 ADAPT:Quaternion.cpp:93-136 (result full_quaternion feeds only the 45401 log, MISSING; 45347 fallback_angle_rad MISSING)
            CVector a = tr->GetPosition();
            float tp[3] = { a.x, a.y, a.z };
            float ts[3] = { tr->m_vecMoveSpeed.x, tr->m_vecMoveSpeed.y, tr->m_vecMoveSpeed.z };
            float tu[3] = { tr->m_vecTurnSpeed.x, tr->m_vecTurnSpeed.y, tr->m_vecTurnSpeed.z };
            samp_ios_send_trailer(td, tp, tq, ts, tu);
        }
    }
    else
    {
        int seat = 0;
        for (int k = 0; k < MAX_PASSENGERS; k++)
            if (cv->pPassengers[k] == me) { seat = k + 1; break; }
        if (seat > 0)
        {
            lastPass = 1;
            float ppos[3] = { pp.x, pp.y, pp.z };
            CTask *dbCur = me->GetPedIntelligence()->GetTaskPrimary(); // PORT-ONLY DRIVEBY_V1 ENGINE:script10.cpp:896
            bool dbOn = dbCur && dbCur->GetTaskType() == CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY; // PORT-ONLY DRIVEBY_V1 ENGINE:script10.cpp:897
            CWeapon &rf = me->m_WeaponSlots[WEAPONSLOT_TYPE_RIFLE]; // PORT-ONLY DRIVEBY_V3
            CWeapon &smg = me->m_WeaponSlots[WEAPONSLOT_TYPE_SMG]; // PORT-ONLY DRIVEBY_V3
            bool rifle = (rf.m_eWeaponType == WEAPONTYPE_AK47 || rf.m_eWeaponType == WEAPONTYPE_M4) && rf.m_nAmmoTotal > 0; // PORT-ONLY DRIVEBY_V3
            bool smgOk = smg.m_eWeaponType != WEAPONTYPE_UNARMED && smg.m_nAmmoTotal > 0; // PORT-ONLY DRIVEBY_V3
            if (dbOn && rifle && smgOk && (pad->CycleWeaponLeftJustDown() || pad->CycleWeaponRightJustDown())) // PORT-ONLY DRIVEBY_V3
                me->SetCurrentWeapon(me->GetWeapon()->m_eWeaponType == smg.m_eWeaponType ? rf.m_eWeaponType : smg.m_eWeaponType); // PORT-ONLY DRIVEBY_V3
            if (pad->GroupControlBackJustDown()) { // PORT-ONLY DRIVEBY_V1 H toggle (user approved)
                if (dbOn) dbCur->MakeAbortable(me, CTask::ABORT_PRIORITY_URGENT, NULL); // PORT-ONLY DRIVEBY_V1 off path (user approved) ENGINE:TaskAttack.cpp:5715
                else if ((rifle || smgOk) && cv->CanPedLeanOut(me)) { // PORT-ONLY DRIVEBY_V3
                    me->SetCurrentWeapon(rifle ? rf.m_eWeaponType : smg.m_eWeaponType); // PORT-ONLY DRIVEBY_V3
                    bool bRhsSeat = true; // PORT-ONLY DRIVEBY_V1 ENGINE:TaskCar.cpp:3200
                    if (cv->pPassengers[1] == me) // PORT-ONLY DRIVEBY_V1 ENGINE:TaskCar.cpp:3201
                        bRhsSeat = false; // PORT-ONLY DRIVEBY_V1 ENGINE:TaskCar.cpp:3202
                    CTask *pTask = new CTaskSimpleGangDriveBy(NULL, NULL, CAR_DRIVE_GANG_DRIVEBY_ABORT_RANGE, // PORT-ONLY DRIVEBY_V1 ENGINE:TaskCar.cpp:3203
                                                              CAR_DRIVE_GANG_DRIVEBY_FREQUENCY, DRIVEBY_AI_ALL_DIRN, bRhsSeat); // PORT-ONLY DRIVEBY_V1 ENGINE:TaskCar.cpp:3204
                    CEventScriptCommand eventScriptCommand(TASK_PRIORITY_PRIMARY, pTask, false); // PORT-ONLY DRIVEBY_V1 ENGINE:TaskCar.cpp:3205
                    me->GetPedIntelligence()->AddEvent(eventScriptCommand, false); // PORT-ONLY DRIVEBY_V1 ENGINE:TaskCar.cpp:3206
                } // PORT-ONLY DRIVEBY_V1 end of gate
            } // PORT-ONLY DRIVEBY_V1 end of H toggle
            samp_ios_send_passenger(vid, seat, ppos, keys, pad->NewState.LeftStickX, 0, dbOn ? 1 : 0); // PORT-ONLY DRIVEBY_V1 bit 6 from the running task
            SampUnoccupied(me, cv, vid);
        }
    }
}
static bool SampFirearm(int w) { return (w >= 22 && w <= 38) || w == 41 || w == 42; }
// libsamp local_damage_find_remote_target_with_limits_compat: nearest remote player in range, within z tolerance, in front of the shooter
static bool SampFindTarget(CPed *me, float range, float zTol, float dotMin, int *outId, CVector *outPos)
{
    CVector mp = me->GetPosition();
    CVector fw = me->GetForward();
    int localId = samp_ios_local_id();
    float best = range * range;
    bool found = false;
    for (int i = 0; i < 1000; i++)
    {
        CPed *rp = g_sampPed[i];
        if (!rp || rp == me || i == localId || rp->m_nHealth <= 0.0f || samp_ios_remote_health(i) <= 0) continue;
        CVector tp = rp->GetPosition();
        float dx = tp.x - mp.x, dy = tp.y - mp.y, dz = tp.z - mp.z;
        if (fabsf(dz) > zTol) continue;
        float d2 = dx * dx + dy * dy;
        if (d2 > best) continue;
        if (d2 > 1.15f * 1.15f)
        {
            float inv = 1.0f / sqrtf(d2);
            if (dx * inv * fw.x + dy * inv * fw.y < dotMin) continue;
        }
        best = d2;
        *outId = i;
        *outPos = tp;
        found = true;
    }
    return found;
}
// animation group and block of a weapon: BlendAnimation reads the group's association, which is missing when its block is not loaded
static void SampWeaponAnimCheck(CPed *me, int wt, const char *why)
{
    if (wt <= 0 || wt >= WEAPONTYPE_LAST_WEAPONTYPE) return;
    CWeaponInfo *wi = CWeaponInfo::GetWeaponInfo((eWeaponType)wt, me->GetWeaponSkill());
    if (!wi) return;
    AssocGroupId g = wi->GetAnimGroup();
    auto *ag = CAnimManager::GetAnimBlendAssoc(g);
    CAnimBlock *b = ag ? ag->GetAnimBlock() : NULL;
    const char *bn = CAnimManager::GetAnimBlockName(g);
    char cb[176];
    snprintf(cb, sizeof(cb), "weapon anim check %s w=%d group=%d block=%s loaded=%d", why, wt, (int)g, bn ? bn : "none", b ? (b->m_loaded ? 1 : 0) : -1);
    SampCrumb(cb);
}
// true when the weapon's animation block is loaded; else requests it the way the engine's own code does (PlayerPed.cpp:1333)
static bool SampWeaponAnimReady(CPed *me, int wt)
{
    if (wt <= 0 || wt >= WEAPONTYPE_LAST_WEAPONTYPE) return true;
    CWeaponInfo *wi = CWeaponInfo::GetWeaponInfo((eWeaponType)wt, me->GetWeaponSkill());
    if (!wi) return true;
    AssocGroupId g = wi->GetAnimGroup();
    auto *ag = CAnimManager::GetAnimBlendAssoc(g);
    CAnimBlock *b = ag ? ag->GetAnimBlock() : NULL;
    if (!b)
    {
        const char *bn = CAnimManager::GetAnimBlockName(g);
        if (!bn) return true;
        b = CAnimManager::GetAnimationBlock(bn);
    }
    if (!b || b->m_loaded) return true;
    static int lastReq = -1;
    int blockIndex = (int)(b - CAnimManager::ms_aAnimBlocks);
    CStreaming::RequestAnimations(blockIndex, STRFLAG_FORCE_LOAD);
    if (lastReq != wt)
    {
        lastReq = wt;
        char cb[96];
        snprintf(cb, sizeof(cb), "weapon anim block requested w=%d block=%s index=%d", wt, b->m_name, blockIndex);
        SampCrumb(cb);
    }
    return false;
}
// keeps the chosen weapon on fists while its block loads, then applies it; checked every frame so a block that streams out is caught too
static void SampWeaponGuard(CPed *me)
{
    auto *pd = me->GetPlayerData();
    if (!pd) return;
    static int held = -1;
    char cb[96];
    if (held >= 0)
    {
        if ((int)pd->m_nChosenWeapon != 0) held = -1;
        else
        {
            int hw = (int)me->m_WeaponSlots[held].m_eWeaponType;
            if (hw <= 0) { held = -1; return; }
            if (!SampWeaponAnimReady(me, hw)) return;
            pd->m_nChosenWeapon = held;
            snprintf(cb, sizeof(cb), "weapon anim block loaded, slot=%d w=%d applied", held, hw);
            SampCrumb(cb);
            held = -1;
            return;
        }
    }
    int cur = (int)pd->m_nChosenWeapon;
    if (cur <= 0 || cur >= NUM_WEAPON_SLOTS) return;
    int wt = (int)me->m_WeaponSlots[cur].m_eWeaponType;
    if (wt <= 0 || SampWeaponAnimReady(me, wt)) return;
    held = cur;
    pd->m_nChosenWeapon = WEAPONSLOT_TYPE_UNARMED;
    snprintf(cb, sizeof(cb), "weapon held on fists, block not loaded slot=%d w=%d", cur, wt);
    SampCrumb(cb);
}
// libsamp runtime_bridge.c local_weapon_model_id_compat (line 42893), copied entry for entry
static int SampWeaponModelId(int weapon)
{
    switch (weapon)
    {
        case 1u: return 331;
        case 2u: return 333;
        case 3u: return 334;
        case 4u: return 335;
        case 5u: return 336;
        case 6u: return 337;
        case 7u: return 338;
        case 8u: return 339;
        case 9u: return 341;
        case 10u: return 321;
        case 11u: return 322;
        case 12u: return 323;
        case 13u: return 324;
        case 14u: return 325;
        case 15u: return 326;
        case 16u: return 342;
        case 17u: return 343;
        case 18u: return 344;
        case 22u: return 346;
        case 23u: return 347;
        case 24u: return 348;
        case 25u: return 349;
        case 26u: return 350;
        case 27u: return 351;
        case 28u: return 352;
        case 29u: return 353;
        case 30u: return 355;
        case 31u: return 356;
        case 32u: return 372;
        case 33u: return 357;
        case 34u: return 358;
        case 35u: return 359;
        case 36u: return 360;
        case 37u: return 361;
        case 38u: return 362;
        case 39u: return 363;
        case 40u: return 364;
        case 41u: return 365;
        case 42u: return 366;
        case 43u: return 367;
        case 44u: return 368;
        case 45u: return 369;
        case 46u: return 371;
        default: return -1;
    }
}
// libsamp gta_local_request_weapon_model_compat: model info must exist; if not loaded, REQUEST_MODEL (0x0247), LOAD_ALL_MODELS_NOW (0x038B),
// then up to 10 tries of Sleep(1) + 0x038B while 0x0248 HAS_MODEL_LOADED is false. The engine's own script commands do these calls
// (script3.cpp REQUEST_MODEL: MISSION_REQUIRED | FORCE_LOAD; script4.cpp LOAD_ALL_MODELS_NOW: Suspend, LoadAllRequestedModels(false), Resume)
static bool SampWeaponModelReady(int weapon, int *outModel)
{
    int model = SampWeaponModelId(weapon);
    if (outModel) *outModel = model;
    if (model < 0 || !CModelInfo::GetModelInfo(model)) return false;
    if (!CStreaming::HasModelLoaded(model))
    {
        CStreaming::RequestModel(model, STRFLAG_MISSION_REQUIRED | STRFLAG_FORCE_LOAD);
        CTimer::Suspend();
        CStreaming::LoadAllRequestedModels(false);
        CTimer::Resume();
        for (int tries = 0; tries < 10 && !CStreaming::HasModelLoaded(model); ++tries)
        {
            usleep(1000);
            CTimer::Suspend();
            CStreaming::LoadAllRequestedModels(false);
            CTimer::Resume();
        }
    }
    return CStreaming::HasModelLoaded(model);
}
static void SampWeaponApply(CPed *me)
{
    int k, a, b;
    while (samp_ios_weapon_take(&k, &a, &b))
    {
        char cb[96];
        if (k == 1)
        {
            if (a <= 0 || a >= WEAPONTYPE_LAST_WEAPONTYPE) continue;
            int slot = me->GetWeaponSlot((eWeaponType)a);
            if (slot < 0) continue;
            UInt32 ammo = (b <= 0 || b > 1000000) ? 9999u : (UInt32)b;
            int wmodel = -1;
            bool wready = SampWeaponModelReady(a, &wmodel);
            slot = me->GiveWeapon((eWeaponType)a, ammo, true);
            if (me->GetPlayerData()) me->GetPlayerData()->m_nChosenWeapon = slot;
            snprintf(cb, sizeof(cb), "weapon given w=%d ammo=%d slot=%d model=%d model_ok=%d", a, (int)ammo, slot, wmodel, wready ? 1 : 0);
            SampCrumb(cb);
            SampWeaponAnimCheck(me, a, "given");
        }
        else if (k == 2)
        {
            if (a <= 0)
            {
                if (me->GetPlayerData()) me->GetPlayerData()->m_nChosenWeapon = WEAPONSLOT_TYPE_UNARMED;
            }
            else if (a < WEAPONTYPE_LAST_WEAPONTYPE)
            {
                int slot = me->GetWeaponSlot((eWeaponType)a);
                if (slot >= 0 && me->m_WeaponSlots[slot].m_eWeaponType == (eWeaponType)a && me->GetPlayerData())
                    me->GetPlayerData()->m_nChosenWeapon = slot;
            }
            snprintf(cb, sizeof(cb), "weapon armed w=%d", a);
            SampCrumb(cb);
            SampWeaponAnimCheck(me, a, "armed");
        }
        else if (k == 3)
        {
            me->ClearWeapons();
            SampCrumb("weapons reset");
        }
        else if (k == 4)
        {
            me->m_nHealth = (float)a;
            snprintf(cb, sizeof(cb), "health set %d", a);
            SampCrumb(cb);
        }
        else if (k == 5)
        {
            me->m_nArmour = (float)a;
            snprintf(cb, sizeof(cb), "armour set %d", a);
            SampCrumb(cb);
        }
        else if (k == 6)
        {
            // libsamp gta_local_set_weapon_ammo_compat: only a slot that already holds that weapon is changed. The target's CPed::SetAmmo does the write (total ammo,
            // clip clamp and out-of-ammo state). Weapon 0 (fists) is skipped.
            int slot = (a > 0 && a < WEAPONTYPE_LAST_WEAPONTYPE) ? me->GetWeaponSlot((eWeaponType)a) : -1;
            if (slot >= 0 && me->m_WeaponSlots[slot].m_eWeaponType == (eWeaponType)a)
            {
                me->SetAmmo((eWeaponType)a, (UInt32)b);
                snprintf(cb, sizeof(cb), "ammo_apply: w=%d requested=%d slot=%d total=%d", a, b, slot, (int)me->m_WeaponSlots[slot].m_nAmmoTotal);
            }
            else
                snprintf(cb, sizeof(cb), "ammo_apply: ignored w=%d ammo=%d (weapon not held)", a, b);
            SampCrumb(cb);
        }
        else if (k == 7)
        {
            // libsamp opcode 0x0109 = COMMAND_ADD_SCORE (script.cpp): Score += amount on the local player
            CPlayerInfo &pi = CWorld::Players[CWorld::PlayerInFocus];
            pi.Score += a;
            snprintf(cb, sizeof(cb), "money_apply: give %d score=%d display=%d", a, (int)pi.Score, (int)pi.DisplayScore);
            SampCrumb(cb);
        }
        else if (k == 8)
        {
            // libsamp adds minus the current money
            CPlayerInfo &pi = CWorld::Players[CWorld::PlayerInFocus];
            int before = (int)pi.Score;
            pi.Score += -pi.Score;
            snprintf(cb, sizeof(cb), "money_apply: reset previous=%d score=%d", before, (int)pi.Score);
            SampCrumb(cb);
        }
    }
}
// next / previous weapon: the next slot that holds a weapon (slot 0, the fists, always counts)
static void SampWeaponCycle(CPed *me, int dir)
{
    auto *pd = me->GetPlayerData();
    if (!pd) return;
    int cur = (int)pd->m_nChosenWeapon;
    for (int n = 1; n <= NUM_WEAPON_SLOTS; n++)
    {
        int s = ((cur + dir * n) % NUM_WEAPON_SLOTS + NUM_WEAPON_SLOTS) % NUM_WEAPON_SLOTS;
        if (s == 0 || me->m_WeaponSlots[s].m_eWeaponType != WEAPONTYPE_UNARMED)
        {
            pd->m_nChosenWeapon = s;
            char cb[64];
            snprintf(cb, sizeof(cb), "weapon switch slot=%d w=%d", s, (int)me->m_WeaponSlots[s].m_eWeaponType);
            SampCrumb(cb);
            SampWeaponAnimCheck(me, (int)me->m_WeaponSlots[s].m_eWeaponType, "switch");
            return;
        }
    }
}
static bool SampFin(float f) { return f == f && f > -3.0e38f && f < 3.0e38f; }
// libsamp send_aim_sync_compat + gta_camera_read_aim_compat + gta_camera_zoom_weapon_state_compat.
// libsamp's x86 addresses are CCamera::Cams[0] fields (0xB6F1A8 Mode, 0xB6F250 FOV, 0xB6F32C Front then Source; checked against Camera.h offsets)
static int gta_ped_read_aim_z_compat(CPed *ped, float *out_aim_z) { // LS:43209
    CPlayerPedData *player_info = NULL; // LS:43210 ADAPT:Ped.h:320
    float aim_z = 0.0f; // LS:43211

    if (out_aim_z == NULL || ped == NULL) { // LS:43213
        return 0; // LS:43214
    } // LS:43215

    aim_z = ped->m_ik.SampTorsoPitch(); // LS:43223 ADAPT:Ped.h:337 PedIK.h:47
    if (__builtin_isfinite(aim_z) && aim_z > -10.0f && aim_z < 10.0f) { // LS:43224
        *out_aim_z = aim_z; // LS:43225
        return 1; // LS:43226
    } // LS:43227
    player_info = ped->GetPlayerData(); // LS:43230 ADAPT:Ped.h:320
    if (player_info != NULL) { // LS:43231
        aim_z = player_info->m_fLookPitch; // LS:43233 ADAPT:player.h:63
        if (__builtin_isfinite(aim_z) && aim_z > -10.0f && aim_z < 10.0f) { // LS:43234
            *out_aim_z = aim_z; // LS:43235
            return 1; // LS:43236
        } // LS:43237
    } // LS:43238
    return 0; // LS:43240
} // LS:43241
static int gta_weapon_uses_clip_state_compat(unsigned char weapon) { // LS:43288
    return (weapon >= 22u && weapon <= 38u) || weapon == 41u || weapon == 42u || weapon == 43u; // LS:43289
} // LS:43290
static unsigned char gta_camera_zoom_weapon_state_compat(CPed *ped, unsigned char weapon) { // LS:43292
    float zoom = 0.0f; // LS:43293
    unsigned int zoom_byte = 0u; // LS:43294
    unsigned int weapon_state = gta_weapon_uses_clip_state_compat(weapon) ? 2u : 0u; // LS:43295
    unsigned char slot = 0u; // LS:43296

    if (ped != NULL) { // LS:43302 ADAPT:Ped.h:373
        slot = (unsigned char)ped->m_nCurrentWeapon; // LS:43304 ADAPT:Ped.h:373
        if (slot < 13u) { // LS:43305
            CWeapon *slot_addr = &ped->m_WeaponSlots[slot]; // LS:43306 ADAPT:Ped.h:369
            unsigned int slot_weapon = 0u; // LS:43307
            unsigned int slot_state = 0u; // LS:43308
            unsigned int ammo_in_clip = 0u; // LS:43309
            slot_weapon = (unsigned int)slot_addr->m_eWeaponType; // LS:43311 ADAPT:Weapon.h:70
            slot_state = (unsigned int)slot_addr->m_eState; // LS:43312 ADAPT:Weapon.h:71
            ammo_in_clip = (unsigned int)slot_addr->m_nAmmoInClip; // LS:43313 ADAPT:Weapon.h:72
            if (slot_weapon == (unsigned int)weapon || weapon == 0u) { // LS:43315
                if (slot_state == 2u) { // LS:43316
                    weapon_state = 3u; // LS:43317
                } else if (ammo_in_clip > 1u && ammo_in_clip < 1000000u) { // LS:43318
                    weapon_state = 2u; // LS:43319
                } else if (ammo_in_clip == 1u) { // LS:43320
                    weapon_state = 1u; // LS:43321
                } else { // LS:43322
                    weapon_state = 0u; // LS:43323
                } // LS:43324
            } // LS:43325
        } // LS:43327
    } // LS:43328
    zoom = TheCamera.Cams[0].FOV; // LS:43330 ADAPT:Camera.h:640,260
    zoom = (zoom - 35.0f) / 35.0f; // LS:43331
    if (__builtin_isfinite(zoom) && zoom > 0.0f) { // LS:43332
        if (zoom > 1.0f) { // LS:43333
            zoom = 1.0f; // LS:43334
        } // LS:43335
        zoom_byte = (unsigned int)(zoom * 63.0f + 0.5f); // LS:43336
    } // LS:43337
    return (unsigned char)((zoom_byte & 0x3Fu) | ((weapon_state & 0x03u) << 6)); // LS:43339
} // LS:43340
#define SAMP_DEG_TO_RAD 0.01745329251994329577f // LS:614
static int valid_world_position_compat(float x, float y, float z) { // LS:40213
    return __builtin_isfinite(x) && __builtin_isfinite(y) && __builtin_isfinite(z) && x > -20000.0f && x < 20000.0f && y > -20000.0f && // LS:40214
           y < 20000.0f && z > -1000.0f && z < 200000.0f; // LS:40215
} // LS:40216
static int gta_entity_read_forward_compat(CPed *entity, float out_forward[3]) { // LS:43187
    if (out_forward == NULL || entity == NULL) { // LS:43190 ADAPT:Placeable.h:87
        return 0; // LS:43192
    } // LS:43193
    CVector matrix_up = entity->GetUp(); // LS:43200 ADAPT:matrix.h:47 (offset 32)
    out_forward[0] = matrix_up.x; out_forward[1] = matrix_up.y; out_forward[2] = matrix_up.z; // LS:43200 ADAPT:Placeable.h:87
    if (!__builtin_isfinite(out_forward[0]) || !__builtin_isfinite(out_forward[1]) || !__builtin_isfinite(out_forward[2]) || // LS:43201
        (out_forward[0] * out_forward[0] + out_forward[1] * out_forward[1] + out_forward[2] * out_forward[2]) < // LS:43202
            0.000001f) { // LS:43203
        return 0; // LS:43204
    } // LS:43205
    return 1; // LS:43206
} // LS:43207
static int gta_camera_read_aim_compat(CPed *ped, float out_front[3], float out_position[3], float *out_aim_z) { // LS:43342
    float aim_raw[12]; // LS:43343
    int from_internal = 0; // LS:43344

    if (out_front == NULL || out_position == NULL || out_aim_z == NULL) { // LS:43346
        return 0; // LS:43347
    } // LS:43348
    memset(aim_raw, 0, sizeof(aim_raw)); // LS:43349

    { // LS:43356
        const CCam &internal_aim = TheCamera.Cams[0]; // LS:43357 ADAPT:Camera.h:640
        aim_raw[0] = internal_aim.Front.x; aim_raw[1] = internal_aim.Front.y; aim_raw[2] = internal_aim.Front.z; // LS:43357 ADAPT:Camera.h:301
        aim_raw[3] = internal_aim.Source.x; aim_raw[4] = internal_aim.Source.y; aim_raw[5] = internal_aim.Source.z; // LS:43357 ADAPT:Camera.h:302
        if (__builtin_isfinite(aim_raw[0]) && __builtin_isfinite(aim_raw[1]) && __builtin_isfinite(aim_raw[2]) && // LS:43358
            __builtin_isfinite(aim_raw[3]) && __builtin_isfinite(aim_raw[4]) && __builtin_isfinite(aim_raw[5]) && // LS:43359
            valid_world_position_compat(aim_raw[3], aim_raw[4], aim_raw[5]) && // LS:43360
            (aim_raw[0] * aim_raw[0] + aim_raw[1] * aim_raw[1] + aim_raw[2] * aim_raw[2]) > 0.000001f) { // LS:43361
            out_front[0] = aim_raw[0]; // LS:43362
            out_front[1] = aim_raw[1]; // LS:43363
            out_front[2] = aim_raw[2]; // LS:43364
            out_position[0] = aim_raw[3]; // LS:43365
            out_position[1] = aim_raw[4]; // LS:43366
            out_position[2] = aim_raw[5]; // LS:43367
            from_internal = 1; // LS:43368
        } // LS:43369
    } // LS:43370

    if (!from_internal) { // LS:43372
        float ped_pos[3]; // LS:43373
        if (!gta_entity_read_forward_compat(ped, out_front)) { // LS:43374
            float angle_rad = 0.0f; // LS:43375
            if (ped != NULL) { // LS:43376 ADAPT:Ped.h:356
                angle_rad = ped->m_fDesiredHeading; // LS:43377 ADAPT:Ped.h:356
            } // LS:43378
            if (!__builtin_isfinite(angle_rad)) { // LS:43379
                float spawn[4] = { 0.0f, 0.0f, 0.0f, 0.0f }; // LS:43380 ADAPT:samp_net_ios.cpp:1992
                samp_ios_spawn_point(spawn); // LS:43380 ADAPT:samp_net_ios.cpp:1992
                angle_rad = spawn[3] * SAMP_DEG_TO_RAD; // LS:43380
            } // LS:43381
            out_front[0] = cosf(angle_rad); // LS:43382
            out_front[1] = sinf(angle_rad); // LS:43383
            out_front[2] = 0.0f; // LS:43384
        } // LS:43385
        { // LS:43386
            CVector at = ped->GetPosition(); // LS:43386 ADAPT:Placeable.h
            ped_pos[0] = at.x; ped_pos[1] = at.y; ped_pos[2] = at.z; // LS:43386 ADAPT:Placeable.h
            if (!__builtin_isfinite(ped_pos[0]) || !__builtin_isfinite(ped_pos[1]) || !__builtin_isfinite(ped_pos[2])) { // LS:43386 ADAPT:runtime_bridge.c:39886
                return 0; // LS:43387
            } // LS:43388
        } // LS:43388
        out_position[0] = ped_pos[0] - (out_front[0] * 2.0f); // LS:43389
        out_position[1] = ped_pos[1] - (out_front[1] * 2.0f); // LS:43390
        out_position[2] = ped_pos[2] + 0.7f; // LS:43391
    } // LS:43392

    if (!gta_ped_read_aim_z_compat(ped, out_aim_z)) { // LS:43394
        *out_aim_z = 0.0f; // LS:43395
    } // LS:43396
    return from_internal ? 2 : 1; // LS:43397
} // LS:43398
static void SampSendAim(CPed *me, CWeapon *w, int wt)
{
    if (!samp_ios_aim_due()) return;
    CCam &cam = TheCamera.Cams[0];
    float front[3] = { 0.0f, 0.0f, 0.0f }; // LS:43452
    float pos[3] = { 0.0f, 0.0f, 0.0f }; // LS:43452
    float aimZ = 0.0f; // LS:43452
    int src = gta_camera_read_aim_compat(me, front, pos, &aimZ); // LS:43452
    if (src == 0) { // LS:43453
        static int n = 0; if (++n <= 3 || (n % 20) == 0) SampCrumb("aim_sync: skip reason=aim_read"); // crumb log
        return; // LS:43458
    } // LS:43459
    int mode = (int)((unsigned)cam.Mode & 0xFFu);
    if (mode == 0 || mode == 0xFF) mode = 4;
    unsigned char zoom_weapon_state = gta_camera_zoom_weapon_state_compat(me, (unsigned char)wt); // LS:43460
    // SPEC_GATE_V1: libsamp runtime_bridge.c:46668-46675 = no aim/bullet sync while client_spectate_active
    if (!g_spec)
        samp_ios_send_aim(mode, front, pos, aimZ, (int)zoom_weapon_state, wt, src); // LS:43460
    else
    { static int once = 0; if (!once) { once = 1; SampCrumb("spec_gate: aim blocked"); } }
}
// libsamp process_local_damage_compat, melee branch: fire held, on foot, non-firearm weapon, nearest remote player within 2.25 m
// (z tolerance 2.0, forward dot min 0.10), 550 ms cooldown that is set on every attempt that found a target
static void SampMelee(CPed *me, int wt)
{
    static double lastMelee = 0.0;
    if (me->m_nPedFlags.bInVehicle || SampFirearm(wt)) return;
    if (CPad::GetPad(0)->GetWeapon((CPlayerPed *)me) <= 0) return;
    double now = SampClock();
    if (lastMelee > 0.0 && now - lastMelee < 0.550) return;
    int tid = -1;
    CVector tp;
    if (!SampFindTarget(me, 2.25f, 2.0f, 0.10f, &tid, &tp)) return;
    CVector mp = me->GetPosition();
    float dx = tp.x - mp.x, dy = tp.y - mp.y;
    samp_ios_send_melee(tid, sqrtf(dx * dx + dy * dy), wt);
    lastMelee = now;
}
static int SampRemoteIdOf(const void *e)
{
    for (int i = 0; i < 1000; i++)
        if (g_sampPed[i] && (const void *)g_sampPed[i] == e) return i;
    return -1;
}
static int bullet_impact_read_weapon_compat(int weapon_value, unsigned char *out_weapon) { // LS:43637 ADAPT:samp_main_hooks.py:11
    unsigned int weapon = 0u; // LS:43638
    if (out_weapon == NULL) { // LS:43639
        return 0; // LS:43641
    } // LS:43642
    weapon = (unsigned int)weapon_value; // LS:43643 ADAPT:samp_main_hooks.py:11
    if (weapon > 0xFFu || !SampFirearm((int)(unsigned char)weapon)) { // LS:43644 ADAPT:SampGame.inc:1629
        return 0; // LS:43645
    } // LS:43646
    *out_weapon = (unsigned char)weapon; // LS:43647
    return 1; // LS:43648
} // LS:43649
static bool SampMyVehGun(CPed *me, const void *src, int weapon) // PORT-ONLY VEHGUNDMG_V1
{ // PORT-ONLY VEHGUNDMG_V1
    CVehicle *v = me && me->m_nPedFlags.bInVehicle ? me->m_pMyVehicle : NULL; // PORT-ONLY VEHGUNDMG_V1
    return v && src == (const void *)v && v->pDriver == me && SampGunModel(v->GetModelIndex()) && (weapon == WEAPONTYPE_M4 || weapon == WEAPONTYPE_MINIGUN); // PORT-ONLY VEHGUNDMG_V1
} // PORT-ONLY VEHGUNDMG_V1
extern "C" void SampBulletImpactHook(int weapon, void *firedBy, void *victim, const float *start, const float *end, const float *colPoint)
{
    CPed *me = FindPlayerPed();
    unsigned char weapon_id = 0u; // LS:43756
    if (me && firedBy && firedBy != (void *)me && start && end && SampRemoteIdOf(firedBy) >= 0) // PORT-ONLY DRVAIM_V2
    { // PORT-ONLY DRVAIM_V2
        CPed *s = (CPed *)firedBy; // PORT-ONLY DRVAIM_V2
        CVehicle *sv = s->m_nPedFlags.bInVehicle ? s->m_pMyVehicle : NULL; // PORT-ONLY DRVAIM_V2
        static unsigned at; // PORT-ONLY DRVAIM_V2
        if (sv && sv->pDriver == s && (victim == (void *)me || CTimer::GetTimeInMilliseconds() - at >= 500)) // PORT-ONLY DRVAIM_V2
        { // PORT-ONLY DRVAIM_V2
            at = CTimer::GetTimeInMilliseconds(); // PORT-ONLY DRVAIM_V2
            CVector a(start[0], start[1], start[2]), ab = CVector(end[0], end[1], end[2]) - a, p = me->GetPosition(); // PORT-ONLY DRVAIM_V2
            float len2 = DotProduct(ab, ab), t = len2 > 0.0f ? DotProduct(p - a, ab) / len2 : 0.0f; // PORT-ONLY DRVAIM_V2
            t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t); // PORT-ONLY DRVAIM_V2
            const char *hit = !victim ? "none" : victim == (void *)me ? "me" : (me->m_nPedFlags.bInVehicle && victim == (void *)me->m_pMyVehicle) ? "mycar" : "other"; // PORT-ONLY DRVAIM_V2
            char b[128]; // PORT-ONLY DRVAIM_V2
            snprintf(b, sizeof(b), "drvshot: p=%d hit=%s miss=%.2f dist=%.1f org=%.1f", SampRemoteIdOf(firedBy), hit, (double)(a + ab * t - p).Magnitude(), (double)(p - s->GetPosition()).Magnitude(), (double)(a - s->GetPosition()).Magnitude()); // PORT-ONLY DRVAIM_V2
            SampCrumb(b); // PORT-ONLY DRVAIM_V2
        } // PORT-ONLY DRVAIM_V2
    } // PORT-ONLY DRVAIM_V2
    if (!me || (firedBy != (void *)me && !SampMyVehGun(me, firedBy, weapon)) || !samp_ios_spawned() || !bullet_impact_read_weapon_compat(weapon, &weapon_id) || !start) return; // LS:43770 // PORT-ONLY VEHGUNDMG_V1
    const float *hv = victim ? colPoint : end; // a miss never reads the col point
    if (!hv) return;
    float o[3] = { start[0], start[1], start[2] };
    float h[3] = { hv[0], hv[1], hv[2] };
    for (int i = 0; i < 3; i++)
        if (!__builtin_isfinite(o[i]) || !__builtin_isfinite(h[i])) return;
    // BULLET_V1: libsamp 43775 + 43798 valid_world_position_compat (40213-40216)
    if (!(o[0] > -20000.0f && o[0] < 20000.0f && o[1] > -20000.0f && o[1] < 20000.0f && o[2] > -1000.0f && o[2] < 200000.0f)) return;
    if (!(h[0] > -20000.0f && h[0] < 20000.0f && h[1] > -20000.0f && h[1] < 20000.0f && h[2] > -1000.0f && h[2] < 200000.0f)) return;
    float off[3] = { 0.0f, 0.0f, 0.0f };
    int type = 0, id = 0xFFFF;
    if (victim)
    {
        int found = SampRemoteIdOf(victim);
        if (found >= 0) type = 1;
        if (!type && (found = SampVehIdOf((CVehicle *)victim)) >= 0) type = 2;
        if (!type)
            for (int i = 0; i < 2000; i++)
                if (g_sampObj[i] && (void *)g_sampObj[i] == victim) { found = i; type = 3; break; }
        if (type)
        {
            id = found;
            if (type == 2)
            {
                char ib[140];
                snprintf(ib, sizeof(ib), "impact on vehicle v=%d weapon=%d local_health=%.1f", id, weapon, (double)((CVehicle *)victim)->m_nHealth);
                SampCrumb(ib);
            }
            CMatrix &m = ((CEntity *)victim)->GetMatrix();
            CVector d = CVector(h[0], h[1], h[2]) - m.GetTranslate();
            CVector r = m.GetRight(), f = m.GetForward(), u = m.GetUp();
            off[0] = d.x * r.x + d.y * r.y + d.z * r.z;
            off[1] = d.x * f.x + d.y * f.y + d.z * f.z;
            off[2] = d.x * u.x + d.y * u.y + d.z * u.z;
            {
                const CVector &tl = m.GetTranslate();
                float chk[15] = { r.x, r.y, r.z, f.x, f.y, f.z, u.x, u.y, u.z, tl.x, tl.y, tl.z, off[0], off[1], off[2] };
                bool okf = true;
                for (int i = 0; i < 15; i++) if (!__builtin_isfinite(chk[i])) okf = false;
                if (!okf)
                {
                    type = 0; id = 0xFFFF; off[0] = h[0]; off[1] = h[1]; off[2] = h[2];
                    SampCrumb("impact: offset not finite, sent as world hit");
                }
            }
        }
        else
        {
            off[0] = h[0]; off[1] = h[1]; off[2] = h[2];
        }
    }
    // SPEC_GATE_V1: libsamp runtime_bridge.c:46668-46675 = no aim/bullet sync while client_spectate_active
    if (!g_spec)
        samp_ios_send_impact(weapon, type, id, o, h, off);
    else
    { static int once = 0; if (!once) { once = 1; SampCrumb("spec_gate: impact blocked"); } }
}
// true: the hit was on a remote player, GTA's local damage is skipped
extern "C" int SampVehicleFireHook(const void *veh) // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
{ // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
    CPed *me = FindPlayerPed(); // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
    for (int i = 0; i < 2000; i++) // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
    { // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
        CVehicle *v = g_sampVeh[i]; // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
        if (!v || (const void *)v != veh) continue; // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
        if (v->pDriver == me && me) return (SampGunModel(v->GetModelIndex()) && !CPad::GetPad(0)->DisablePlayerControls && CPad::GetPad(0)->NewState.RightShoulder1) ? 1 : -1; // PORT-ONLY VEHGUNR1_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6336
        if (!v->pDriver) return 0; // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
        int lr = 0, keys = 0; // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
        samp_ios_veh_keys(i, &lr, &keys); // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
        return (keys & 4) != 0 ? 1 : (((keys & 1) != 0 && SampRocketModel(v->GetModelIndex())) ? 2 : 0); // PORT-ONLY VEHROCKET_V1
    } // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
    return -1; // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
} // PORT-ONLY VEHGUN_V1 ENGINE:src/Game/Vehicles/Vehicle.cpp:6338
// LS:16911 ADAPT:src/Game/Weapons/Weapon.cpp:2161 libsamp makes the remote shooter the current player, so drive-by auto-aim excludes the shooter, not us
extern "C" void *SampDriveByAimer(void *driver, void *local) // PORT-ONLY DRVAIM_V1
{ // PORT-ONLY DRVAIM_V1
    if (!driver || driver == local) return local; // PORT-ONLY DRVAIM_V1
    int id = SampRemoteIdOf(driver); // PORT-ONLY DRVAIM_V1
    if (id < 0) return local; // PORT-ONLY DRVAIM_V1
    static unsigned at; // PORT-ONLY DRVAIM_V1
    if (CTimer::GetTimeInMilliseconds() - at >= 1000) { at = CTimer::GetTimeInMilliseconds(); char b[64]; snprintf(b, sizeof(b), "drvaim: shooter=%d", id); SampCrumb(b); } // PORT-ONLY DRVAIM_V1
    return driver; // PORT-ONLY DRVAIM_V1
} // PORT-ONLY DRVAIM_V1
extern "C" bool SampDamageResponseHook(const void *damager, float damage, int bodypart, int weapon, void *victim)
{
    CPed *me = FindPlayerPed();
    if (me && victim == (void *)me && damager && samp_ios_same_team(SampRemoteIdOf(damager))) return true; // PORT-ONLY TEAM_V1
    if (me && victim == (void *)me && damager && damager != (const void *)me && SampRemoteIdOf(damager) >= 0) { static unsigned at; if (CTimer::GetTimeInMilliseconds() - at >= 1000) { at = CTimer::GetTimeInMilliseconds(); char b[80]; snprintf(b, sizeof(b), "taken: from=%d w=%d dmg=%.1f hp=%.1f", SampRemoteIdOf(damager), weapon, (double)damage, (double)me->m_nHealth); SampCrumb(b); } } // PORT-ONLY DRVAIM_V1
    if (!me || !victim || (damager != (const void *)me && !SampMyVehGun(me, damager, weapon))) return false; // PORT-ONLY VEHGUNDMG_V1
    int id = SampRemoteIdOf(victim);
    if (id < 0 || !__builtin_isfinite(damage) || damage < 0.0f || bodypart < 3 || bodypart > 9) return false;
    samp_ios_send_damage(id, damage, weapon, bodypart);
    return true;
}
static void SampRemoteWeapon(int i, CPed *ped)
{
    static CPed *owner[1000];
    static CTask *aimTask[1000];
    static int aimWeapon[1000], applied[1000];
    static unsigned seenAim[1000];
    if (owner[i] != ped) { owner[i] = ped; aimTask[i] = NULL; seenAim[i] = 0; applied[i] = 0; }
    int weapon = 0, keys = 0, zws = 0;
    unsigned aimSeq = 0;
    float fr[3], cam[3];
    if (!samp_ios_remote_weapon(i, &weapon, &keys, &aimSeq, &zws, fr, cam)) return;
    bool onFoot = !ped->m_nPedFlags.bInVehicle;
    if (onFoot && weapon >= 0 && weapon <= 46 && (int)ped->GetWeapon()->m_eWeaponType != weapon)
    {
        if (weapon == 0)
            ped->SetCurrentWeapon(WEAPONTYPE_UNARMED);
        else
        {
            CWeaponInfo *wi = CWeaponInfo::GetWeaponInfo((eWeaponType)weapon, WEAPONSKILL_STD);
            int model = wi ? (int)wi->GetModelId() : -1;
            if (model >= 0)
            {
                // weapon model and anim block stream in without blocking; applied on a later frame
                bool anim = SampWeaponAnimReady(ped, weapon);
                if (!CStreaming::HasModelLoaded(model)) CStreaming::RequestModel(model, STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED);
                else if (anim)
                {
                    ped->GiveWeapon((eWeaponType)weapon, 9999, true);
                    ped->SetCurrentWeapon((eWeaponType)weapon);
                }
            }
        }
    }
    bool holds = (int)ped->GetWeapon()->m_eWeaponType == weapon;
    if (holds && applied[i] != weapon)
    {
        applied[i] = weapon;
        char b[64];
        snprintf(b, sizeof(b), "remote weapon applied p=%d w=%d", i, weapon);
        SampCrumb(b);
    }
    // aim packet: the top two bits of zoom_weapon_state set reload / clip
    if (onFoot && holds && aimSeq && aimSeq != seenAim[i])
    {
        seenAim[i] = aimSeq;
        int st = (zws >> 6) & 3;
        CWeapon *w = ped->GetWeapon();
        if (st == 3) w->m_eState = WEAPONSTATE_RELOADING;
        else if (st <= 1) w->m_nAmmoInClip = st;
        else if (w->m_nAmmoInClip < 2) w->m_nAmmoInClip = 2;
    }
    CTaskManager &tm = ped->GetPedIntelligence()->GetTaskManager();
    if (aimTask[i] && tm.GetTaskSecondary(TASK_SECONDARY_ATTACK) != aimTask[i]) aimTask[i] = NULL;
    // aim target: camera position + normalised camera front * 50; wanted while KEY_HANDBRAKE (128) is held with a gun
    float len2 = fr[0] * fr[0] + fr[1] * fr[1] + fr[2] * fr[2];
    bool wants = onFoot && holds && aimSeq && weapon >= 22 && weapon <= 34 && (keys & 128) && len2 >= 0.01f && len2 <= 4.0f;
    if (aimTask[i] && (!wants || aimWeapon[i] != weapon))
    {
        if (aimTask[i]->MakeAbortable(ped, CTask::ABORT_PRIORITY_IMMEDIATE, NULL))
        {
            tm.SetTaskSecondary(NULL, TASK_SECONDARY_ATTACK);
            aimTask[i] = NULL;
        }
    }
    if (!wants) return;
    float k = 50.0f / sqrtf(len2);
    CVector target(cam[0] + fr[0] * k, cam[1] + fr[1] * k, cam[2] + fr[2] * k);
    if (!aimTask[i])
    {
        if (tm.GetTaskSecondary(TASK_SECONDARY_ATTACK)) return; // leave a foreign task alone
        CTaskSimpleUseGun *t = new CTaskSimpleUseGun(NULL, target, GCOMMAND_AIM, 1, 0);
        tm.SetTaskSecondary(t, TASK_SECONDARY_ATTACK);
        aimTask[i] = t;
        aimWeapon[i] = weapon;
        char b[64];
        snprintf(b, sizeof(b), "remote aim p=%d w=%d", i, weapon);
        SampCrumb(b);
        return;
    }
    CTaskSimpleUseGun *t = (CTaskSimpleUseGun *)aimTask[i];
    t->SampSetTarget(target);
    t->ControlGun(ped, NULL, GCOMMAND_AIM);
}
static void SampRemoteDriverShoot(int i, CPed *ped) // PORT-ONLY DRVSHOOT_V1
{ // PORT-ONLY DRVSHOOT_V1
    static CPed *owner[1000]; // PORT-ONLY DRVSHOOT_V1
    static bool shooting[1000]; // PORT-ONLY DRVSHOOT_V1
    if (owner[i] != ped) { owner[i] = ped; shooting[i] = false; } // PORT-ONLY DRVSHOOT_V1
    CVehicle *cv = ped->m_nPedFlags.bInVehicle ? ped->m_pMyVehicle : NULL; // PORT-ONLY DRVSHOOT_V1
    if (!cv || cv->pDriver != ped) { shooting[i] = false; return; } // PORT-ONLY DRVSHOOT_V1
    if (cv->GetVehicleType() == VEHICLE_TYPE_HELI || cv->GetVehicleType() == VEHICLE_TYPE_PLANE) return; // PORT-ONLY DRVSHOOT_V1
    CTask *cur = ped->GetPedIntelligence()->GetTaskPrimary(); // PORT-ONLY DRVSHOOT_V1
    if (cur && cur->GetTaskType() == CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY) return; // PORT-ONLY DRVSHOOT_V1
    int weapon = 0, keys = 0, zws = 0; // PORT-ONLY DRVSHOOT_V1
    unsigned aimSeq = 0; // PORT-ONLY DRVSHOOT_V1
    float fr[3], cam[3]; // PORT-ONLY DRVSHOOT_V1
    if (!samp_ios_remote_weapon(i, &weapon, &keys, &aimSeq, &zws, fr, cam)) return; // PORT-ONLY DRVSHOOT_V1
    CWeaponInfo *wi = (weapon >= 22 && weapon <= 34) ? CWeaponInfo::GetWeaponInfo((eWeaponType)weapon, WEAPONSKILL_STD) : NULL; // PORT-ONLY DRVSHOOT_V1
    bool smg = wi && wi->m_nWeaponSlot == WEAPONSLOT_TYPE_SMG; // PORT-ONLY DRVSHOOT_V1
    bool bike = cv->GetRideAnimData() != NULL; // PORT-ONLY DRVSHOOT_V1
    bool left = (keys & 256) != 0 && !(keys & 64); // PORT-ONLY DRVSHOOT_V1
    bool right = (keys & 64) != 0 && !(keys & 256); // PORT-ONLY DRVSHOOT_V1
    bool fire = smg && (keys & (1 | 4)) != 0 && (bike || left || right); // PORT-ONLY DRVSHOOT_V1
    AnimationId ids[3]; // PORT-ONLY DRVSHOOT_V1
    AssocGroupId grp = ANIM_STD_PED; // PORT-ONLY DRVSHOOT_V1
    if (bike) // PORT-ONLY DRVSHOOT_V1
    { // PORT-ONLY DRVSHOOT_V1
        grp = cv->GetRideAnimData()->m_animGroup; // PORT-ONLY DRVSHOOT_V1
        ids[0] = ANIM_BIKE_DRIVEBY_LHS; // PORT-ONLY DRVSHOOT_V1
        ids[1] = ANIM_BIKE_DRIVEBY_RHS; // PORT-ONLY DRVSHOOT_V1
        ids[2] = ANIM_BIKE_DRIVEBY_FORWARD; // PORT-ONLY DRVSHOOT_V1
    } // PORT-ONLY DRVSHOOT_V1
    else // PORT-ONLY DRVSHOOT_V1
    { // PORT-ONLY DRVSHOOT_V1
        bool low = cv->m_nVehicleFlags.bLowVehicle; // PORT-ONLY DRVSHOOT_V1
        ids[0] = low ? ANIM_STD_CAR_DRIVEBY_LEFT_LO : ANIM_STD_CAR_DRIVEBY_LEFT; // PORT-ONLY DRVSHOOT_V1
        ids[1] = low ? ANIM_STD_CAR_DRIVEBY_RIGHT_LO : ANIM_STD_CAR_DRIVEBY_RIGHT; // PORT-ONLY DRVSHOOT_V1
        ids[2] = ANIM_STD_NUM; // PORT-ONLY DRVSHOOT_V1
    } // PORT-ONLY DRVSHOOT_V1
    RpClump *clump = (RpClump *)ped->m_pRwObject; // PORT-ONLY DRVSHOOT_V1
    if (!clump) return; // PORT-ONLY DRVSHOOT_V1
    if (!fire) // PORT-ONLY DRVSHOOT_V1
    { // PORT-ONLY DRVSHOOT_V1
        if (!shooting[i]) return; // PORT-ONLY DRVSHOOT_V1
        shooting[i] = false; // PORT-ONLY DRVSHOOT_V1
        for (int k = 0; k < 3; k++) // PORT-ONLY DRVSHOOT_V1
        { // PORT-ONLY DRVSHOOT_V1
            CAnimBlendAssociation *x = ids[k] != ANIM_STD_NUM ? RpAnimBlendClumpGetAssociation(clump, ids[k]) : NULL; // PORT-ONLY DRVSHOOT_V1
            if (x) x->SetBlendDelta(-8.0f); // PORT-ONLY DRVSHOOT_V1
        } // PORT-ONLY DRVSHOOT_V1
        return; // PORT-ONLY DRVSHOOT_V1
    } // PORT-ONLY DRVSHOOT_V1
    if ((int)ped->GetWeapon()->m_eWeaponType != weapon) // PORT-ONLY DRVSHOOT_V1
    { // PORT-ONLY DRVSHOOT_V1
        int model = (int)wi->GetModelId(); // PORT-ONLY DRVSHOOT_V1
        if (model < 0) return; // PORT-ONLY DRVSHOOT_V1
        bool ready = SampWeaponAnimReady(ped, weapon); // PORT-ONLY DRVSHOOT_V1
        if (!CStreaming::HasModelLoaded(model)) CStreaming::RequestModel(model, STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED); // PORT-ONLY DRVSHOOT_V1
        else if (ready) // PORT-ONLY DRVSHOOT_V1
        { // PORT-ONLY DRVSHOOT_V1
            ped->GiveWeapon((eWeaponType)weapon, 9999, true); // PORT-ONLY DRVSHOOT_V1
            ped->SetCurrentWeapon((eWeaponType)weapon); // PORT-ONLY DRVSHOOT_V1
        } // PORT-ONLY DRVSHOOT_V1
        return; // PORT-ONLY DRVSHOOT_V1
    } // PORT-ONLY DRVSHOOT_V1
    if (!shooting[i]) { char b[64]; snprintf(b, sizeof(b), "remote driver shoot p=%d w=%d", i, weapon); SampCrumb(b); } // PORT-ONLY DRVSHOOT_V1
    shooting[i] = true; // PORT-ONLY DRVSHOOT_V1
    AnimationId want = left ? ids[0] : (right ? ids[1] : ids[2]); // PORT-ONLY DRVSHOOT_V1
    CAnimBlendAssociation *as = RpAnimBlendClumpGetAssociation(clump, want); // PORT-ONLY DRVSHOOT_V1
    if (!as || as->GetBlendDelta() < 0.0f) CAnimManager::BlendAnimation(clump, grp, want, 16.0f); // PORT-ONLY DRVSHOOT_V1
    CWeapon *w = ped->GetWeapon(); // PORT-ONLY DRVSHOOT_V1
    w->Update(NULL); // PORT-ONLY DRVSHOOT_V1
    if (CTimer::GetTimeInMilliseconds() > w->m_nTimer) // PORT-ONLY DRVSHOOT_V1
    { // PORT-ONLY DRVSHOOT_V1
        ped->UpdateRwMatrix(); // PORT-ONLY DRVAIM_V2: a driver whose car was not pre-rendered keeps old bone matrices
        ped->UpdateRwFrame(); // PORT-ONLY DRVAIM_V2
        ped->UpdateRpHAnim(); // PORT-ONLY DRVAIM_V2
        w->FireFromCar(cv, left, right); // PORT-ONLY DRVSHOOT_V1
        w->m_nTimer = CTimer::GetTimeInMilliseconds() + DRIVEBY_FIRE_TIME; // PORT-ONLY DRVSHOOT_V1
        ped->DoGunFlash(250, false); // PORT-ONLY DRVSHOOT_V1
    } // PORT-ONLY DRVSHOOT_V1
} // PORT-ONLY DRVSHOOT_V1
static void SampRemoteDriveBy(int i, CPed *ped) // PORT-ONLY DRIVEBY_V2
{ // PORT-ONLY DRIVEBY_V2
    CVehicle *cv = ped->m_pMyVehicle; // PORT-ONLY DRIVEBY_V2
    bool inCar = ped->m_nPedFlags.bInVehicle && cv; // PORT-ONLY DRIVEBY_V2
    CTask *dbCur = ped->GetPedIntelligence()->GetTaskPrimary(); // PORT-ONLY DRIVEBY_V2 ENGINE:script10.cpp:896
    bool dbOn = dbCur && dbCur->GetTaskType() == CTaskTypes::TASK_SIMPLE_GANG_DRIVEBY; // PORT-ONLY DRIVEBY_V2 ENGINE:script10.cpp:897
    bool want = inCar && samp_ios_remote_driveby(i); // PORT-ONLY DRIVEBY_V2 bit stored from LS:19886
    if (dbOn && !want) dbCur->MakeAbortable(ped, CTask::ABORT_PRIORITY_URGENT, NULL); // PORT-ONLY DRIVEBY_V2 off path, same call as SampGame.inc:1629 ENGINE:TaskAttack.cpp:5715
    if (!want) return; // PORT-ONLY DRIVEBY_V2
    int weapon = 0, keys = 0, zws = 0; // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2211
    unsigned aimSeq = 0; // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2212
    float fr[3], cam[3]; // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2213
    if (!samp_ios_remote_weapon(i, &weapon, &keys, &aimSeq, &zws, fr, cam)) return; // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2214
    if (!SampFirearm(weapon)) return; // PORT-ONLY DRIVEBY_V2
    if ((int)ped->GetWeapon()->m_eWeaponType != weapon) // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2216 without the onFoot term
    { // PORT-ONLY DRIVEBY_V2
        CWeaponInfo *wi = CWeaponInfo::GetWeaponInfo((eWeaponType)weapon, WEAPONSKILL_STD); // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2222
        int model = wi ? (int)wi->GetModelId() : -1; // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2223
        if (model < 0) return; // PORT-ONLY DRIVEBY_V2 inverted SampGame.inc:2224
        bool anim = SampWeaponAnimReady(ped, weapon); // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2227
        if (!CStreaming::HasModelLoaded(model)) CStreaming::RequestModel(model, STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED); // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2228
        else if (anim) // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2229
        { // PORT-ONLY DRIVEBY_V2
            ped->GiveWeapon((eWeaponType)weapon, 9999, true); // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2231
            ped->SetCurrentWeapon((eWeaponType)weapon); // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2232
        } // PORT-ONLY DRIVEBY_V2
        return; // PORT-ONLY DRIVEBY_V2 the task starts on a later frame
    } // PORT-ONLY DRIVEBY_V2
    float len2 = fr[0] * fr[0] + fr[1] * fr[1] + fr[2] * fr[2]; // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2258
    if (!aimSeq || len2 < 0.01f || len2 > 4.0f) // PORT-ONLY DRIVEBY_V2 aim terms of SampGame.inc:2259
    { // PORT-ONLY DRIVEBY_V2
        static int once = 0; if (!once) { once = 1; SampCrumb("remote driveby: no aim data"); } // PORT-ONLY DRIVEBY_V2 crumb
        return; // PORT-ONLY DRIVEBY_V2
    } // PORT-ONLY DRIVEBY_V2
    float k = 50.0f / sqrtf(len2); // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2269
    CVector target(cam[0] + fr[0] * k, cam[1] + fr[1] * k, cam[2] + fr[2] * k); // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:2270
    if (dbOn) // PORT-ONLY DRIVEBY_V2 target update, pattern of SampGame.inc:2284
    { // PORT-ONLY DRIVEBY_V2
        ((CTaskSimpleGangDriveBy *)dbCur)->SampSetTarget(target); // PORT-ONLY DRIVEBY_V2 setter added by tools/ios/samp_main_hooks.py
        return; // PORT-ONLY DRIVEBY_V2
    } // PORT-ONLY DRIVEBY_V2
    if (!cv->CanPedLeanOut(ped)) return; // PORT-ONLY DRIVEBY_V2 copy of SampGame.inc:1631 ENGINE:TaskCar.cpp:3197
    bool bRhsSeat = true; // PORT-ONLY DRIVEBY_V2 ENGINE:TaskCar.cpp:3200
    if (cv->pPassengers[1] == ped) // PORT-ONLY DRIVEBY_V2 ENGINE:TaskCar.cpp:3201
        bRhsSeat = false; // PORT-ONLY DRIVEBY_V2 ENGINE:TaskCar.cpp:3202
    CTask *pTask = new CTaskSimpleGangDriveBy(NULL, &target, CAR_DRIVE_GANG_DRIVEBY_ABORT_RANGE, // PORT-ONLY DRIVEBY_V2 ENGINE:TaskCar.cpp:3203
                                              CAR_DRIVE_GANG_DRIVEBY_FREQUENCY, DRIVEBY_AI_ALL_DIRN, bRhsSeat); // PORT-ONLY DRIVEBY_V2 ENGINE:TaskCar.cpp:3204
    CEventScriptCommand eventScriptCommand(TASK_PRIORITY_PRIMARY, pTask, false); // PORT-ONLY DRIVEBY_V2 ENGINE:TaskCar.cpp:3205
    ped->GetPedIntelligence()->AddEvent(eventScriptCommand, false); // PORT-ONLY DRIVEBY_V2 ENGINE:TaskCar.cpp:3206
} // PORT-ONLY DRIVEBY_V2
// HEALTH_ROUND_V1: libsamp runtime_bridge.c:42876 byte_from_percent_float_compat
static unsigned char SampPercentByte(float value, unsigned char fallback)
{
    { static int once = 0; if (!once) { once = 1; SampCrumb("health_round: on"); } }
    if (!__builtin_isfinite(value)) return fallback;
    if (value <= 0.0f) return 0u;
    if (value >= 255.0f) return 255u;
    return (unsigned char)(value + 0.5f);
}

struct SampPadAct { const char *name; int action; int incar; }; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
static const SampPadAct sPadActs[] = { // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Fire", PED_FIREWEAPON, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Sprint", PED_SPRINT, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Jump", PED_JUMPING, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Crouch", PED_DUCK, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Lock target", PED_LOCK_TARGET, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Weapon left", PED_CYCLE_WEAPON_LEFT, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Weapon right", PED_CYCLE_WEAPON_RIGHT, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Look behind", PED_LOOKBEHIND, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Answer phone", PED_ANSWER_PHONE, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Fire alt", PED_FIREWEAPON_ALT, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Enter / exit car", VEHICLE_ENTER_EXIT, 0 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Accelerate", VEHICLE_ACCELERATE, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Brake", VEHICLE_BRAKE, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Fire", VEHICLE_FIREWEAPON, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Fire alt", VEHICLE_FIREWEAPON_ALT, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Horn", VEHICLE_HORN, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Handbrake", VEHICLE_HANDBRAKE, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Look left", VEHICLE_LOOKLEFT, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Look right", VEHICLE_LOOKRIGHT, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Radio next", VEHICLE_RADIO_STATION_UP, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Radio previous", VEHICLE_RADIO_STATION_DOWN, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { "Change camera view", CAMERA_CHANGE_VIEW_ALL_SITUATIONS, 1 }, // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
}; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
static int sPadBindQ[64][2]; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
static volatile int sPadBindHead = 0, sPadBindTail = 0; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
extern "C" int samp_ios_pad_count() { return (int)(sizeof(sPadActs) / sizeof(sPadActs[0])); } // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
extern "C" const char *samp_ios_pad_name(int i, int *incar) { *incar = sPadActs[i].incar; return sPadActs[i].name; } // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
extern "C" int samp_ios_pad_get(int i) { return (int)ControlsManager.GetControllerKeyAssociatedWithAction((e_ControllerAction)sPadActs[i].action, JOY_STICK); } // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2577
extern "C" void samp_ios_pad_set(int i, int btn) // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
{ // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
    int h = sPadBindHead; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
    if (h - sPadBindTail >= 64) return; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
    sPadBindQ[h % 64][0] = i; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
    sPadBindQ[h % 64][1] = btn; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
    __sync_synchronize(); // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
    sPadBindHead = h + 1; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
} // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
static void SampPadApply() // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
{ // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
    while (sPadBindTail != sPadBindHead) // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/controllerconfig.h:76
    { // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
        int *q = sPadBindQ[sPadBindTail % 64]; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
        if (q[0] < 0) // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
            ControlsManager.InitDefaultControlConfigJoyPad(JOYBUTTON_SIXTEEN); // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:333
        else // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
        { // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
            ControlsManager.ClearSettingsAssociatedWithAction((e_ControllerAction)sPadActs[q[0]].action, JOY_STICK); // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2258
            ControlsManager.SetControllerKeyAssociatedWithAction((e_ControllerAction)sPadActs[q[0]].action, q[1], JOY_STICK); // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
        } // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
        __sync_synchronize(); // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
        sPadBindTail = sPadBindTail + 1; // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
    } // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
} // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
static void SampCombat(CPed *me)
{
    SampPadApply(); // PORT-ONLY PADBIND_V2 ENGINE:src/Game/Core/ControllerConfig.cpp:2610
    if (!samp_ios_spawned()) return;
    SampWeaponApply(me);
    { int wc = samp_ios_weapon_cycle_take(); if (wc) SampWeaponCycle(me, wc); }
    SampWeaponGuard(me);
    static int lastWeapon = -1, lastClip = -1, lastTotal = -1, dead = 0;
    static double lastShot = 0.0;
    CWeapon *w = me->GetWeapon();
    int wt = (int)w->m_eWeaponType;
    samp_ios_set_local_state((int)SampPercentByte(me->m_nHealth, 100), (int)SampPercentByte(me->m_nArmour, 0), wt, w->m_eState == WEAPONSTATE_FIRING ? 4 : 0);
    // death: RPC Death (reason, responsible player) once, RPC Spawn-after-respawn once health is back (libsamp local_death_reported / local_respawn_pending)
    int pedState = (int)me->GetPedState();
    static int lastHealth = -1000;
    if ((int)me->m_nHealth != lastHealth)
    {
        lastHealth = (int)me->m_nHealth;
        char hb[64];
        snprintf(hb, sizeof(hb), "local health %d state=%d", lastHealth, pedState);
        SampCrumb(hb);
    }
    // libsamp local_death_compat_process_report: health <= 0 or the ped is in the death / wasted state
    if (me->m_nHealth <= 0.0f || pedState == PED_DIE || pedState == PED_DEAD)
    {
        if (!dead)
        {
            dead = 1;
            int killer = 65535;
            CEntity *ke = me->pLastDamageEntity;
            if (ke)
                for (int i = 0; i < 1000; i++)
                    if (g_sampPed[i] == (CPed *)ke) { killer = i; break; }
            int reason = me->LastDamagedWeaponType;
            samp_ios_send_death(reason < 0 ? 255 : reason, killer);
            // libsamp gta_restart_if_wasted_at_compat (opcode 016C): the game restarts at the SpawnInfo point
            float sp[4];
            if (samp_ios_spawn_point(sp))
            {
                CRestart::OverrideNextRestart(CVector(sp[0], sp[1], sp[2]), sp[3]);
                char rb[96];
                snprintf(rb, sizeof(rb), "death: restart at %.1f %.1f %.1f", (double)sp[0], (double)sp[1], (double)sp[2]);
                SampCrumb(rb);
            }
        }
        return;
    }
    if (dead)
    {
        dead = 0;
        samp_ios_send_respawn();
    }
    SampSendAim(me, w, wt);
    SampMelee(me, wt);
}
// STEP7-1 weather, world time and clock (engine side). samp_ios_timeweather() is the net side's answer (samp_net_ios.cpp). Engine calls:
// CWeather::ForceWeatherNow, CClock::SetGameClock(hours, minutes, 0) (day 0 leaves the day alone) and CHud::m_ClockState, which CHud::Draw shows the
// clock for when it is 1 (the target's own init sets it to 1, hud.cpp). While the clock is off the time is held, so it is applied again every tick
// (libsamp: hold = !enabled); a new wanted time is applied once. The adapter has no sequence number for these, so values are compared with the last applied.
extern "C" int samp_ios_timeweather(unsigned *weather, int *timeOk, unsigned *hour, unsigned *minute, unsigned *clockOn);
static int g_twEWeatherLast = -1, g_twETimeApplied = 0, g_twEClockLast = -1, g_twERejected = -1;
static unsigned g_twEHour = 0, g_twEMin = 0;
static void SampApplyTimeWeather()
{
    unsigned weather = 0, hour = 0, minute = 0, clockOn = 0;
    int timeOk = 0;
    if (!samp_ios_timeweather(&weather, &timeOk, &hour, &minute, &clockOn))
    {
        g_twEWeatherLast = -1;
        g_twETimeApplied = 0;
        g_twEClockLast = -1;
        g_twERejected = -1;
        return;
    }
    if (weather == 9u) weather = 0u; // PORT-ONLY WEATHERTEST_V1 ENGINE:src/Game/Renderer/weather.h:14
    char b[200];
    // weather. libsamp writes the id as given; the target indexes tables of WEATHER_LAST entries with it (Windyness[], weather.cpp), so an id past the
    // table is refused and logged, not mapped to another weather
    if (weather >= (unsigned)WEATHER_LAST)
    {
        if (g_twERejected != (int)weather)
        {
            g_twERejected = (int)weather;
            snprintf(b, sizeof(b), "weather_apply: rejected id=%u limit=%u reason=target_table_size", weather, (unsigned)WEATHER_LAST);
            SampCrumb(b);
        }
    }
    else
    {
        g_twERejected = -1;
        if ((int)weather != g_twEWeatherLast || CWeather::ForcedWeatherType != (Int16)weather || CWeather::NewWeatherType != (Int16)weather ||
            CWeather::OldWeatherType != (Int16)weather)
        {
            CWeather::ForceWeatherNow((Int16)weather);
            if ((int)weather != g_twEWeatherLast)
            {
                snprintf(b, sizeof(b), "weather_apply: id=%u forced=%d old=%d new=%d", weather, (int)CWeather::ForcedWeatherType, (int)CWeather::OldWeatherType,
                         (int)CWeather::NewWeatherType);
                SampCrumb(b);
            }
            g_twEWeatherLast = (int)weather;
        }
        unsigned weather_value = (unsigned)weather; // LS:35646 ADAPT:src/Game/Renderer/weather.h:87 WEATHER_V1
        CWeather::OldWeatherType = (Int16)weather_value; // LS:35660 ADAPT:src/Game/Renderer/weather.h:87
        CWeather::NewWeatherType = (Int16)weather_value; // LS:35661 ADAPT:src/Game/Renderer/weather.h:88
    }
    // world time
    if (timeOk)
    {
        int changed = !g_twETimeApplied || hour != g_twEHour || minute != g_twEMin;
        if (changed || !clockOn)
        {
            CClock::SetGameClock((uint8)hour, (uint8)minute, 0);
            if (changed)
            {
                snprintf(b, sizeof(b), "time_apply: %02u:%02u hold=%u", hour, minute, clockOn ? 0u : 1u);
                SampCrumb(b);
            }
            g_twEHour = hour;
            g_twEMin = minute;
            g_twETimeApplied = 1;
        }
        int time_valid = (hour < 24u && minute < 60u); // LS:35647 LS:35618 ADAPT:world_time_valid term not copied (DIFFERENT)
        if (time_valid) { CClock::SetGameClock((uint8)hour, (uint8)minute, 0); } // LS:35656 LS:35657 LS:35658 ADAPT:src/Game/Core/Clock.cpp:44-56
    }
    // clock display, set every tick because the target's own init sets it to 1
    Int32 wantState = clockOn ? 1 : 0;
    if ((int)clockOn != g_twEClockLast)
    {
        g_twEClockLast = (int)clockOn;
        snprintf(b, sizeof(b), "clock_apply: enabled=%u hold=%u hud_state=%d previous_hud_state=%d", clockOn, clockOn ? 0u : 1u, (int)wantState,
                 (int)CHud::m_ClockState);
        SampCrumb(b);
    }
    if (CHud::m_ClockState != wantState)
        CHud::m_ClockState = wantState;
}
// STEP7-2 skin and fighting style (engine side). samp_ios_local_skin / samp_ios_fight_style are the net side's answers (samp_net_ios.cpp). Local skin follows the
// target's COMMAND_SET_PLAYER_MODEL (script13.cpp): DeleteRwObject, m_nModelIndex = -1, SetModelIndex(model), m_motionAnimGroup restored. The model is requested and
// waited for without blocking, with the same ped check the remote skins use. Fighting style follows COMMAND_GIVE_MELEE_ATTACK_TO_CHAR (script11.cpp, libsamp's 07FE
// with 6 moves): a changed style resets the combo flags, then the flags get 0xf.
extern "C" int samp_ios_local_skin(int *skin, unsigned *seq);
extern "C" int samp_ios_fight_style(int id);
static unsigned g_lkSkinApplied = 0;
static double g_lkSkinReqAt = 0.0;
static void SampApplyFightStyle(CPed *p, int style, int id)
{
    if (!p || style <= 0) return;
    uint8 st = (uint8)style;
    int changed = p->m_nExtraMeleeCombo != st || (p->m_nExtraMeleeComboFlags & 0xf) != 0xf;
    if (p->m_nExtraMeleeCombo != st)
    {
        p->m_nExtraMeleeCombo = st;
        p->m_nExtraMeleeComboFlags = 0;
    }
    p->m_nExtraMeleeComboFlags |= 0xf;
    if (changed)
    {
        char b[100];
        snprintf(b, sizeof(b), "fighting_style_apply: target=%d style=%d flags=0x%x", id, style, (unsigned)p->m_nExtraMeleeComboFlags);
        SampCrumb(b);
    }
}
#include "Directory.h"
#include "ModelIds.h"
bool CStreaming::SampHasExtraObject(const char *pName)
{
    uint32 posn = 0, size = 0;
    return ms_pExtraObjectsDir && ms_pExtraObjectsDir->FindItem(pName, posn, size);
}
#include "../RwStuff/handy.h"
static bool SampSpecialSkin(int id)
{
    static const char *names[10] = { "rose", "paul", "cesar", "ogloc", "wuzimu", "torino", "jizzy", "maddogg", "cat", "claude" };
    static int st[10];
    if (id < 290 || id > 299) return false;
    int k = id - 290;
    if (st[k] == 0)
    {
        CBaseModelInfo *mi = CModelInfo::GetModelInfo(id);
        int ped = mi && mi->GetModelType() == MI_TYPE_PED;
        int found = CStreaming::SampHasExtraObject(names[k]) ? 1 : 0;
        char b[96];
        snprintf(b, sizeof(b), "skin%d: slot_ped=%d %s_in_img=%d", id, ped, names[k], found);
        SampCrumb(b);
        st[k] = 2;
        if (ped && found)
        {
            CStreaming::RequestSpecialModel(id, names[k], STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED);
            snprintf(b, sizeof(b), "skin%d: %s requested", id, names[k]);
            SampCrumb(b);
            st[k] = 1;
        }
    }
    return st[k] == 1;
}
static bool g_lkHeld[290];
static void SampReleaseLocalSkins(int keep, int cur)
{
    int n = 0;
    for (int id = 1; id < 290; id++)
        if (g_lkHeld[id] && id != keep && id != cur)
        {
            g_lkHeld[id] = false;
            CStreaming::SetModelIsDeletable(id);
            n++;
        }
    if (n)
    {
        char rb[80];
        snprintf(rb, sizeof(rb), "skin_apply: released %d unused local skin model(s), keep=%d cur=%d", n, keep, cur);
        SampCrumb(rb);
    }
}
static void SampApplyLocalLook(CPed *me)
{
    int skin = 0;
    unsigned seq = 0;
    static int skinScanned = 0;
    if (!skinScanned && samp_ios_local_skin(&skin, &seq))
    {
        skinScanned = 1;
        char sl[160]; int sn = 0; sl[0] = 0;
        for (int id = 0; id <= 311; id++)
        {
            CBaseModelInfo *smi = CModelInfo::GetModelInfo(id);
            int sp = (smi && smi->GetModelType() == MI_TYPE_PED) ? 1 : 0;
            int sc = CStreaming::IsObjectInCdImage(id) ? 1 : 0;
            if (sp && sc) continue;
            sn += snprintf(sl + sn, sizeof(sl) - sn, " %d[mi%d,ped%d,cd%d]", id, smi ? 1 : 0, sp, sc);
            if (sn > 110) { char sb[200]; snprintf(sb, sizeof(sb), "skinscan: not_ped_in_img:%s", sl); SampCrumb(sb); sn = 0; sl[0] = 0; }
        }
        if (sn > 0) { char sb[200]; snprintf(sb, sizeof(sb), "skinscan: not_ped_in_img:%s", sl); SampCrumb(sb); }
        static const char *spNames[] = { "truth", "maccer", "bbthin", "bb", "hern", "jethro" };
        char nb[200]; int nn = snprintf(nb, sizeof(nb), "skinscan: special names in img:");
        for (int k = 0; k < 6; k++) nn += snprintf(nb + nn, sizeof(nb) - nn, " %s=%d", spNames[k], CStreaming::SampHasExtraObject(spNames[k]) ? 1 : 0);
        SampCrumb(nb);
    }
    if (samp_ios_local_skin(&skin, &seq) && seq != g_lkSkinApplied)
    {
        char b[160];
        CBaseModelInfo *mi = CModelInfo::GetModelInfo(skin);
        if (skin >= 290 && skin <= 299) SampSpecialSkin(skin);
        if (!(mi && mi->GetModelType() == MI_TYPE_PED && CStreaming::IsObjectInCdImage(skin)))
        {
            snprintf(b, sizeof(b), "skin_apply: rejected local skin=%d reason=not_a_ped_in_img model_info=%d ped=%d cd=%d", skin, mi ? 1 : 0, (mi && mi->GetModelType() == MI_TYPE_PED) ? 1 : 0, CStreaming::IsObjectInCdImage(skin) ? 1 : 0);
            SampCrumb(b);
            g_lkSkinApplied = seq;
        }
        else if (!CStreaming::HasModelLoaded(skin))
        {
            double now = SampClock();
            if (g_lkSkinReqAt == 0.0 || now - g_lkSkinReqAt > 1.0)
            {
                g_lkSkinReqAt = now;
                CStreaming::RequestModel(skin, STRFLAG_DONTDELETE);
                if (skin >= 1 && skin < 290) g_lkHeld[skin] = true;
                SampReleaseLocalSkins(skin, (int)me->m_nModelIndex);
                snprintf(b, sizeof(b), "skin_apply: requested local skin=%d", skin);
                SampCrumb(b);
            }
        }
        else
        {
            int before = (int)me->m_nModelIndex;
            AssocGroupId animGrp = me->m_motionAnimGroup;
            me->DeleteRwObject();
            me->m_nModelIndex = -1;
            me->SetModelIndex(skin);
            me->m_PedSpeechAudioEntity.Initialise(me); // LS:36329 ADAPT:AEPedSpeechAudioEntity.cpp:792
            me->m_motionAnimGroup = animGrp;
            snprintf(b, sizeof(b), "skin_apply: local skin=%d before=%d after=%d seq=%u", skin, before, (int)me->m_nModelIndex, seq);
            SampCrumb(b);
            g_lkSkinApplied = seq;
            g_lkSkinReqAt = 0.0;
            SampReleaseLocalSkins(skin, (int)me->m_nModelIndex);
        }
    }
    SampApplyFightStyle(me, samp_ios_fight_style(-1), -1);
}
// STEP7-4 animations and special action (engine side). samp_ios_anim_peek / samp_ios_anim_pop are the net side's queue (samp_net_ios.cpp).
// Animation follows libsamp's opcodes 04ED / 04EE / 0812 = COMMAND_REQUEST_ANIMATION, COMMAND_HAS_ANIMATION_LOADED and COMMAND_TASK_PLAY_ANIM_NON_INTERRUPTABLE (commands.h index
// 1261 / 1262 / 2066): script7.cpp requests the block with STRFLAG_MISSION_REQUIRED, and PlayAnimScriptCommand (script11.cpp) builds the CTaskSimpleRunNamedAnim from blend delta,
// loop, lock x, lock y, hold the last frame and time, and gives it to the ped as a CEventScriptCommand (script.cpp GivePedScriptedTask, the branch for a ped that is not in a group; the
// scripted task record it also keeps is not kept here). The block is not waited for with Sleep as libsamp does; the queue holds until it has loaded, up to 600 ticks.
// Special action follows 05C4 = COMMAND_TASK_HANDS_UP with SCRIPT_TIME_FOREVER (script8.cpp), 0729 = COMMAND_TASK_USE_MOBILE_PHONE (script10.cpp), the jetpack through
// CCheat::JetpackCheat (cheat.cpp, libsamp calls the same function after a Teleport to the ped's own position) and the jetpack task's MakeAbortable for NONE. libsamp's NONE also
// sets the ped's position again afterwards; that is not done here. Clear animations: libsamp teleports the ped to its own position. CPed::Teleport flushes a player's tasks, but only
// flushes a non-player ped that is leaving a car, so a remote ped, which is not a player in this engine, also gets FlushImmediately(true).
extern "C" int samp_ios_anim_peek(int *kind, int *who, char *lib, char *name, float *delta, int *fl, int *tms);
extern "C" void samp_ios_anim_pop();
static int g_anWait = 0;
static void SampGiveTask(CPed *p, CTask *task)
{
    CEventScriptCommand ev(TASK_PRIORITY_PRIMARY, task, false);
    p->GetPedIntelligence()->AddEvent(ev, false);
}
#include "../Task/TaskSecondary.h" // PORT-ONLY RSPECIAL_V1
static bool SampStandaloneDuckAllowed(CPedIntelligence *in) // PORT-ONLY DUCKFIX_V1
{ // PORT-ONLY DUCKFIX_V1
    return !in->FindTaskByType(CTaskTypes::TASK_COMPLEX_JUMP) && !in->FindTaskByType(CTaskTypes::TASK_SIMPLE_NAMED_ANIM); // PORT-ONLY DUCKFIX_V1
} // PORT-ONLY DUCKFIX_V1
static void SampRemoteSpecial(int i, CPed *p) // LS:18437 ADAPT:SampGame.inc:SampGiveTask RSPECIAL_V1
{ // LS:18437 RSPECIAL_V1
    static unsigned char applied[1000]; // LS:18449 RSPECIAL_V1
    static unsigned gen[1000]; // PORT-ONLY RSPECIAL_V1
    static unsigned char ducked[1000]; // PORT-ONLY DUCKFIX_V1
    static double duckAt[1000]; // PORT-ONLY DUCKFIX_V1
    if (i < 0 || i >= 1000) return; // LS:18444-18445 RSPECIAL_V1
    if (gen[i] != samp_ios_remote_gen(i) + 1u) { gen[i] = samp_ios_remote_gen(i) + 1u; applied[i] = 0; ducked[i] = 0; } // PORT-ONLY RSPECIAL_V1 DUCKFIX_V1
    const int action = p->m_nPedFlags.bInVehicle ? 0 : samp_ios_remote_special(i); // PORT-ONLY RSPECIAL_V1
    const int previous = applied[i]; // LS:18449 RSPECIAL_V1
    CPedIntelligence *in = p->GetPedIntelligence(); // PORT-ONLY RSPECIAL_V1
    if (ducked[i]) { // PORT-ONLY DUCKFIX_V1
        CTaskSimpleDuck *dk = (CTaskSimpleDuck *)in->FindTaskByType(CTaskTypes::TASK_SIMPLE_DUCK); // also finds it under an event response // PORT-ONLY DUCKFIX_V1
        if (dk && dk->GetControlType() != DUCK_SCRIPT_CONTROLLED) dk = NULL; // PORT-ONLY DUCKFIX_V1
        if (action != 1) { // release until the task is gone, including one still pending in the event queue // PORT-ONLY DUCKFIX_V1
            if (dk) { if (!dk->GetIsFinished()) dk->MakeAbortable(p, CTask::ABORT_PRIORITY_URGENT, NULL); } // PORT-ONLY DUCKFIX_V1
            else { // PORT-ONLY DUCKFIX_V1
                if (!in->GetTaskDuck(true)) p->m_nPedFlags.bIsDucking = false; // PORT-ONLY DUCKFIX_V1
                if (SampClock() - duckAt[i] > 1.0) ducked[i] = 0; // PORT-ONLY DUCKFIX_V1
            } // PORT-ONLY DUCKFIX_V1
        } else if (previous == 1 && !dk && SampClock() - duckAt[i] > 1.0 && !p->m_nPedFlags.bIsInTheAir && SampStandaloneDuckAllowed(in)) { // PORT-ONLY DUCKFIX_V1
            duckAt[i] = SampClock(); // PORT-ONLY DUCKFIX_V1
            SampGiveTask(p, new CTaskSimpleDuck(DUCK_SCRIPT_CONTROLLED, 0, -1)); // PORT-ONLY DUCKFIX_V1
            char rb[48]; snprintf(rb, sizeof(rb), "remote_duck: p=%d given again", i); SampCrumb(rb); // PORT-ONLY DUCKFIX_V1
        } // PORT-ONLY DUCKFIX_V1
    } // PORT-ONLY DUCKFIX_V1
    if (action == previous) return; // LS:18450-18451 RSPECIAL_V1
    if (previous == 11 && action != 11) { // LS:18454 RSPECIAL_V1
        CTask *ph = in->FindTaskPrimaryByType(CTaskTypes::TASK_COMPLEX_USE_MOBILE_PHONE); // LS:18455 ADAPT:src/Game/Control/script10.cpp:1085-1086 RSPECIAL_V1
        if (ph && ph->GetTaskType() == CTaskTypes::TASK_COMPLEX_USE_MOBILE_PHONE) ((CTaskComplexUseMobilePhone *)ph)->Stop(p); // LS:18455 ADAPT:SampGame.inc kind 3 RSPECIAL_V1
    } // LS:18456 RSPECIAL_V1
    if (previous == 10 && action != 10) { // LS:18457 RSPECIAL_V1
        CTask *hu = in->FindTaskByType(CTaskTypes::TASK_SIMPLE_HANDS_UP); // LS:18459 ADAPT:src/Game/Task/TaskAnims.cpp:91 RSPECIAL_V1
        if (hu) hu->MakeAbortable(p, CTask::ABORT_PRIORITY_URGENT, NULL); // LS:18459 ADAPT:src/Game/Task/TaskAnims.cpp:91 RSPECIAL_V1
    } // LS:18460 RSPECIAL_V1
    if (action == 11) // LS:18474 RSPECIAL_V1
        SampGiveTask(p, new CTaskComplexUseMobilePhone(-1)); // LS:18475 ADAPT:src/Game/Control/script10.cpp:1079 RSPECIAL_V1
    else if (action == 10) // LS:18478 RSPECIAL_V1
        SampGiveTask(p, new CTaskSimpleHandsUp(SCRIPT_LOOK_AT_FOREVER)); // LS:18479 ADAPT:src/Game/Control/script8.cpp:843-846 RSPECIAL_V1
    else if (action == 1) { // PORT-ONLY RSPECIAL_V1
        SampGiveTask(p, new CTaskSimpleDuck(DUCK_SCRIPT_CONTROLLED, 0, -1)); // PORT-ONLY RSPECIAL_V1 ENGINE:src/Game/Task/TaskBasic.cpp:221 RDUCKWALK_V1
        ducked[i] = 1; duckAt[i] = SampClock(); // PORT-ONLY DUCKFIX_V1
    } // PORT-ONLY DUCKFIX_V1
    applied[i] = (unsigned char)action; // LS:18501 RSPECIAL_V1
    char b[64]; snprintf(b, sizeof(b), "remote_special: p=%d %d->%d", i, previous, action); SampCrumb(b); // PORT-ONLY RSPECIAL_V1
} // LS:18503 RSPECIAL_V1
#include "../Task/TaskJumpFall.h" // PORT-ONLY RJUMP_V1
static void SampRemoteJump(int i, CPed *p) // LS:16660 ADAPT:src/Game/Control/script8.cpp:690-692 RJUMP_V1
{ // PORT-ONLY RJUMP_V1
    static unsigned seen[1000], gen[1000]; // PORT-ONLY RJUMP_V1
    if (i < 0 || i >= 1000) return; // PORT-ONLY RJUMP_V1
    const unsigned n = samp_ios_remote_jump(i); // PORT-ONLY RJUMP_V1
    if (gen[i] != samp_ios_remote_gen(i) + 1u) { gen[i] = samp_ios_remote_gen(i) + 1u; seen[i] = n; return; } // PORT-ONLY RJUMP_V1
    if (n == seen[i]) return; // LS:16660 ADAPT:src/Game/Task/TaskPlayer.cpp:1338 (press edge) RJUMP_V1
    seen[i] = n; // PORT-ONLY RJUMP_V1
    if (p->m_nPedFlags.bInVehicle || p->m_nPedFlags.bIsInTheAir) return; // PORT-ONLY RJUMP_V1 ENGINE:src/Game/Task/TaskPlayer.cpp:1336
    if (p->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_COMPLEX_JUMP)) return; // PORT-ONLY RJUMP_V1 ENGINE:src/Game/Task/TaskPlayer.cpp:1348
    CTaskComplexJump *t = new CTaskComplexJump(0); // LS:16660 ADAPT:src/Game/Control/script8.cpp:690 RJUMP_V1
    t->SetUsePlayerLaunchForce(true); // PORT-ONLY RJUMP_V1 ENGINE:src/Game/Control/script8.cpp:691
    SampGiveTask(p, t); // LS:16660 ADAPT:src/Game/Control/script8.cpp:692 RJUMP_V1
    char b[48]; snprintf(b, sizeof(b), "remote_jump: p=%d", i); SampCrumb(b); // PORT-ONLY RJUMP_V1
} // PORT-ONLY RJUMP_V1

// LS:44912-45007 local_passenger_entry_compat, adapted to the native 1.00 engine. Differences from libsamp, all listed in ledger_maps/local_passenger_entry_compat.md:
// the control set at 0xB73458 is CPad::GetPad(0) (keys1 = NewState at +0x00, keys2 = OldState at +0x30, index 8 = DPadUp: Pad.h:131, 209-210; GROUP_CONTROL_FWD sets DPadUp, ControllerConfig.cpp:1074-1085),
// opcodes 0x01B9 and 0x05CA (commands.h index 441 and 1482) are run through their engine handler bodies (script2.cpp:609-618, script8.cpp:900-923) with SampGiveTask, not a script VM.
#define SAMP_PASSENGER_ENTRY_MAX_DISTANCE 4.0f // LS:485
static unsigned int g_sampPassEntryTick = 0u; // LS:2809 passenger_entry_tick
static unsigned char g_sampPassEntryPending = 0u; // LS:2821 passenger_entry_pending
static unsigned char g_sampPassEntrySeenSeated = 0u; // LS:2822 passenger_entry_seen_seated
static unsigned short g_sampPassEntryVehicleId = 0u; // LS:2823 passenger_entry_vehicle_id
static long g_sampPassEntrySendCount = 0; // LS:3120 passenger_entry_send_count
static int SampLocalPassengerEntry(CPed *me) { // LS:44912
    CPad *controls = CPad::GetPad(0); // LS:44913-44914
    CVehicle *nearest_vehicle = NULL; // LS:44915
    unsigned short nearest_vehicle_id = 0xFFFFu; // LS:44916
    float ped_pos[3] = { 0.0f, 0.0f, 0.0f }; // LS:44917
    float nearest_distance_sq = SAMP_PASSENGER_ENTRY_MAX_DISTANCE * SAMP_PASSENGER_ENTRY_MAX_DISTANCE; // LS:44918-44919
    unsigned int i = 0u; // LS:44920
    int script_ok = 0; // LS:44921
    int send_result = -1; // LS:44922

    if (me->m_nPedFlags.bInVehicle || // LS:44925
        controls->NewState.DPadUp == 0 || controls->OldState.DPadUp != 0) { // LS:44927
        return -1; // LS:44930
    } // LS:44931
    { // LS:44928
        CVector ped_at = me->GetPosition(); // LS:44928-44929
        ped_pos[0] = ped_at.x; ped_pos[1] = ped_at.y; ped_pos[2] = ped_at.z; // LS:44928-44929
    } // LS:44930

    for (i = 0u; i < 2000u; ++i) { // LS:44939 SAMP_RAKNET_MAX_VEHICLES
        CVehicle *vehicle = g_sampVeh[i]; // LS:44952 (slot->active, gta_id and pool get_at 44948-44952 are DIFFERENT, see MAP)
        float vehicle_pos[3] = { 0.0f, 0.0f, 0.0f }; // LS:44942
        float dx = 0.0f; // LS:44943
        float dy = 0.0f; // LS:44944
        float dz = 0.0f; // LS:44945
        float distance_sq = 0.0f; // LS:44946

        if (vehicle == NULL) { // LS:44953
            continue; // LS:44956
        } // LS:44957
        { // LS:44954
            CVector vehicle_at = vehicle->GetPosition(); // LS:44954-44955
            vehicle_pos[0] = vehicle_at.x; vehicle_pos[1] = vehicle_at.y; vehicle_pos[2] = vehicle_at.z; // LS:44954-44955
        } // LS:44957
        dx = ped_pos[0] - vehicle_pos[0]; // LS:44958
        dy = ped_pos[1] - vehicle_pos[1]; // LS:44959
        dz = ped_pos[2] - vehicle_pos[2]; // LS:44960
        distance_sq = dx * dx + dy * dy + dz * dz; // LS:44961
        if (!__builtin_isfinite(distance_sq) || distance_sq >= nearest_distance_sq) { // LS:44962
            continue; // LS:44963
        } // LS:44964
        nearest_distance_sq = distance_sq; // LS:44965
        nearest_vehicle = vehicle; // LS:44966
        nearest_vehicle_id = (unsigned short)i; // LS:44967
    } // LS:44968

    if (nearest_vehicle == NULL || // LS:44970
        nearest_vehicle_id >= 2000u) { // LS:44971
        SampCrumb("passenger_entry: key_edge=1 result=no_vehicle radius=4.0"); // crumb log
        return -1; // LS:44975
    } // LS:44976

    if (me->GetWeapon()->m_eWeaponType == 46) { // LS:44978 (local_current_weapon_compat 40271, opcode 0470 body script6.cpp:824-829; slot and server fallback 40276-40286 not copied)
        if (me->IsPlayer()) me->GetPlayerData()->m_nChosenWeapon = WEAPONSLOT_TYPE_UNARMED; // LS:44979-44980 opcode 01B9, value 0 (script2.cpp:612-615)
        else me->SetCurrentWeapon(WEAPONSLOT_TYPE_UNARMED); // LS:44979-44980 (script2.cpp:616-617)
    } // LS:44981
    { // LS:44982
        CVehicle *pVehicle = nearest_vehicle; // LS:44984 (script8.cpp:908 pool lookup, same vehicle)
        int iTargetDoor = 0; // LS:44984 seat -1 (script8.cpp:910-912, door not computed)
        CTask *pTask = new CTaskComplexEnterCarAsPassengerTimed(pVehicle, iTargetDoor, 3000, true); // LS:44983-44984 time 3000 (script8.cpp:920)
        ((CTaskComplexEnterCarAsPassengerTimed *)pTask)->SetMoveState(CPedIntelligence::ms_iDesiredMoveState); // LS:44982 (script8.cpp:921)
        CPedIntelligence::ms_iDesiredMoveState = PEDMOVE_RUN; // LS:44982 (script8.cpp:922)
        SampGiveTask(me, pTask); // LS:44982 (script8.cpp:923, GivePedScriptedTask branch for a ped not in a group)
        script_ok = 1; // LS:44982 result of gta_script_command_compat
    } // LS:44984
    if (script_ok) { // LS:44985
        send_result = samp_ios_send_enter((int)nearest_vehicle_id, 1); // LS:44991-44992
        g_sampPassEntryVehicleId = nearest_vehicle_id; // LS:44993
        g_sampPassEntryTick = (unsigned int)(SampMono() * 1000.0); // LS:44994 (GetTickCount is DIFFERENT, ms of SampMono)
        g_sampPassEntryPending = 1u; // LS:44995
        g_sampPassEntrySeenSeated = 0u; // LS:44996
        if (send_result == 0) { // LS:44997
            g_sampPassEntrySendCount++; // LS:44998
        } // LS:44999
    } // LS:45000
    { // crumb log
        char cb[128]; // crumb log
        snprintf(cb, sizeof(cb), "passenger_entry: key_edge=1 vehicle=%u distance=%.3f opcode=05CA script_ok=%d rpc26=%d", (unsigned)nearest_vehicle_id, (double)sqrtf(nearest_distance_sq), script_ok, send_result); // crumb log (libsamp 45001-45006)
        SampCrumb(cb); // crumb log
    } // crumb log
    return script_ok ? (int)nearest_vehicle_id : -1; // LS:45000 (void in libsamp, port returns the vehicle id sent or -1)
} // LS:45007
#define SAMP_PASSENGER_ENTRY_PENDING_MS 5000u // LS:486
#define SAMP_VEHICLE_PASSENGER_COUNT 8u // LS:560
static long g_sampPassExitSendCount = 0; // LS:3121 passenger_exit_send_count
static int vehicle_compat_is_local_driver(CVehicle *vehicle, CPed *ped) { // LS:11100
    if (vehicle == NULL || ped == NULL) { // LS:11103 ADAPT:Vehicle.h pDriver (11104 readable read SKIPPED)
        return 0; // LS:11105
    } // LS:11106
    return vehicle->pDriver == ped ? 1 : 0; // LS:11107 ADAPT:Vehicle.h pDriver
} // LS:11108
static int vehicle_compat_local_passenger_seat(CVehicle *vehicle, CPed *ped, // LS:44823 ADAPT:Vehicle.h pPassengers
                                               unsigned char *seat_id) { // LS:44824
    unsigned int i = 0u; // LS:44826
    if (seat_id != NULL) { // LS:44828
        *seat_id = 0u; // LS:44829
    } // LS:44830
    if (vehicle == NULL || ped == NULL || // LS:44831 ADAPT:Ped.h:364
        vehicle_compat_is_local_driver(vehicle, ped)) { // LS:44832
        return 0; // LS:44833
    } // LS:44834
    for (i = 0u; i < SAMP_VEHICLE_PASSENGER_COUNT; ++i) { // LS:44835
        if (vehicle->pPassengers[i] == ped) { // LS:44841 ADAPT:Vehicle.h:354
            if (seat_id != NULL) { // LS:44842
                *seat_id = (unsigned char)(i + 1u); // LS:44843
            } // LS:44844
            return 1; // LS:44845
        } // LS:44846
    } // LS:44847
    return 0; // LS:44848
} // LS:44849
static void local_passenger_transition_compat(CPed *ped) { // LS:45009
    CVehicle *vehicle = NULL; // LS:45010
    unsigned short vehicle_id = 0xFFFFu; // LS:45011
    unsigned char seat_id = 0u; // LS:45012
    unsigned int now = (unsigned int)(SampMono() * 1000.0); // LS:45013 ADAPT:SampGame.inc:141

    if (g_sampPassEntryPending == 0u) { // LS:45015
        return; // LS:45016
    } // LS:45017
    if (ped->m_nPedFlags.bInVehicle && ped->m_pMyVehicle != NULL) { // LS:45018 ADAPT:Ped.h:157,364
        vehicle = ped->m_pMyVehicle; // LS:45018 ADAPT:Ped.h:364
        vehicle_id = (unsigned short)SampVehIdOf(vehicle); // LS:45019 ADAPT:SampGame.inc:1388 (-1 becomes 0xFFFF)
        if (vehicle_id != 0xFFFFu && // LS:45019
            vehicle_id == g_sampPassEntryVehicleId && // LS:45020
            vehicle_compat_local_passenger_seat(vehicle, ped, &seat_id)) { // LS:45021
            g_sampPassEntrySeenSeated = 1u; // LS:45022
        } else if (vehicle_id != 0xFFFFu && // LS:45023
                   vehicle_id != g_sampPassEntryVehicleId) { // LS:45024
            g_sampPassEntryPending = 0u; // LS:45025
            g_sampPassEntrySeenSeated = 0u; // LS:45026
        } // LS:45027
        return; // LS:45028
    } // LS:45029

    if (g_sampPassEntrySeenSeated != 0u) { // LS:45031
        int result = samp_ios_send_exit( // LS:45032 ADAPT:samp_net_ios.cpp:2263
            g_sampPassEntryVehicleId); // LS:45034
        if (result == 0) { // LS:45035
            g_sampPassExitSendCount++; // LS:45036
        } // LS:45037
        { // crumb log
            char cb[96]; // crumb log
            snprintf(cb, sizeof(cb), "passenger_exit: vehicle=%u rpc154=%d detection=seat_transition", (unsigned)g_sampPassEntryVehicleId, result); // crumb log
            SampCrumb(cb); // crumb log
        } // crumb log
        g_sampPassEntryPending = 0u; // LS:45042
        g_sampPassEntrySeenSeated = 0u; // LS:45043
    } else if ((unsigned int)(now - g_sampPassEntryTick) > // LS:45044
               SAMP_PASSENGER_ENTRY_PENDING_MS) { // LS:45045
        { // crumb log
            char cb[96]; // crumb log
            snprintf(cb, sizeof(cb), "passenger_entry: pending_expired vehicle=%u elapsed_ms=%lu", (unsigned)g_sampPassEntryVehicleId, (unsigned long)(now - g_sampPassEntryTick)); // crumb log
            SampCrumb(cb); // crumb log
        } // crumb log
        g_sampPassEntryPending = 0u; // LS:45051
    } // LS:45052
} // LS:45053
static void SampDriverEnterExit(CPed *me) { // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:src/Game/Peds/Ped.h:364
    static int entering = -1, seated = -1; // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:SampGame.inc:1557
    CTask *t = me->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER); // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:src/Game/Peds/PedIntelligence.h:995
    CVehicle *tv = t ? ((CTaskComplexEnterCarAsDriver *)t)->GetTargetVehicle() : NULL; // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:src/Game/Task/TaskCar.h:128
    int tid = tv ? SampVehIdOf(tv) : -1; // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:SampGame.inc:1431
    if (tid >= 0 && tid != entering) samp_ios_send_enter(tid, 0); // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:samp_net_ios.cpp:2268
    entering = tid; // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:SampGame.inc:1557
    CVehicle *cv = me->m_nPedFlags.bInVehicle ? me->m_pMyVehicle : NULL; // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:src/Game/Peds/Ped.h:160
    if (cv && vehicle_compat_is_local_driver(cv, me)) seated = SampVehIdOf(cv); // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:SampGame.inc:2777
    else if (!cv && seated >= 0) { samp_ios_send_exit(seated); seated = -1; } // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:samp_net_ios.cpp:2276
} // PORT-ONLY DRIVER_ENTRY_V1 ENGINE:SampGame.inc:2850
static void SampApplyAnim(CPed *me)
{
    int kind, who, fl, tms;
    float delta;
    char lib[64], name[64];
    while (samp_ios_anim_peek(&kind, &who, lib, name, &delta, &fl, &tms))
    {
        char b[220];
        CPed *p = who < 0 ? me : (who < 1000 ? g_sampPed[who] : NULL);
        if (who >= 0 && !p)
        {
            snprintf(b, sizeof(b), "anim_apply: dropped kind=%d id=%d (remote ped not in the world)", kind, who);
            SampCrumb(b);
            samp_ios_anim_pop(); g_anWait = 0;
            continue;
        }
        if (who < 0 && !samp_ios_spawned())
        {
            if (++g_anWait > 600)
            {
                snprintf(b, sizeof(b), "anim_apply: dropped kind=%d (local player did not spawn within 600 ticks)", kind);
                SampCrumb(b);
                samp_ios_anim_pop(); g_anWait = 0;
                continue;
            }
            return;
        }
        if (kind == 1)
        {
            if (!lib[0] || strlen(lib) >= ANIM_BLOCK_NAME_LENGTH || !name[0] || strlen(name) >= ANIM_NAME_LENGTH)
            {
                snprintf(b, sizeof(b), "anim_apply: rejected lib='%s' name='%s' (empty or longer than the engine's %d / %d)", lib, name, ANIM_BLOCK_NAME_LENGTH - 1, ANIM_NAME_LENGTH - 1);
                SampCrumb(b);
                samp_ios_anim_pop(); g_anWait = 0;
                continue;
            }
            int bi = CAnimManager::GetAnimationBlockIndex(lib);
            if (bi < 0)
            {
                snprintf(b, sizeof(b), "anim_apply: rejected lib='%s' name='%s' (no such animation block)", lib, name);
                SampCrumb(b);
                samp_ios_anim_pop(); g_anWait = 0;
                continue;
            }
            if (!CAnimManager::GetAnimationBlock(bi)->m_loaded)
            {
                if (g_anWait == 0)
                {
                    snprintf(b, sizeof(b), "anim_apply: requested block lib='%s' index=%d", lib, bi);
                    SampCrumb(b);
                }
                CStreaming::RequestAnimations(bi, STRFLAG_MISSION_REQUIRED);
                if (++g_anWait > 600)
                {
                    snprintf(b, sizeof(b), "anim_apply: dropped lib='%s' name='%s' (block not loaded within 600 ticks)", lib, name);
                    SampCrumb(b);
                    samp_ios_anim_pop(); g_anWait = 0;
                    continue;
                }
                return;
            }
            bool loop = (fl & 1) != 0, lockX = (fl & 2) != 0, lockY = (fl & 4) != 0, freeze = (fl & 8) != 0;
            Int32 flags = ABA_FLAG_ISPARTIAL;
            if (loop || (tms > 0 && !freeze)) flags |= ABA_FLAG_ISLOOPED;
            if (lockX) flags |= ABA_FLAG_CANEXTRACTVELOCITY;
            if (lockY) flags |= ABA_FLAG_CANEXTRACTXVELOCITY;
            if (!freeze) flags |= ABA_FLAG_ISFINISHAUTOREMOVE;
            SampGiveTask(p, new CTaskSimpleRunNamedAnim(name, lib, flags, delta, tms > 0 ? tms : -1, true, false, false, false));
            snprintf(b, sizeof(b), "anim_apply: id=%d lib='%s' name='%s' delta=%.3f flags=0x%x time=%d", who, lib, name, (double)delta, (unsigned)flags, tms);
            SampCrumb(b);
        }
        else if (kind == 2)
        {
            CVector pos = p->GetPosition();
            if (who >= 0) p->GetPedIntelligence()->FlushImmediately(true);
            p->Teleport(pos, false);
            snprintf(b, sizeof(b), "anim_apply: clear id=%d at (%.2f, %.2f, %.2f)", who, (double)pos.x, (double)pos.y, (double)pos.z);
            SampCrumb(b);
        }
        else if (kind == 3)
        {
            if (tms == 10)
                SampGiveTask(me, new CTaskSimpleHandsUp(SCRIPT_LOOK_AT_FOREVER));
            else if (tms == 11)
                SampGiveTask(me, new CTaskComplexUseMobilePhone(-1));
            else if (tms == 2)
            {
                me->Teleport(me->GetPosition(), false);
                CCheat::JetpackCheat();
            }
            else
            {
                CTask *ph = me->GetPedIntelligence()->FindTaskPrimaryByType(CTaskTypes::TASK_COMPLEX_USE_MOBILE_PHONE);
                if (ph && ph->GetTaskType() == CTaskTypes::TASK_COMPLEX_USE_MOBILE_PHONE) ((CTaskComplexUseMobilePhone *)ph)->Stop(me);
                CTaskSimpleJetPack *jp = me->GetPedIntelligence()->GetTaskJetPack();
                if (jp) jp->MakeAbortable(me, CTask::ABORT_PRIORITY_IMMEDIATE, NULL);
                CTask *hu = me->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_SIMPLE_HANDS_UP); // PORT-ONLY HANDSUP_CLEAR_V1 ENGINE:src/Game/Task/TaskAnims.cpp:91
                if (hu) hu->MakeAbortable(me, CTask::ABORT_PRIORITY_URGENT, NULL); // PORT-ONLY HANDSUP_CLEAR_V1 ENGINE:src/Game/Task/TaskAnims.cpp:91
            }
            snprintf(b, sizeof(b), "special_action_apply: action=%d", tms);
            SampCrumb(b);
        }
        samp_ios_anim_pop(); g_anWait = 0;
    }
}
// STEP_MOVE_V1 server-forced movement. Each request is the libsamp function named, run once per new seq (the net side in samp_net_ios.cpp).
// find-Z: gta_apply_player_pos_find_z_compat = opcode 02CE for the ground Z, then teleport to (x, y, ground + 1.5); the facing angle is not touched.
// player velocity: gta_apply_player_velocity_compat only writes the three move-speed floats (no ApplyMoveSpeed).
// remove from vehicle: gta_remove_local_player_from_vehicle_compat gives opcode 05CD (TASK_LEAVE_CAR) only when the ped is in a SAMP vehicle; the task is
// given as script.cpp GivePedScriptedTask does for a ped that is not in a group, as COMMAND_TASK_LEAVE_CAR builds it: CTaskComplexLeaveCar(veh, 0, 0, true, false).
// vehicle velocity: gta_apply_current_vehicle_velocity_compat writes the move speed (turn 0) or turn speed (turn 1) of the ped's SAMP vehicle.
static bool SampFinite(float v) { return v - v == 0.0f; }
static int gta_entity_teleport_compat(CPed *entity, float x, float y, float z); // LS:3487
static void SampForcedMove(CPed *me)
{
    float f[4];
    char mb[160];
    if (samp_ios_forced_take(0, f))
    {
        float gz = 0.0f;
        bool ok = SampFinite(f[0]) && SampFinite(f[1]) && SampFinite(f[2]);
        if (ok)
        {
            bool found = false;
            gz = CWorld::FindGroundZFor3DCoord(f[0], f[1], f[2], &found, NULL);
            ok = SampFinite(gz);
        }
        if (ok)
        {
            CVector p(f[0], f[1], gz + 1.5f);
            CColStore::RequestCollision(p, CGame::currArea);
            gta_entity_teleport_compat(me, p.x, p.y, p.z); // LS:36663
            snprintf(mb, sizeof(mb), "move: pos_find_z applied requested=(%.3f,%.3f,%.3f) ground_z=%.3f", f[0], f[1], f[2], gz);
        }
        else snprintf(mb, sizeof(mb), "move: pos_find_z not applied requested=(%.3f,%.3f,%.3f)", f[0], f[1], f[2]);
        SampCrumb(mb);
    }
    if (samp_ios_forced_take(1, f))
    {
        bool ok = SampFinite(f[0]) && SampFinite(f[1]) && SampFinite(f[2]);
        if (ok) me->SetMoveSpeed(f[0], f[1], f[2]);
        snprintf(mb, sizeof(mb), "move: player_velocity applied=%d velocity=(%.4f,%.4f,%.4f)", ok ? 1 : 0, f[0], f[1], f[2]);
        SampCrumb(mb);
    }
    if (samp_ios_forced_take(2, f))
    {
        CVehicle *cv = me->m_nPedFlags.bInVehicle ? me->m_pMyVehicle : NULL;
        int vid = cv ? SampVehIdOf(cv) : -1;
        if (vid >= 0)
        {
            if (g_sampPassEntryPending != 0u && // LS:36701
                vid == (int)g_sampPassEntryVehicleId) { // LS:36702
                g_sampPassEntryPending = 0u; // LS:36708
                g_sampPassEntrySeenSeated = 0u; // LS:36709
            } // LS:36714
            SampGiveTask(me, new CTaskComplexLeaveCar(cv, 0, 0, true, false));
            g_sampSrvEject = 1;
        }
        snprintf(mb, sizeof(mb), "move: remove_player_from_vehicle applied=%d vehicle=%d", vid >= 0 ? 1 : 0, vid);
        SampCrumb(mb);
    }
    if (samp_ios_forced_take(3, f))
    {
        CVehicle *cv = me->m_nPedFlags.bInVehicle ? me->m_pMyVehicle : NULL;
        int vid = cv ? SampVehIdOf(cv) : -1;
        int turn = (int)f[3];
        bool ok = vid >= 0 && turn >= 0 && turn <= 1 && SampFinite(f[0]) && SampFinite(f[1]) && SampFinite(f[2]);
        if (ok)
        {
            if (turn) cv->m_vecTurnSpeed = CVector(f[0], f[1], f[2]);
            else cv->SetMoveSpeed(f[0], f[1], f[2]);
        }
        snprintf(mb, sizeof(mb), "move: vehicle_velocity applied=%d vehicle=%d turn=%d velocity=(%.4f,%.4f,%.4f)", ok ? 1 : 0, vid, turn, f[0], f[1], f[2]);
        SampCrumb(mb);
    }
}
// STEP_CAM_V1 server-controlled camera. Each part is the libsamp code named, with the engine function the script command calls.
// RPC 157/158 (camera_rpc_compat_apply_pending): opcode 0925 = CCamera::InitialiseScriptableComponents, the attach and interpolate latches are cleared, then
//   015F = SetCamPositionForFixedMode(pos, 0,0,0) or 0160 = TakeControlNoEntity(point, switch style, 1) (COMMAND_POINT_CAMERA_AT_POINT also looks the ground up for z <= SCRIPT_FIND_GROUND_Z).
// attach to object (client_control_apply): every frame, 015F at the object's position. interpolate: lerp from -> to over the duration, 015F for position or 0160 style 2 for look at.
// spectate: every frame 0159 (POINT_CAMERA_AT_CHAR, mode 4, or 15 for mode 2, 14 for mode 3, style 2) for a player or 0158 (POINT_CAMERA_AT_CAR, mode 3 / 15 / 14) for a vehicle;
// toggled off it runs 02EB (RestoreWithJumpCut) and 0373 (SetCameraDirectlyBehindForFollowPed_CamOnAString).
static int g_camAttachOn = 0, g_camAttachObj = 0, g_camInterpOn = 0, g_camInterpPos = 0, g_camInterpMs = 0, g_specType = 0, g_specId = 0, g_specMode = 0;
static float g_camFrom[3], g_camTo[3];
static double g_camStart = 0.0;
static void SampCamPoint(float x, float y, float z, int style)
{
    if (z <= SCRIPT_FIND_GROUND_Z) z = CWorld::FindGroundZForCoord(x, y);
    TheCamera.TakeControlNoEntity(CVector(x, y, z), style, 1);
}
static void SampCameraCtl(CPed *me)
{
    int kind, a, b;
    float f[6];
    char cb[160];
    while (samp_ios_camq_take(&kind, &a, &b, f))
    {
        if (kind == 1 || kind == 2)
        {
            TheCamera.InitialiseScriptableComponents();
            g_camAttachOn = 0;
            g_camInterpOn = 0;
            if (kind == 1) TheCamera.SetCamPositionForFixedMode(CVector(f[0], f[1], f[2]), CVector(0.0f, 0.0f, 0.0f));
            else SampCamPoint(f[0], f[1], f[2], a);
            snprintf(cb, sizeof(cb), "camera_rpc: apply rpc=%d pos=(%.3f,%.3f,%.3f)", kind == 1 ? 157 : 158, f[0], f[1], f[2]);
            SampCrumb(cb);
        }
        else if (kind == 3) { g_camAttachObj = a; g_camAttachOn = 1; g_camInterpOn = 0; }
        else if (kind == 4)
        {
            g_camInterpPos = a;
            g_camInterpMs = b;
            memcpy(g_camFrom, f, 12);
            memcpy(g_camTo, f + 3, 12);
            g_camStart = SampMono();
            g_camInterpOn = 1;
            g_camAttachOn = 0;
        }
        else if (kind == 5)
        {
            g_spec = a;
            if (!a)
            {
                g_specType = 0;
                TheCamera.RestoreWithJumpCut();
                TheCamera.SetCameraDirectlyBehindForFollowPed_CamOnAString();
            }
            SampCrumb(a ? "spectate: on" : "spectate: off, camera restored");
        }
        else if (kind == 6 || kind == 7)
        {
            g_specId = a;
            g_specMode = b;
            g_specType = kind == 6 ? 1 : 2;
        }
        else if (kind == 8)
        {
            g_camAttachOn = 0; g_camInterpOn = 0;
            { char rb[64]; snprintf(rb, sizeof(rb), "restart: area reset was=%d", (int)CGame::currArea); SampCrumb(rb); } // PORT-ONLY VEHGMX_V1
            CGame::currArea = 0; // LS:37122 (04BB) VEHGMX_V1
            CStreaming::RemoveBuildingsNotInArea(0); // LS:37122
            me->SetAreaCode(0); // LS:37124 (0860, script11.cpp:976-979)
            me->m_pLastEntryExit = NULL; // LS:37124 (script11.cpp:981-983)
            if (me->IsPlayer()) { CEntryExitManager::ClearEntryExitStack(); CTimeCycle::StopExtraColour(false); } // LS:37124 (script11.cpp:984-988)
        }
        else if (kind == 9)
        {
            TheCamera.InitialiseScriptableComponents(); // LS:37116 SESSRESET_V1 (0925, script12.cpp:1404-1405)
            TheCamera.RestoreWithJumpCut(); // LS:37117 (02EB)
            TheCamera.SetCameraDirectlyBehindForFollowPed_CamOnAString(); // LS:37118 (0373)
            CWorld::Players[CWorld::PlayerInFocus].MakePlayerSafe(false, 10.0f); // LS:37119 (01B4)
            me->m_nPhysicalFlags.bCoorsFrozenByScript = false; // LS:37120 (04D7)
            CGame::currArea = 0; // LS:37122 (04BB)
            CStreaming::RemoveBuildingsNotInArea(0); // LS:37122
            me->SetAreaCode(0); // LS:37124 (0860, script11.cpp:976-979)
            me->m_pLastEntryExit = NULL; // LS:37124 (script11.cpp:981-983)
            if (me->IsPlayer()) { CEntryExitManager::ClearEntryExitStack(); CTimeCycle::StopExtraColour(false); } // LS:37124 (script11.cpp:984-988)
            g_camAttachOn = 0; g_camInterpOn = 0; // LS:37184-37187
            g_spec = 0; g_specType = 0; // LS:37228-37229
            g_specId = 0; g_specMode = 0; // LS:37230-37231
        }
    }
    if (g_camAttachOn && g_camAttachObj >= 0 && g_camAttachObj < 2000 && g_sampObj[g_camAttachObj])
    {
        CVector op = g_sampObj[g_camAttachObj]->GetPosition();
        TheCamera.SetCamPositionForFixedMode(op, CVector(0.0f, 0.0f, 0.0f));
    }
    if (g_camInterpOn)
    {
        float t = g_camInterpMs <= 0 ? 1.0f : (float)((SampMono() - g_camStart) * 1000.0) / (float)g_camInterpMs;
        bool finished = t >= 1.0f;
        if (finished) { t = 1.0f; g_camInterpOn = 0; }
        float v[3];
        for (int i = 0; i < 3; i++) v[i] = g_camFrom[i] + (g_camTo[i] - g_camFrom[i]) * t;
        if (g_camInterpPos) TheCamera.SetCamPositionForFixedMode(CVector(v[0], v[1], v[2]), CVector(0.0f, 0.0f, 0.0f));
        else SampCamPoint(v[0], v[1], v[2], 2);
        if (finished)
        {
            snprintf(cb, sizeof(cb), "client_control: camera_interpolate_complete %s=(%.3f,%.3f,%.3f)", g_camInterpPos ? "pos" : "look", v[0], v[1], v[2]);
            SampCrumb(cb);
        }
    }
    if (g_spec && g_specType == 1 && g_specId >= 0 && g_specId < 1000)
    {
        CPed *sp = g_sampPed[g_specId];
        int mode = g_specMode == 2 ? 15 : (g_specMode == 3 ? 14 : 4);
        if (sp) TheCamera.TakeControl(sp->IsPlayer() ? NULL : (CEntity *)sp, mode, 2, 1);
    }
    else if (g_spec && g_specType == 2 && g_specId >= 0 && g_specId < 2000)
    {
        CVehicle *sv = g_sampVeh[g_specId];
        int mode = g_specMode == 2 ? 15 : (g_specMode == 3 ? 14 : 3);
        if (sv) TheCamera.TakeControl(sv, mode, 2, 1);
    }
}
static int gta_entity_teleport_compat(CPed *entity, float x, float y, float z) // LS:40633
{ // LS:40633
    int method_called = 0; // LS:40634
    int direct_ok = 0; // LS:40635
    float actual_x = 0.0f; // LS:40636
    float actual_y = 0.0f; // LS:40637
    float actual_z = 0.0f; // LS:40638
    uint16_t model_index = 0; // LS:40642
    model_index = (uint16_t)entity->GetModelIndex(); // LS:40648
    if (model_index != 449u && model_index != 537u && model_index != 538u) // LS:40650
    { // LS:40650
        entity->Teleport(CVector(x, y, z), false); // LS:40655
        method_called = 1; // LS:40656
    } // LS:40658
    entity->GetMatrix().GetTranslate() = CVector(x, y, z); // LS:39667-39669
    entity->m_vecMoveSpeed.x = 0.0f; entity->m_vecMoveSpeed.y = 0.0f; entity->m_vecMoveSpeed.z = 0.0f; // LS:39670-39672
    direct_ok = 1; // LS:40666
    CVector actual = entity->GetPosition(); // LS:40667
    actual_x = actual.x; actual_y = actual.y; actual_z = actual.z; // LS:39883-39885
    if (__builtin_isfinite(actual_x) && __builtin_isfinite(actual_y) && __builtin_isfinite(actual_z)) // LS:39886
    { // LS:40667
        float dx = actual_x - x < 0.0f ? -(actual_x - x) : actual_x - x; // LS:40668
        float dy = actual_y - y < 0.0f ? -(actual_y - y) : actual_y - y; // LS:40669
        float dz = actual_z - z < 0.0f ? -(actual_z - z) : actual_z - z; // LS:40670
        if (dx > 1.0f || dy > 1.0f || dz > 1.0f) // LS:40671
        { // LS:40671
            char mb[384]; // LS:40672
            snprintf(mb, sizeof(mb), "mp_session_bridge: teleport matrix mismatch method=%d direct=%d target=(%.3f,%.3f,%.3f) " // LS:40672
                     "actual=(%.3f,%.3f,%.3f) delta=(%.3f,%.3f,%.3f)", // LS:40673
                     method_called, direct_ok, (double)x, (double)y, (double)z, (double)actual_x, // LS:40674
                     (double)actual_y, (double)actual_z, (double)dx, (double)dy, (double)dz); // LS:40675
            SampCrumb(mb); // LS:40672
        } // LS:40676
    } // LS:40677
    return (method_called || direct_ok) ? 1 : 0; // LS:40678
} // LS:40679
#define SAMP_GTA_MODEL_INFO_COUNT 20000u // LS:1183 ADAPT:src/Game/ModelInfo/ModelInfo.h:32
static int object_compat_model_plausible(int32_t model) { // LS:7524
  return model >= 0 && model < (int32_t)SAMP_GTA_MODEL_INFO_COUNT; // LS:7525
} // LS:7526
static uintptr_t object_compat_model_info_ptr(int32_t model) { // LS:7551
  if (!object_compat_model_plausible(model)) { // LS:7554
    return 0u; // LS:7555
  } // LS:7556
  return (uintptr_t)CModelInfo::GetModelInfo(model); // LS:7563 LS:7564 ADAPT:src/Game/ModelInfo/ModelInfo.h:102
} // LS:7565
#include <ctype.h> // PORT-ONLY SAMPIDX_V1
#include <fcntl.h> // PORT-ONLY SAMPIDX_V1 native file API (replaces LS:29464-29563 create_file_a/read_file/close_handle)
#include <math.h> // PORT-ONLY SAMPIDX_V1
#include <sys/stat.h> // PORT-ONLY SAMPIDX_V1
#include <unistd.h> // PORT-ONLY SAMPIDX_V1
#define SAMP_OBJECT_COMPAT_SAMP_MODEL_MIN 18631 // LS:963
#define SAMP_ASSET_NAME_BYTES 32u // LS:1198
#define SAMP_ASSET_IDE_FILE_MAX (1024u * 1024u) // LS:1200
#define SAMP_ASSET_IDE_SOURCE_SAMP 1u // LS:1211
#define SAMP_ASSET_IDE_SOURCE_CUSTOM 2u // LS:1212
#define SAMP_ASSET_IDE_SECTION_UNKNOWN 0u // LS:custom_asset_bulk_compat.h:7
#define SAMP_ASSET_IDE_SECTION_OBJS 1u // LS:custom_asset_bulk_compat.h:8
#define SAMP_ASSET_IDE_SECTION_TOBJ 2u // LS:custom_asset_bulk_compat.h:9
#define SAMP_ASSET_IDE_SECTION_ANIM 3u // LS:custom_asset_bulk_compat.h:10
typedef struct samp_asset_model_entry_compat { // LS:1968
  uint8_t present; // LS:1969
  uint8_t source; // LS:1970
  uint8_t section; // LS:1971
  uint8_t reserved; // LS:1972
  int32_t model_id; // LS:1973
  float draw_distance; // LS:1974
  uint32_t flags; // LS:1975
  char model_name[SAMP_ASSET_NAME_BYTES]; // LS:1976
  char txd_name[SAMP_ASSET_NAME_BYTES]; // LS:1977
  char anim_name[SAMP_ASSET_NAME_BYTES]; // LS:1978
} samp_asset_model_entry_compat; // LS:1979
static samp_asset_model_entry_compat g_sampAssetModels[SAMP_GTA_MODEL_INFO_COUNT]; // LS:3221 ADAPT static storage replaces g_runtime member, 112 bytes x 20000 = 2.24 MB
static int32_t g_sampAssetModelOrder[SAMP_GTA_MODEL_INFO_COUNT]; // LS:3222 ADAPT static storage replaces g_runtime member (LONG -> int32_t), 80 KB
static int32_t g_sampAssetIndexBuilt; // LS:3071 ADAPT plain variable, no Interlocked, no lock
static int32_t g_sampAssetModelCount; // LS:3072
static int32_t g_sampAssetModelOrderCount; // LS:3073
static int32_t g_sampAssetCustomModelCount; // LS:3074
static char *samp_asset_trim_inplace_compat(char *text) { // LS:29406
  char *end = NULL; // LS:29407
  if (text == NULL) { // LS:29409
    return NULL; // LS:29410
  } // LS:29411
  while (*text != '\0' && isspace((unsigned char)*text)) { // LS:29412
    ++text; // LS:29413
  } // LS:29414
  end = text + strlen(text); // LS:29415
  while (end > text && isspace((unsigned char)end[-1])) { // LS:29416
    --end; // LS:29417
  } // LS:29418
  *end = '\0'; // LS:29419
  return text; // LS:29420
} // LS:29421
static void samp_asset_copy_name_compat(char *out, size_t out_size, const char *in) { // LS:29423
  size_t i = 0u; // LS:29424
  const char *trimmed = in; // LS:29425
  char scratch[128]; // LS:29426
  if (out == NULL || out_size == 0u) { // LS:29428
    return; // LS:29429
  } // LS:29430
  out[0] = '\0'; // LS:29431
  if (in == NULL) { // LS:29432
    return; // LS:29433
  } // LS:29434
  snprintf(scratch, sizeof(scratch), "%s", in); // LS:29436
  trimmed = samp_asset_trim_inplace_compat(scratch); // LS:29437
  while (trimmed != NULL && trimmed[i] != '\0' && i + 1u < out_size) { // LS:29438
    out[i] = (char)tolower((unsigned char)trimmed[i]); // LS:29439
    ++i; // LS:29440
  } // LS:29441
  out[i] = '\0'; // LS:29442
} // LS:29443
static int samp_asset_name_equal_compat(const char *a, const char *b) { // LS:29445
  unsigned char ca = 0u; // LS:29446
  unsigned char cb = 0u; // LS:29447
  if (a == NULL || b == NULL) { // LS:29449
    return 0; // LS:29450
  } // LS:29451
  while (*a != '\0' && *b != '\0') { // LS:29452
    ca = (unsigned char)tolower((unsigned char)*a); // LS:29453
    cb = (unsigned char)tolower((unsigned char)*b); // LS:29454
    if (ca != cb) { // LS:29455
      return 0; // LS:29456
    } // LS:29457
    ++a; // LS:29458
    ++b; // LS:29459
  } // LS:29460
  return *a == '\0' && *b == '\0'; // LS:29461
} // LS:29462
#define SAMP_ASSET_IMG_INDEX_MAX 8192u // LS:1199
#define SAMP_ASSET_ARCHIVE_UNKNOWN 0u // LS:1206
#define SAMP_ASSET_ARCHIVE_SAMP_IMG 1u // LS:1207
#define SAMP_ASSET_ARCHIVE_CUSTOM_IMG 2u // LS:1208
#define SAMP_ASSET_ARCHIVE_SAMPCOL_IMG 3u // LS:1209
typedef struct samp_asset_img_entry_compat { // LS:1981
  uint8_t present; // LS:1982
  uint8_t archive; // LS:1983
  uint16_t reserved; // LS:1984
  uint32_t offset_sectors; // LS:1985
  uint32_t size_sectors; // LS:1986
  char name[SAMP_ASSET_NAME_BYTES]; // LS:1987
} samp_asset_img_entry_compat; // LS:1988
static int32_t g_sampAssetImgEntryCount; // LS:3075 ADAPT:static storage replaces g_runtime member (LONG -> int32_t), no engine file
static int32_t g_sampAssetColEntryCount; // LS:3076 ADAPT:static storage replaces g_runtime member (LONG -> int32_t), no engine file
static samp_asset_img_entry_compat g_sampAssetImgEntries[SAMP_ASSET_IMG_INDEX_MAX]; // LS:3223 ADAPT:static storage replaces g_runtime member, 44 bytes x 8192 = 352 KB, no engine file
static void samp_asset_register_img_entry_compat(uint8_t archive, uint32_t offset_sectors, uint32_t size_sectors, // LS:29761
                                                 const char *name) { // LS:29762
  int32_t index = g_sampAssetImgEntryCount; // LS:29763 ADAPT:g_runtime member -> static, LONG -> int32_t, no engine file
  samp_asset_img_entry_compat *entry = NULL; // LS:29764
  if (name == NULL || *name == '\0') { // LS:29766
    return; // LS:29767
  } // LS:29768
  if (index < 0 || index >= (int32_t)SAMP_ASSET_IMG_INDEX_MAX) { // LS:29769 ADAPT:LONG -> int32_t cast, no engine file
    return; // LS:29770
  } // LS:29771
  entry = &g_sampAssetImgEntries[index]; // LS:29772 ADAPT:g_runtime member -> static, no engine file
  memset(entry, 0, sizeof(*entry)); // LS:29773
  entry->present = 1u; // LS:29774
  entry->archive = archive; // LS:29775
  entry->offset_sectors = offset_sectors; // LS:29776
  entry->size_sectors = size_sectors; // LS:29777
  samp_asset_copy_name_compat(entry->name, sizeof(entry->name), name); // LS:29778
  ++g_sampAssetImgEntryCount; // LS:29779 ADAPT:g_runtime member -> static, no engine file
  if (archive == SAMP_ASSET_ARCHIVE_SAMPCOL_IMG) { // LS:29780
    ++g_sampAssetColEntryCount; // LS:29781 ADAPT:g_runtime member -> static, no engine file
  } // LS:29782
} // LS:29783
static int samp_asset_build_path_compat(const char *relative_path, char *out_path, size_t out_path_size) { // PORT-ONLY replaces build_module_relative_path LS:29286-29302
  const char *root = CFileMgr::GetRootDirectory(); // ENGINE:src/Game/Core/FileMgr.h:51 (getcwd at start + trailing backslash, FileMgr.cpp:26-30)
  size_t len = 0u;
  int written = 0;
  if (relative_path == NULL || *relative_path == '\0' || out_path == NULL || out_path_size == 0u) { // LS:29289
    return 0; // LS:29290
  } // LS:29291
  if (root == NULL || *root == '\0') { // LS:29292 (module_dir empty)
    return 0; // LS:29293
  } // LS:29294
  len = strlen(root);
  while (len > 0u && (root[len - 1u] == '\\' || root[len - 1u] == '/')) --len; // PORT-ONLY drop the engine's trailing backslash
  written = snprintf(out_path, out_path_size, "%.*s/%s", (int)len, root, relative_path); // LS:29296
  if (written <= 0 || (size_t)written >= out_path_size) { // LS:29297
    out_path[0] = '\0'; // LS:29298
    return 0; // LS:29299
  } // LS:29300
  return 1; // LS:29301
} // LS:29302
static int samp_asset_read_exact_compat(int handle, void *buffer, uint32_t bytes) { // LS:29464 ADAPT HANDLE -> fd
  uint32_t total = 0u; // LS:29465
  if (handle < 0 || buffer == NULL) { // LS:29467
    return 0; // LS:29468
  } // LS:29469
  while (total < bytes) { // LS:29470
    ssize_t got = read(handle, (uint8_t *)buffer + total, bytes - total); // LS:29472-29473 ADAPT read_file -> read(2)
    if (got <= 0) { // LS:29474-29475
      return 0; // LS:29476
    } // LS:29477
    total += (uint32_t)got; // LS:29478
  } // LS:29479
  return 1; // LS:29480
} // LS:29481
static int samp_asset_open_read_compat(const char *label, const char *relative_path, int *out_handle, char *out_path, size_t out_path_size) { // LS:29483
  char path[1024]; // LS:29485 ADAPT MAX_PATH
  int handle = -1; // LS:29486
  if (out_handle == NULL) { // LS:29488
    return 0; // LS:29489
  } // LS:29490
  *out_handle = -1; // LS:29491
  if (label == NULL || relative_path == NULL || !samp_asset_build_path_compat(relative_path, path, sizeof(path))) { // LS:29492-29495
    return 0; // LS:29496
  } // LS:29497
  handle = open(path, O_RDONLY); // LS:29499 ADAPT create_file_a(GENERIC_READ, OPEN_EXISTING) -> open(2)
  if (handle < 0) { // LS:29500
    return 0; // LS:29501 runtime_tracef 29501-29503 NOT COPIED
  } // LS:29504
  if (out_path != NULL && out_path_size != 0u) { // LS:29507
    snprintf(out_path, out_path_size, "%s", path); // LS:29508
  } // LS:29509
  *out_handle = handle; // LS:29510
  return 1; // LS:29511
} // LS:29512
static int samp_asset_read_text_file_compat(const char *label, const char *relative_path, uint8_t **out_data, uint32_t *out_size) { // LS:29513
  char path[1024]; // LS:29515 ADAPT MAX_PATH
  int handle = -1; // LS:29516
  struct stat st; // LS:29517-29518 ADAPT size_high/size_low -> fstat
  uint32_t size_low = 0u; // LS:29518
  uint8_t *buffer = NULL; // LS:29519
  if (out_data == NULL || out_size == NULL) { // LS:29521
    return 0; // LS:29522
  } // LS:29523
  *out_data = NULL; // LS:29524
  *out_size = 0u; // LS:29525
  if (!samp_asset_open_read_compat(label, relative_path, &handle, path, sizeof(path))) { // LS:29526
    return 0; // LS:29527
  } // LS:29528
  if (fstat(handle, &st) != 0 || st.st_size < 0 || (unsigned long long)st.st_size > (unsigned long long)SAMP_ASSET_IDE_FILE_MAX) { // LS:29535-29536 ADAPT GetFileSize error/high/limit -> fstat, 1 MB limit kept
    close(handle); // LS:29540 ADAPT close_handle (text skipped log 29537-29539 NOT COPIED)
    return 0; // LS:29541
  } // LS:29542
  size_low = (uint32_t)st.st_size; // LS:29534
  buffer = (uint8_t *)calloc((size_t)size_low + 1u, 1u); // LS:29544 ADAPT HeapAlloc(HEAP_ZERO_MEMORY) -> calloc
  if (buffer == NULL) { // LS:29545
    close(handle); // LS:29547
    return 0; // LS:29548
  } // LS:29549
  if (size_low != 0u && !samp_asset_read_exact_compat(handle, buffer, size_low)) { // LS:29551
    free(buffer); // LS:29555 ADAPT HeapFree (read failed log 29552-29554 NOT COPIED)
    close(handle); // LS:29556
    return 0; // LS:29557
  } // LS:29558
  close(handle); // LS:29560
  buffer[size_low] = '\0'; // LS:29561
  *out_data = buffer; // LS:29562
  *out_size = size_low; // LS:29563
  return 1; // LS:29564
} // LS:29563
static void samp_asset_strip_comment_compat(char *line) { // LS:29565
  char *hash = NULL; // LS:29566
  char *slash = NULL; // LS:29567
  char *comment = NULL; // LS:29568
  if (line == NULL) { // LS:29570
    return; // LS:29571
  } // LS:29572
  hash = strchr(line, '#'); // LS:29573
  slash = strstr(line, "//"); // LS:29574
  if (hash != NULL && slash != NULL) { // LS:29575
    comment = hash < slash ? hash : slash; // LS:29576
  } else { // LS:29577
    comment = hash != NULL ? hash : slash; // LS:29578
  } // LS:29579
  if (comment != NULL) { // LS:29580
    *comment = '\0'; // LS:29581
  } // LS:29582
} // LS:29583
static int samp_asset_next_csv_token_compat(char **cursor, char *out, size_t out_size) { // LS:29585
  char *start = NULL; // LS:29586
  char *end = NULL; // LS:29587
  char *trimmed = NULL; // LS:29588
  if (cursor == NULL || *cursor == NULL || out == NULL || out_size == 0u) { // LS:29590
    return 0; // LS:29591
  } // LS:29592
  start = *cursor; // LS:29593
  if (*start == '\0') { // LS:29594
    return 0; // LS:29595
  } // LS:29596
  end = strchr(start, ','); // LS:29597
  if (end != NULL) { // LS:29598
    *end = '\0'; // LS:29599
    *cursor = end + 1; // LS:29600
  } else { // LS:29601
    *cursor = start + strlen(start); // LS:29602
  } // LS:29603
  trimmed = samp_asset_trim_inplace_compat(start); // LS:29605
  snprintf(out, out_size, "%s", trimmed != NULL ? trimmed : ""); // LS:29606
  return 1; // LS:29607
} // LS:29608
static void samp_asset_register_ide_line_compat(const char *label, uint8_t source, uint8_t section, char *line) { // LS:29610
  char *cursor = line; // LS:29611
  char id_token[32]; // LS:29612
  char model_token[128]; // LS:29613
  char txd_token[128]; // LS:29614
  char anim_token[128]; // LS:29615
  char draw_token[32]; // LS:29616
  char flags_token[32]; // LS:29617
  char *endptr = NULL; // LS:29618
  long model_id = 0; // LS:29619
  double draw_distance = 0.0; // LS:29620
  unsigned long flags = 0ul; // LS:29621
  samp_asset_model_entry_compat *entry = NULL; // LS:29622
  int was_present = 0; // LS:29623
  (void)label; // PORT-ONLY label was only used by the NOT COPIED trace logs
  if (line == NULL || section == SAMP_ASSET_IDE_SECTION_UNKNOWN) { // LS:29625
    return; // LS:29626
  } // LS:29627
  if (!samp_asset_next_csv_token_compat(&cursor, id_token, sizeof(id_token)) || // LS:29628
      !samp_asset_next_csv_token_compat(&cursor, model_token, sizeof(model_token)) || // LS:29629
      !samp_asset_next_csv_token_compat(&cursor, txd_token, sizeof(txd_token))) { // LS:29630
    return; // LS:29631
  } // LS:29632
  endptr = NULL; // LS:29634
  model_id = strtol(id_token, &endptr, 10); // LS:29635
  if (endptr == id_token || model_id < 0 || model_id >= (long)SAMP_GTA_MODEL_INFO_COUNT) { // LS:29636
    return; // LS:29637
  } // LS:29638
  anim_token[0] = '\0'; // LS:29640
  if (section == SAMP_ASSET_IDE_SECTION_ANIM && // LS:29641
      !samp_asset_next_csv_token_compat(&cursor, anim_token, sizeof(anim_token))) { // LS:29642
    return; // LS:29643
  } // LS:29644
  if (section == SAMP_ASSET_IDE_SECTION_OBJS || section == SAMP_ASSET_IDE_SECTION_ANIM) { // LS:29645
    if (samp_asset_next_csv_token_compat(&cursor, draw_token, sizeof(draw_token))) { // LS:29646
      endptr = NULL; // LS:29647
      draw_distance = strtod(draw_token, &endptr); // LS:29648
      if (endptr == draw_token || !isfinite(draw_distance) || draw_distance < 0.0) { // LS:29649
        draw_distance = 0.0; // LS:29650
      } // LS:29651
    } // LS:29652
    if (samp_asset_next_csv_token_compat(&cursor, flags_token, sizeof(flags_token))) { // LS:29653
      endptr = NULL; // LS:29654
      flags = strtoul(flags_token, &endptr, 0); // LS:29655
      if (endptr == flags_token) { // LS:29656
        flags = 0ul; // LS:29657
      } // LS:29658
    } // LS:29659
  } // LS:29660
  entry = &g_sampAssetModels[model_id]; // LS:29662 ADAPT g_runtime.samp_asset_models -> static array
  was_present = entry->present != 0u; // LS:29663
  memset(entry, 0, sizeof(*entry)); // LS:29664
  entry->present = 1u; // LS:29665
  entry->source = source; // LS:29666
  entry->section = section; // LS:29667
  entry->model_id = (int32_t)model_id; // LS:29668
  entry->draw_distance = (float)draw_distance; // LS:29669
  entry->flags = (uint32_t)flags; // LS:29670
  samp_asset_copy_name_compat(entry->model_name, sizeof(entry->model_name), model_token); // LS:29671
  samp_asset_copy_name_compat(entry->txd_name, sizeof(entry->txd_name), txd_token); // LS:29672
  samp_asset_copy_name_compat(entry->anim_name, sizeof(entry->anim_name), anim_token); // LS:29673
  if (!was_present) { // LS:29675
    int32_t order_index = g_sampAssetModelOrderCount; // LS:29676
    if (order_index >= 0 && order_index < (int32_t)SAMP_GTA_MODEL_INFO_COUNT) { // LS:29678
      g_sampAssetModelOrder[order_index] = (int32_t)model_id; // LS:29679
      g_sampAssetModelOrderCount = order_index + 1; // LS:29680
    } // LS:29681 else-branch order_overflow log 29682-29686 NOT COPIED
    ++g_sampAssetModelCount; // LS:29687
    if (object_compat_model_plausible((int32_t)model_id)) { // LS:29688
      ++g_sampAssetCustomModelCount; // LS:29689
    } // LS:29690
  } // LS:29691 empty model_name log 29692-29694 NOT COPIED
} // LS:29696
static void samp_asset_parse_ide_compat(const char *label, const char *relative_path, uint8_t source) { // LS:29698
  uint8_t *data = NULL; // LS:29699
  uint32_t size = 0u; // LS:29700
  char *cursor = NULL; // LS:29701
  uint8_t section = SAMP_ASSET_IDE_SECTION_UNKNOWN; // LS:29702
  if (!samp_asset_read_text_file_compat(label, relative_path, &data, &size)) { // LS:29706
    return; // LS:29707
  } // LS:29708
  cursor = (char *)data; // LS:29710
  while (cursor != NULL && *cursor != '\0') { // LS:29711
    char *line = cursor; // LS:29712
    char *next = strchr(cursor, '\n'); // LS:29713
    char *trimmed = NULL; // LS:29714
    char lower[32]; // LS:29715
    if (next != NULL) { // LS:29717
      *next = '\0'; // LS:29718
      cursor = next + 1; // LS:29719
    } else { // LS:29720
      cursor = NULL; // LS:29721
    } // LS:29722
    samp_asset_strip_comment_compat(line); // LS:29724
    trimmed = samp_asset_trim_inplace_compat(line); // LS:29725
    if (trimmed == NULL || *trimmed == '\0') { // LS:29726
      continue; // LS:29727
    } // LS:29728
    samp_asset_copy_name_compat(lower, sizeof(lower), trimmed); // LS:29730
    if (strcmp(lower, "objs") == 0) { // LS:29731
      section = SAMP_ASSET_IDE_SECTION_OBJS; // LS:29732
      continue; // LS:29733
    } // LS:29734
    if (strcmp(lower, "tobj") == 0) { // LS:29735
      section = SAMP_ASSET_IDE_SECTION_TOBJ; // LS:29736
      continue; // LS:29737
    } // LS:29738
    if (strcmp(lower, "anim") == 0) { // LS:29739
      section = SAMP_ASSET_IDE_SECTION_ANIM; // LS:29740
      continue; // LS:29741
    } // LS:29742
    if (strcmp(lower, "end") == 0) { // LS:29743
      section = SAMP_ASSET_IDE_SECTION_UNKNOWN; // LS:29744
      continue; // LS:29745
    } // LS:29746
    if (section == SAMP_ASSET_IDE_SECTION_OBJS || section == SAMP_ASSET_IDE_SECTION_TOBJ || // LS:29747
        section == SAMP_ASSET_IDE_SECTION_ANIM) { // LS:29748
      samp_asset_register_ide_line_compat(label, source, section, trimmed); // LS:29749
    } // LS:29750
  } // LS:29751 summary log 29753-29757 NOT COPIED, line_count/parsed_before only fed that log
  free(data); // LS:29758 ADAPT HeapFree
} // LS:29759
#define SAMP_ASSET_IMG_DIR_ENTRY_BYTES 32u // LS:1201
#define SAMP_ASSET_IMG_NAME_BYTES 24u // LS:1202
static uint32_t samp_asset_read_le32_compat(const uint8_t *data) { // LS:29361
  if (data == NULL) { // LS:29362
    return 0u; // LS:29363
  } // LS:29364
  return (uint32_t)data[0] | ((uint32_t)data[1] << 8) | ((uint32_t)data[2] << 16) | // LS:29365
         ((uint32_t)data[3] << 24); // LS:29366
} // LS:29367
static void samp_asset_parse_img_compat(const char *label, const char *relative_path, uint8_t archive) { // LS:29785
  char path[1024]; // LS:29786 ADAPT:MAX_PATH -> 1024 as in samp_asset_open_read_compat, no engine file
  int handle = -1; // LS:29787 ADAPT:HANDLE/INVALID_HANDLE_VALUE -> int fd/-1, no engine file
  uint8_t header[8]; // LS:29788
  uint32_t entry_count = 0u; // LS:29789
  uint32_t i = 0u; // LS:29790
  uint32_t added = 0u; // LS:29791
  int truncated = 0; // LS:29792
  if (!samp_asset_open_read_compat(label, relative_path, &handle, path, sizeof(path))) { // LS:29794
    return; // LS:29795
  } // LS:29796
  if (!samp_asset_read_exact_compat(handle, header, sizeof(header)) || memcmp(header, "VER2", 4u) != 0) { // LS:29800
    close(handle); // LS:29803 ADAPT:close_handle shim -> close(2), no engine file (trace 29801-29802 NOT COPIED)
    return; // LS:29804
  } // LS:29805
  entry_count = samp_asset_read_le32_compat(header + 4u); // LS:29807
  if (entry_count > 65536u) { // LS:29808
    close(handle); // LS:29811 ADAPT:close_handle shim -> close(2), no engine file (trace 29809-29810 NOT COPIED)
    return; // LS:29812
  } // LS:29813
  for (i = 0u; i < entry_count; ++i) { // LS:29815
    uint8_t raw[SAMP_ASSET_IMG_DIR_ENTRY_BYTES]; // LS:29816
    char raw_name[SAMP_ASSET_IMG_NAME_BYTES + 1u]; // LS:29817
    uint32_t before = (uint32_t)g_sampAssetImgEntryCount; // LS:29818 ADAPT:g_runtime member -> static, no engine file
    uint32_t offset_sectors = 0u; // LS:29819
    uint32_t size_sectors = 0u; // LS:29820
    if (!samp_asset_read_exact_compat(handle, raw, sizeof(raw))) { // LS:29822 (trace 29823-29824 NOT COPIED)
      break; // LS:29825
    } // LS:29826
    memcpy(raw_name, raw + 8u, SAMP_ASSET_IMG_NAME_BYTES); // LS:29827
    raw_name[SAMP_ASSET_IMG_NAME_BYTES] = '\0'; // LS:29828
    offset_sectors = samp_asset_read_le32_compat(raw); // LS:29829
    size_sectors = samp_asset_read_le32_compat(raw + 4u); // LS:29832
    if (g_sampAssetImgEntryCount < (int32_t)SAMP_ASSET_IMG_INDEX_MAX) { // LS:29833 ADAPT:g_runtime member -> static, LONG -> int32_t, no engine file
      samp_asset_register_img_entry_compat(archive, offset_sectors, size_sectors, raw_name); // LS:29834
      if ((uint32_t)g_sampAssetImgEntryCount != before) { // LS:29835 ADAPT:g_runtime member -> static, no engine file
        ++added; // LS:29836
      } // LS:29837
    } else { // LS:29838
      truncated = 1; // LS:29839
    } // LS:29840
  } // LS:29841
  close(handle); // LS:29847 ADAPT:close_handle shim -> close(2), no engine file (trace 29843-29846 NOT COPIED)
} // LS:29848
static const samp_asset_model_entry_compat *samp_asset_model_lookup_compat(int32_t model) { // LS:29850
  if (model < 0 || model >= (int32_t)SAMP_GTA_MODEL_INFO_COUNT) { // LS:29851
    return NULL; // LS:29852
  } // LS:29853
  if (g_sampAssetModels[model].present == 0u) { // LS:29854
    return NULL; // LS:29855
  } // LS:29856
  return &g_sampAssetModels[model]; // LS:29857
} // LS:29858
static void samp_asset_index_build_compat(void) { // LS:32078 ADAPT IDE and IMG parse; 32091 blocked-models memset and 32104-32110 NOT COPIED
  if (g_sampAssetIndexBuilt != 0) { // LS:32079 ADAPT InterlockedCompareExchange -> plain variable
    return; // LS:32080
  } // LS:32081
  g_sampAssetIndexBuilt = 1; // LS:32079
  memset(g_sampAssetModels, 0, sizeof(g_sampAssetModels)); // LS:32088
  memset(g_sampAssetModelOrder, 0, sizeof(g_sampAssetModelOrder)); // LS:32089
  memset(g_sampAssetImgEntries, 0, sizeof(g_sampAssetImgEntries)); // LS:32090 ADAPT:g_runtime member -> static g_sampAssetImgEntries, no engine file
  g_sampAssetModelCount = 0; // LS:32092
  g_sampAssetModelOrderCount = 0; // LS:32093
  g_sampAssetCustomModelCount = 0; // LS:32094
  g_sampAssetImgEntryCount = 0; // LS:32095 ADAPT:g_runtime member -> static, no engine file
  g_sampAssetColEntryCount = 0; // LS:32096 ADAPT:g_runtime member -> static, no engine file
  samp_asset_parse_ide_compat("samp_ide", "SAMP/SAMP.ide", SAMP_ASSET_IDE_SOURCE_SAMP); // LS:32098 ADAPT path "SAMP\\samp.IDE" -> on-disk name under the game data folder
  samp_asset_parse_ide_compat("custom_ide", "SAMP/CUSTOM.ide", SAMP_ASSET_IDE_SOURCE_CUSTOM); // LS:32099 ADAPT path "SAMP\\custom.IDE" -> on-disk name
  samp_asset_parse_img_compat("samp_img", "SAMP/SAMP.img", SAMP_ASSET_ARCHIVE_SAMP_IMG); // LS:32100 ADAPT path "SAMP\\SAMP.IMG" -> on-disk name (screenshot: SAMP.img)
  samp_asset_parse_img_compat("custom_img", "SAMP/custom.img", SAMP_ASSET_ARCHIVE_CUSTOM_IMG); // LS:32101 ADAPT path "SAMP\\CUSTOM.IMG" -> on-disk name (screenshot: custom.img)
  samp_asset_parse_img_compat("sampcol_img", "SAMP/SAMPCOL.img", SAMP_ASSET_ARCHIVE_SAMPCOL_IMG); // LS:32102 ADAPT path "SAMP\\SAMPCOL.IMG" -> on-disk name (screenshot: SAMPCOL.img)
} // LS:32111 summary log and samp_asset_log_* calls 32104-32110 NOT COPIED
static int samp_asset_model_is_indexed_compat(int32_t model) { // LS:29882
  if (!object_compat_model_plausible(model)) { // LS:29883
    return 0; // LS:29884
  } // LS:29885
  if (g_sampAssetIndexBuilt == 0) { // LS:29886 ADAPT InterlockedCompareExchange -> plain read
    samp_asset_index_build_compat(); // LS:29887
  } // LS:29888
  return samp_asset_model_lookup_compat(model) != NULL; // LS:29889
} // LS:29890
static const samp_asset_img_entry_compat *samp_asset_find_img_entry_compat(const char *name) { // LS:29892
  int32_t count = g_sampAssetImgEntryCount; // LS:29893 ADAPT:LONG -> int32_t, g_runtime member -> static, no engine file
  int32_t i = 0; // LS:29894 ADAPT:LONG -> int32_t
  if (name == NULL || *name == '\0' || count <= 0) { // LS:29896
    return NULL; // LS:29897
  } // LS:29898
  if (count > (int32_t)SAMP_ASSET_IMG_INDEX_MAX) { // LS:29899 ADAPT:LONG -> int32_t (cast)
    count = (int32_t)SAMP_ASSET_IMG_INDEX_MAX; // LS:29900 ADAPT:LONG -> int32_t (cast)
  } // LS:29901
  for (i = 0; i < count; ++i) { // LS:29902
    const samp_asset_img_entry_compat *entry = &g_sampAssetImgEntries[i]; // LS:29903 ADAPT:g_runtime member -> static, no engine file
    if (entry->present != 0u && samp_asset_name_equal_compat(entry->name, name)) { // LS:29904
      return entry; // LS:29905
    } // LS:29906
  } // LS:29907
  return NULL; // LS:29908
} // LS:29909
static int object_compat_is_samp_custom_range_model(int32_t model) { // LS:7528
  return model >= SAMP_OBJECT_COMPAT_SAMP_MODEL_MIN && model < (int32_t)SAMP_GTA_MODEL_INFO_COUNT; // LS:7529
} // LS:7530
static int object_compat_is_samp_custom_model(int32_t model) { // LS:7536
  if (!object_compat_model_plausible(model)) { // LS:7537
    return 0; // LS:7538
  } // LS:7539
  if (object_compat_is_samp_custom_range_model(model)) { // LS:7540
    return 1; // LS:7541
  } // LS:7542
  return samp_asset_model_is_indexed_compat(model); // LS:7548 comment 7543-7547 (PROBE_TRACE + OBSERVED_037 + TODO_VERIFY) reported in the MAP
} // LS:7549
static int object_compat_model_available(int32_t model) { // LS:7740
  CBaseModelInfo *model_info = (CBaseModelInfo *)object_compat_model_info_ptr(model); // LS:7741 ADAPT uintptr_t -> engine pointer (object_compat_model_info_ptr returns the accessor value)
  if (model_info == NULL) { // LS:7744
    return 0; // LS:7745
  } // LS:7746
  if (!object_compat_is_samp_custom_model(model)) { // LS:7747
    return 1; // LS:7748
  } // LS:7749
  return model_info->GetHashKey() != 0u; // LS:7750-7754 ADAPT memory_is_readable_compat probe (VirtualQuery) SKIPPED; memcpy at offset 4 -> GetHashKey() BaseModelInfo.h:76
} // LS:7755
static void gta_streaming_request_model_compat(int32_t model_id, int32_t flags) { // LS:38873
  typedef void(*gta_streaming_request_model_fn)(int32_t, int32_t); // LS:38874 ADAPT:src/Game/Renderer/Streaming.h:177
  gta_streaming_request_model_fn request_model = // LS:38875
      (gta_streaming_request_model_fn)CStreaming::RequestModel; // LS:38876 ADAPT:src/Game/Renderer/streaming.cpp:778
  uintptr_t model_info = 0u; // LS:38877
  if (model_id < 0) { // LS:38879
    return; // LS:38880
  } // LS:38881
  model_info = object_compat_model_info_ptr(model_id); // LS:38882
  if (model_info == 0u) { // LS:38883
    return; // LS:38887
  } // LS:38888
  request_model(model_id, flags); // LS:38889
} // LS:38890
#include "../IOP/cdstream/CdStream.h" // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
#include "../ModelInfo/ModelInfo.h" // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
#include "../Buildings/Building.h" // PORT-ONLY WORLDDIAG_V1 POOLINC_V1 ENGINE:src/Game/Templates/Pool.h:27
#include "Dummy.h" // PORT-ONLY WORLDDIAG_V1 POOLINC_V1 ENGINE:src/Game/Templates/Pool.h:27
#include "EntryInfoNode.h" // PORT-ONLY WORLDDIAG_V1 POOLINC_V1 ENGINE:src/Game/Templates/Pool.h:27
extern int32 gRadarTextures[]; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
static int SampStat(int32 id) { return (id >= 0 && id < NUM_RESOURCE_IDS) ? (int)CStreaming::ms_aInfoForModel[id].GetStatus() : -1; } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
static void SampDescId(const char *tg, int32 id) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
{ // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    char b[220]; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    CStreamingInfo &si = CStreaming::ms_aInfoForModel[id]; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int txd = -1, anim = -1; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    CBaseModelInfo *mi = id < RESOURCE_ID_TXD ? CModelInfo::GetModelInfo(id) : NULL; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    if (mi) { txd = mi->GetTexDictionary(); anim = mi->GetAnimFileIndex(); } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    snprintf(b, sizeof(b), "%s id=%d st=%d fl=%02x size=%u posn=%08x mi=%d txd=%d/st%d anim=%d/st%d", tg, (int)id, (int)si.GetStatus(), (unsigned)si.GetFlags(), (unsigned)si.GetCdSize(), (unsigned)si.GetCdPosn(), mi ? 1 : 0, txd, txd >= 0 ? SampStat(txd + RESOURCE_ID_TXD) : -1, anim, anim >= 0 ? SampStat(anim + RESOURCE_ID_IFP) : -1); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
} // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
static void SampDiagOnce() // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
{ // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    char b[220]; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int i = 0; i < NUM_STREAMING_FILES; i++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        snprintf(b, sizeof(b), "sd_file: %d name=%.40s register=%d", i, CStreaming::SampFile(i).m_name, (int)CStreaming::SampFile(i).m_bRegister); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int i = 0; i < MAX_CDIMAGES; i++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        if (gCdImageNames[i][0]) { snprintf(b, sizeof(b), "sd_img: %d %.63s", i, gCdImageNames[i]); SampCrumb(b); } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int noMi = 0, noCd = 0; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int32 id = 0; id < RESOURCE_ID_TXD; id++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        uint32 sz = CStreaming::ms_aInfoForModel[id].GetCdSize(); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        if (sz && !CModelInfo::GetModelInfo(id)) noMi++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        if (!sz && CModelInfo::GetModelInfo(id)) noCd++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    snprintf(b, sizeof(b), "sd_models: cd_without_modelinfo=%d modelinfo_without_cd=%d", noMi, noCd); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    static const int peds[] = { 0, 1, 2, 7, 8, 42, 65, 101, 217 }; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int k = 0; k < (int)(sizeof(peds) / sizeof(peds[0])); k++) SampDescId("sd_ped:", peds[k]); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
} // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
static void SampStreamDiag(CPed *me) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
{ // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    char b[400]; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    static bool once = false; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    if (!once) { once = true; SampDiagOnce(); } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int32 o[5]; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    CStreaming::SampState(o); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    const unsigned int *cd = SampCdStats(); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    const uint32 *cv = CStreaming::SampConvStats(); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    snprintf(b, sizeof(b), "sd_gen: prio=%d big=%d cherr=%d bufsec=%d mem=%d/%u lastPrioModel=%d", (int)o[0], (int)o[1], (int)o[2], (int)o[3], (int)o[4], (unsigned)CStreaming::ms_memoryAvailable, (int)*CStreaming::SampPrioModel()); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    snprintf(b, sizeof(b), "sd_cd: sub=%u done=%u err=%u short=%u errno=%u busy=%u shortAt=%u shortWant=%u", cd[0], cd[1], cd[2], cd[3], cd[4], cd[5], cd[6], cd[7]); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    snprintf(b, sizeof(b), "sd_conv: ok=%u fail=%u lastfail=%u,%u,%u,%u,%u,%u,%u,%u", (unsigned)cv[0], (unsigned)cv[1], (unsigned)cv[2], (unsigned)cv[3], (unsigned)cv[4], (unsigned)cv[5], (unsigned)cv[6], (unsigned)cv[7], (unsigned)cv[8], (unsigned)cv[9]); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int ch = 0; ch < NUM_STREAMING_CHANNELS; ch++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        const CStreaming::StreamChannel &c = CStreaming::SampChannel(ch); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        int n = snprintf(b, sizeof(b), "sd_ch%d: st=%d time=%d start=%08x sec=%d att=%d err=%d ids=", ch, (int)c.status, (int)c.loadTime, (unsigned)c.loadStart, (int)c.loadSize, (int)c.attempts, (int)c.error); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        for (int i = 0; i < NUM_STREAMING_CHANNEL_MODELS && n < (int)sizeof(b) - 16; i++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            if (c.currentLoading[i] != -1) n += snprintf(b + n, sizeof(b) - n, "%d,", (int)c.currentLoading[i]); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int cnt[5][9] = { { 0 } }; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    static const int32 lim[9] = { RESOURCE_ID_TXD, RESOURCE_ID_COL, RESOURCE_ID_IPL, RESOURCE_ID_DAT, RESOURCE_ID_IFP, RESOURCE_ID_RRR, RESOURCE_ID_SCM, RESOURCE_ID_LISTS, NUM_RESOURCE_IDS }; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int shown = 0; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int32 id = 0, t = 0; id < NUM_RESOURCE_IDS; id++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        while (id >= lim[t]) t++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        int st = SampStat(id); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        if (st < 0 || st > 4) continue; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        cnt[st][t]++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        if (st >= 2 && shown < 16) { shown++; SampDescId("sd_req:", id); } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int st = 1; st < 5; st++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        snprintf(b, sizeof(b), "sd_sum: st%d dff=%d txd=%d col=%d ipl=%d dat=%d ifp=%d rrr=%d scm=%d other=%d", st, cnt[st][0], cnt[st][1], cnt[st][2], cnt[st][3], cnt[st][4], cnt[st][5], cnt[st][6], cnt[st][7], cnt[st][8]); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    snprintf(b, sizeof(b), "sd_pool: bld=%d/%d dummy=%d/%d obj=%d/%d ptr1=%d/%d ptr2=%d/%d entry=%d/%d col=%d/%d", // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        (int)CPools::GetBuildingPool().GetNoOfUsedSpaces(), (int)CPools::GetBuildingPool().GetSize(), // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        (int)CPools::GetDummyPool().GetNoOfUsedSpaces(), (int)CPools::GetDummyPool().GetSize(), // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        (int)CPools::GetObjectPool().GetNoOfUsedSpaces(), (int)CPools::GetObjectPool().GetSize(), // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        (int)CPools::GetPtrNodeSingleLinkPool().GetNoOfUsedSpaces(), (int)CPools::GetPtrNodeSingleLinkPool().GetSize(), // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        (int)CPools::GetPtrNodeDoubleLinkPool().GetNoOfUsedSpaces(), (int)CPools::GetPtrNodeDoubleLinkPool().GetSize(), // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        (int)CPools::GetEntryInfoNodePool().GetNoOfUsedSpaces(), (int)CPools::GetEntryInfoNodePool().GetSize(), // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        (int)CPools::GetColModelPool().GetNoOfUsedSpaces(), (int)CPools::GetColModelPool().GetSize()); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    CVector p = me->GetPosition(); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int32 sx = (int32)SECTOR_FROM_COORD(p.x), sy = (int32)SECTOR_FROM_COORD(p.y); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int total = 0, norw = 0, otherArea = 0, listed = 0; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int32 x = sx - 1; x <= sx + 1; x++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        for (int32 y = sy - 1; y <= sy + 1; y++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            for (CPtrNode *nd = CWorld::GetSector(x, y).GetOverlapBuildingPtrList().GetHeadPtr(); nd; nd = nd->GetNextPtr()) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
                CEntity *ent = (CEntity *)nd->GetPtr(); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
                total++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
                if (!ent->IsInArea(CGame::currArea)) otherArea++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
                if (!ent->GetRwObject()) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
                { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
                    norw++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
                    if (listed < 8) { listed++; SampDescId("sd_miss:", ent->GetModelIndex()); } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
                } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    snprintf(b, sizeof(b), "sd_sec: pos=%.0f,%.0f,%.0f area=%d sector=%d,%d buildings=%d no_rwobject=%d other_area=%d", p.x, p.y, p.z, (int)CGame::currArea, (int)sx, (int)sy, total, norw, otherArea); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int used = 0, loaded = 0, req = 0, near = 0; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int32 i = 0; i < CIplStore::ms_pPool->GetSize(); i++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        IplDef *d = CIplStore::ms_pPool->GetSlot(i); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        if (!d) continue; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        used++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        if (d->loaded) loaded++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        if (d->required) req++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        float x0 = d->bb.left < d->bb.right ? d->bb.left : d->bb.right, x1 = d->bb.left < d->bb.right ? d->bb.right : d->bb.left; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        float y0 = d->bb.top < d->bb.bottom ? d->bb.top : d->bb.bottom, y1 = d->bb.top < d->bb.bottom ? d->bb.bottom : d->bb.top; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        if (p.x > x0 - 100.0f && p.x < x1 + 100.0f && p.y > y0 - 100.0f && p.y < y1 + 100.0f && near < 12) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            near++; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            snprintf(b, sizeof(b), "sd_ipl: slot=%d name=%.*s loaded=%d req=%d interior=%d ignore=%d st=%d size=%u", (int)i, (int)sizeof(d->name), d->name, (int)d->loaded, (int)d->required, (int)d->interior, (int)d->ignore, SampStat(RESOURCE_ID_IPL + i), (unsigned)CStreaming::ms_aInfoForModel[RESOURCE_ID_IPL + i].GetCdSize()); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    snprintf(b, sizeof(b), "sd_iplsum: used=%d loaded=%d required=%d", used, loaded, req); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int tx = (int)((p.x + 3000.0f) / 500.0f), ty = (int)((3000.0f - p.y) / 500.0f); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    int n = snprintf(b, sizeof(b), "sd_radar: tile=%d,%d", tx, ty); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    for (int j = ty - 1; j <= ty + 1; j++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        for (int i = tx - 1; i <= tx + 1; i++) // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        { // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            if (i < 0 || i > 11 || j < 0 || j > 11) continue; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            int slot = gRadarTextures[i + j * 12]; // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
            n += snprintf(b + n, sizeof(b) - n, " %d:%d/st%d", i + j * 12, slot, slot >= 0 ? SampStat(slot + RESOURCE_ID_TXD) : -1); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
        } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    SampCrumb(b); // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
} // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
static void gta_prepare_scene_at_compat(const char *reason, float x, float y, float z, int32_t skin_model) // LS:38917
{ // LS:38917
    char tb[220]; // LS:38935
    snprintf(tb, sizeof(tb), "scene_prepare_step: reason=%s step=DirectSceneLoads action=skip " // LS:38935
             "pos=(%.3f,%.3f,%.3f) " // LS:38936
             "evidence=STATIC_037:samp.dll(no_refs_0x40ED80,0x40EB70),PROBE_TRACE", // LS:38937
             reason != NULL ? reason : "unknown", (double)x, (double)y, // LS:38938
             (double)z); // LS:38939
    SampCrumb(tb); // LS:38935
    snprintf(tb, sizeof(tb), "scene_prepare_step: reason=%s step=04E4 phase=begin " // LS:38949
             "evidence=PROBE_TRACE,GTA_REVERSED_REF", // LS:38950
             reason != NULL ? reason : "unknown"); // LS:38951
    SampCrumb(tb); // LS:38949
    CColStore::RequestCollision(CVector(x, y, 0.0f), CGame::currArea); // LS:38952
    snprintf(tb, sizeof(tb), "scene_prepare_step: reason=%s step=04E4 phase=end " // LS:38953
             "evidence=PROBE_TRACE,GTA_REVERSED_REF", // LS:38954
             reason != NULL ? reason : "unknown"); // LS:38955
    SampCrumb(tb); // LS:38953
    snprintf(tb, sizeof(tb), "scene_prepare: reason=%s pos=(%.3f,%.3f,%.3f) skin=%ld", // LS:38957
             reason != NULL ? reason : "unknown", (double)x, (double)y, (double)z, (long)skin_model); // LS:38958
    SampCrumb(tb); // LS:38957
} // LS:38960

static float SampClampSpeedComponent(float value) { // LS:18128 ADAPT:src/Game/Core/Physical.h:82
    if (!__builtin_isfinite(value)) return 0.0f; // LS:18129-18131
    if (value > 1.5f) return 1.5f; // LS:18132-18133,1095
    if (value < -1.5f) return -1.5f; // LS:18135-18136,1095
    return value; // LS:18138
} // LS:18139
// opcode 0362 = COMMAND_WARP_CHAR_FROM_CAR_TO_COORD, handler copied // LS:18519 ADAPT:src/Game/Control/script4.cpp:851-863
static void SampWarpCharToCoord(CPed *pPed, const float pos[3]) { // LS:18519 ADAPT:src/Game/Control/script4.cpp:853-856
    float NewX = pos[0], NewY = pos[1], NewZ = pos[2]; // LS:18519-18519 ADAPT:src/Game/Control/script4.cpp:854-856
    if (NewZ <= SCRIPT_FIND_GROUND_Z) // LS:18519 ADAPT:src/Game/Control/script4.cpp:857
        NewZ = CWorld::FindGroundZForCoord(NewX, NewY); // LS:18519 ADAPT:src/Game/Control/script4.cpp:858
    pPed->GetPedIntelligence()->FlushImmediately(true); // LS:18519 ADAPT:src/Game/Control/script4.cpp:859
    NewZ += pPed->GetDistanceFromCentreOfMassToBaseOfModel(); // LS:18519 ADAPT:src/Game/Control/script4.cpp:860
    pPed->Teleport(CVector(NewX, NewY, NewZ), false); // LS:18519 ADAPT:src/Game/Control/script4.cpp:861
    CTheScripts::ClearSpaceForMissionEntity(CVector(NewX, NewY, NewZ), pPed); // LS:18519 ADAPT:src/Game/Control/script4.cpp:862
} // LS:18519 ADAPT:src/Game/Control/script4.cpp:863
static void SampOnfootTarget(CPed *ped, const float pos[3], const float move_speed[3]) { // LS:18505
    float current_pos[3] = {0.0f, 0.0f, 0.0f}; // LS:18507
    float current_speed[3] = {0.0f, 0.0f, 0.0f}; // LS:18508
    float next_speed[3] = {0.0f, 0.0f, 0.0f}; // LS:18509
    float delta[3] = {0.0f, 0.0f, 0.0f}; // LS:18510
    int read_speed = 0; // LS:18511
    CVector cp = ped->GetPosition(); // LS:18518,39882-39885 ADAPT:src/Game/Core/Placeable.h:60
    current_pos[0] = cp.x; current_pos[1] = cp.y; current_pos[2] = cp.z; // LS:39883-39885
    if (!__builtin_isfinite(current_pos[0]) || !__builtin_isfinite(current_pos[1]) || !__builtin_isfinite(current_pos[2])) { // LS:18518,39886
        SampWarpCharToCoord(ped, pos); return; // LS:18519-18521
    } // LS:18521
    delta[0] = pos[0] - current_pos[0]; // LS:18523
    delta[1] = pos[1] - current_pos[1]; // LS:18524
    delta[2] = pos[2] - current_pos[2]; // LS:18525
    if (fabsf(delta[0]) <= 0.025f && // LS:18527,1091
        fabsf(delta[1]) <= 0.025f && // LS:18528,1091
        fabsf(delta[2]) <= 0.025f) { // LS:18529,1091
        return; // LS:18530
    } // LS:18531
    if (fabsf(delta[0]) > 8.0f || // LS:18533,1092
        fabsf(delta[1]) > 8.0f || // LS:18534,1092
        fabsf(delta[2]) > 8.0f) { // LS:18535,1092
        if (ped->m_pMat) { // LS:18536,39662-39665 ADAPT:src/Game/Core/Placeable.h:60
            ped->m_pMat->tx = pos[0]; ped->m_pMat->ty = pos[1]; ped->m_pMat->tz = pos[2]; // LS:39667-39669 ADAPT:src/Game/Core/Physical.cpp:407-409
            ped->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f); // LS:39670-39672 ADAPT:src/Game/Core/Physical.h:82
            if (__builtin_isfinite(move_speed[0]) && __builtin_isfinite(move_speed[1]) && __builtin_isfinite(move_speed[2])) // LS:18537,39891
                ped->m_vecMoveSpeed = CVector(move_speed[0], move_speed[1], move_speed[2]); // LS:39897 ADAPT:src/Game/Core/Physical.h:82
            return; // LS:18538
        } // LS:18539
        SampWarpCharToCoord(ped, pos); return; // LS:18540-18541
    } // LS:18542
    current_speed[0] = ped->m_vecMoveSpeed.x; current_speed[1] = ped->m_vecMoveSpeed.y; current_speed[2] = ped->m_vecMoveSpeed.z; // LS:18544,40142 ADAPT:src/Game/Core/Physical.h:82
    read_speed = 1; // LS:18544,40149
    if (!__builtin_isfinite(current_speed[0]) || !__builtin_isfinite(current_speed[1]) || !__builtin_isfinite(current_speed[2])) { // LS:40143
        current_speed[0] = 0.0f; current_speed[1] = 0.0f; current_speed[2] = 0.0f; // LS:40144-40146
        read_speed = 0; // LS:40147
    } // LS:40148
    if (!read_speed) { // LS:18545
        memcpy(current_speed, move_speed, sizeof(current_speed)); // LS:18546
    } // LS:18547
    next_speed[0] = current_speed[0] + (delta[0] * 0.08f); // LS:18549,1093
    next_speed[1] = current_speed[1] + (delta[1] * 0.08f); // LS:18550,1093
    next_speed[2] = current_speed[2] + (delta[2] * 0.03f); // LS:18551,1094
    next_speed[0] = SampClampSpeedComponent(next_speed[0]); // LS:18552
    next_speed[1] = SampClampSpeedComponent(next_speed[1]); // LS:18553
    next_speed[2] = SampClampSpeedComponent(next_speed[2]); // LS:18554
    if (!__builtin_isfinite(next_speed[0]) || !__builtin_isfinite(next_speed[1]) || !__builtin_isfinite(next_speed[2])) { // LS:18556,39891
        SampWarpCharToCoord(ped, pos); return; // LS:18557-18558
    } // LS:18559
    ped->m_vecMoveSpeed = CVector(next_speed[0], next_speed[1], next_speed[2]); // LS:39897 ADAPT:src/Game/Core/Physical.h:82
    ped->ApplyMoveSpeed(); // LS:18560,40041-40046 ADAPT:src/Game/Core/Physical.cpp:399
} // LS:18562

extern "C" int samp_ios_use_cj_walk(); // PORT-ONLY CJWALK OMP:Shared/NetCode/core.hpp:165
extern bool g_sampUseCjWalk; // PORT-ONLY CJWALK OMP:Shared/NetCode/core.hpp:165
#include "../ModelInfo/PedModelInfo.h" // PORT-ONLY RANIMGRP_V1
static void SampRemoteAnimGroup(CPed *p) // user order: remote players always move with CJ anims, whatever the server flag says // PORT-ONLY RPUPPET_V1
{ // PORT-ONLY RPUPPET_V1
    if (p->m_motionAnimGroup == ANIM_PLAYER_PED) return; // PORT-ONLY RPUPPET_V1
    p->m_motionAnimGroup = ANIM_PLAYER_PED; // PORT-ONLY RPUPPET_V1
    if (!p->m_nPedFlags.bInVehicle) p->m_eMoveStateAnim = PEDMOVE_NONE; // SetMoveAnim then blends from the new group // PORT-ONLY RPUPPET_V1
} // PORT-ONLY RPUPPET_V1
// a remote ped is moved by packets only: a forever stand still (FlushImmediately(true) gives one to a mission ped) forces PEDMOVE_STILL every frame // PORT-ONLY RPUPPET_V1
static void SampRemotePuppet(int i, CPed *p) // PORT-ONLY RPUPPET_V1
{ // PORT-ONLY RPUPPET_V1
    CPedIntelligence *in = p->GetPedIntelligence(); // PORT-ONLY RPUPPET_V1
    CTask *def = in->GetTaskDefault(); // PORT-ONLY RPUPPET_V1
    if (def && def->GetTaskType() == CTaskTypes::TASK_SIMPLE_STAND_STILL) // PORT-ONLY RPUPPET_V1
    { // PORT-ONLY RPUPPET_V1
        in->GetTaskManager().SetTask(NULL, TASK_PRIORITY_DEFAULT, false); // PORT-ONLY RPUPPET_V1
        p->m_eMoveStateAnim = PEDMOVE_NONE; // PORT-ONLY RPUPPET_V1
        char b[64]; snprintf(b, sizeof(b), "remote_puppet: p=%d stand still removed", i); SampCrumb(b); // PORT-ONLY RPUPPET_V1
    } // PORT-ONLY RPUPPET_V1
    static CPed *owner[1000]; // PORT-ONLY RPUPPET_V1
    static int seen[1000]; // PORT-ONLY RPUPPET_V1
    CTask *act = in->GetTaskActive(); // PORT-ONLY RPUPPET_V1
    const int type = act ? (int)act->GetTaskType() : -1; // PORT-ONLY RPUPPET_V1
    if (owner[i] != p || seen[i] != type) // PORT-ONLY RPUPPET_V1
    { // PORT-ONLY RPUPPET_V1
        owner[i] = p; seen[i] = type; // PORT-ONLY RPUPPET_V1
        char b[64]; snprintf(b, sizeof(b), "remote_task: p=%d task=%d", i, type); SampCrumb(b); // PORT-ONLY RPUPPET_V1
    } // PORT-ONLY RPUPPET_V1
} // PORT-ONLY RPUPPET_V1

#include "../Animation/AnimBlendSequence.h" // PORT-ONLY RDIRMOVE_V1
static float SampClipSpeed(AnimationId anim) // ground speed (m/s) of a ped.ifp clip, from its root translation // PORT-ONLY RDIRMOVE_V1
{ // PORT-ONLY RDIRMOVE_V1
    CAnimBlendStaticAssociation *st = CAnimManager::GetAnimAssociation(ANIM_STD_PED, anim); // PORT-ONLY RDIRMOVE_V1
    if (!st || !st->GetAnimHierarchy()) return 0.0f; // PORT-ONLY RDIRMOVE_V1
    CAnimBlendHierarchy *h = st->GetAnimHierarchy(); // PORT-ONLY RDIRMOVE_V1
    float dist = 0.0f; // PORT-ONLY RDIRMOVE_V1
    for (int32 k = 0; k < h->GetNumSequences(); k++) // PORT-ONLY RDIRMOVE_V1
    { // PORT-ONLY RDIRMOVE_V1
        CAnimBlendSequence *q = h->GetAnimSequence(k); // PORT-ONLY RDIRMOVE_V1
        if (q->GetNumKeyFrames() < 1 || !q->IsFlagSet(ABS_FLAG_HASTRANSLATION)) continue; // PORT-ONLY RDIRMOVE_V1
        float x, y; // PORT-ONLY RDIRMOVE_V1
        if (q->IsFlagSet(ABS_FLAG_ISCOMPRESSED)) { // PORT-ONLY RDIRMOVE_V1
            x = DecompressAnimTranslationFloat(q->GetCompressedKeyFrame(q->GetNumKeyFrames() - 1).m_vecTranslation.x); // PORT-ONLY RDIRMOVE_V1
            y = DecompressAnimTranslationFloat(q->GetCompressedKeyFrame(q->GetNumKeyFrames() - 1).m_vecTranslation.y); // PORT-ONLY RDIRMOVE_V1
        } else { // PORT-ONLY RDIRMOVE_V1
            x = q->GetKeyFrame(q->GetNumKeyFrames() - 1).m_vecTranslation.x; // PORT-ONLY RDIRMOVE_V1
            y = q->GetKeyFrame(q->GetNumKeyFrames() - 1).m_vecTranslation.y; // PORT-ONLY RDIRMOVE_V1
        } // PORT-ONLY RDIRMOVE_V1
        dist += sqrtf(x * x + y * y); // PORT-ONLY RDIRMOVE_V1
    } // PORT-ONLY RDIRMOVE_V1
    return h->GetTotalTime() > 0.0f ? dist / h->GetTotalTime() : 0.0f; // PORT-ONLY RDIRMOVE_V1
} // PORT-ONLY RDIRMOVE_V1
// along/side: unit velocity in the ped's frame. Returns true when it has driven the movement animation. // PORT-ONLY RDIRMOVE_V1
static bool SampRemoteDirMove(int i, CPed *p, float spS, float along, float side) // PORT-ONLY RDIRMOVE_V1
{ // PORT-ONLY RDIRMOVE_V1
    static CPed *owner[1000]; // PORT-ONLY RDIRMOVE_V1
    static unsigned char dir[1000], mode[1000]; // dir: 0 fwd, 1 right, 2 back, 3 left. mode: 0 engine, 1 clip, 2 gun task // PORT-ONLY RDIRMOVE_V1
    if (owner[i] != p) { owner[i] = p; dir[i] = 0; mode[i] = 0; } // PORT-ONLY RDIRMOVE_V1
    if (!p->m_pRwObject) return false; // PORT-ONLY RDIRMOVE_V1
    CPedIntelligence *in = p->GetPedIntelligence(); // PORT-ONLY RDIRMOVE_V1
    CTask *atk = in->GetTaskSecondaryAttack(); // PORT-ONLY RDIRMOVE_V1
    CTaskSimpleUseGun *gun = (atk && atk->GetTaskType() == CTaskTypes::TASK_SIMPLE_USE_GUN) ? (CTaskSimpleUseGun *)atk : NULL; // PORT-ONLY RDIRMOVE_V1
    const bool moving = spS >= (mode[i] ? 0.4f : 0.5f); // PORT-ONLY RDIRMOVE_V1
    if (!moving) dir[i] = 0; // PORT-ONLY RDIRMOVE_V1
    else { // PORT-ONLY RDIRMOVE_V1
        static const float centre[4] = { 0.0f, 1.5707963f, 3.1415927f, -1.5707963f }; // PORT-ONLY RDIRMOVE_V1
        const float a = atan2f(side, along); // PORT-ONLY RDIRMOVE_V1
        if (fabsf(remainderf(a - centre[dir[i]], 6.2831853f)) > 1.0471976f) // 60 deg: 15 deg past the 45 deg boundary // PORT-ONLY RDIRMOVE_V1
            dir[i] = (unsigned char)((int)floorf(a / 1.5707963f + 0.5f) & 3); // PORT-ONLY RDIRMOVE_V1
    } // PORT-ONLY RDIRMOVE_V1
    const bool usable = !p->m_nPedFlags.bIsDucking && !p->m_nPedFlags.bIsInTheAir && !in->GetTaskPrimary() && (!atk || gun); // PORT-ONLY RDIRMOVE_V1
    const int want = !usable ? 0 : (gun ? 2 : ((moving && dir[i]) ? 1 : 0)); // PORT-ONLY RDIRMOVE_V1
    if (want != mode[i]) { // PORT-ONLY RDIRMOVE_V1
        if (!want) p->m_eMoveStateAnim = PEDMOVE_NONE; // SetMoveAnim blends its own anim again // PORT-ONLY RDIRMOVE_V1
        char b[64]; snprintf(b, sizeof(b), "remote_dir: p=%d mode=%d dir=%d speed=%.1f", i, want, (int)dir[i], spS); SampCrumb(b); // PORT-ONLY RDIRMOVE_V1
        mode[i] = (unsigned char)want; // PORT-ONLY RDIRMOVE_V1
    } // PORT-ONLY RDIRMOVE_V1
    if (!want) return false; // PORT-ONLY RDIRMOVE_V1
    p->SetMoveState(PEDMOVE_STILL); // PORT-ONLY RDIRMOVE_V1
    p->m_eMoveStateAnim = PEDMOVE_STILL; // SetMoveAnim returns early and leaves the directional anim alone // PORT-ONLY RDIRMOVE_V1
    if (gun) { // fed every frame: a zero vector returns the task to its stance // PORT-ONLY RDIRMOVE_V1
        CVector2D v(0.0f, 0.0f); // x: right +, y: back + (CTaskSimpleUseGun::SetMoveAnim) // PORT-ONLY RDIRMOVE_V1
        if (moving) { // PORT-ONLY RDIRMOVE_V1
            v.x = dir[i] == 1 ? 1.0f : (dir[i] == 3 ? -1.0f : 0.0f); // PORT-ONLY RDIRMOVE_V1
            v.y = dir[i] == 2 ? 1.0f : (dir[i] == 0 ? -1.0f : 0.0f); // PORT-ONLY RDIRMOVE_V1
        } // PORT-ONLY RDIRMOVE_V1
        gun->ControlGunMove(&v); // PORT-ONLY RDIRMOVE_V1
        return true; // PORT-ONLY RDIRMOVE_V1
    } // PORT-ONLY RDIRMOVE_V1
    const AnimationId anim = dir[i] == 1 ? ANIM_STD_WEAPON_RIGHT : (dir[i] == 2 ? ANIM_STD_WEAPON_BACK : ANIM_STD_WEAPON_LEFT); // PORT-ONLY RDIRMOVE_V1
    RpClump *clump = (RpClump *)p->m_pRwObject; // PORT-ONLY RDIRMOVE_V1
    CAnimBlendAssociation *as = RpAnimBlendClumpGetAssociation(clump, anim); // PORT-ONLY RDIRMOVE_V1
    if (!as || as->GetBlendDelta() < 0.0f || (as->GetBlendAmount() < 1.0f && as->GetBlendDelta() <= 0.0f)) // PORT-ONLY RDIRMOVE_V1
        as = CAnimManager::BlendAnimation(clump, ANIM_STD_PED, anim, 8.0f); // PORT-ONLY RDIRMOVE_V1
    const float base = SampClipSpeed(anim); // PORT-ONLY RDIRMOVE_V1
    float rate = base > 0.0f ? spS / base : 1.0f; // PORT-ONLY RDIRMOVE_V1
    rate = rate < 0.5f ? 0.5f : (rate > 2.5f ? 2.5f : rate); // PORT-ONLY RDIRMOVE_V1
    as->SetSpeed(rate); // PORT-ONLY RDIRMOVE_V1
    as->SetFlag(ABA_FLAG_ISPLAYING); // PORT-ONLY RDIRMOVE_V1
    return true; // PORT-ONLY RDIRMOVE_V1
} // PORT-ONLY RDIRMOVE_V1

// crouched movement: ControlDuckMove is the engine's own input (x: right +, y: back +). Side movement is the engine's crouch roll. // PORT-ONLY RDUCKWALK_V1
static void SampRemoteDuckMove(int i, CPed *p, float spS, float along, float side) // PORT-ONLY RDUCKWALK_V1
{ // PORT-ONLY RDUCKWALK_V1
    static CPed *owner[1000]; // PORT-ONLY RDUCKWALK_V1
    static unsigned char dir[1000], moved[1000], rolled[1000]; // dir: 0 fwd, 1 right, 2 back, 3 left // PORT-ONLY RDUCKWALK_V1
    static double sideAt[1000]; // PORT-ONLY RDUCKWALK_V1
    if (owner[i] != p) { owner[i] = p; dir[i] = 0; moved[i] = 0; rolled[i] = 0; sideAt[i] = 0.0; } // PORT-ONLY RDUCKWALK_V1
    if (!p->m_nPedFlags.bIsDucking) { moved[i] = 0; rolled[i] = 0; sideAt[i] = 0.0; return; } // PORT-ONLY RDUCKWALK_V1
    p->m_eMoveStateAnim = PEDMOVE_NONE; // so SetMoveAnim blends the standing anim again after the crouch // PORT-ONLY RDUCKWALK_V1
    CTaskSimpleDuck *dk = (CTaskSimpleDuck *)p->GetPedIntelligence()->FindTaskByType(CTaskTypes::TASK_SIMPLE_DUCK); // PORT-ONLY RDUCKWALK_V1
    if (!dk || dk->GetControlType() != DUCK_SCRIPT_CONTROLLED || dk->GetIsFinished() || dk->GetIsAborting()) return; // PORT-ONLY RDUCKWALK_V1
    const bool moving = spS >= (moved[i] ? 0.4f : 0.5f); // PORT-ONLY RDUCKWALK_V1
    moved[i] = moving ? 1 : 0; // PORT-ONLY RDUCKWALK_V1
    if (!moving) dir[i] = 0; // PORT-ONLY RDUCKWALK_V1
    else { // PORT-ONLY RDUCKWALK_V1
        static const float centre[4] = { 0.0f, 1.5707963f, 3.1415927f, -1.5707963f }; // PORT-ONLY RDUCKWALK_V1
        const float a = atan2f(side, along); // PORT-ONLY RDUCKWALK_V1
        if (fabsf(remainderf(a - centre[dir[i]], 6.2831853f)) > 1.0471976f) // PORT-ONLY RDUCKWALK_V1
            dir[i] = (unsigned char)((int)floorf(a / 1.5707963f + 0.5f) & 3); // PORT-ONLY RDUCKWALK_V1
    } // PORT-ONLY RDUCKWALK_V1
    CVector2D v(0.0f, 0.0f); // PORT-ONLY RDUCKWALK_V1
    if (moving && (dir[i] & 1)) { // one roll per sideways movement, after it has lasted 0.15 s (not on a turn) // PORT-ONLY RDUCKWALK_V1
        if (sideAt[i] == 0.0) sideAt[i] = SampClock(); // PORT-ONLY RDUCKWALK_V1
        if (!rolled[i] && SampClock() - sideAt[i] >= 0.15) { // PORT-ONLY RDUCKWALK_V1
            v.x = dir[i] == 1 ? 1.0f : -1.0f; // PORT-ONLY RDUCKWALK_V1
            rolled[i] = 1; // PORT-ONLY RDUCKWALK_V1
            char b[64]; snprintf(b, sizeof(b), "remote_duck: p=%d roll %s speed=%.1f", i, dir[i] == 1 ? "right" : "left", spS); SampCrumb(b); // PORT-ONLY RDUCKWALK_V1
        } // PORT-ONLY RDUCKWALK_V1
    } else { // PORT-ONLY RDUCKWALK_V1
        sideAt[i] = 0.0; // PORT-ONLY RDUCKWALK_V1
        rolled[i] = 0; // PORT-ONLY RDUCKWALK_V1
        if (moving) { // PORT-ONLY RDUCKWALK_V1
            const float base = SampClipSpeed(dir[i] ? ANIM_STD_WEAPON_CROUCH_BACK : ANIM_STD_WEAPON_CROUCH_FWD); // PORT-ONLY RDUCKWALK_V1
            float m = base > 0.0f ? spS / base : 1.0f; // the engine plays the clip at this rate, not below 0.6 // PORT-ONLY RDUCKWALK_V1
            if (m > 1.0f) m = 1.0f; // PORT-ONLY RDUCKWALK_V1
            v.y = dir[i] ? m : -m; // PORT-ONLY RDUCKWALK_V1
        } // PORT-ONLY RDUCKWALK_V1
    } // PORT-ONLY RDUCKWALK_V1
    dk->ControlDuckMove(v); // PORT-ONLY RDUCKWALK_V1
} // PORT-ONLY RDUCKWALK_V1

void SampNetTick()
{
    SampPhase("tick-in");
    SampBbTick();
    static double lastTick = 0.0;
    double nowTick = SampClock();
    if (lastTick > 0.0 && nowTick - lastTick > 1.0)
    {
        char sb[80];
        snprintf(sb, sizeof(sb), "STALL %.0f ms between ticks", (nowTick - lastTick) * 1000.0);
        SampCrumb(sb);
    }
    if (lastTick > 0.0 && nowTick - lastTick > 0.15) { char tg[48]; snprintf(tg, sizeof(tg), "tickgap: %.0f ms", (nowTick - lastTick) * 1000.0); SampCrumb(tg); } // PORT-ONLY LOADWAIT_V1 ENGINE:src/Game/IOP/cdstream/CdStream.h:15-16
    lastTick = nowTick;
    SampInstallCrashHandler();
    g_sampTickMono = SampMono();
    static double lastFlush = 0.0;
    if (nowTick - lastFlush >= 1.0) { fflush(NULL); lastFlush = nowTick; }
    samp_ios_tick();
    SampPhase("net-done");
    g_sampUseCjWalk = samp_ios_use_cj_walk() != 0; // PORT-ONLY CJWALK OMP:Shared/NetCode/core.hpp:165
    { static int l = -1; if (l != (int)g_sampUseCjWalk) { l = (int)g_sampUseCjWalk; SampCrumb(l ? "cjwalk: server=CJ anims" : "cjwalk: server=skin anims"); } } // PORT-ONLY CJWALK OMP:Shared/NetCode/core.hpp:165 crumb
    { static double lastGate = 0.0; if (nowTick - lastGate >= 1.0) { lastGate = nowTick; char gb[160]; snprintf(gb, sizeof(gb), "stream_gate: disabled=%d loadprio=%d outsideTunnels=%d area=%d requested=%d", (int)CStreaming::IsStreamingDisabled(), (int)CRenderer::IsLoadingPriority(), (int)CRenderer::ms_bRenderOutsideTunnels, (int)CGame::currArea, (int)CStreaming::GetNumberModelsRequested()); SampCrumb(gb); } } // PORT-ONLY STREAMGATE_CRUMB ENGINE:src/Game/Renderer/Streaming.h:153,157 src/Game/Core/Renderer.h:27,53 src/Game/Renderer/streaming.cpp:401
    CPed *me = FindPlayerPed();
    if (!me) return;
    { static double lastDiag = 0.0; if (nowTick - lastDiag >= 2.0) { lastDiag = nowTick; SampStreamDiag(me); } } // PORT-ONLY WORLDDIAG_V1 ENGINE:src/Game/Renderer/Streaming.h:315-346
    samp_ios_set_world(1);
    CEntryExitManager::DisableAllEntryExits(true); // INTERIOR_V2
    SampApplyTimeWeather();
    SampApplyLocalLook(me);
    SampApplyAnim(me);
    // INTERIOR_V1: libsamp runtime_bridge.c:45912 = opcode 04BB (SET_AREA_VISIBLE: currArea + RemoveBuildingsNotInArea) then 0860
    // (SET_CHAR_AREA_VISIBLE on the local ped); script7.cpp:233 and script11.cpp:976 are the engine versions
    {
        static int appliedInt = -1;
        int in = samp_ios_interior();
        // INTERIOR_V3: libsamp 45912-45918 runs 04BB then 0860 on every bridge tick while the interior flag is set, not only on change.
        // The 0860 engine handler (script11.cpp:976-989) also clears the entry/exit state when the area is the main map.
        if (in >= 0)
        {
            CGame::currArea = in;
            CStreaming::RemoveBuildingsNotInArea(in);
            me->SetAreaCode(in);
            if (in == AREA_MAIN_MAP)
            {
                me->m_pLastEntryExit = NULL;
                if (me->IsPlayer())
                {
                    CEntryExitManager::ClearEntryExitStack();
                    CTimeCycle::StopExtraColour(false);
                }
            }
        }
        float itx[2]; // LS:45920
        if (in >= 0 && samp_ios_interior_target(itx)) // LS:45912,45919
        { // LS:45919
            CColStore::RequestCollision(CVector(itx[0], itx[1], 0.0f), CGame::currArea); // LS:45920
            static int itLogged = -1; // LS:45920
            if (itLogged != in) { itLogged = in; char tb[80]; snprintf(tb, sizeof(tb), "interior: refresh at %.1f %.1f area=%d", (double)itx[0], (double)itx[1], in); SampCrumb(tb); } // LS:45920
        } // LS:45919
        if (in >= 0 && in != appliedInt)
        {
            appliedInt = in;
            char ib[64];
            snprintf(ib, sizeof(ib), "interior: applied %d", in);
            SampCrumb(ib);
        }
    }
    samp_ios_report_interior((int)CGame::currArea); // PORT-ONLY INTRPT_V1: after the interior apply, before this tick's position send
    // STREAM_MEM_1024: user request 1024 MB (libsamp runtime_bridge.c:35354 uses 128 MB)
    if (CStreaming::ms_memoryAvailable < 1073741824u)
    {
        char mb[64];
        snprintf(mb, sizeof(mb), "stream_mem: %u -> 1073741824", (unsigned)CStreaming::ms_memoryAvailable);
        CStreaming::ms_memoryAvailable = 1073741824u;
        SampCrumb(mb);
    }
    CPad *cpad = CPad::GetPad(0); { static int pb[3]; int nb[3] = { cpad->NewState.LeftShoulder1 ? 1 : 0, cpad->NewState.RightShoulder1 ? 1 : 0, cpad->NewState.ButtonCross ? 1 : 0 }; for (int k = 0; k < 3; k++) { if (nb[k] && !pb[k] && !samp_ios_spawned()) samp_ios_ui_cmd(k + 1); pb[k] = nb[k]; } }
    // GTA's own CONVERSATION_NO: keyboard N (also a spawned N key) or D-pad left
    if (cpad->ConversationNoJustDown()) { samp_ios_ui_cmd(9); SampCrumb("key N requested"); }
    if (cpad->GroupControlBackJustDown()) { samp_ios_ui_cmd(10); SampCrumb("key H requested"); } // PORT-ONLY HYKEY_V1
    if (cpad->ConversationYesJustDown()) { samp_ios_ui_cmd(11); SampCrumb("key Y requested"); } // PORT-ONLY HYKEY_V1
    samp_ios_set_walk(cpad->GetPedWalk() ? 1 : 0); // PORT-ONLY WALK_V1 ENGINE:src/Game/Core/Pad.h:361 OMP:omp_player.inc:373
    samp_ios_set_footkeys((cpad->GetDuck() ? 2 : 0) | (cpad->NewState.ButtonCross ? 8 : 0) | // PORT-ONLY KEYS_FROZEN_V1 ENGINE:src/Game/Core/Pad.cpp:1188 OMP:omp_player.inc:361-372
                          (cpad->NewState.ButtonTriangle ? 16 : 0) | (cpad->NewState.ButtonSquare ? 32 : 0) | // PORT-ONLY KEYS_FROZEN_V1 ENGINE:src/Game/Core/Pad.cpp:848,1167 OMP:omp_player.inc:361-372
                          (cpad->GetWeapon(FindPlayerPed()) ? 4 : 0) | // LS:40300 ADAPT:src/Game/Core/Pad.cpp:876
                          (cpad->GetTarget() ? 128 : 0)); // PORT-ONLY KEYS_V1 ENGINE:src/Game/Core/Pad.h:452 OMP:omp_player.inc:361-372
    static unsigned lastMask = 0xffffu;
    int cv = samp_ios_ctl_take();
    int camNow = samp_ios_cam_take();
    // the stock intro script is stopped, so undo its fade and widescreen once
    static int introCleared = 0;
    if (!introCleared)
    {
        introCleared = 1;
        TheCamera.SetWideScreenOff();
        TheCamera.Fade(0.0f, CCamera::FADE_IN);
        SampCrumb("intro cleared");
    }
    float classPos[3], classLook[3];
    if (samp_ios_class_cam(classPos, classLook))
    {
        TheCamera.SetCamPositionForFixedMode(CVector(classPos[0], classPos[1], classPos[2]), CVector(0.0f, 0.0f, 0.0f));
        TheCamera.TakeControlNoEntity(CVector(classLook[0], classLook[1], classLook[2]), CCamera::TRANS_JUMP_CUT, 1);
        SampCrumb("class camera");
        IOSLoadingHide();
    }
    static int spawnDone = 0;
    if (!samp_ios_spawned()) spawnDone = 0; // PORT-ONLY GMXRESET_V1
    if (!spawnDone && samp_ios_spawned())
    {
        spawnDone = 1;
        IOSLoadingHide();
        camNow = 1;
        cv = 1;
    }
    if (cv == 0)
        cpad->DisableControlsScript();
    else if (cv == 1)
        cpad->DisablePlayerControls = 0;
    if (cv == 0 || cv == 1)
    { // CTL_LOCK_V1: libsamp runtime_bridge.c apply_player_controllable = 01B4, 04D7, teleport in place on enable
        CWorld::Players[CWorld::PlayerInFocus].MakePlayerSafe(cv == 0, 10.0f); // 01B4, script2.cpp:590
        me->m_nPhysicalFlags.bCoorsFrozenByScript = (cv == 0);              // 04D7, script7.cpp:405
        if (cv == 1 && !(me->m_nPedFlags.bInVehicle && me->m_pMyVehicle))
        {
            CVector cp = me->GetPosition();
            // CTLPOS_V1: libsamp 45975-45978 + 40213-40216
            if (__builtin_isfinite(cp.x) && __builtin_isfinite(cp.y) && __builtin_isfinite(cp.z) && cp.x > -20000.0f && cp.x < 20000.0f && cp.y > -20000.0f &&
                cp.y < 20000.0f && cp.z > -1000.0f && cp.z < 200000.0f)
            { // LS:45977 CTLPOS_V2
                (void)gta_entity_teleport_compat(me, cp.x, cp.y, cp.z); // LS:45977
            } // LS:45977
        }
        char cb[48];
        snprintf(cb, sizeof(cb), "ctl: controllable=%d", cv);
        SampCrumb(cb);
    }
    if (camNow)
    {
        TheCamera.RestoreWithJumpCut();
        TheCamera.SetCameraDirectlyBehindForFollowPed_CamOnAString();
        SampCrumb("camera behind player");
    }
    {
        static int classLocked = 0;
        static unsigned classStateSeq = 0u;
        unsigned infoSeq = 0u;
        if (samp_ios_class_lock(&infoSeq))
        {
            CPlayerPed *pp = FindPlayerPed();
            if (infoSeq != 0u && infoSeq != classStateSeq)
            {
                pp->SetInitialState(false);
                classStateSeq = infoSeq;
            }
            pp->m_nHealth = 100.0f;
            CWorld::Players[CWorld::PlayerInFocus].MakePlayerSafe(true, 10.0f);
            pp->m_nPhysicalFlags.bCoorsFrozenByScript = true;
            if (!classLocked)
            {
                classLocked = 1;
                SampCrumb("class_lock: on");
            }
        }
        else if (classLocked && samp_ios_spawned())
        {
            classLocked = 0;
            CWorld::Players[CWorld::PlayerInFocus].MakePlayerSafe(false, 10.0f);
            me->m_nPhysicalFlags.bCoorsFrozenByScript = false;
            SampCrumb("class_lock: off");
        }
    }
    unsigned mk = cpad->DisablePlayerControls;
    if (mk != lastMask)
    {
        char mb[64];
        lastMask = mk;
        snprintf(mb, sizeof(mb), "pad control mask %x", mk);
        SampCrumb(mb);
    }
    static double refAt = 0.0; // SETPOS_V2: shared with the streaming refresh below so setpos can reset it (libsamp 46636)
    float lp[4];
    if (samp_ios_local_set(lp))
    {
        CVector holdPos(lp[0], lp[1], lp[2]);
        // SETPOS_NOHOLD_V1: libsamp runtime_bridge.c:46620-46622 = scene prep, teleport, 0373. No freeze/hold.
        gta_prepare_scene_at_compat("server_player_pos", holdPos.x, holdPos.y, holdPos.z, -1); // LS:46620
        float sp[4]; // PORT-ONLY SPAWNFIN ENGINE:samp_net_ios.cpp:960
        int spawnfin = samp_ios_spawnfin_take(sp); // PORT-ONLY SPAWNFIN ENGINE:samp_net_ios.cpp:960
        if (spawnfin) // PORT-ONLY SPAWNFIN ENGINE:samp_net_ios.cpp:960
        { // PORT-ONLY SPAWNFIN ENGINE:samp_net_ios.cpp:960
            float NewX = sp[0]; // LS:46429 ADAPT:script2.cpp:258
            float NewY = sp[1]; // LS:46429 ADAPT:script2.cpp:259
            float NewZ = sp[2]; // LS:46429 ADAPT:script2.cpp:260
            float NewHeading = sp[3]; // LS:46429 ADAPT:script2.cpp:261
            int ActualIndex = 0; // LS:38983 ADAPT:script2.cpp:262
            if (NewZ <= SCRIPT_FIND_GROUND_Z) // LS:46429 ADAPT:script2.cpp:263
                NewZ = CWorld::FindGroundZForCoord(NewX, NewY); // LS:46429 ADAPT:script2.cpp:264
            CRestart::AddHospitalRestartPoint(CVector(NewX, NewY, NewZ), NewHeading, ActualIndex); // LS:38983 ADAPT:script2.cpp:265
            TheCamera.Restore(); // LS:46441 ADAPT:script2.cpp:171
        } // PORT-ONLY SPAWNFIN ENGINE:samp_net_ios.cpp:960
        int teleported = 0; // LS:46612
        teleported = gta_entity_teleport_compat(me, holdPos.x, holdPos.y, holdPos.z); // LS:46621
        if (spawnfin) me->m_PedSpeechAudioEntity.Initialise(me); // LS:46488 ADAPT:AEPedSpeechAudioEntity.cpp:792 (helper 39583-39617, offset 660 = Ped.h:313 0x294) // PORT-ONLY SPAWNFIN ENGINE:samp_net_ios.cpp:960
        float hd = lp[3] * 0.0174533f;
        me->m_fCurrentHeading = hd;
        me->m_fDesiredHeading = hd;
        me->SetHeading(hd);
        TheCamera.SetCameraDirectlyBehindForFollowPed_CamOnAString();
        samp_ios_target_reached();
        g_sampN++; // LS:46626
        if (teleported) // LS:46627
        { // LS:46627
            g_sampTeleHoldUntil = SampClock() + 1.5; // LS:46634
            refAt = 0.0; // LS:46636
            char vb[128]; // LS:46637
            snprintf(vb, sizeof(vb), "vehicle: hold_after_teleport ms=%lu pos=(%.3f,%.3f,%.3f)", 1500ul, (double)holdPos.x, (double)holdPos.y, (double)holdPos.z); // LS:46637
            SampCrumb(vb); // LS:46637
        } // LS:46640
        char hb[128]; // LS:46641
        snprintf(hb, sizeof(hb), "setpos: teleport nohold %.1f %.1f %.1f area=%d teleported=%d", holdPos.x, holdPos.y, holdPos.z, (int)CGame::currArea, teleported); // LS:46642
        SampCrumb(hb); // LS:46641
    }
    { // LS:46650 FACING_V1
        float fa; // LS:46651
        if (samp_ios_facing_take(&fa)) // LS:46650
        { // LS:46650
            float angle_rad = fa * 0.01745329251994329577f; // LS:46652
            me->m_fCurrentHeading = angle_rad; // LS:46654 (offset 1368 = Ped.h:355)
            me->m_fDesiredHeading = angle_rad; // LS:46655 (offset 1372 = Ped.h:356)
            float fh = fa; // LS:46656 (0173 = script2.cpp:325-343)
            if (fh < 0.0f) fh += 360.0f; // LS:46656
            if (fh > 360.0f) fh -= 360.0f; // LS:46656
            CVehicle *fv = me->m_nPedFlags.bInVehicle ? me->m_pMyVehicle : NULL; // LS:46656
            if (!fv) // LS:46656
            { // LS:46656
                me->m_fCurrentHeading = DEGTORAD(fh); // LS:46656
                me->m_fDesiredHeading = DEGTORAD(fh); // LS:46656
                me->SetHeading(DEGTORAD(fh)); // LS:46656
                me->UpdateRwMatrix(); // LS:46656
            } // LS:46656
        } // LS:46650
    } // LS:46650
    // libsamp refresh_local_streaming_from_entity_compat: every 500 ms once moved 35 m
    if (samp_ios_spawned())
    {
        static CVector refPos;
        CVector p = me->m_nPedFlags.bInVehicle && me->m_pMyVehicle ? me->m_pMyVehicle->GetPosition() : me->GetPosition();
        float dx = p.x - refPos.x, dy = p.y - refPos.y, dz = p.z - refPos.z;
        double now = SampClock();
        if (refAt == 0.0 || (now - refAt >= 0.5 && dx * dx + dy * dy + dz * dz >= 35.0f * 35.0f))
        {
            refAt = now;
            refPos = p;
            CColStore::RequestCollision(p, CGame::currArea);
            CStreaming::AddModelsToRequestList(p, 0); // PORT-ONLY WORLDREQ_PLAYER ENGINE:src/Game/Renderer/streaming.cpp:553 ENGINE:src/Game/Renderer/streaming.cpp:406
        }
    }
    CStreaming::LoadRequestedModels(); // PORT-ONLY LOADSPEED_V1 ENGINE:src/Game/Renderer/streaming.cpp:1612
    CStreaming::LoadRequestedModels(); // PORT-ONLY LOADSPEED_V1 ENGINE:src/Game/Renderer/streaming.cpp:1612
    CStreaming::LoadRequestedModels(); // PORT-ONLY LOADSPEED_V1 ENGINE:src/Game/Renderer/streaming.cpp:1612
    { // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
        static double logAt = 0.0; // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
        double t0 = SampClock(); // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
        int before = CStreaming::GetNumberModelsRequested(); // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
        for (int n = 0; n < 64 && CStreaming::GetNumberModelsRequested() > 8 && SampClock() - t0 < 0.010; n++) // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
        { // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
            while (SampClock() - t0 < 0.010 && (CdStreamGetStatus(0) >= CDSTREAM_STATUS_QUEUED || CdStreamGetStatus(1) >= CDSTREAM_STATUS_QUEUED)) usleep(200); // PORT-ONLY LOADWAIT_V1 ENGINE:src/Game/IOP/cdstream/CdStream.h:15-16
            CStreaming::LoadRequestedModels(); // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
        } // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
        if (before > 50 && t0 - logAt > 1.0) // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
        { // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
            logAt = t0; // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
            char lb[96]; snprintf(lb, sizeof(lb), "loadbudget: queued %d -> %d in %.1f ms", before, (int)CStreaming::GetNumberModelsRequested(), (SampClock() - t0) * 1000.0); SampCrumb(lb); // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
        } // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
    } // PORT-ONLY LOADBUDGET ENGINE:port/linux/platform/cdstream_linux.cpp:206
    SampFireWatch();
    SampPhase("vehicles");
    SampForcedMove(me);
    SampCameraCtl(me);
    SampVehicles(me);
    SampPhase("world");
    SampWorld(me);
    SampPhase("remote-peds");
    for (int i = 0; i < 1000; i++)
    {
        float pos[3], rot;
        int skin;
        int on = samp_ios_remote(i, pos, &rot, &skin);
        if (g_sampNoPeds) on = 0;
        static int pedModel[1000];
        static unsigned pedGen[1000]; // LIFECYCLE
        if (g_sampPed[i] && !SampPedAlive(g_sampPed[i], pedModel[i]))
        {
            SampCrumb("ped was gone");
            g_sampPed[i] = NULL;
        }
        // LIFECYCLE: server sent ADD/REMOVE/DEATH since this ped was built (libsamp 'replace'): rebuild it
        if (on && g_sampPed[i] && pedGen[i] != samp_ios_remote_gen(i))
        {
            SampCrumb("ped replace (server event since build)");
            CWorld::Remove(g_sampPed[i]);
            delete g_sampPed[i];
            g_sampPed[i] = NULL;
        }
        if (on && !g_sampPed[i])
        {
            int m = skin;
            if (m >= 290 && m <= 299) SampSpecialSkin(m); // PORT-ONLY REMOTEFALLBACK ENGINE:src/Game/Renderer/streaming.cpp:2729
            if (!(m >= 0 && m <= 311 && CModelInfo::GetModelInfo(m) && CModelInfo::GetModelInfo(m)->GetModelType() == MI_TYPE_PED && CStreaming::IsObjectInCdImage(m))) m = 7; // PORT-ONLY REMOTEFALLBACK ENGINE:src/Game/Renderer/streaming.cpp:772
            if (!(m >= 0 && m <= 311 && object_compat_model_available(m))) continue; // LS:17976,15899 ADAPT:src/Game/ModelInfo/ModelInfo.h:100 SAMPIDX_V1 gate = LS:7740-7755 (custom-model key check, index from SAMP.ide)
            if (!(CModelInfo::GetModelInfo(m)->GetModelType() == MI_TYPE_PED && CStreaming::IsObjectInCdImage(m))) continue; // PORT-ONLY REMOTESKIN_CD ENGINE:src/Game/Peds/Ped.cpp:528-529 ENGINE:src/Game/Renderer/streaming.cpp:772 ENGINE:src/Game/ModelInfo/BaseModelInfo.h:75
            CStreaming::RequestModel(m, STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED); // LS:17991,1087 ADAPT:src/Game/Renderer/streaming.cpp:778 flags 0x06=Streaming.h:19-20
            CStreaming::LoadAllRequestedModels(false); // LS:17992 ADAPT:src/Game/Renderer/streaming.cpp:1638
            { char cb[64]; snprintf(cb, sizeof(cb), "addped begin p=%d m=%d s=%d", i, m, skin); SampCrumb(cb); }
            g_sampPed[i] = CPopulation::AddPed(PEDTYPE_CIVMALE, m, CVector(pos[0], pos[1], pos[2]), false);
            if (g_sampPed[i])
            {
                g_sampPed[i]->SetCharCreatedBy(MISSION_CHAR);
                g_sampPed[i]->GetPedIntelligence()->SetPedDecisionMakerType(CDecisionMakerTypes::DECISION_MAKER_PED_EMPTY); // LS:16053 ADAPT:src/Game/Control/script8.cpp:1396-1404 (LS:1097 65542 = slot 6, m_empty.ped)
                g_sampPed[i]->m_nPedFlags.bDontAcceptIKLookAts = true; // PORT-ONLY RPUPPET_V1 ENGINE:src/Game/Peds/PedIntelligence.cpp:LookAtInterestingEntities
                int ri = samp_ios_interior(); // LS:18017
                if (ri > 0) g_sampPed[i]->SetAreaCode(ri); // LS:18017-18018 REMOTEINT_V1 (0860 = script11.cpp:976-979)
                pedModel[i] = m;
                pedGen[i] = samp_ios_remote_gen(i);
                char ab[96]; snprintf(ab, sizeof(ab), "remote_animgrp: p=%d m=%d model_group=%s cj=%d", i, m, CAnimManager::GetAnimGroupName(g_sampPed[i]->m_motionAnimGroup), (int)g_sampUseCjWalk); SampCrumb(ab); // PORT-ONLY RANIMGRP_V1
            }
            SampCrumb("addped done");
            if (skin >= 290 && skin <= 299)
            {
                char b[96];
                snprintf(b, sizeof(b), "skin%d: ped p=%d model=%d created=%d", skin, i, m, g_sampPed[i] ? 1 : 0);
                SampCrumb(b);
            }
        }
        else if (!on && g_sampPed[i])
        {
            { char rb[64]; snprintf(rb, sizeof(rb), "ped remove p=%d why=%s", i, g_sampNoPeds ? "noPeds" : samp_ios_remote_why(i)); SampCrumb(rb); }
            CWorld::Remove(g_sampPed[i]);
            delete g_sampPed[i];
            g_sampPed[i] = NULL;
        }
        if (on && g_sampPed[i])
        {
            static double visAt[1000];
            static int normalId = -1;
            CPed *vp = g_sampPed[i];
            if (normalId < 0 && skin != MODEL_SPECIAL10 && (int)vp->m_nModelIndex == skin) normalId = i;
            if ((skin == MODEL_SPECIAL10 || i == normalId) && SampClock() - visAt[i] > 3.0)
            {
                visAt[i] = SampClock();
                int model = (int)vp->m_nModelIndex;
                CBaseModelInfo *mi = CModelInfo::GetModelInfo(model);
                RpHAnimHierarchy *hier = vp->m_pRwObject ? GetAnimHierarchyFromSkinClump((RpClump *)vp->m_pRwObject) : NULL;
                CVector a = vp->GetPosition(), b0 = me->GetPosition();
                float dx = a.x - b0.x, dy = a.y - b0.y, dz = a.z - b0.z;
                char b[256];
                snprintf(b, sizeof(b), "pedvis: p=%d skin=%d model=%d rw=%d bones=%d txd=%d claudetxd=%d vis=%d dontrender=%d onscreen=%d dist=%.1f dz=%.1f",
                         i, skin, model, vp->m_pRwObject ? 1 : 0, hier ? (int)hier->numNodes : -1, mi ? (int)mi->GetTexDictionary() : -1,
                         (int)CTxdStore::FindTxdSlot("claude"), vp->GetIsVisible() ? 1 : 0, vp->m_nPedFlags.bDontRender ? 1 : 0,
                         vp->GetIsOnScreen() ? 1 : 0, sqrtf(dx * dx + dy * dy + dz * dz), dz);
                SampCrumb(b);
            }
        }
        SampPedMarker(i, (on && g_sampPed[i]) ? g_sampPed[i] : NULL);
        SampFarMarker(i, on && g_sampPed[i]); // PORT-ONLY FARMARK
        if (on && g_sampPed[i]) SampPedVehicle(i, g_sampPed[i]);
        if (on && g_sampPed[i]) SampRemoteAnimGroup(g_sampPed[i]); // PORT-ONLY RANIMGRP_V1
        if (on && g_sampPed[i]) SampRemotePuppet(i, g_sampPed[i]); // PORT-ONLY RPUPPET_V1
        if (on && g_sampPed[i]) SampApplyFightStyle(g_sampPed[i], samp_ios_fight_style(i), i);
        if (on && g_sampPed[i]) SampRemoteWeapon(i, g_sampPed[i]);
        if (on && g_sampPed[i]) SampRemoteDriveBy(i, g_sampPed[i]); // PORT-ONLY DRIVEBY_V2
        if (on && g_sampPed[i]) SampRemoteDriverShoot(i, g_sampPed[i]); // PORT-ONLY DRVSHOOT_V1
        if (on && g_sampPed[i]) SampRemoteSpecial(i, g_sampPed[i]); // LS:20699 RSPECIAL_V1
        if (on && g_sampPed[i]) SampRemoteJump(i, g_sampPed[i]); // LS:16660 RJUMP_V1
        if (on && g_sampPed[i]) { g_sampPed[i]->m_nHealth = 100.0f; g_sampPed[i]->m_nArmour = (float)samp_ios_remote_armour(i); } // LS:18178-18181,1096 ADAPT:src/Game/Peds/Ped.h:350,352
        if (on && g_sampPed[i]) { // LS:16051 ADAPT:src/Game/Control/script3.cpp:665-667 SET_CHAR_PROOFS, actor = g_sampPed[i]
            g_sampPed[i]->m_nPhysicalFlags.bNotDamagedByBullets = true; // LS:16051 ADAPT:src/Game/Control/script3.cpp:668-669 param 1
            g_sampPed[i]->m_nPhysicalFlags.bNotDamagedByFlames = true; // LS:16051 ADAPT:src/Game/Control/script3.cpp:672-673 param 1
            g_sampPed[i]->m_nPhysicalFlags.bIgnoresExplosions = true; // LS:16051 ADAPT:src/Game/Control/script3.cpp:676-677 param 1
            g_sampPed[i]->m_nPhysicalFlags.bNotDamagedByCollisions = true; // LS:16051 ADAPT:src/Game/Control/script3.cpp:680-681 param 1
            g_sampPed[i]->m_nPhysicalFlags.bNotDamagedByMelee = true; } // LS:16051 ADAPT:src/Game/Control/script3.cpp:684-685 param 1, closes block
        if (on && g_sampPed[i] && !g_sampPed[i]->m_nPedFlags.bInVehicle)
        {
            float hd = rot * 0.0174533f;
            static unsigned lastSeq[1000]; // PORT-ONLY ONFOOT_LATCH ENGINE:src/Game/Core/Physical.cpp:399
            float move_speed[3]; // LS:20676
            unsigned seq = samp_ios_remote_onfoot(i, move_speed); // LS:20664
            static double pktAt[1000]; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
            if (seq != lastSeq[i]) { // PORT-ONLY ONFOOT_LATCH ENGINE:src/Game/Core/Physical.cpp:399
                lastSeq[i] = seq; // PORT-ONLY ONFOOT_LATCH ENGINE:src/Game/Core/Physical.cpp:399
                pktAt[i] = SampClock(); // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
                SampOnfootTarget(g_sampPed[i], pos, move_speed); // LS:20700
            } // PORT-ONLY ONFOOT_LATCH ENGINE:src/Game/Core/Physical.cpp:399
            float age = (float)(SampClock() - pktAt[i]) * 50.0f; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
            if (age > 10.0f) age = 10.0f; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
            const float blend = 1.0f - powf(0.8f, CTimer::GetTimeStep()); // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
            { // PORT-ONLY ONFOOT_SNAP ENGINE:src/Game/Core/Physical.cpp:407
                CVector sc = g_sampPed[i]->GetPosition(); // PORT-ONLY ONFOOT_SNAP ENGINE:src/Game/Core/Physical.cpp:407
                float ex = pos[0] + move_speed[0] * age - sc.x, ey = pos[1] + move_speed[1] * age - sc.y, ez = pos[2] - sc.z; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
                float err = sqrtf(ex * ex + ey * ey); // PORT-ONLY ONFOOT_SNAP ENGINE:src/Game/Core/Physical.cpp:407
                static double errAt[1000]; // PORT-ONLY ONFOOT_SNAP ENGINE:src/Game/Core/Physical.cpp:407
                if (err > 0.5f && SampClock() - errAt[i] > 2.0) { errAt[i] = SampClock(); char eb[96]; snprintf(eb, sizeof(eb), "onfoot_err: p=%d behind=%.2f dz=%.2f", i, err, ez); SampCrumb(eb); } // PORT-ONLY ONFOOT_SNAP ENGINE:src/Game/Core/Physical.cpp:407
                if (g_sampPed[i]->m_pMat && err > 0.15f && err <= 8.0f && fabsf(ez) <= 8.0f) // PORT-ONLY ONFOOT_SNAP ENGINE:src/Game/Core/Physical.cpp:407
                { // PORT-ONLY ONFOOT_SNAP ENGINE:src/Game/Core/Physical.cpp:407
                    g_sampPed[i]->m_pMat->tx += ex * blend; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
                    g_sampPed[i]->m_pMat->ty += ey * blend; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
                    if (fabsf(ez) > 1.0f) g_sampPed[i]->m_pMat->tz += ez * blend; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
                } // PORT-ONLY ONFOOT_SNAP ENGINE:src/Game/Core/Physical.cpp:407
            } // PORT-ONLY ONFOOT_SNAP ENGINE:src/Game/Core/Physical.cpp:407
            hd = g_sampPed[i]->m_fCurrentHeading + remainderf(hd - g_sampPed[i]->m_fCurrentHeading, 6.2831853f) * blend; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
            g_sampPed[i]->m_fCurrentHeading = hd;
            g_sampPed[i]->m_fDesiredHeading = hd;
            g_sampPed[i]->SetHeading(hd);
            {
                static int spCr[1000]; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
                float spS = sqrtf(move_speed[0] * move_speed[0] + move_speed[1] * move_speed[1]) * 50.0f; // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
                int spM = spS < 0.5f ? PEDMOVE_STILL : (spS < 3.0f ? PEDMOVE_WALK : (spS < 5.5f ? PEDMOVE_RUN : PEDMOVE_SPRINT)); // PORT-ONLY ONFOOT_SMOOTH_V1 ENGINE:src/Game/Core/Timer.h:112
                float fr = rot * 0.0174533f, along = spS >= 0.5f ? (move_speed[1] * cosf(fr) - move_speed[0] * sinf(fr)) * 50.0f / spS : 1.0f; // PORT-ONLY ONFOOT_DIR_V1 ENGINE:src/Game/Peds/Ped.cpp:1363-1364
                static double faceAt[1000]; // PORT-ONLY ONFOOT_DIR_V1 ENGINE:src/Game/Peds/Ped.cpp:1363-1364
                float side = spS >= 0.5f ? (move_speed[0] * cosf(fr) + move_speed[1] * sinf(fr)) * 50.0f / spS : 0.0f; // PORT-ONLY RDIRMOVE_V1
                SampRemoteDuckMove(i, g_sampPed[i], spS, along, side); // PORT-ONLY RDUCKWALK_V1
                if (!SampRemoteDirMove(i, g_sampPed[i], spS, along, side)) { // PORT-ONLY RDIRMOVE_V1
                if (along < 0.5f) spM = PEDMOVE_STILL; // PORT-ONLY ONFOOT_DIR_V1 ENGINE:src/Game/Peds/Ped.cpp:1363-1364
                if (along < 0.5f && SampClock() - faceAt[i] > 2.0) { faceAt[i] = SampClock(); char fb[96]; snprintf(fb, sizeof(fb), "onfoot_face: p=%d face=%.0f along=%.2f speed=%.1f", i, rot, along, spS); SampCrumb(fb); } // PORT-ONLY ONFOOT_DIR_V1 ENGINE:src/Game/Peds/Ped.cpp:1363-1364
                    g_sampPed[i]->SetMoveState((eMoveState)spM);
                    g_sampPed[i]->SetMoveAnim();
                } // PORT-ONLY RDIRMOVE_V1
                if (spM >= PEDMOVE_WALK && !spCr[i]) { spCr[i] = 1; SampCrumb("move anim"); }
            }
        }
    }
    SampPhase("remote-done");
    SampOpenArea69(); // PORT-ONLY A69OPEN_V1 ENGINE:src/Game/Core/ModelIds.h:2966
    SampVehShots(me); // PORT-ONLY VEHSHOT ENGINE:src/Game/Vehicles/Vehicle.cpp:1674
    SampStick(me, CPad::GetPad(0)); // PORT-ONLY STICK ENGINE:src/Game/Peds/Ped.cpp:2102
    CVector pp = me->GetPosition();
    snprintf(g_sampDbg, sizeof(g_sampDbg), "me %.0f %.0f %.0f  moved %d", pp.x, pp.y, pp.z, g_sampN);
    CPad *pad = CPad::GetPad(0);
    // AIM_ORDER_V1: libsamp runtime_bridge.c:46663-46676 = apply state first, then damage, aim, bullet, onfoot
    SampCombat(me);
    { static int once; if (!once) { once = 1; SampCrumb("aim_order: after apply"); } }
    SampLocalSend(me, pad, pp);
    SampUnoccupiedPush(me); // PORT-ONLY UNOCCPUSH_V1 ENGINE:src/Game/Core/Physical.h:176 OMP:Server/Components/Vehicles/vehicle.cpp:268
    SampExitSync(me); // PORT-ONLY EXITSYNC_V1
    { // RENDERDIAG_V1: diagnostic only
        static int diagN = 0;
        struct D { static void Chk(const char *kind, int id, CEntity *e)
        {
            static int n = 0;
            if (!e || n >= 30) return;
            int mdl = (int)e->m_nModelIndex;
            bool bad = mdl < 0 || mdl >= 20000 || CModelInfo::GetModelInfo(mdl) == NULL;
            if (bad) { n++; char db[120]; snprintf(db, sizeof(db), "render_diag: BAD %s id=%d model=%d rw=%d", kind, id, mdl, e->m_pRwObject ? 1 : 0); SampCrumb(db); }
        } };
        (void)diagN;
        D::Chk("local", -1, me);
        for (int i = 0; i < 2000; i++) { D::Chk("obj", i, g_sampObj[i]); D::Chk("veh", i, g_sampVeh[i]); }
        for (int i = 0; i < 1000; i++) D::Chk("ped", i, g_sampPed[i]);
    }
    SampPhase("tick-out");
}

static int SampHex6(const char *s)
{
    // value of a {RRGGBB} tag at s, or -1
    if (s[0] != '{') return -1;
    int v = 0;
    for (int i = 1; i <= 6; i++)
    {
        char c = s[i];
        int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
        if (d < 0) return -1;
        v = v * 16 + d;
    }
    return s[7] == '}' ? v : -1;
}

static void SampSegLog(const char *line, int si, int col, float x, float y, float w, const char *part)
{
    static unsigned seen[200]; static int ns = 0;
    if (line[0] != '{' || ns >= 200) return;
    unsigned h = 2166136261u;
    for (const char *p = line; *p; p++) h = (h ^ (unsigned char)*p) * 16777619u;
    h = (h ^ (unsigned)si) * 16777619u;
    for (int k = 0; k < ns; k++) if (seen[k] == h) return;
    seen[ns++] = h;
    char b[160];
    snprintf(b, sizeof(b), "chatseg i=%d col=%06X x=%.0f y=%.0f w=%.1f n=%d '%.24s'", si, col, x, y, w, (int)strlen(part), part);
    SampCrumb(b);
}

static float g_sampChatXOff = 0.0f;

static void SampPrintLine(float y, const char *text)
{
    float x = RsGlobal.screenWidth * 0.02f + g_sampChatXOff;
    CFont::SetColor(CRGBA(255, 255, 255, 255));
    const char *s = text;
    int curC = 0xFFFFFF, si = 0;
    if (text[0] == '{')
    {
        char flatBuf[256]; char flatGxt[256]; int fn = 0;
        for (const char *q = text; *q && fn < 250; )
        {
            if (SampHex6(q) >= 0) { q += 8; continue; }
            flatBuf[fn++] = *q == '~' ? '-' : *q;
            q++;
        }
        flatBuf[fn] = 0;
        AsciiToGxtChar(flatBuf, flatGxt);
        CFont::SetColor(CRGBA(255, 255, 255, 255));
        CFont::PrintString(x, y, flatGxt);
        return; // CHATONE
    }
    while (*s)
    {
        int c = SampHex6(s);
        if (c >= 0)
        {
            CFont::SetColor(CRGBA((c >> 16) & 255, (c >> 8) & 255, c & 255, 255)); curC = c;
            s += 8;
            continue;
        }
        char part[201];
        char gxt[256];
        int n = 0;
        while (*s && n < 200 && SampHex6(s) < 0)
        {
            // '~' starts a game text token, so server text must not contain it
            part[n++] = *s == '~' ? '-' : *s;
            s++;
        }
        part[n] = 0;
        AsciiToGxtChar(part, gxt);
        CFont::PrintString(x, y, gxt);
        float segW = CFont::GetStringWidth(gxt, true, false);
        SampSegLog(text, si++, curC, x, y, segW, part);
        x += segW;
    }
}

static const char *SampKeyName(const char *k)
{
    if (!strcmp(k, "CONVERSATION_NO")) return "N";
    if (!strcmp(k, "CONVERSATION_YES")) return "Y";
    if (!strcmp(k, "VEHICLE_ENTER_EXIT")) return "ENTER";
    if (!strcmp(k, "PED_SPRINT")) return "SPACE";
    if (!strcmp(k, "PED_JUMPING")) return "SHIFT";
    if (!strcmp(k, "PED_FIREWEAPON")) return "CTRL";
    if (!strcmp(k, "PED_ANSWER_PHONE")) return "TAB";
    if (!strcmp(k, "PED_DUCK")) return "C";
    if (!strcmp(k, "GROUP_CONTROL_BWD")) return "H";
    if (!strcmp(k, "GO_FORWARD")) return "W"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:208
    if (!strcmp(k, "GO_BACK")) return "S"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:214
    if (!strcmp(k, "GO_LEFT")) return "A"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:209
    if (!strcmp(k, "GO_RIGHT")) return "D"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:215
    if (!strcmp(k, "PED_WALK")) return "ALT"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:236
    if (!strcmp(k, "PED_FIREWEAPON_ALT")) return "\\"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:223
    if (!strcmp(k, "PED_CYCLE_WEAPON_LEFT")) return "Q"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:210
    if (!strcmp(k, "PED_CYCLE_WEAPON_RIGHT")) return "E"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:216
    if (!strcmp(k, "PED_LOCK_TARGET")) return "DEL"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:237
    if (!strcmp(k, "PED_CYCLE_TARGET_LEFT")) return "["; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:289
    if (!strcmp(k, "PED_CYCLE_TARGET_RIGHT")) return "]"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:290
    if (!strcmp(k, "PED_SNIPER_ZOOM_IN")) return "PGUP"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:221
    if (!strcmp(k, "PED_SNIPER_ZOOM_OUT")) return "PGDN"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:222
    if (!strcmp(k, "CAMERA_CHANGE_VIEW_ALL_SITUATIONS")) return "V"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:229
    if (!strcmp(k, "PED_LOOKBEHIND")) return "NUM1"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:244
    if (!strcmp(k, "PED_1RST_PERSON_LOOK_LEFT")) return "NUM4"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:239
    if (!strcmp(k, "PED_1RST_PERSON_LOOK_RIGHT")) return "NUM6"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:240
    if (!strcmp(k, "PED_1RST_PERSON_LOOK_UP")) return "NUM2"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:241
    if (!strcmp(k, "PED_1RST_PERSON_LOOK_DOWN")) return "NUM8"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:242
    if (!strcmp(k, "PED_CENTER_CAMERA_BEHIND_PLAYER")) return "#"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:243
    if (!strcmp(k, "VEHICLE_ACCELERATE")) return "W"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:263
    if (!strcmp(k, "VEHICLE_BRAKE")) return "S"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:271
    if (!strcmp(k, "VEHICLE_STEER_LEFT")) return "A"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:259
    if (!strcmp(k, "VEHICLE_STEER_RIGHT")) return "D"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:272
    if (!strcmp(k, "VEHICLE_STEER_UP")) return "UP"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:245
    if (!strcmp(k, "VEHICLE_STEER_DOWN")) return "DOWN"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:246
    if (!strcmp(k, "VEHICLE_HANDBRAKE")) return "SPACE"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:277
    if (!strcmp(k, "VEHICLE_HORN")) return "H"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:276
    if (!strcmp(k, "VEHICLE_LOOKLEFT")) return "Q"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:260
    if (!strcmp(k, "VEHICLE_LOOKRIGHT")) return "E"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:279
    if (!strcmp(k, "VEHICLE_FIREWEAPON")) return "ALT"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:268
    if (!strcmp(k, "VEHICLE_FIREWEAPON_ALT")) return "CTRL"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:269
    if (!strcmp(k, "VEHICLE_TURRETLEFT")) return "NUM4"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:280
    if (!strcmp(k, "VEHICLE_TURRETRIGHT")) return "NUM6"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:281
    if (!strcmp(k, "VEHICLE_TURRETUP")) return "NUM2"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:282
    if (!strcmp(k, "VEHICLE_TURRETDOWN")) return "NUM8"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:283
    if (!strcmp(k, "VEHICLE_RADIO_STATION_UP")) return "INSERT"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:247
    if (!strcmp(k, "VEHICLE_RADIO_STATION_DOWN")) return "R"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:288
    if (!strcmp(k, "VEHICLE_RADIO_TRACK_SKIP")) return "F5"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:286
    if (!strcmp(k, "TOGGLE_SUBMISSIONS")) return "2"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:262
    if (!strcmp(k, "GROUP_CONTROL_FWD")) return "G"; // PORT-ONLY KEYNAMES_V1 ENGINE:src/Game/Core/ControllerConfig.cpp:224
    return "?";
}

// '~k~~NAME~' becomes the key name; underscores become spaces. Other ~x~ tokens stay for CFont.
static void SampTdPrep(const char *in, char *out, int cap)
{
    int n = 0;
    while (*in && n < cap - 8)
    {
        if (in[0] == '~' && in[1] == 'k' && in[2] == '~' && in[3] == '~')
        {
            char name[48];
            int m = 0;
            const char *p = in + 4;
            while (*p && *p != '~' && m < 47) name[m++] = *p++;
            name[m] = 0;
            if (*p == '~') p++;
            const char *kn = SampKeyName(name);
            while (*kn && n < cap - 8) out[n++] = *kn++;
            in = p;
            continue;
        }
        out[n++] = *in == '_' ? ' ' : *in;
        in++;
    }
    out[n] = 0;
}

// PORT-ONLY CHATKEY_V1: chat lines get the same '~k~~NAME~' key names as textdraws; every other character (underscores too) is kept
static void SampChatKeys(const char *in, char *out, int cap)
{
    int n = 0;
    while (*in && n < cap - 1)
    {
        const char *end = strncmp(in, "~k~~", 4) == 0 ? strchr(in + 4, '~') : NULL;
        if (end && end - (in + 4) < 48)
        {
            char name[48];
            snprintf(name, sizeof(name), "%.*s", (int)(end - (in + 4)), in + 4);
            for (const char *kn = SampKeyName(name); *kn && n < cap - 1; kn++) out[n++] = *kn;
            in = end + 1;
            continue;
        }
        out[n++] = *in++;
    }
    out[n] = 0;
}

// STEP6 textdraw font 4 (sprite), hud library only. libsamp runtime_bridge.c textdraw_sprite_split_name_compat,
// textdraw_sprite_resolve_txd_compat (library hud: CTxdStore::FindTxdSlot, no file), textdraw_sprite_prepare_compat and
// textdraw_sprite_draw_native_compat (CRect from x, y, line width and height at 640x448, colour = letter colour).
// Other libraries need TXD files whose place on the device is unproven, so they log unavailable and draw nothing.
// Font 5 (model preview) is not ported: it logs once per slot and draws nothing. SampFin is the one defined above for the aim code.
struct SampSpr { RwTexture *tex; char key[256]; int tried; int unsup; int drawLogged; };
static SampSpr g_spr[4096];
static void SampSprRelease(int i, const char *why)
{
    SampSpr *s = &g_spr[i];
    if (s->tex)
    {
        char cb[400];
        RwTextureDestroy(s->tex);
        snprintf(cb, sizeof(cb), "textdraw_sprite: release id=%d text='%.96s' reason=%s", i, s->key, why);
        SampCrumb(cb);
    }
    memset(s, 0, sizeof(*s));
}
static bool SampSprSplit(const char *text, char *lib, char *tex)
{
    lib[0] = 0;
    tex[0] = 0;
    size_t n = strlen(text);
    if (n == 0 || n >= 64 || strchr(text, 92) || strchr(text, 47)) return false;
    const char *sep = strchr(text, 58);
    if (!sep || sep == text || !sep[1]) return false;
    size_t ln = (size_t)(sep - text);
    memcpy(lib, text, ln);
    lib[ln] = 0;
    strncpy(tex, sep + 1, 63);
    tex[63] = 0;
    return true;
}
static RwTexture *SampSprPrepare(int i, const char *text)
{
    SampSpr *s = &g_spr[i];
    char lib[64], tn[64], cb[400];
    if (s->tried && !strcmp(s->key, text)) return s->tex;
    if (s->tex) SampSprRelease(i, "text_change");
    memset(s, 0, sizeof(*s));
    snprintf(s->key, sizeof(s->key), "%s", text);
    s->tried = 1;
    if (!SampSprSplit(text, lib, tn))
    {
        snprintf(cb, sizeof(cb), "textdraw_sprite: unavailable id=%d text='%.96s' reason=bad_name", i, text);
        SampCrumb(cb);
        return NULL;
    }
    if (strcmp(lib, "hud"))
    {
        snprintf(cb, sizeof(cb), "textdraw_sprite: unavailable id=%d library='%.32s' texture='%.32s' reason=library_not_supported", i, lib, tn);
        SampCrumb(cb);
        return NULL;
    }
    int slot = CTxdStore::FindTxdSlot("hud");
    if (slot < 0)
    {
        snprintf(cb, sizeof(cb), "textdraw_sprite: unavailable id=%d texture='%.32s' reason=hud_txd_missing", i, tn);
        SampCrumb(cb);
        return NULL;
    }
    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(slot);
    s->tex = RwTextureRead(tn, NULL);
    CTxdStore::PopCurrentTxd();
    snprintf(cb, sizeof(cb), "textdraw_sprite: prepare id=%d library='hud' texture='%.32s' txd=%d rw_texture=%s", i, tn, slot, s->tex ? "found" : "missing");
    SampCrumb(cb);
    return s->tex;
}
static void SampDrawSprite(int i, const SampTd &d, float W, float H, float hh, float hv)
{
    if (!SampFin(d.x) || !SampFin(d.y) || !SampFin(d.lw) || !SampFin(d.lh)) return;
    RwTexture *tex = SampSprPrepare(i, d.text);
    if (!tex) return;
    CRect r(d.x * W * hh, (d.y + d.lh) * H * hv, (d.x + d.lw) * W * hh, d.y * H * hv);
    CRGBA c((int)(d.lc & 255), (int)((d.lc >> 8) & 255), (int)((d.lc >> 16) & 255), (int)(d.lc >> 24));
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);
    CSprite2d spr;
    spr.mpTexture = tex;
    spr.Draw(r, c);
    spr.mpTexture = NULL;
    if (!g_spr[i].drawLogged)
    {
        char cb[200];
        g_spr[i].drawLogged = 1;
        snprintf(cb, sizeof(cb), "textdraw_sprite: draw id=%d rect=(%.3f,%.3f,%.3f,%.3f) color=0x%08x", i, (double)r.left, (double)r.top, (double)r.right, (double)r.bottom, d.lc);
        SampCrumb(cb);
    }
}

// Tap on a selectable textdraw while the server's SelectTextDraw is on. libsamp textdraw_compat_handle_mouse: the primary button release
// submits the topmost selectable textdraw under the cursor (highest id first); rectangles are libsamp textdraw_compat_slot_rect.
static void SampTdClick()
{
    float tx = 0, ty = 0, vw = 0, vh = 0;
    bool tapped = samp_ios_td_tap_take(&tx, &ty, &vw, &vh) != 0; // taken every frame, so a stale tap never fires later
    if (!tapped || !samp_ios_td_select() || vw <= 0.0f || vh <= 0.0f) return;
    // the view point to the game screen: the largest rectangle of the mode's aspect, centred (window_sdl2.cpp GameRect)
    float gw = (float)RsGlobal.screenWidth, gh = (float)RsGlobal.screenHeight;
    float rw = vw, rh = vh;
    if (vw * gh > vh * gw) rw = vh * gw / gh; else rh = vw * gh / gw;
    int mx = (int)((tx - (vw - rw) * 0.5f) * gw / rw), my = (int)((ty - (vh - rh) * 0.5f) * gh / rh);
    float W = (float)RsGlobal.screenWidth, H = (float)RsGlobal.screenHeight;
    float sx = W / 640.0f, sy = H / 448.0f;
    unsigned hit = 0xFFFF;
    for (int i = 4095; i >= 0; --i)
    {
        SampTd d;
        if (!samp_ios_td(i, &d) || !d.sel) continue;
        bool pv = d.style == 4 || d.style == 5;
        if (!pv && !d.text[0] && !(d.flags & 1)) continue;
        bool ctr = (d.flags & 8) != 0, rgt = (d.flags & 4) != 0, lhw = false;
        int x = (int)(d.x * sx), y = (int)(d.y * sy), w = 48, h = 22;
        if (pv && d.lw > 0.0f) w = (int)(d.lw * sx);
        else if (ctr && d.lh > 0.0f) { w = (int)(d.lh * sx); lhw = true; }
        else if (d.lw > d.x) w = (int)((d.lw - d.x) * sx);
        if (pv && d.lh > 0.0f) h = (int)(d.lh * sy);
        else if (!lhw && d.lh > d.y) h = (int)((d.lh - d.y) * sy);
        if (!pv && w < 48) w = 48;
        if (!pv && (ctr || rgt) && w <= 48) w = (int)W / 2;
        if (!pv && w > (int)W) w = (int)W;
        float lh = (isfinite(d.th) && d.th > 0.0f) ? d.th : 1.0f;
        int fh = (int)(((H / 448.0f) * lh * 12.0f) + 0.5f);
        if (fh < 10) fh = 10;
        if (fh > 70) fh = 70;
        int bucket = (fh - 10 + 2) / 4;
        if (bucket < 0) bucket = 0;
        if (bucket > 15) bucket = 15;
        if ((!pv && lhw) || h < 18 || (!pv && d.lh <= 0.0f && d.th > 2.0f)) h = 10 + bucket * 4 + 6;
        if (!pv && h > (int)H) h = (int)H;
        if (!pv)
        {
            if (ctr) x -= w / 2;
            else if (rgt) x -= w;
            if (x < 0) x = 0;
            if (x + w > (int)W) w = (int)W - x;
        }
        if (w > 0 && h > 0 && mx >= x && my >= y && mx < x + w && my < y + h) { hit = (unsigned)i; break; }
    }
    char b[112];
    if (hit != 0xFFFF)
        snprintf(b, sizeof(b), "textdraw: click id=%u result=%d", hit, samp_ios_td_click(hit));
    else
        snprintf(b, sizeof(b), "textdraw: release x=%d y=%d no selectable textdraw under it", mx, my);
    SampCrumb(b);
}
static void SampDrawTextdraws()
{
    // libsamp docs/re/textdraw_render_stack.md + runtime_bridge.c textdraw gta font draw (hud_horiz = 1/640, hud_vert = 1/448)
    float W = (float)RsGlobal.screenWidth, H = (float)RsGlobal.screenHeight;
    float hh = 1.0f / 640.0f, hv = 1.0f / 448.0f;
    static int logged = 0;
    SampTdClick();
    for (int i = 0; i < 4096; i++)
    {
        SampTd d;
        // styles 4 (sprite) and 5 (model preview) carry a sprite or model, not text: libsamp draws those on its own path
        if (!samp_ios_td(i, &d))
        {
            if (g_spr[i].tried || g_spr[i].unsup) SampSprRelease(i, "hide");
            continue;
        }
        if (d.style != 4 && g_spr[i].tried) SampSprRelease(i, "style_change");
        if (d.style != 5) g_spr[i].unsup = 0;
        if (d.style == 4)
        {
            SampDrawSprite(i, d, W, H, hh, hv);
            continue;
        }
        if (d.style == 5)
        {
            if (!g_spr[i].unsup)
            {
                char cb[120];
                g_spr[i].unsup = 1;
                snprintf(cb, sizeof(cb), "textdraw_preview: unsupported id=%d font=5 reason=model_preview_not_ported", i);
                SampCrumb(cb);
            }
            continue;
        }
        if (d.style > 3) continue;
        bool box = (d.flags & 1) != 0;
        if (!d.text[0] && !box) continue;
        char txt[300];
        SampTdPrep(d.text, txt, (int)sizeof(txt));
        if (!logged)
        {
            logged = 1;
            char cb[64];
            snprintf(cb, sizeof(cb), "textdraw first draw id=%d", i);
            SampCrumb(cb);
        }
        float scaleX = W * hh * d.tw;
        float scaleY = H * hv * d.th * 0.5f;
        float useX = W - ((640.0f - d.x) * (W * hh));
        float useY = H - ((448.0f - d.y) * (H * hv));
        // wire colours are ABGR (libsamp textdraw_compat_abgr_to_argb), which is CRGBA's byte order: r = low byte
        CFont::SetScale(scaleX, scaleY);
        CFont::SetColor(CRGBA((int)(d.lc & 255), (int)((d.lc >> 8) & 255), (int)((d.lc >> 16) & 255), (int)(d.lc >> 24)));
        CFont::SetJustify(false);
        if (d.flags & 4) CFont::SetOrientation(FO_RIGHT);
        else if (d.flags & 8) CFont::SetOrientation(FO_CENTRE);
        else CFont::SetOrientation(FO_LEFT);
        CFont::SetWrapx(W * hh * d.lw);
        CFont::SetCentreSize(W * hh * d.lh);
        CFont::SetBackground(box, false);
        CFont::SetBackgroundColor(CRGBA((int)(d.bc & 255), (int)((d.bc >> 8) & 255), (int)((d.bc >> 16) & 255), (int)(d.bc >> 24)));
        CFont::SetProportional((d.flags & 16) != 0);
        CFont::SetDropColor(CRGBA((int)(d.bg & 255), (int)((d.bg >> 8) & 255), (int)((d.bg >> 16) & 255), (int)(d.bg >> 24)));
        CFont::SetEdge(0);
        CFont::SetDropShadowPosition(0);
        if (d.outline) CFont::SetEdge((int8)d.outline);
        else CFont::SetDropShadowPosition((int8)d.shadow);
        CFont::SetFontStyle(d.style);
        char gxt[300];
        AsciiToGxtChar(txt, gxt);
        CFont::PrintString(useX, useY, gxt);
        CFont::SetEdge(0);
    }
}

// STEP6b gang zones, drawn from CRadar::DrawRadarGangOverlay (hooked by the Gang zones into the radar step), so the radar and the pause map both get
// them. libsamp runtime_bridge.c gang_zone_compat_draw_callback: every active slot is drawn, the shared 500 ms phase picks the base or the alternate
// colour, and the bounds are {minX, maxY, maxX, minY} = left, top, right, bottom. The colour is the wire value as libsamp passes it (no RGBA/ABGR
// conversion), read in CRGBA byte order like the textdraw colours. libsamp itself marks the colour parity as unverified.
extern "C" int samp_ios_gangzone(int i, float *b, unsigned *base, unsigned *alt);
extern "C" int samp_ios_gangzone_phase();
extern "C" void samp_ios_draw_gang_zones(bool fullMap)
{
    static unsigned char seen[1024];
    int alt = samp_ios_gangzone_phase();
    for (int i = 0; i < 1024; i++)
    {
        float b[4];
        unsigned base, a;
        if (!samp_ios_gangzone(i, b, &base, &a))
        {
            seen[i] = 0;
            continue;
        }
        unsigned c = alt ? a : base;
        CRect r;
        r.left = b[0];
        r.top = b[1];
        r.right = b[2];
        r.bottom = b[3];
        CRadar::DrawAreaOnRadar(r, CRGBA((int)(c & 255), (int)((c >> 8) & 255), (int)((c >> 16) & 255), (int)(c >> 24)), fullMap);
        if (!seen[i])
        {
            char cb[200];
            seen[i] = 1;
            snprintf(cb, sizeof(cb), "gang_zone: engine draw zone=%d full=%d rect=(%.3f,%.3f,%.3f,%.3f) color=0x%08x", i, fullMap ? 1 : 0, (double)r.left, (double)r.top, (double)r.right, (double)r.bottom, c);
            SampCrumb(cb);
        }
    }
}

// STEP5 labels. libsamp text_label_compat_draw_d3dx_overlay: world position (plus the player or vehicle it is attached to),
// hidden beyond its draw distance (it does not fade), optional line-of-sight test against the camera, centred on the
// projected point, up to 8 non-empty lines, {RRGGBB} tags recoloured in place, colour 0 means white.
static bool SampLabelPos(int pid, int vid, const float *off, CPed *me, float *out)
{
    float b[3] = {0.0f, 0.0f, 0.0f};
    if (pid != 0xFFFF)
    {
        if (pid == samp_ios_local_id())
        {
            CVector p = me->GetPosition();
            b[0] = p.x; b[1] = p.y; b[2] = p.z;
        }
        else if (pid >= 0 && pid < 1000)
        {
            CPed *rp = g_sampPed[pid];
            if (rp)
            {
                CVector p = rp->GetPosition();
                b[0] = p.x; b[1] = p.y; b[2] = p.z;
            }
            else
            {
                float rpos[3], rrot;
                int skin;
                if (!samp_ios_remote(pid, rpos, &rrot, &skin)) return false;
                b[0] = rpos[0]; b[1] = rpos[1]; b[2] = rpos[2];
            }
        }
        else return false;
    }
    else if (vid != 0xFFFF)
    {
        if (vid < 0 || vid >= 2000) return false;
        CVehicle *v = g_sampVeh[vid];
        if (v)
        {
            CVector p = v->GetPosition();
            b[0] = p.x; b[1] = p.y; b[2] = p.z;
        }
        else
        {
            int vm, c1, c2, dr;
            float vp[3], vr, vh, q[4], sp[3];
            if (!samp_ios_veh(vid, &vm, vp, &vr, &vh, &c1, &c2, q, &dr, sp)) return false;
            b[0] = vp[0]; b[1] = vp[1]; b[2] = vp[2];
        }
    }
    out[0] = b[0] + off[0];
    out[1] = b[1] + off[1];
    out[2] = b[2] + off[2];
    return true;
}
static void SampLabelLine(float cx, float y, const char *text, int dc)
{
    char flat[300], gxt[300];
    int fn = 0;
    for (const char *q = text; *q && fn < 280; )
    {
        if (SampHex6(q) >= 0) { q += 8; continue; }
        flat[fn++] = *q == '~' ? '-' : *q;
        q++;
    }
    flat[fn] = 0;
    AsciiToGxtChar(flat, gxt);
    float x = cx - CFont::GetStringWidth(gxt, true, false) * 0.5f;
    int cur = dc;
    const char *s = text;
    while (*s)
    {
        int c = SampHex6(s);
        if (c >= 0) { cur = c; s += 8; continue; }
        char part[201], g2[256];
        int n = 0;
        while (*s && n < 200 && SampHex6(s) < 0)
        {
            part[n++] = *s == '~' ? '-' : *s;
            s++;
        }
        part[n] = 0;
        AsciiToGxtChar(part, g2);
        CFont::SetColor(CRGBA((cur >> 16) & 255, (cur >> 8) & 255, cur & 255, 255));
        CFont::PrintString(x, y, g2);
        x += CFont::GetStringWidth(g2, true, false);
    }
}
static void SampDrawLabels()
{
    CPed *me = FindPlayerPed(0);
    if (!me || !samp_ios_spawned()) return;
    float k = RsGlobal.screenWidth / 1280.0f;
    bool fontSet = false;
    CVector cam = TheCamera.GetPosition();
    static int shown = 0;
    for (int i = 0; i < 2048; i++)
    {
        unsigned color = 0;
        float pos[3], dist = 0.0f;
        int los = 0, pid = 0xFFFF, vid = 0xFFFF;
        char text[512];
        if (!samp_ios_label(i, &color, pos, &dist, &los, &pid, &vid, text)) continue;
        if (!text[0]) continue;
        float w[3];
        if (!SampLabelPos(pid, vid, pos, me, w)) continue;
        CVector mp = me->GetPosition();
        float dx = w[0] - mp.x, dy = w[1] - mp.y, dz = w[2] - mp.z;
        float d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (!(dist > 0.0f) || dist > 10000.0f || d > dist) continue;
        if (los && !CWorld::GetIsLineOfSightClear(CVector(w[0], w[1], w[2]), cam, true, false, false, false, false, false, false)) continue;
        RwV3d in;
        in.x = w[0]; in.y = w[1]; in.z = w[2];
        RwV3d sc;
        float sx, sy;
        if (!CSprite::CalcScreenCoors(in, &sc, &sx, &sy, true, true)) continue;
        if (sc.x < -400.0f || sc.x > RsGlobal.screenWidth + 400.0f || sc.y < -100.0f || sc.y > RsGlobal.screenHeight + 100.0f) continue;
        if (!fontSet)
        {
            fontSet = true;
            CFont::SetOrientation(FO_LEFT);
            CFont::SetJustify(false);
            CFont::SetWrapx(RsGlobal.screenWidth * 8.0f);
            CFont::SetBackground(false, false);
            CFont::SetSlant(0.0f);
            CFont::SetProportional(true);
            CFont::SetFontStyle(FO_FONT_STYLE_STANDARD);
            CFont::SetScale(0.55f * k, 1.0f * k);
            CFont::SetDropColor(CRGBA(0, 0, 0, 255));
            CFont::SetEdge(1);
        }
        char lines[8][300];
        int nl = 0;
        const char *p = text;
        while (*p && nl < 8)
        {
            int n = 0;
            while (*p && *p != 10 && *p != 13)
            {
                if (n < 290) lines[nl][n++] = *p;
                p++;
            }
            lines[nl][n] = 0;
            while (*p == 10 || *p == 13) p++;
            if (n) nl++;
        }
        if (!nl) continue;
        int dc = color ? (int)(color >> 8) : 0xFFFFFF;
        float lh = CFont::GetHeight();
        float y = sc.y - (nl - 1) * lh * 0.5f;
        for (int j = 0; j < nl; j++)
            SampLabelLine(sc.x, y + j * lh, lines[j], dc);
        if (shown++ == 0) SampCrumb("label first draw");
    }
    if (fontSet) CFont::SetEdge(0);
}

// libsamp draw_name_tag_bar: black 1px frame, back colour 41x6, fill (value * 39 / 100) wide; libsamp pixels scaled by screen width / 1280
static void SampTagBar(float cx, float y, int value, int fr, int fg, int fb, int br, int bg, int bb, float k)
{
    int v = value < 0 ? 0 : (value > 100 ? 100 : value);
    float x = cx - 20.0f * k;
    float h = 6.0f * k;
    CSprite2d::DrawRect(CRect(x - k, y - k, x + 41.0f * k + k, y + h + k), CRGBA(0, 0, 0, 255));
    CSprite2d::DrawRect(CRect(x, y, x + 41.0f * k, y + h), CRGBA(br, bg, bb, 255));
    int fw = (v * 39) / 100;
    if (fw > 0) CSprite2d::DrawRect(CRect(x + k, y + k, x + k + fw * k, y + h - k), CRGBA(fr, fg, fb, 255));
}
// libsamp remote_player_compat_draw_name_tags_d3dx_overlay: tag 1.0 + 0.05 * distance above the remote, hidden past the draw distance or
// behind solid geometry (line of sight to the camera), name(id) in the player colour, armour bar if above 0, then the health bar
static void SampDrawNameTags()
{
    CPed *me = FindPlayerPed(0);
    float tagDist = 0.0f;
    if (!me || !samp_ios_spawned() || !samp_ios_tags_cfg(&tagDist)) return;
    float k = RsGlobal.screenWidth / 1280.0f;
    CVector cam = TheCamera.GetPosition();
    CVector mp = me->GetPosition();
    int localId = samp_ios_local_id();
    bool fontSet = false;
    static int shown = 0;
    for (int i = 0; i < 1000; i++)
    {
        CPed *rp = g_sampPed[i];
        if (!rp || i == localId) continue;
        char label[48];
        unsigned color = 0xFFFFFFFFu;
        int hp = 0, ar = 0;
        if (!samp_ios_tag_info(i, label, sizeof(label), &color, &hp, &ar)) continue;
        CVector tp = rp->GetPosition();
        float dx = tp.x - mp.x, dy = tp.y - mp.y, dz = tp.z - mp.z;
        float d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (!(d <= tagDist)) continue;
        if (!CWorld::GetIsLineOfSightClear(CVector(tp.x, tp.y, tp.z), cam, true, false, false, false, false, false, false)) continue;
        RwV3d in;
        in.x = tp.x; in.y = tp.y; in.z = tp.z + 1.0f + d * 0.05f;
        RwV3d sc;
        float sx, sy;
        if (!CSprite::CalcScreenCoors(in, &sc, &sx, &sy, true, true)) continue;
        if (sc.x < -400.0f || sc.x > RsGlobal.screenWidth + 400.0f || sc.y < -100.0f || sc.y > RsGlobal.screenHeight + 100.0f) continue;
        if (!fontSet)
        {
            fontSet = true;
            CFont::SetOrientation(FO_LEFT);
            CFont::SetJustify(false);
            CFont::SetWrapx(RsGlobal.screenWidth * 8.0f);
            CFont::SetBackground(false, false);
            CFont::SetSlant(0.0f);
            CFont::SetProportional(true);
            CFont::SetFontStyle(FO_FONT_STYLE_STANDARD);
            CFont::SetScale(0.55f * k, 1.0f * k);
            CFont::SetDropColor(CRGBA(0, 0, 0, 255));
            CFont::SetEdge(1);
        }
        char flat[48];
        int fn = 0;
        for (const char *q = label; *q && fn < 46; q++) flat[fn++] = *q == '~' ? '-' : *q;
        flat[fn] = 0;
        char gxt[96];
        AsciiToGxtChar(flat, gxt);
        CFont::SetColor(CRGBA((color >> 24) & 255, (color >> 16) & 255, (color >> 8) & 255, 255));
        float tw = CFont::GetStringWidth(gxt, true, false);
        CFont::PrintString(sc.x - tw * 0.5f, sc.y, gxt);
        float by = sc.y + 18.0f * k;
        if (ar > 0)
        {
            SampTagBar(sc.x, by, ar, 0xB7, 0xB7, 0xB7, 0x50, 0x50, 0x50, k);
            by += 8.0f * k;
        }
        SampTagBar(sc.x, by, hp, 0xB9, 0x22, 0x28, 0x4B, 0x0B, 0x14, k);
        if (shown++ == 0) { char tb[64]; snprintf(tb, sizeof(tb), "name_tag: first draw id=%d dist=%.1f", i, (double)d); SampCrumb(tb); }
    }
    if (fontSet) CFont::SetEdge(0);
}

// STEP5 game text. Styles 0-4 and 6: libsamp game_text_compat_draw_d3dx_overlay (libsamp tags this path evidence=MTA_REF,INFERRED,TODO_VERIFY, so
// its layout is UNVERIFIED against a real client). Style 5: libsamp game_text_compat_prepare_native_style5, a textdraw with open.mp values
// (OPENMP_REF, PROBE_TRACE). libsamp pixels are scaled by screen width / 1280 as for the name tags. CFont::GetHeight is ScaleY * 18
// (font.h: 32 / 2 + 2), so a libsamp font height of H px becomes ScaleY = H * k / 18; ScaleX keeps the 0.55 ratio used by the labels.
static int SampGTFontPx(int style)
{
    // game_text_compat_style_bucket, then textdraw_compat_font_height_for_bucket: 10 + bucket * 4
    int bucket = 8;
    if (style == 0 || style == 1 || style == 3) bucket = 10;
    else if (style == 2) bucket = 8;
    else if (style == 4 || style == 5) bucket = 7;
    else if (style == 6) bucket = 9;
    return 10 + bucket * 4;
}
static unsigned SampGTRgb(int style)
{
    // game_text_compat_style_color
    if (style == 2) return 0xFFD040u;
    if (style == 4 || style == 5) return 0xE8E8E8u;
    return 0xFFFFFFu;
}
static bool SampGTHash(const char *s, unsigned *rgb)
{
    // libsamp textdraw_compat_parse_mta_hex_color: #RRGGBB
    if (s[0] != '#') return false;
    unsigned v = 0;
    for (int i = 1; i <= 6; i++)
    {
        char c = s[i];
        int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
        if (d < 0) return false;
        v = v * 16 + (unsigned)d;
    }
    *rgb = v;
    return true;
}
// one line, split into {RRGGBB} and #RRGGBB colour segments (libsamp textdraw_compat_draw_render_line); the ~x~ tokens stay for CFont.
// returns the width; with draw set it prints, left aligned at x
static float SampGTLine(float x, float y, const char *line, unsigned defc, bool draw)
{
    float w = 0.0f;
    unsigned cur = defc;
    const char *s = line;
    while (*s)
    {
        int c = SampHex6(s);
        unsigned h = 0;
        if (c >= 0) { cur = (unsigned)c; s += 8; continue; }
        if (SampGTHash(s, &h)) { cur = h; s += 7; continue; }
        char part[300], gxt[300];
        int n = 0;
        while (*s && n < 299 && SampHex6(s) < 0 && !SampGTHash(s, &h)) part[n++] = *s++;
        part[n] = 0;
        AsciiToGxtChar(part, gxt);
        if (draw)
        {
            CFont::SetColor(CRGBA((cur >> 16) & 255, (cur >> 8) & 255, cur & 255, 255));
            CFont::PrintString(x + w, y, gxt);
        }
        w += CFont::GetStringWidth(gxt, true, false);
    }
    return w;
}
static void SampDrawGameText()
{
    float W = (float)RsGlobal.screenWidth, H = (float)RsGlobal.screenHeight;
    float k = W / 1280.0f;
    static unsigned logged[7] = {0, 0, 0, 0, 0, 0, 0};
    for (int style = 0; style < 7; style++)
    {
        char raw[512];
        unsigned seq = 0;
        if (!samp_ios_gametext(style, raw, (int)sizeof(raw), &seq)) { logged[style] = 0; continue; }
        char txt[300];
        SampTdPrep(raw, txt, (int)sizeof(txt));
        for (char *q = txt; *q; q++)
            if ((unsigned char)*q < 32 && (unsigned char)*q != 10) *q = ' ';
        if (!txt[0]) continue;
        bool first = logged[style] != seq;
        logged[style] = seq;
        CFont::SetJustify(false);
        CFont::SetBackground(false, false);
        CFont::SetSlant(0.0f);
        CFont::SetProportional(true);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetEdge(2);
        CFont::SetDropShadowPosition(0);
        if (style == 5)
        {
            // textdraw x 320 y 217, letter 0.6 x 2.75, colour 0xFFE1E1E1, line width 200, line height 620, box colour 0, flags 0x19
            // (box, centre, proportional), shadow 0, outline 2, background 0xFF000000, font 2; drawn as SampDrawTextdraws draws one
            float hh = 1.0f / 640.0f, hv = 1.0f / 448.0f;
            CFont::SetScale(W * hh * 0.6f, H * hv * 2.75f * 0.5f);
            CFont::SetColor(CRGBA(0xE1, 0xE1, 0xE1, 0xFF));
            CFont::SetOrientation(FO_CENTRE);
            CFont::SetWrapx(W * hh * 200.0f);
            CFont::SetCentreSize(W * hh * 620.0f);
            CFont::SetBackground(true, false);
            CFont::SetBackgroundColor(CRGBA(0, 0, 0, 0));
            CFont::SetFontStyle(2);
            char gxt[300];
            AsciiToGxtChar(txt, gxt);
            CFont::PrintString(W - ((640.0f - 320.0f) * (W * hh)), H - ((448.0f - 217.0f) * (H * hv)), gxt);
            CFont::SetBackground(false, false);
            if (first)
            {
                char cb[160];
                snprintf(cb, sizeof(cb), "game_text: native_textdraw drawing seq=%u style=5 pos=(320.000,217.000) font_style=2 flags=0x19 outline=2", seq);
                SampCrumb(cb);
            }
            CFont::SetEdge(0);
            continue;
        }
        // libsamp game_text_compat_style_rect: full client viewport, text centred horizontally, lines font_height + 4 apart
        float vh = H / k;
        int fh = SampGTFontPx(style);
        float height = (float)(fh * 4);
        if (height < 64.0f) height = 64.0f;
        float top = vh * 0.5f - height * 0.5f;
        if (style == 0 || style == 1) top = 58.0f;
        else if (style == 2) top = vh - height - 82.0f;
        else if (style == 4 || style == 5) top = vh - height - 118.0f;
        else if (style == 6) top = vh - height - 156.0f;
        float step = (float)(fh + 4);
        float sy = (float)fh * k / 18.0f;
        CFont::SetOrientation(FO_LEFT);
        CFont::SetWrapx(W * 8.0f);
        CFont::SetFontStyle(FO_FONT_STYLE_STANDARD);
        CFont::SetScale(0.55f * sy, sy);
        unsigned defc = SampGTRgb(style);
        int li = 0;
        const char *p = txt;
        char line[300];
        int ln = 0;
        for (;;)
        {
            bool brk = false;
            int skip = 0;
            if (*p == 0) brk = true;
            else if ((unsigned char)*p == 10) { brk = true; skip = 1; }
            else if (p[0] == '~' && (p[1] == 'n' || p[1] == 'N') && p[2] == '~') { brk = true; skip = 3; }
            if (!brk)
            {
                if (ln < 299) line[ln++] = *p;
                p++;
                continue;
            }
            line[ln] = 0;
            if (ln > 0)
            {
                float lw = SampGTLine(0.0f, 0.0f, line, defc, false);
                SampGTLine(W * 0.5f - lw * 0.5f, (top + (float)li * step) * k, line, defc, true);
            }
            li++;
            ln = 0;
            if (*p == 0) break;
            p += skip;
        }
        CFont::SetEdge(0);
        if (first)
        {
            char cb[200];
            snprintf(cb, sizeof(cb), "game_text: drawing seq=%u style=%d font_px=%d scale=(%.3f,%.3f) lines=%d evidence=INFERRED,TODO_VERIFY",
                     seq, style, fh, (double)(0.55f * sy), (double)sy, li);
            SampCrumb(cb);
        }
    }
}
// STEP_NATIVE_CHAT: libsamp chat_compat_draw_d3dx_overlay and death_window_compat_draw_d3dx_overlay. D3DX fonts become glyph
// atlases (Arial bold 14, GTAWEAPON3 20). libsamp pixels are for 800x600, so they are scaled by screen height / 600.
extern "C" int IOSFontAtlas(int symbol, int px, int outline, unsigned char **rgba, int *aw, int *ah, int *cw, int *ch, int *pad, float *adv);
extern "C" int IOSChatInput(char *out, int cap);
extern "C" int samp_ios_chat_count();
extern "C" const char *samp_ios_chat_get(int i, unsigned *rgb);
extern "C" int samp_ios_death_slots();
extern "C" int samp_ios_death_get(int i, char *killer, unsigned *killerRgb, char *killee, unsigned *killeeRgb, int cap, int *reason, int *hasKiller);

struct SampFont
{
    RwTexture *tex;
    int aw, ah, cw, ch, pad, outline, tried;
    float adv[256];
};
static SampFont g_sfText, g_sfWeap;

static bool SampFontLoad(SampFont &f, int symbol, int px, int outline)
{
    if (f.tried) return f.tex != NULL;
    f.tried = 1;
    unsigned char *pix = NULL;
    if (!IOSFontAtlas(symbol, px, outline, &pix, &f.aw, &f.ah, &f.cw, &f.ch, &f.pad, f.adv))
    {
        SampCrumb(symbol ? "native_chat: no gtaweap3.ttf, killfeed uses reason names" : "native_chat: Arial atlas FAILED");
        return false;
    }
    f.outline = outline;
    RwImage *img = RwImageCreate(f.aw, f.ah, 32);
    if (img)
    {
        RwImageSetPixels(img, pix);
        RwImageSetStride(img, f.aw * 4);
        int32 w, h, d, fl;
        RwImageFindRasterFormat(img, rwRASTERTYPETEXTURE, &w, &h, &d, &fl);
        RwRaster *r = RwRasterCreate(w, h, d, fl);
        if (r)
        {
            RwRasterSetFromImage(r, img);
            f.tex = RwTextureCreate(r);
        }
        RwImageDestroy(img);
    }
    free(pix);
    char cb[96];
    snprintf(cb, sizeof(cb), "native_chat: font symbol=%d px=%d atlas=%dx%d ok=%d", symbol, px, f.aw, f.ah, f.tex != NULL);
    SampCrumb(cb);
    return f.tex != NULL;
}

static float SampTextWidth(const SampFont &f, const char *s, int n)
{
    float w = 0.0f;
    for (int i = 0; i < n && s[i]; i++) w += f.adv[(unsigned char)s[i]];
    return w;
}

// one pass of a run; row 0 of the atlas is the glyph, row 14 its outline
static void SampGlyphs(SampFont &f, float x, float y, const char *s, int n, const CRGBA &col, int block)
{
    float pen = x;
    for (int i = 0; i < n && s[i]; i++)
    {
        int c = (unsigned char)s[i];
        if (c > 32)
        {
            int col16 = (c - 32) % 16, row = (c - 32) / 16 + block * 14;
            float u0 = (float)(col16 * f.cw) / f.aw, u1 = (float)((col16 + 1) * f.cw) / f.aw;
            float v0 = (float)(row * f.ch) / f.ah, v1 = (float)((row + 1) * f.ch) / f.ah;
            float gx = floorf(pen + 0.5f) - f.pad, gy = floorf(y + 0.5f) - f.pad;
            CSprite2d::AddToBuffer(CRect(gx, gy, gx + f.cw, gy + f.ch), col, u0, v0, u1, v0, u0, v1, u1, v1);
        }
        pen += f.adv[c];
    }
}

static void SampFontBind(SampFont &f)
{
    CSprite2d::RenderVertexBuffer();
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(f.tex));
}

// libsamp chat_compat_d3dx_draw_text_outline: black 1px up, down, left, right (baked into the atlas), then the colour
static void SampOutlined(float x, float y, const char *s, int n, unsigned rgb)
{
    SampGlyphs(g_sfText, x, y, s, n, CRGBA(0, 0, 0, 255), 1);
    SampGlyphs(g_sfText, x, y, s, n, CRGBA((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255, 255), 0);
}

// libsamp chat_compat_d3dx_draw_text_outline_segments: {RRGGBB} switches the colour
static void SampSegments(float x, float y, const char *s, unsigned rgb)
{
    while (*s)
    {
        int c = SampHex6(s);
        if (c >= 0) { rgb = (unsigned)c; s += 8; continue; }
        int n = 0;
        while (s[n] && SampHex6(s + n) < 0) n++;
        SampOutlined(x, y, s, n, rgb);
        x += SampTextWidth(g_sfText, s, n);
        s += n;
    }
}

// libsamp death_window_compat_weapon_glyph
static char SampWeaponGlyph(int r)
{
    static const char g[] = "%B>(C?&\"!1EEEE$#@D";  // 0..17
    static const char h[] = "623=0+I8H57.A4)PF<;/,";  // 22..42
    if (r >= 0 && r <= 17) return g[r];
    if (r >= 22 && r <= 42) return h[r - 22];
    switch (r)
    {
    case 46: return ':';
    case 49: return 'L';
    case 50: return 'R';
    case 51: return 'Q';
    case 53: return 'J';
    case 54: return 'K';
    case 200: case 201: return 'N';
    }
    return 'J';
}

// libsamp death_window_compat_reason_name (used when the weapon font is missing)
static const char *SampReasonName(int r)
{
    static const char *const a[] = { "Fist", "Brass", "Golf", "Stick", "Knife", "Bat", "Shovel", "Pool", "Katana", "Chainsaw",
        "Melee", "Melee", "Melee", "Melee", "Flower", "Cane", "Grenade", "Gas" };
    static const char *const b[] = { "9mm", "SDPistol", "Deagle", "Shotgun", "SawnOff", "SPAS", "Uzi", "MP5", "AK", "M4", "Tec9",
        "Rifle", "Sniper", "Rocket", "Heatseek", "Flame", "Minigun", "Satchel", "Bomb", "Spray", "Exting" };
    if (r >= 0 && r <= 17) return a[r];
    if (r >= 22 && r <= 42) return b[r - 22];
    switch (r)
    {
    case 46: return "Chute";
    case 49: return "Vehicle";
    case 50: return "Blades";
    case 51: return "Explosion";
    case 53: return "Drown";
    case 54: return "Splat";
    case 200: return "Connect";
    case 201: return "Disconnect";
    }
    return "Death";
}

static void SampDrawChatAndDeaths()
{
    float k = RsGlobal.screenHeight / 600.0f;
    if (!SampFontLoad(g_sfText, 0, (int)(14.0f * k + 0.5f), (int)(k + 0.5f) > 0 ? (int)(k + 0.5f) : 1)) return;
    bool weap = SampFontLoad(g_sfWeap, 1, (int)(20.0f * k + 0.5f), 0);

    CFont::RenderFontBuffer();  // names, textdraws and game text first, as libsamp draws chat after textdraws
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);

    // chat: x 45, y 10, 15px rows, 10-line page anchored at the bottom
    float x = 45.0f * k, y = 10.0f * k, lh = 15.0f * k;
    char input[129];
    int typing = IOSChatInput(input, sizeof(input));
    char shown[144];
    float inputY = y + 10.0f * lh + 5.0f * k;
    if (typing)
    {
        snprintf(shown, sizeof(shown), "> %s%c", input, ((unsigned)(SampMono() * 1000.0) / 450u) % 2u ? ' ' : '_');
        float w = SampTextWidth(g_sfText, shown, (int)strlen(shown)) + 8.0f * k;
        if (w < 28.0f * k) w = 28.0f * k;
        float px = x - 4.0f * k, py = inputY - 2.0f * k, ph = lh + 5.0f * k;
        CSprite2d::RenderVertexBuffer();
        CSprite2d::DrawRect(CRect(px, py, px + w, py + ph), CRGBA(0, 0, 0, 0x33));
        CRGBA edge(255, 255, 255, 0xA0);
        CSprite2d::DrawRect(CRect(px, py, px + w, py + k), edge);
        CSprite2d::DrawRect(CRect(px, py + ph - k, px + w, py + ph), edge);
        CSprite2d::DrawRect(CRect(px, py, px + k, py + ph), edge);
        CSprite2d::DrawRect(CRect(px + w - k, py, px + w, py + ph), edge);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    }
    SampFontBind(g_sfText);
    int count = samp_ios_chat_count();
    for (int i = 0; i < count; i++)
    {
        unsigned rgb = 0xECECECu;
        const char *line = samp_ios_chat_get(i, &rgb);
        char keyed[256]; SampChatKeys(line, keyed, (int)sizeof(keyed)); // PORT-ONLY CHATKEY_V1
        SampSegments(x, y + (10 - count + i) * lh, keyed, rgb);
    }
    if (typing) SampOutlined(x, inputY, shown, (int)strlen(shown), 0xFFFFFFu);
    CSprite2d::RenderVertexBuffer();

    // death window, in libsamp pixels (vw x 600) and then scaled
    float vw = RsGlobal.screenWidth / k, vh = 600.0f;
    float nameW = SampTextWidth(g_sfText, "LONGESTNICKNICKK", 16) / k;
    nameW = nameW < 118.0f ? 118.0f : (nameW > 180.0f ? 180.0f : nameW);
    float weapW = weap ? 30.0f : 70.0f;
    float total = nameW + 5.0f + weapW + nameW;
    float bx = vw <= 800.5f ? vw * 0.65f : vw * 0.75f;
    if (bx + total > vw - 12.0f) bx = vw - total - 12.0f;
    if (bx < 20.0f) bx = 20.0f;
    float by = vh * 0.3f;
    int slots = samp_ios_death_slots();
    for (int i = 0; i < slots; i++)
    {
        char killer[32], killee[32];
        unsigned krgb = 0, ergb = 0;
        int reason = 0, hasKiller = 0;
        if (!samp_ios_death_get(i, killer, &krgb, killee, &ergb, (int)sizeof(killer), &reason, &hasKiller)) continue;
        float ry = (by + i * 30.0f) * k;
        const char *left = hasKiller ? killer : killee;
        int ln = (int)strlen(left);
        float tw = SampTextWidth(g_sfText, left, ln);
        if (tw > nameW * k) tw = nameW * k;
        float weapX = (bx + nameW + 5.0f) * k;
        SampFontBind(g_sfText);
        SampOutlined((bx + nameW) * k - tw, ry, left, ln, hasKiller ? krgb : ergb);
        if (hasKiller) SampOutlined(weapX + weapW * k, ry, killee, (int)strlen(killee), ergb);
        if (weap)
        {
            char glyph[2] = { SampWeaponGlyph(reason), 0 };
            CRGBA col = reason == 200 ? CRGBA(0, 0, 0x44, 255) : reason == 201 ? CRGBA(0x44, 0, 0, 255) : CRGBA(255, 255, 255, 255);
            SampFontBind(g_sfWeap);
            SampGlyphs(g_sfWeap, weapX, ry - 3.0f * k, glyph, 1, col, 0);
        }
        else
        {
            const char *rn = SampReasonName(reason);
            SampOutlined(weapX, ry, rn, (int)strlen(rn), 0xBFC7D5u);
        }
        CSprite2d::RenderVertexBuffer();
    }
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (void *)NULL);
}

void SampNetDraw()
{
    SampPhase("draw-in");
    g_sampDrawMono = SampMono();
    float k = RsGlobal.screenWidth / 1280.0f;
    CFont::SetColor(CRGBA(255, 255, 255, 255));
    CFont::SetEdge(1);
    CFont::SetDropColor(CRGBA(0, 0, 0, 255));
    CFont::SetWrapx(RsGlobal.screenWidth);
    CFont::SetOrientation(FO_LEFT);
    CFont::SetJustify(false);
    CFont::SetProportional(true);
    CFont::SetBackground(false, false);
    CFont::SetSlant(0.0f);
    CFont::SetFontStyle(FO_FONT_STYLE_STANDARD);
    CFont::SetScale(0.55f * k, 1.0f * k);
    SampPrintLine(RsGlobal.screenHeight * 0.92f, g_sampDbg);
    SampDrawLabels();
    SampDrawNameTags();
    SampDrawTextdraws();
    SampDrawGameText();
    SampDrawChatAndDeaths();
    SampPhase("draw-out");
}
