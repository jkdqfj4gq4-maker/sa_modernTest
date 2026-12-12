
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
extern "C" int samp_ios_remote_health(int id);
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
extern "C" int samp_ios_local_set(float *out);
extern "C" void samp_ios_target_reached();
extern "C" void samp_ios_set_world(int w);
extern "C" void samp_ios_set_onfoot_motion(float x, float y, float z, int jet);
extern "C" void samp_ios_set_onfoot_anim(int idx, int flags); // ONFOOT_ANIM_V1
extern "C" void samp_ios_send_onfoot(float x, float y, float z, float h, int lr, int ud);
extern "C" int samp_ios_ctl_take();
extern "C" int samp_ios_class_lock(unsigned *infoSeq);
extern "C" int samp_ios_cam_take();
extern "C" int samp_ios_class_cam(float *pos, float *look);
extern "C" int samp_ios_spawned(); extern "C" void samp_ios_ui_cmd(int c);
extern "C" int samp_ios_interior(); // INTERIOR_V1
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
#include "../Control/restart.h"
extern "C" int samp_ios_weapon_cycle_take();

static CPed *g_sampPed[1000];

extern "C" int samp_ios_veh(int id, int *model, float *pos, float *rot, float *health, int *c1, int *c2, float *q, int *driven, float *spd);
extern "C" unsigned samp_ios_veh_gen(int id);
extern "C" int samp_ios_veh_dirty(int id);
extern "C" int samp_ios_remote_veh(int pid, int *vid, int *seat);
extern "C" int samp_ios_tire_popping();
extern "C" int samp_ios_put_peek(int *vid, int *seat);
extern "C" void samp_ios_put_done();
extern "C" void samp_ios_send_enter(int vid, int passenger);
extern "C" void samp_ios_send_exit(int vid);
extern "C" void samp_ios_send_incar(int vid, const float *q, const float *pos, const float *spd, float vhealth, int keys, int lr, int ud);
extern "C" void samp_ios_send_passenger(int vid, int seat, const float *pos, int keys, int lr, int ud);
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
extern "C" void samp_ios_send_pickup(int id, int type);
extern "C" int samp_ios_label(int id, unsigned *color, float *pos, float *dist, int *los, int *pid, int *vid, char *text);
extern "C" int samp_ios_local_id();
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
extern "C" void samp_ios_send_spectator(float x, float y, float z, int lr, int ud);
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
// STEP_VEH_STATE: libsamp vehicle_compat_apply_script_event and _apply_created_state, as engine calls.
// Departs from libsamp in two places (the user's choice): doors locked uses the door lock, not FREEZE_CAR_POSITION (0x0519),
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
        if ((mask & 4) && s[2] >= 0) v->SetCarDoorLocks(s[2] ? CARLOCK_LOCKED : CARLOCK_UNLOCKED);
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
            if (me->m_pMyVehicle == v) continue;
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
                invState[i] = inv + 1;
                char nb[140];
                snprintf(nb, sizeof(nb), "veh invulnerable v=%d value=%d tire_vulnerable=%d", i, inv, tireVulnerable);
                SampCrumb(nb);
            }
        }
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
            { char cb[64]; snprintf(cb, sizeof(cb), "veh created v=%d m=%d", i, model); SampCrumb(cb); }
            SampLogVehPool("created", i, model);
            continue;
        }
        if (on && v && v != me->m_pMyVehicle)
        {
            if (samp_ios_veh_dirty(i))
            {
                v->SetPosition(CVector(pos[0], pos[1], pos[2]));
                v->SetHeading(rot * 0.0174533f);
                v->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                v->m_nHealth = health;
            }
            if (driven)
            {
                if (!wasDriven[i]) { wasDriven[i] = 1; v->SetStatus(STATUS_PLAYER_REMOTE); SampCrumb("veh remote driven"); }
                SampVehSetQuat(v, q);
                v->SetPosition(CVector(pos[0], pos[1], pos[2]));
                v->m_vecMoveSpeed = CVector(spd[0], spd[1], spd[2]);
                v->m_nHealth = health;
                v->UpdateRwFrame();
            }
            else if (wasDriven[i])
            {
                wasDriven[i] = 0;
                v->SetStatus(STATUS_ABANDONED);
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
            int h = CPickups::GenerateNewOne(CVector(pos[0], pos[1], pos[2]), (UInt32)model, (UInt8)type, 0, 0, false, NULL);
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
        if (shopTouch && now >= g_sampPickNext[i])
        {
            samp_ios_send_pickup(i, type);
            g_sampPickNext[i] = now + 1.5;
        }
        else if (type != PICKUP_IN_SHOP && now >= g_sampPickNext[i] && CPickups::IsPickUpPickedUp(g_sampPickH[i]))
        {
            samp_ios_send_pickup(i, type);
            g_sampPickNext[i] = now + 0.25;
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
        int aid = a->GetAnimId(), agrp = a->GetAnimGrp();
        if (blend > 0.001f && aid >= 0 && !(fl & 0x8000u) && ((fl & 0x1u) || (fl & 0x10u)))
        {
            int idx = SampAnimIndex(agrp, aid);
            if (idx > 0)
            {
                float score = blend + ((fl & 0x10u) ? 0.125f : 0.0f);
                if (!found || score > bestScore) { bestIdx = idx; bestFlags = (int)(short)fl; bestScore = score; found = 1; }
            }
        }
        a = RpAnimBlendGetNextAssociation(a);
    }
    samp_ios_set_onfoot_anim(found ? bestIdx : 0, found ? bestFlags : 0);
}

static void SampLocalSend(CPed *me, CPad *pad, const CVector &pp)
{
    static int lastVid = -1, lastPass = 0, enterVid = -1;
    if (g_spec)
    {
        // libsamp: while spectating, client_spectator_sync_compat is sent instead of the on-foot, vehicle, aim and bullet syncs
        CVector sc = TheCamera.GetPosition();
        samp_ios_send_spectator(sc.x, sc.y, sc.z, pad->NewState.LeftStickX, pad->NewState.LeftStickY);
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
    int vid = cv ? SampVehIdOf(cv) : -1;
    if (!cv)
    {
        CTask *pe = me->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER);
        if (pe)
        {
            CVehicle *tv = ((CTaskComplexEnterCar *)pe)->GetTargetVehicle();
            int ev = tv ? SampVehIdOf(tv) : -1;
            if (ev >= 0 && ev != enterVid) { enterVid = ev; samp_ios_send_enter(ev, 1); }
        }
        else enterVid = -1;
        if (lastVid >= 0)
        {
            if (lastPass && !g_sampSrvEject) samp_ios_send_exit(lastVid);
            g_sampSrvEject = 0;
            lastVid = -1;
        }
    }
    if (vid < 0)
    {
        samp_ios_set_onfoot_motion(me->m_vecMoveSpeed.x, me->m_vecMoveSpeed.y, me->m_vecMoveSpeed.z, me->GetPedIntelligence()->GetTaskJetPack() ? 1 : 0);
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
        float qh = me->m_fCurrentHeading; // ONFOOT_QUAT_V1: libsamp runtime_bridge.c:40054
        {
            const CVector &qr = me->GetMatrix().GetRight();
            float ql = qr.x * qr.x + qr.y * qr.y;
            if (__builtin_isfinite(qr.x) && __builtin_isfinite(qr.y) && ql > 0.000001f) qh = atan2f(qr.y, qr.x);
            if (!__builtin_isfinite(qh)) qh = 0.0f;
        }
        samp_ios_send_onfoot(pp.x, pp.y, pp.z, qh, pad->NewState.LeftStickX, pad->NewState.LeftStickY);
        return;
    }
    lastVid = vid;
    int keys = 0;
    if (pad->GetAccelerate() > 0) keys |= 8;
    if (pad->GetBrake() > 0) keys |= 32;
    if (pad->GetHandBrake() > 0) keys |= 128;
    if (cv->pDriver == me)
    {
        lastPass = 0;
        float q[4];
        SampVehGetQuat(cv, q);
        CVector vp = cv->GetPosition();
        float vpos[3] = { vp.x, vp.y, vp.z };
        float vspd[3] = { cv->m_vecMoveSpeed.x, cv->m_vecMoveSpeed.y, cv->m_vecMoveSpeed.z };
        samp_ios_send_incar(vid, q, vpos, vspd, cv->m_nHealth, keys, pad->NewState.LeftStickX, 0);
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
            samp_ios_send_passenger(vid, seat, ppos, keys, pad->NewState.LeftStickX, 0);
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
static void SampSendAim(CPed *me, CWeapon *w, int wt)
{
    if (!samp_ios_aim_due()) return;
    CCam &cam = TheCamera.Cams[0];
    float front[3] = { cam.Front.x, cam.Front.y, cam.Front.z };
    float pos[3] = { cam.Source.x, cam.Source.y, cam.Source.z };
    int src = 2;
    bool ok = SampFin(front[0]) && SampFin(front[1]) && SampFin(front[2]) && SampFin(pos[0]) && SampFin(pos[1]) && SampFin(pos[2])
        && pos[0] > -20000.0f && pos[0] < 20000.0f && pos[1] > -20000.0f && pos[1] < 20000.0f && pos[2] > -1000.0f && pos[2] < 200000.0f
        && (front[0] * front[0] + front[1] * front[1] + front[2] * front[2]) > 0.000001f;
    if (!ok)
    {
        src = 1;
        CVector fw = me->GetForward();
        CVector pp = me->GetPosition();
        front[0] = fw.x; front[1] = fw.y; front[2] = fw.z;
        pos[0] = pp.x - fw.x * 2.0f; pos[1] = pp.y - fw.y * 2.0f; pos[2] = pp.z + 0.7f;
    }
    int mode = (int)((unsigned)cam.Mode & 0xFFu);
    if (mode == 0 || mode == 0xFF) mode = 4;
    float aimZ = 0.0f;
    CPlayerPedData *pd = me->GetPlayerData();
    if (pd && SampFin(pd->m_fLookPitch) && pd->m_fLookPitch > -10.0f && pd->m_fLookPitch < 10.0f) aimZ = pd->m_fLookPitch;
    unsigned ws = ((wt >= 22 && wt <= 38) || wt == 41 || wt == 42 || wt == 43) ? 2u : 0u;
    if (me->m_nCurrentWeapon >= 0 && me->m_nCurrentWeapon < 13)
    {
        unsigned clip = (unsigned)w->m_nAmmoInClip;
        if (w->m_eState == WEAPONSTATE_RELOADING) ws = 3u;
        else if (clip > 1u && clip < 1000000u) ws = 2u;
        else if (clip == 1u) ws = 1u;
        else ws = 0u;
    }
    float z = (cam.FOV - 35.0f) / 35.0f;
    unsigned zb = 0u;
    if (SampFin(z) && z > 0.0f) { if (z > 1.0f) z = 1.0f; zb = (unsigned)(z * 63.0f + 0.5f); }
    samp_ios_send_aim(mode, front, pos, aimZ, (int)((zb & 0x3Fu) | ((ws & 3u) << 6)), wt, src);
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
extern "C" void SampBulletImpactHook(int weapon, void *firedBy, void *victim, const float *start, const float *end, const float *colPoint)
{
    CPed *me = FindPlayerPed();
    if (!me || firedBy != (void *)me || !samp_ios_spawned() || !SampFirearm(weapon) || !start) return;
    const float *hv = victim ? colPoint : end; // a miss never reads the col point
    if (!hv) return;
    float o[3] = { start[0], start[1], start[2] };
    float h[3] = { hv[0], hv[1], hv[2] };
    for (int i = 0; i < 3; i++)
        if (!__builtin_isfinite(o[i]) || !__builtin_isfinite(h[i])) return;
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
        }
        else
        {
            off[0] = h[0]; off[1] = h[1]; off[2] = h[2];
        }
    }
    samp_ios_send_impact(weapon, type, id, o, h, off);
}
// true: the hit was on a remote player, GTA's local damage is skipped
extern "C" bool SampDamageResponseHook(const void *damager, float damage, int bodypart, int weapon, void *victim)
{
    CPed *me = FindPlayerPed();
    if (!me || !victim || damager != (const void *)me) return false;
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
static void SampCombat(CPed *me)
{
    if (!samp_ios_spawned()) return;
    SampWeaponApply(me);
    { int wc = samp_ios_weapon_cycle_take(); if (wc) SampWeaponCycle(me, wc); }
    SampWeaponGuard(me);
    static int lastWeapon = -1, lastClip = -1, lastTotal = -1, dead = 0;
    static double lastShot = 0.0;
    CWeapon *w = me->GetWeapon();
    int wt = (int)w->m_eWeaponType;
    samp_ios_set_local_state((int)me->m_nHealth, (int)me->m_nArmour, wt, w->m_eState == WEAPONSTATE_FIRING ? 4 : 0);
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
            me->Teleport(p, false);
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
        else if (kind == 8) { g_camAttachOn = 0; g_camInterpOn = 0; }
        else if (kind == 9) { g_camAttachOn = 0; g_camInterpOn = 0; g_spec = 0; g_specType = 0; }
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
    lastTick = nowTick;
    SampInstallCrashHandler();
    g_sampTickMono = SampMono();
    static double lastFlush = 0.0;
    if (nowTick - lastFlush >= 1.0) { fflush(NULL); lastFlush = nowTick; }
    samp_ios_tick();
    SampPhase("net-done");
    CPed *me = FindPlayerPed();
    if (!me) return;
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
        if (in >= 0 && in != appliedInt)
        {
            appliedInt = in;
            CGame::currArea = in;
            CStreaming::RemoveBuildingsNotInArea(in);
            me->SetAreaCode(in);
            CColStore::RequestCollision(me->GetPosition(), in);
            char ib[64];
            snprintf(ib, sizeof(ib), "interior: applied %d", in);
            SampCrumb(ib);
        }
    }
    SampCombat(me);
    CPad *cpad = CPad::GetPad(0); { static int pb[3]; int nb[3] = { cpad->NewState.LeftShoulder1 ? 1 : 0, cpad->NewState.RightShoulder1 ? 1 : 0, cpad->NewState.ButtonCross ? 1 : 0 }; for (int k = 0; k < 3; k++) { if (nb[k] && !pb[k] && !samp_ios_spawned()) samp_ios_ui_cmd(k + 1); pb[k] = nb[k]; } }
    // GTA's own CONVERSATION_NO: keyboard N (also a spawned N key) or D-pad left
    if (cpad->ConversationNoJustDown()) { samp_ios_ui_cmd(9); SampCrumb("key N requested"); }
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
    static int posHold = 0;
    static CVector holdPos;
    static double holdStart = 0.0;
    static bool holdNoFreeze = false; // NOFREEZE_V1 (test): skip bCoorsFrozenByScript when the server put us in an interior
    float lp[4];
    if (samp_ios_local_set(lp))
    {
        { // ENEXSYNC_V1: a server setpos applies the server's interior first, so a stock-marker area can't strand the hold
            int si = samp_ios_interior();
            if (si >= 0 && (int)CGame::currArea != si)
            {
                char eb[80];
                snprintf(eb, sizeof(eb), "setpos: area %d -> server interior %d", (int)CGame::currArea, si);
                SampCrumb(eb);
                CGame::currArea = si;
                CStreaming::RemoveBuildingsNotInArea(si);
                me->SetAreaCode(si);
            }
        }
        holdPos = CVector(lp[0], lp[1], lp[2]);
        holdNoFreeze = false; // INTERIORFREEZE_V1: freeze interior teleport until collision/IPL ready
        CColStore::RequestCollision(holdPos, CGame::currArea);
        me->Teleport(holdPos, false);
        float hd = lp[3] * 0.0174533f;
        me->m_fCurrentHeading = hd;
        me->m_fDesiredHeading = hd;
        me->SetHeading(hd);
        TheCamera.SetCameraDirectlyBehindForFollowPed_CamOnAString();
        samp_ios_target_reached();
        posHold = 1;
        holdStart = SampClock();
        g_sampTeleHoldUntil = holdStart + 1.5;
        g_sampN++;
        char hb[128];
        snprintf(hb, sizeof(hb), "setpos_hold: begin %.1f %.1f %.1f area=%d", holdPos.x, holdPos.y, holdPos.z, (int)CGame::currArea);
        SampCrumb(hb);
    }
    if (posHold)
    {
        me->m_nPhysicalFlags.bCoorsFrozenByScript = !holdNoFreeze;
        int colOk = CColStore::HasCollisionLoaded(holdPos, CGame::currArea) ? 1 : 0;
        int iplOk = CIplStore::HaveIplsLoaded(holdPos, CGame::currArea) ? 1 : 0;
        int reqN = CStreaming::GetNumberModelsRequested();
        double heldFor = SampClock() - holdStart;
        static double holdLogAt = 0.0;
        if (SampClock() - holdLogAt >= 1.0)
        {
            char wb[128];
            holdLogAt = SampClock();
            snprintf(wb, sizeof(wb), "setpos_hold: waiting col=%d ipl=%d models_requested=%d held=%.0f ms", colOk, iplOk, reqN, heldFor * 1000.0);
            SampCrumb(wb);
        }
        if (colOk && iplOk && (reqN == 0 || heldFor >= 3.0)) // EXTFREEZE_V1: max hold 6.0 -> 3.0 s
        {
            posHold = 0;
            char hb[96];
            snprintf(hb, sizeof(hb), "setpos_hold: world loaded after %.0f ms models_requested=%d", (SampClock() - holdStart) * 1000.0, reqN);
            SampCrumb(hb);
            if (samp_ios_spawned())
            {
                me->m_nPhysicalFlags.bCoorsFrozenByScript = false;
                SampCrumb("setpos_hold: released");
            }
        }
    }
    // libsamp refresh_local_streaming_from_entity_compat: every 500 ms once moved 35 m
    if (samp_ios_spawned())
    {
        static double refAt = 0.0;
        static CVector refPos;
        CVector p = me->m_nPedFlags.bInVehicle && me->m_pMyVehicle ? me->m_pMyVehicle->GetPosition() : me->GetPosition();
        float dx = p.x - refPos.x, dy = p.y - refPos.y, dz = p.z - refPos.z;
        double now = SampClock();
        if (refAt == 0.0 || (now - refAt >= 0.5 && dx * dx + dy * dy + dz * dz >= 35.0f * 35.0f))
        {
            refAt = now;
            refPos = p;
            CColStore::RequestCollision(p, CGame::currArea);
        }
    }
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
        static int pedWant[1000]; static signed char skOk[312]; static double upAt[1000]; // SKINUPGRADE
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
        // SKINUPGRADE: ped spawned with fallback skin; swap to the real skin once it streams in (non-blocking)
        if (on && g_sampPed[i] && pedWant[i] > 0 && pedWant[i] != pedModel[i])
        {
            if (CStreaming::HasModelLoaded(pedWant[i]))
            {
                SampCrumb("skin upgrade");
                CWorld::Remove(g_sampPed[i]);
                delete g_sampPed[i];
                g_sampPed[i] = NULL;
                pedWant[i] = 0;
            }
            else
            {
                double upNow = SampClock();
                if (upNow - upAt[i] > 1.0) { upAt[i] = upNow; CStreaming::RequestModel(pedWant[i], STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED); }
            }
        }
        if (on && !g_sampPed[i])
        {
            int m = skin;
            if (m <= 0 || m > 311 || m == 74 || (m >= 290 && m <= 299 && !SampSpecialSkin(m))) m = 7;
            int mWant = m;
            if (!CStreaming::HasModelLoaded(m))
            {
                static double reqAt[312];
                double nowR = SampClock() + 1.0;
                if (reqAt[m] == 0.0)
                {
                    reqAt[m] = nowR;
                    { char cb[64]; snprintf(cb, sizeof(cb), "skin load begin p=%d m=%d", i, m); SampCrumb(cb); }
                    // SKINCHECK: only request a ped model that has model info and is in the IMG
                    CBaseModelInfo *smi = CModelInfo::GetModelInfo(m);
                    int sped = smi && smi->GetModelType() == MI_TYPE_PED;
                    int scd = CStreaming::IsObjectInCdImage(m) ? 1 : 0;
                    { char cb[96]; snprintf(cb, sizeof(cb), "skin check m=%d ped=%d cd=%d txd=%d anim=%d", m, sped, scd, smi ? (int)smi->GetTexDictionary() : -1, smi ? (int)smi->GetAnimFileIndex() : -1); SampCrumb(cb); }
                    // SKINGATE (libsamp remote_player_compat_skin_valid): 0..311, not 74, ped type, in IMG
                    if (sped && scd && m >= 0 && m <= 311 && m != 74) { skOk[m] = 1; CStreaming::RequestModel(m, STRFLAG_DONTDELETE | STRFLAG_MISSION_REQUIRED); }
                    else { skOk[m] = 2; reqAt[m] = 0.0; m = 0; SampCrumb("skin gate: not streamable, fallback 0 now"); }
                    // SKINASYNC: no blocking load here, normal streaming loads the model
                    SampCrumb("skin requested");
                }
                if (nowR - reqAt[m] < 3.0 || !CStreaming::HasModelLoaded(0)) continue;
                reqAt[m] = 0.0;
                m = 0; SampCrumb("skin fallback");
            }
            { char cb[64]; snprintf(cb, sizeof(cb), "addped begin p=%d m=%d s=%d", i, m, skin); SampCrumb(cb); }
            g_sampPed[i] = CPopulation::AddPed(PEDTYPE_CIVMALE, m, CVector(pos[0], pos[1], pos[2]), false);
            if (g_sampPed[i])
            {
                g_sampPed[i]->SetCharCreatedBy(MISSION_CHAR);
                pedModel[i] = m;
                pedWant[i] = (m != mWant && skOk[mWant] == 1) ? mWant : 0;
                pedGen[i] = samp_ios_remote_gen(i);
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
        if (on && g_sampPed[i]) SampPedVehicle(i, g_sampPed[i]);
        if (on && g_sampPed[i]) SampApplyFightStyle(g_sampPed[i], samp_ios_fight_style(i), i);
        if (on && g_sampPed[i]) SampRemoteWeapon(i, g_sampPed[i]);
        if (on && g_sampPed[i] && !g_sampPed[i]->m_nPedFlags.bInVehicle)
        {
            float hd = rot * 0.0174533f;
            g_sampPed[i]->SetPosition(CVector(pos[0], pos[1], pos[2]));
            g_sampPed[i]->m_fCurrentHeading = hd;
            g_sampPed[i]->m_fDesiredHeading = hd;
            g_sampPed[i]->SetHeading(hd);
            {
                static float spLast[1000][3]; static double spT[1000]; static float spV[1000]; static int spOk[1000]; static int spCr[1000];
                struct timespec spTs; clock_gettime(CLOCK_MONOTONIC, &spTs);
                double spNow = (double)spTs.tv_sec + (double)spTs.tv_nsec * 1e-9;
                float spDx = pos[0] - spLast[i][0], spDy = pos[1] - spLast[i][1];
                if (!spOk[i]) { spLast[i][0] = pos[0]; spLast[i][1] = pos[1]; spT[i] = spNow; spOk[i] = 1; }
                else if ((spDx != 0.0f || spDy != 0.0f) && spNow - spT[i] > 0.001)
                {
                    float spS = sqrtf(spDx * spDx + spDy * spDy) / (float)(spNow - spT[i]);
                    if (spS > 12.0f) spS = 0.0f;
                    spV[i] = spV[i] * 0.5f + spS * 0.5f;
                    spLast[i][0] = pos[0]; spLast[i][1] = pos[1]; spT[i] = spNow;
                }
                else if (spNow - spT[i] > 0.4) spV[i] = 0.0f;
                int spM = spV[i] < 0.5f ? PEDMOVE_STILL : (spV[i] < 3.0f ? PEDMOVE_WALK : (spV[i] < 5.5f ? PEDMOVE_RUN : PEDMOVE_SPRINT));
                g_sampPed[i]->SetMoveState((eMoveState)spM);
                g_sampPed[i]->SetMoveAnim();
                if (spM >= PEDMOVE_WALK && !spCr[i]) { spCr[i] = 1; SampCrumb("move anim"); }
            }
        }
    }
    SampPhase("remote-done");
    CVector pp = me->GetPosition();
    snprintf(g_sampDbg, sizeof(g_sampDbg), "me %.0f %.0f %.0f  moved %d", pp.x, pp.y, pp.z, g_sampN);
    CPad *pad = CPad::GetPad(0);
    SampLocalSend(me, pad, pp);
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
        SampSegments(x, y + (10 - count + i) * lh, line, rgb);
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
