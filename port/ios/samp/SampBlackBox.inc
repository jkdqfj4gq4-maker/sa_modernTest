// SampBlackBox.inc: crash / freeze / silent-kill black box for the iOS SAMP port. Included from SampGame.inc after SampLogContext.
// Everything it writes goes to the usual logs: samp_crumb.log (lines starting "bb "), samp_crash.log, plus samp_last_state.log
// (overwritten once a second, survives a kill) and samp_running.flag (exists only while a session is alive).
// REMOVE IT: add  #define SAMP_BB_OFF  above the include (every hook becomes an empty function), or delete the include and the Bb hook lines.
// Reads only: it changes no game state. Needs SampCrumb, SampCrashLine, SampMono, SampPhase's g_sampPhaseName, g_sampMainThread,
// g_sampPed, g_sampVeh, SAMP_RUN from SampGame.inc.
#include <stdarg.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>
#if defined(__APPLE__)
#include <mach/mach.h>
#include <mach-o/dyld.h>
#include <mach-o/getsect.h>
#include <mach-o/loader.h>
#include <sys/sysctl.h>
#include <dispatch/dispatch.h>
#include <os/proc.h>
#include <dlfcn.h>
#endif

#ifdef SAMP_BB_OFF
static void SampBbPhaseHook(const char *) {}
static void SampBbStartup() {}
static void SampBbInstallAltStack() {}
static void SampBbTick() {}
static void SampBbCrashExtra(int, void *, bool) {}
static void SampBbWatchdogGap(double) {}
static void SampBbFreezeReport(double) {}
static void SampBbFreezeLater(double) {}
#else

#define SAMP_BB_PHASES 64
#define SAMP_BB_SNAPS 12
#define SAMP_BB_NPOOLS 18
#define SAMP_BB_BUF 1800
#if defined(__APPLE__)
#define SAMP_BB_ISMAIN (pthread_main_np() ? 1 : 0)
#else
#define SAMP_BB_ISMAIN 0
#endif

static volatile int g_bbOn = 0;
static struct { const char *name; double t; } g_bbPhase[SAMP_BB_PHASES];
static unsigned g_bbPhaseN = 0;
static const char *volatile g_bbPhaseCur = "none";
static volatile double g_bbPhaseT = 0.0;
static char g_bbBuf[2][SAMP_BB_BUF];
static volatile int g_bbBufIdx = 0;
static char g_bbSnap[SAMP_BB_SNAPS][240];
static unsigned g_bbSnapN = 0;
static int g_bbStateFd = -1;
static volatile unsigned g_bbFrame = 0;
static volatile double g_bbBootMono = 0.0;
static volatile int g_bbPressure = 0;
static volatile int g_bbFreezeOpen = 0;
static char g_bbImageLine[420] = "bb image: unavailable";
static uintptr_t g_bbTextLo = 0, g_bbTextHi = 0;
static long g_bbSlide = 0;
static uintptr_t g_bbMainStackLo = 0, g_bbMainStackHi = 0;
#if defined(__APPLE__)
static mach_port_t g_bbMainMach = MACH_PORT_NULL;
#endif

static int SampBbCat(char *b, int cap, int n, const char *fmt, ...)
{
    if (n < 0) n = 0;
    if (n >= cap - 1) return cap - 1;
    va_list ap;
    va_start(ap, fmt);
    int w = vsnprintf(b + n, (size_t)(cap - n), fmt, ap);
    va_end(ap);
    if (w < 0) return n;
    if (w >= cap - n) return cap - 1;
    return n + w;
}
static void SampBbNote(const char *fmt, ...)
{
    char b[420];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    SampCrumb(b);
}
static void SampBbLine(int fd, const char *fmt, ...)
{
    char b[420];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    SampCrashLine(fd, b);
}

// ---- phase history: SampPhase calls this on every phase change -------------------------------------------------------
static void SampBbPhaseHook(const char *t)
{
    double now = SampMono();
    unsigned i = __atomic_fetch_add(&g_bbPhaseN, 1u, __ATOMIC_RELAXED) % SAMP_BB_PHASES;
    g_bbPhase[i].name = t;
    g_bbPhase[i].t = now;
    const char *prev = g_bbPhaseCur;
    double pt = g_bbPhaseT;
    g_bbPhaseCur = t;
    g_bbPhaseT = now;
    static double lastWarn = 0.0;
    if (g_bbOn && pt > 0.0 && now - pt > 0.25 && now - lastWarn > 0.5)
    {
        lastWarn = now;
        SampBbNote("bb SLOW PHASE: %s -> %s took %.0f ms (frame %u)", prev ? prev : "?", t ? t : "?", (now - pt) * 1000.0, g_bbFrame);
    }
}
static void SampBbDumpPhases(int fd, int maxN)
{
    unsigned n = g_bbPhaseN;
    unsigned start = n > (unsigned)maxN ? n - (unsigned)maxN : 0u;
    double now = SampMono();
    SampBbLine(fd, "bb phase history, oldest first (ms before now; %u transitions total):", n);
    for (unsigned k = start; k < n; k++)
    {
        const char *nm = g_bbPhase[k % SAMP_BB_PHASES].name;
        double t = g_bbPhase[k % SAMP_BB_PHASES].t;
        SampBbLine(fd, "  -%8.1f ms  %s", (now - t) * 1000.0, nm ? nm : "?");
    }
}

// ---- memory, threads --------------------------------------------------------------------------------------------------
struct SampBbMem { int footprintMB, residentMB, availMB, threads; };
static void SampBbReadMem(SampBbMem &m, bool withThreads)
{
    m.footprintMB = m.residentMB = m.availMB = m.threads = -1;
#if defined(__APPLE__)
    task_vm_info_data_t vi;
    mach_msg_type_number_t cnt = TASK_VM_INFO_COUNT;
    if (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&vi, &cnt) == KERN_SUCCESS)
    {
        m.footprintMB = (int)(vi.phys_footprint >> 20);
        m.residentMB = (int)(vi.resident_size >> 20);
    }
    m.availMB = (int)(os_proc_available_memory() >> 20);
    if (withThreads)
    {
        thread_act_array_t th = NULL;
        mach_msg_type_number_t tn = 0;
        if (task_threads(mach_task_self(), &th, &tn) == KERN_SUCCESS)
        {
            m.threads = (int)tn;
            for (mach_msg_type_number_t i = 0; i < tn; i++) mach_port_deallocate(mach_task_self(), th[i]);
            vm_deallocate(mach_task_self(), (vm_address_t)th, tn * sizeof(thread_t));
        }
    }
#else
    (void)withThreads;
#endif
}

// ---- streaming and pool state ------------------------------------------------------------------------------------------
// ms_memoryUsed and ms_channel are private in CStreaming. A explicit template instantiation may name a private member,
// and that is the only way this file reads them without editing Streaming.h. Read-only.
template <typename Tag, typename Tag::type M> struct SampBbRob { friend typename Tag::type SampBbGet(Tag) { return M; } };
struct SampBbTagMem { typedef int32 *type; friend type SampBbGet(SampBbTagMem); };
template struct SampBbRob<SampBbTagMem, &CStreaming::ms_memoryUsed>;
struct SampBbTagCh { typedef CStreaming::StreamChannel (*type)[NUM_STREAMING_CHANNELS]; friend type SampBbGet(SampBbTagCh); };
template struct SampBbRob<SampBbTagCh, &CStreaming::ms_channel>;

static int SampBbStreamText(char *b, int cap, int n)
{
    int32 used = *SampBbGet(SampBbTagMem());
    n = SampBbCat(b, cap, n, "bb stream used=%d avail=%u requested=%d pedsLoaded=%d", (int)used, (unsigned)CStreaming::ms_memoryAvailable,
                  (int)CStreaming::GetNumberModelsRequested(), (int)CStreaming::ms_numPedsLoaded);
    CStreaming::StreamChannel (*ch)[NUM_STREAMING_CHANNELS] = SampBbGet(SampBbTagCh());
    for (int c = 0; c < NUM_STREAMING_CHANNELS; c++)
    {
        CStreaming::StreamChannel &s = (*ch)[c];
        n = SampBbCat(b, cap, n, " ch%d=st%d size=%d tries=%d err=%d models[", c, (int)s.status, (int)s.loadSize, (int)s.attempts, (int)s.error);
        for (int k = 0; k < NUM_STREAMING_CHANNEL_MODELS; k++)
            if (s.currentLoading[k] >= 0) n = SampBbCat(b, cap, n, "%d,", (int)s.currentLoading[k]);
        n = SampBbCat(b, cap, n, "]");
    }
    return n;
}
template <class P> static void SampBbPoolCount(P *p, int &used, int &size)
{
    if (!p) { used = size = -1; return; }
    size = (int)p->GetSize();
    if (size <= 0 || size > 4000000) { used = -1; return; }
    used = (int)p->GetNoOfUsedSpaces();
}
static const char *const g_bbPoolName[SAMP_BB_NPOOLS] = { "ptrS", "ptrD", "entry", "ped", "veh", "bld", "obj", "dummy", "col", "task", "event",
                                                         "route", "patrol", "nroute", "talloc", "pedint", "pedattr", "vstruct" };
static int g_bbPoolUsed[SAMP_BB_NPOOLS], g_bbPoolSize[SAMP_BB_NPOOLS], g_bbPoolLvl[SAMP_BB_NPOOLS];
static void SampBbReadPools()
{
#define SAMP_BB_P(i, p) SampBbPoolCount(p, g_bbPoolUsed[i], g_bbPoolSize[i])
    SAMP_BB_P(0, CPools::ms_pPtrNodeSingleLinkPool);
    SAMP_BB_P(1, CPools::ms_pPtrNodeDoubleLinkPool);
    g_bbPoolUsed[2] = g_bbPoolSize[2] = -1; // CEntryInfoNode is an incomplete type here (sizeof fails in Pool.h:27)
    SAMP_BB_P(3, CPools::ms_pPedPool);
    SAMP_BB_P(4, CPools::ms_pVehiclePool);
    g_bbPoolUsed[5] = g_bbPoolSize[5] = -1; // CBuilding is an incomplete type here (sizeof fails in Pool.h:27)
    SAMP_BB_P(6, CPools::ms_pObjectPool);
    g_bbPoolUsed[7] = g_bbPoolSize[7] = -1; // CDummy is an incomplete type here (sizeof fails in Pool.h:27)
    SAMP_BB_P(8, CPools::ms_pColModelPool);
    SAMP_BB_P(9, CPools::ms_pTaskPool);
    SAMP_BB_P(10, CPools::ms_pEventPool);
    g_bbPoolUsed[11] = g_bbPoolSize[11] = -1; // CPointRoute is an incomplete type here (sizeof fails in Pool.h:27)
    g_bbPoolUsed[12] = g_bbPoolSize[12] = -1; // CPatrolRoute is an incomplete type here (sizeof fails in Pool.h:27)
    g_bbPoolUsed[13] = g_bbPoolSize[13] = -1; // CNodeRoute is an incomplete type here (sizeof fails in Pool.h:27)
    g_bbPoolUsed[14] = g_bbPoolSize[14] = -1; // CTaskAllocatorPlayerCommandAttack is an incomplete type here (sizeof fails in Pool.h:27)
    SAMP_BB_P(15, CPools::ms_pPedIntelligencePool);
    SAMP_BB_P(16, CPools::ms_pPedAttractorPool);
    SAMP_BB_P(17, CVehicleModelInfo::CVehicleStructure::m_pInfoPool);
#undef SAMP_BB_P
}

// ---- the 1 Hz snapshot ------------------------------------------------------------------------------------------------
static void SampBbWriteState(const char *buf, int len)
{
    if (g_bbStateFd < 0 || len <= 0) return;
    ssize_t r = ::pwrite(g_bbStateFd, buf, (size_t)len, 0);
    r = (ssize_t)::ftruncate(g_bbStateFd, (off_t)len);
    (void)r;
}
static const char *SampBbPressureName(int p) { return p >= 2 ? "critical" : (p == 1 ? "warn" : "normal"); }
static void SampBbSnapshot(double now, double fps, double maxdt)
{
    SampBbMem m;
    SampBbReadMem(m, true);
    SampBbReadPools();
    int nPed = 0, nVeh = 0;
    for (int i = 0; i < 1000; i++) if (g_sampPed[i]) nPed++;
    for (int i = 0; i < 2000; i++) if (g_sampVeh[i]) nVeh++;
    float px = 0.f, py = 0.f, pz = 0.f;
    CPed *pl = FindPlayerPed();
    if (pl) { CVector v = pl->GetPosition(); px = v.x; py = v.y; pz = v.z; }
    int idx = 1 - g_bbBufIdx;
    char *b = g_bbBuf[idx];
    int n = 0;
    n = SampBbCat(b, SAMP_BB_BUF, n, "bb last state wall=%ld\n", (long)time(NULL));
    n = SampBbCat(b, SAMP_BB_BUF, n, "bb frame=%u mono=%.1f up=%.0fs phase=%s area=%d pos=%.1f,%.1f,%.1f fps=%.1f maxtick=%.0fms\n", (unsigned)g_bbFrame, now,
                  now - g_bbBootMono, g_sampPhaseName, (int)CGame::currArea, px, py, pz, fps, maxdt * 1000.0);
    n = SampBbCat(b, SAMP_BB_BUF, n, "bb mem footprint=%dMB resident=%dMB avail_before_kill=%dMB threads=%d pressure=%s\n", m.footprintMB, m.residentMB, m.availMB,
                  m.threads, SampBbPressureName(g_bbPressure));
    n = SampBbStreamText(b, SAMP_BB_BUF, n);
    n = SampBbCat(b, SAMP_BB_BUF, n, "\nbb pools");
    for (int i = 0; i < SAMP_BB_NPOOLS; i++) n = SampBbCat(b, SAMP_BB_BUF, n, " %s=%d/%d", g_bbPoolName[i], g_bbPoolUsed[i], g_bbPoolSize[i]);
    n = SampBbCat(b, SAMP_BB_BUF, n, "\nbb samp peds=%d vehs=%d\n", nPed, nVeh);
    g_bbBufIdx = idx;
    SampBbWriteState(b, n);
    // short line for the crash-time ring
    unsigned s = g_bbSnapN % SAMP_BB_SNAPS;
    snprintf(g_bbSnap[s], sizeof(g_bbSnap[s]), "frame=%u up=%.0fs phase=%s fps=%.0f foot=%dMB avail=%dMB thr=%d ped=%d/%d veh=%d/%d samp=%d/%d pos=%.0f,%.0f,%.0f",
             (unsigned)g_bbFrame, now - g_bbBootMono, g_sampPhaseName, fps, m.footprintMB, m.availMB, m.threads, g_bbPoolUsed[3], g_bbPoolSize[3],
             g_bbPoolUsed[4], g_bbPoolSize[4], nPed, nVeh, px, py, pz);
    g_bbSnapN++;
    // warnings, each rate limited by level so a steady state stays quiet
    for (int i = 0; i < SAMP_BB_NPOOLS; i++)
    {
        if (g_bbPoolSize[i] <= 0 || g_bbPoolUsed[i] < 0) continue;
        int pct = (int)((long long)g_bbPoolUsed[i] * 100 / g_bbPoolSize[i]);
        int lvl = g_bbPoolUsed[i] >= g_bbPoolSize[i] ? 3 : (pct >= 95 ? 2 : (pct >= 85 ? 1 : 0));
        if (lvl > g_bbPoolLvl[i])
            SampBbNote("bb POOL %s %s: %d/%d (%d%%) frame=%u phase=%s", g_bbPoolName[i], lvl == 3 ? "FULL" : "nearly full", g_bbPoolUsed[i], g_bbPoolSize[i], pct,
                       (unsigned)g_bbFrame, g_sampPhaseName);
        if (lvl > g_bbPoolLvl[i] || pct < 80) g_bbPoolLvl[i] = pct < 80 ? 0 : lvl;
    }
    static int lastFoot = 0, lastAvailLvl = 0;
    if (m.footprintMB >= 0 && (m.footprintMB >= lastFoot + 100 || m.footprintMB + 150 <= lastFoot))
    {
        SampBbNote("bb MEMORY footprint %dMB -> %dMB (avail_before_kill=%dMB) phase=%s", lastFoot, m.footprintMB, m.availMB, g_sampPhaseName);
        lastFoot = m.footprintMB;
    }
    int availLvl = m.availMB < 0 ? 0 : (m.availMB < 150 ? 3 : (m.availMB < 300 ? 2 : (m.availMB < 600 ? 1 : 0)));
    if (availLvl > lastAvailLvl)
        SampBbNote("bb MEMORY LOW: only %dMB left before the system kills this app (footprint=%dMB, level %d)", m.availMB, m.footprintMB, availLvl);
    lastAvailLvl = availLvl;
    static int lastThreads = 0;
    if (m.threads > 0 && m.threads >= lastThreads + 8)
    {
        SampBbNote("bb THREADS %d -> %d (a thread leak?)", lastThreads, m.threads);
        lastThreads = m.threads;
    }
    // compact heartbeat every 5 s into samp_crumb.log
    static unsigned beat = 0;
    if (++beat % 5 == 0) SampBbNote("bb %s", g_bbSnap[s]);
}
static void SampBbTick()
{
    if (!g_bbOn) return;
    double now = SampMono();
    static double lastT = 0.0, lastSnap = 0.0, maxdt = 0.0, lastSlow = 0.0;
    static unsigned lastFrame = 0, ticks = 0;
    g_bbFrame = CTimer::m_FrameCounter;
    double dt = lastT > 0.0 ? now - lastT : 0.0;
    lastT = now;
    ticks++;
    if (dt > maxdt) maxdt = dt;
    if (dt > 0.3 && now - lastSlow > 0.5)
    {
        lastSlow = now;
        char b[SAMP_BB_BUF];
        int n = SampBbCat(b, sizeof(b), 0, "bb SLOW TICK dt=%.0f ms frame=%u last phase=%s%s ", dt * 1000.0, (unsigned)g_bbFrame, g_sampPhaseName,
                          dt > 5.0 ? " (the app was probably suspended)" : "");
        n = SampBbStreamText(b, sizeof(b), n);
        SampCrumb(b);
    }
    bool firstSnap = (lastSnap == 0.0);
    if (firstSnap || now - lastSnap >= 1.0)
    {
        double el = now - lastSnap;
        double fps = (!firstSnap && el > 0.0) ? (double)((unsigned)g_bbFrame - lastFrame) / el : 0.0;
        lastFrame = g_bbFrame;
        lastSnap = now;
        SampBbSnapshot(now, fps, maxdt);
        maxdt = 0.0;
    }
}

// ---- exception decode and stack scan ----------------------------------------------------------------------------------
#if defined(__APPLE__) && defined(__arm64__)
static const char *SampBbEcName(unsigned ec)
{
    switch (ec)
    {
    case 0x00: return "unknown reason";
    case 0x0e: return "illegal execution state";
    case 0x15: return "svc call";
    case 0x20: return "instruction abort (lower EL)";
    case 0x21: return "instruction abort: jumped to a bad address (bad function pointer or return address)";
    case 0x22: return "pc alignment fault";
    case 0x24: return "data abort (lower EL)";
    case 0x25: return "data abort: bad memory access";
    case 0x26: return "sp alignment fault";
    case 0x2c: return "floating point exception";
    case 0x3c: return "brk instruction: a deliberate trap (assert, __builtin_trap, runtime check)";
    default: return "other";
    }
}
static void SampBbDecodeException(int fd, uint32_t esr, uint64_t far_)
{
    unsigned ec = (esr >> 26) & 0x3f;
    SampBbLine(fd, "bb exception: esr=0x%08x far=0x%016llx class=0x%02x (%s)", esr, (unsigned long long)far_, ec, SampBbEcName(ec));
    if (ec == 0x24 || ec == 0x25)
    {
        unsigned wnr = (esr >> 6) & 1, dfsc = esr & 0x3f;
        const char *kind = (dfsc >> 2) == 1 ? "translation fault (address not mapped)" : ((dfsc >> 2) == 3 ? "permission fault (mapped, wrong access)" :
                           ((dfsc >> 2) == 2 ? "access flag fault" : (dfsc == 0x21 ? "alignment fault" : "other fault")));
        SampBbLine(fd, "bb access: %s, %s (dfsc=0x%02x)", wnr ? "WRITE" : "READ", kind, dfsc);
        if (far_ < 0x1000ull) SampBbLine(fd, "bb fault address is NULL + 0x%llx: a null pointer was dereferenced, the offset is the member", (unsigned long long)far_);
        else if ((far_ >> 47) != 0 && (far_ >> 47) != 0x1ffffull) SampBbLine(fd, "bb fault address is not a canonical user pointer: corrupt or uninitialised pointer");
        else if (far_ >= 0x0000000100000000ull && far_ < 0x0000000100000000ull + 0x100000ull) SampBbLine(fd, "bb fault address is inside the first MB above 4GB: often a stale object or freed pool slot");
    }
}
#endif
static void SampBbSymbolLine(int fd, const char *tag, uintptr_t a)
{
#if defined(__APPLE__)
    Dl_info di;
    if (a && dladdr((void *)a, &di) && di.dli_sname)
    {
        const char *fn = di.dli_fname ? strrchr(di.dli_fname, '/') : NULL;
        SampBbLine(fd, "  %s %p  %s+%lu  [%s]  img+0x%lx", tag, (void *)a, di.dli_sname, (unsigned long)(a - (uintptr_t)di.dli_saddr), fn ? fn + 1 : "?",
                   (unsigned long)(a - g_bbSlide));
        return;
    }
#endif
    SampBbLine(fd, "  %s %p  (no symbol) img+0x%lx", tag, (void *)a, (unsigned long)(a - g_bbSlide));
}
// candidate return addresses on a stack: every word that points into the main executable's __TEXT
static void SampBbStackScan(int fd, uintptr_t sp, uintptr_t lo, uintptr_t hi, int maxWords, int maxHits)
{
    if (!lo || !hi) { SampBbLine(fd, "bb stack scan: stack bounds unknown"); return; }
    if (sp < lo || sp >= hi)
    {
        SampBbLine(fd, "bb stack scan: sp=%p is OUTSIDE the thread stack [%p,%p): stack overflow, or sp corrupted", (void *)sp, (void *)lo, (void *)hi);
        return;
    }
    SampBbLine(fd, "bb stack: sp=%p thread stack [%p,%p) %lu KB used", (void *)sp, (void *)lo, (void *)hi, (unsigned long)((hi - sp) >> 10));
    if (!g_bbTextLo) return;
    int hits = 0;
    uintptr_t *w = (uintptr_t *)(sp & ~(uintptr_t)7);
    for (int k = 0; k < maxWords && (uintptr_t)(w + k + 1) <= hi && hits < maxHits; k++)
    {
        uintptr_t v = w[k];
        if (v >= g_bbTextLo && v < g_bbTextHi)
        {
            char tag[32];
            snprintf(tag, sizeof(tag), "sp+0x%x", (unsigned)(k * 8));
            SampBbSymbolLine(fd, tag, v);
            hits++;
        }
    }
    SampBbLine(fd, "bb stack scan: %d code addresses in the first %d words (innermost first; the real callers are among them, extra ones are stale)", hits, maxWords);
}
static void SampBbDumpState(int fd)
{
    int idx = g_bbBufIdx;
    if (!g_bbBuf[idx][0]) { SampCrashLine(fd, "bb no snapshot taken yet in this session"); return; }
    SampCrashLine(fd, "bb last snapshot (written by the main thread within the last second):");
    SampCrashLine(fd, g_bbBuf[idx]);
    unsigned n = g_bbSnapN;
    SampCrashLine(fd, "bb last snapshots, oldest first (1 per second):");
    for (unsigned k = (n > SAMP_BB_SNAPS ? n - SAMP_BB_SNAPS : 0u); k < n; k++) SampBbLine(fd, "  %s", g_bbSnap[k % SAMP_BB_SNAPS]);
}
static void SampBbCrashExtra(int fd, void *ctx, bool isCrash)
{
    char nm[64] = "";
    pthread_getname_np(pthread_self(), nm, sizeof(nm));
    uint64_t tid = 0;
#if defined(__APPLE__)
    pthread_threadid_np(NULL, &tid);
#endif
    SampBbLine(fd, "bb report: thread tid=%llu name='%s' is_game_thread=%d is_process_main=%d wall=%ld up=%.1fs frame=%u phase=%s", (unsigned long long)tid, nm,
               pthread_equal(pthread_self(), g_sampMainThread) ? 1 : 0, SAMP_BB_ISMAIN, (long)time(NULL), SampMono() - g_bbBootMono, (unsigned)g_bbFrame,
               g_sampPhaseName);
    SampCrashLine(fd, g_bbImageLine);
    uintptr_t sp = 0;
#if defined(SAMP_HAVE_UCTX)
    ucontext_t *uc = (ucontext_t *)ctx;
    if (uc && uc->uc_mcontext)
    {
        if (isCrash) SampBbDecodeException(fd, uc->uc_mcontext->__es.__esr, uc->uc_mcontext->__es.__far);
        auto &ss = uc->uc_mcontext->__ss;
        sp = (uintptr_t)__darwin_arm_thread_state64_get_sp(ss);
        for (int r = 0; r < 28; r += 4)
            SampBbLine(fd, "bb regs x%-2d=%016llx x%-2d=%016llx x%-2d=%016llx x%-2d=%016llx", r, (unsigned long long)ss.__x[r], r + 1, (unsigned long long)ss.__x[r + 1],
                       r + 2, (unsigned long long)ss.__x[r + 2], r + 3, (unsigned long long)ss.__x[r + 3]);
        SampBbLine(fd, "bb regs x28=%016llx fp=%016llx lr=%016llx sp=%016llx pc=%016llx cpsr=%08x", (unsigned long long)ss.__x[28],
                   (unsigned long long)__darwin_arm_thread_state64_get_fp(ss), (unsigned long long)__darwin_arm_thread_state64_get_lr(ss),
                   (unsigned long long)sp, (unsigned long long)__darwin_arm_thread_state64_get_pc(ss), (unsigned)ss.__cpsr);
        SampBbLine(fd, "bb a register that holds 0x0..0xfff next to a fault means a null base pointer; a repeated odd value (0xbaadf00d, 0xdeadbeef, 0x5555...) means freed or poisoned memory");
    }
#else
    (void)ctx;
#endif
    SampBbDumpPhases(fd, 32);
    SampBbDumpState(fd);
#if defined(__APPLE__)
    if (sp)
    {
        uintptr_t top = (uintptr_t)pthread_get_stackaddr_np(pthread_self());
        size_t sz = pthread_get_stacksize_np(pthread_self());
        SampBbStackScan(fd, sp, top - sz, top, 1024, 40);
    }
    SampBbMem m;
    SampBbReadMem(m, false);
    SampBbLine(fd, "bb memory at the moment of the report: footprint=%dMB resident=%dMB avail_before_kill=%dMB pressure=%s", m.footprintMB, m.residentMB, m.availMB,
               SampBbPressureName(g_bbPressure));
#endif
    if (isCrash)
    {
        ::unlink("samp_running.flag");
        SampCrashLine(fd, "bb this crash is recorded here: the running flag was cleared so the next launch will not report a silent kill");
    }
}

// ---- freeze: sample the stuck main thread and all other threads from the watchdog thread ------------------------------
#if defined(__APPLE__) && defined(__arm64__)
struct SampBbSample
{
    int ok;
    int runState, cpu, suspendCount;
    uintptr_t pc, lr, fp, sp;
    uintptr_t chain[12];
    int nchain;
    uintptr_t scan[32];
    int nscan;
};
static const char *SampBbRunName(int s)
{
    switch (s)
    {
    case TH_STATE_RUNNING: return "RUNNING";
    case TH_STATE_STOPPED: return "STOPPED";
    case TH_STATE_WAITING: return "WAITING";
    case TH_STATE_UNINTERRUPTIBLE: return "UNINTERRUPTIBLE";
    case TH_STATE_HALTED: return "HALTED";
    default: return "?";
    }
}
// While the target is suspended this touches no locks: mach calls and plain memory reads only. Printing happens after the resume.
static void SampBbSampleThread(thread_t th, uintptr_t lo, uintptr_t hi, SampBbSample &o)
{
    memset(&o, 0, sizeof(o));
    thread_basic_info_data_t bi;
    mach_msg_type_number_t ic = THREAD_BASIC_INFO_COUNT;
    if (thread_info(th, THREAD_BASIC_INFO, (thread_info_t)&bi, &ic) == KERN_SUCCESS)
    {
        o.runState = bi.run_state;
        o.cpu = bi.cpu_usage;
        o.suspendCount = bi.suspend_count;
    }
    if (thread_suspend(th) != KERN_SUCCESS) return;
    arm_thread_state64_t st;
    mach_msg_type_number_t sc = ARM_THREAD_STATE64_COUNT;
    kern_return_t kr = thread_get_state(th, ARM_THREAD_STATE64, (thread_state_t)&st, &sc);
    if (kr == KERN_SUCCESS)
    {
        o.ok = 1;
        o.pc = (uintptr_t)__darwin_arm_thread_state64_get_pc(st);
        o.lr = (uintptr_t)__darwin_arm_thread_state64_get_lr(st);
        o.fp = (uintptr_t)__darwin_arm_thread_state64_get_fp(st);
        o.sp = (uintptr_t)__darwin_arm_thread_state64_get_sp(st);
        uintptr_t fp = o.fp;
        for (int k = 0; k < 12 && lo && fp >= lo && fp + 16 <= hi && !(fp & 15); k++)
        {
            uintptr_t *f = (uintptr_t *)fp;
            o.chain[o.nchain++] = f[1];
            if (f[0] <= fp) break;
            fp = f[0];
        }
        if (lo && o.sp >= lo && o.sp < hi && g_bbTextLo)
        {
            uintptr_t *w = (uintptr_t *)(o.sp & ~(uintptr_t)7);
            for (int k = 0; k < 512 && (uintptr_t)(w + k + 1) <= hi && o.nscan < 32; k++)
                if (w[k] >= g_bbTextLo && w[k] < g_bbTextHi) o.scan[o.nscan++] = w[k];
        }
    }
    thread_resume(th);
}
static void SampBbPrintSample(int fd, const char *who, const SampBbSample &o, bool deep)
{
    SampBbLine(fd, "bb %s: state=%s cpu=%d.%d%% suspend_count=%d %s", who, SampBbRunName(o.runState), o.cpu / 10, o.cpu % 10, o.suspendCount, o.ok ? "" : "(registers unavailable)");
    if (!o.ok) return;
    SampBbSymbolLine(fd, "pc", o.pc);
    SampBbSymbolLine(fd, "lr", o.lr);
    for (int k = 0; k < o.nchain; k++) { char t[16]; snprintf(t, sizeof(t), "fp[%d]", k); SampBbSymbolLine(fd, t, o.chain[k]); }
    if (deep)
        for (int k = 0; k < o.nscan; k++) SampBbSymbolLine(fd, "stack", o.scan[k]);
}
static void SampBbVerdict(int fd, const SampBbSample *s, int n)
{
    int running = 0, waiting = 0, samePc = 1;
    int maxCpu = 0;
    for (int i = 0; i < n; i++)
    {
        if (!s[i].ok) continue;
        if (s[i].runState == TH_STATE_RUNNING) running++;
        if (s[i].runState == TH_STATE_WAITING || s[i].runState == TH_STATE_UNINTERRUPTIBLE) waiting++;
        if (s[i].cpu > maxCpu) maxCpu = s[i].cpu;
        if (i > 0 && s[i].pc != s[0].pc) samePc = 0;
    }
    if (running == n && maxCpu > 500)
        SampBbLine(fd, "bb VERDICT: the main thread is RUNNING at %d.%d%% cpu%s: an infinite or extremely long loop. Look at the pc and fp[] frames, the loop is there.", maxCpu / 10, maxCpu % 10,
                   samePc ? " and the pc did not move" : " (the pc moves inside the loop)");
    else if (waiting == n)
        SampBbLine(fd, "bb VERDICT: the main thread is WAITING (not using cpu): blocked on a lock, semaphore, queue or IO. The pc symbol names what it waits on, the fp[] frames name who called it. Compare with the other threads below: a deadlock shows another thread blocked on something this one holds.");
    else
        SampBbLine(fd, "bb VERDICT: mixed (running %d, waiting %d of %d samples): heavy work that does finish slowly (streaming, a big load), or a lock that is released and retaken", running, waiting, n);
}
#endif
static void SampBbFreezeAll(int fd, int mainSamples)
{
#if defined(__APPLE__) && defined(__arm64__)
    SampBbSample ms[4];
    int nms = mainSamples > 4 ? 4 : mainSamples;
    if (g_bbMainMach == MACH_PORT_NULL) { SampCrashLine(fd, "bb main thread port unknown, cannot sample"); return; }
    for (int i = 0; i < nms; i++)
    {
        SampBbSampleThread(g_bbMainMach, g_bbMainStackLo, g_bbMainStackHi, ms[i]);
        usleep(120000);
    }
    for (int i = 0; i < nms; i++)
    {
        char who[40];
        snprintf(who, sizeof(who), "main thread sample %d", i + 1);
        SampBbPrintSample(fd, who, ms[i], i == 0);
    }
    SampBbVerdict(fd, ms, nms);
    thread_act_array_t th = NULL;
    mach_msg_type_number_t tn = 0;
    mach_port_t self = mach_thread_self();
    if (task_threads(mach_task_self(), &th, &tn) == KERN_SUCCESS)
    {
        SampBbLine(fd, "bb all threads (%u), one sample each, main and the watchdog skipped:", (unsigned)tn);
        static SampBbSample others[24];
        thread_t ids[24];
        unsigned cnt = 0;
        for (mach_msg_type_number_t i = 0; i < tn && cnt < 24; i++)
        {
            if (th[i] == self || th[i] == g_bbMainMach) continue;
            ids[cnt] = th[i];
            SampBbSampleThread(th[i], 0, 0, others[cnt]);
            cnt++;
        }
        for (unsigned i = 0; i < cnt; i++)
        {
            char who[40];
            snprintf(who, sizeof(who), "thread #%u", i + 1);
            SampBbPrintSample(fd, who, others[i], false);
        }
        for (mach_msg_type_number_t i = 0; i < tn; i++) mach_port_deallocate(mach_task_self(), th[i]);
        vm_deallocate(mach_task_self(), (vm_address_t)th, tn * sizeof(thread_t));
    }
    mach_port_deallocate(mach_task_self(), self);
#else
    (void)fd; (void)mainSamples;
#endif
}
static void SampBbMarkFrozenState()
{
    // the frozen main thread does not rewrite the state file, so this tail stays; the next launch reads it
    if (g_bbStateFd < 0) return;
    int idx = g_bbBufIdx;
    int len = (int)strlen(g_bbBuf[idx]);
    char t[200];
    int tl = snprintf(t, sizeof(t), "bb FREEZE REPORTED wall=%ld phase=%s\n", (long)time(NULL), g_sampPhaseName);
    if (tl > 0) { ssize_t r = ::pwrite(g_bbStateFd, t, (size_t)tl, (off_t)len); (void)r; }
}
static void SampBbFreezeReport(double worst)
{
    int fd = ::open("samp_crash.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) return;
    g_bbFreezeOpen = 1;
    SampBbLine(fd, "=== FREEZE REPORT from the watchdog thread: main loop silent for %.1f s, last phase=%s, wall=%ld ===", worst, g_sampPhaseName, (long)time(NULL));
    SampCrashLine(fd, g_bbImageLine);
    SampBbDumpPhases(fd, 40);
    SampBbDumpState(fd);
    SampBbMem m;
    SampBbReadMem(m, true);
    SampBbLine(fd, "bb memory now: footprint=%dMB resident=%dMB avail_before_kill=%dMB threads=%d pressure=%s", m.footprintMB, m.residentMB, m.availMB, m.threads,
               SampBbPressureName(g_bbPressure));
    SampBbMarkFrozenState();
    SampBbFreezeAll(fd, 3);
    ::close(fd);
    SampBbNote("bb FREEZE report written to samp_crash.log (main thread + all threads sampled, state, phase history)");
}
static void SampBbFreezeLater(double worst)
{
    static double last = 0.0;
    double now = SampMono();
    if (last == 0.0) last = now;
    if (now - last < 8.0) return;
    last = now;
    int fd = ::open("samp_crash.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) return;
    SampBbLine(fd, "=== STILL FROZEN: %.1f s without a tick or draw, phase=%s, wall=%ld ===", worst, g_sampPhaseName, (long)time(NULL));
    SampBbFreezeAll(fd, 2);
    SampBbMem m;
    SampBbReadMem(m, true);
    SampBbLine(fd, "bb memory now: footprint=%dMB avail_before_kill=%dMB threads=%d", m.footprintMB, m.availMB, m.threads);
    ::close(fd);
}
static void SampBbWatchdogGap(double now)
{
    static double lastNow = 0.0;
    if (lastNow > 0.0 && now - lastNow > 3.0)
    {
        SampBbNote("bb WATCHDOG GAP: %.1f s passed during a 0.5 s sleep, so the whole process was suspended (app in background, screen locked, debugger) or starved; freeze timers reset", now - lastNow);
        g_sampTickMono = now;
        g_sampDrawMono = now;
    }
    lastNow = now;
}

// ---- startup: image info, device info, memory pressure, previous-session report ---------------------------------------
#if defined(__APPLE__)
static void SampBbPressureCb(void *ctx)
{
    dispatch_source_t src = (dispatch_source_t)ctx;
    unsigned long d = dispatch_source_get_data(src);
    int p = (d & DISPATCH_MEMORYPRESSURE_CRITICAL) ? 2 : ((d & DISPATCH_MEMORYPRESSURE_WARN) ? 1 : 0);
    g_bbPressure = p;
    SampBbMem m;
    SampBbReadMem(m, false);
    SampBbNote("bb MEMORY PRESSURE event: %s, footprint=%dMB avail_before_kill=%dMB phase=%s frame=%u", SampBbPressureName(p), m.footprintMB, m.availMB, g_sampPhaseName,
               (unsigned)g_bbFrame);
}
static void SampBbSysctlStr(const char *name, char *out, size_t cap)
{
    size_t l = cap - 1;
    out[0] = 0;
    if (sysctlbyname(name, out, &l, NULL, 0) != 0) snprintf(out, cap, "?");
    else out[l < cap ? l : cap - 1] = 0;
}
#endif
static void SampBbCleanExit()
{
    ::unlink("samp_running.flag");
    SampBbNote("bb clean exit (process exit handler ran)");
}
static int SampBbReadFile(const char *path, char *out, int cap)
{
    int fd = ::open(path, O_RDONLY);
    if (fd < 0) return -1;
    ssize_t r = ::read(fd, out, (size_t)(cap - 1));
    ::close(fd);
    if (r < 0) return -1;
    out[r] = 0;
    return (int)r;
}
static int SampBbIntAfter(const char *hay, const char *key)
{
    const char *p = strstr(hay, key);
    return p ? atoi(p + strlen(key)) : -99999;
}
static void SampBbPreviousSession()
{
    char flag[300], state[2400];
    if (SampBbReadFile("samp_running.flag", flag, sizeof(flag)) < 0) { SampBbNote("bb previous session: ended cleanly or crashed with a crash report (no running flag was left)"); return; }
    int sl = SampBbReadFile("samp_last_state.log", state, sizeof(state));
    int fd = ::open("samp_crash.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
    char *nl = strchr(flag, '\n');
    if (nl) *nl = 0;
    if (fd >= 0) SampBbLine(fd, "=== PREVIOUS SESSION ENDED WITH NO CRASH SIGNAL AND NO CLEAN EXIT === (%s)", flag);
    SampBbNote("bb PREVIOUS SESSION ENDED WITH NO CRASH SIGNAL AND NO CLEAN EXIT (%s)", flag);
    if (sl > 0)
    {
        char *line = state;
        while (line && *line)
        {
            char *e = strchr(line, '\n');
            if (e) *e = 0;
            if (fd >= 0) SampBbLine(fd, "bb previous session: %s", line);
            SampBbNote("bb previous session: %s", line);
            line = e ? e + 1 : NULL;
        }
        // re-read: the loop above cut the buffer into lines
        sl = SampBbReadFile("samp_last_state.log", state, sizeof(state));
        long lastWall = 0;
        const char *w = strstr(state, "wall=");
        if (w) lastWall = atol(w + 5);
        int avail = SampBbIntAfter(state, "avail_before_kill="), foot = SampBbIntAfter(state, "footprint=");
        bool frozen = strstr(state, "FREEZE REPORTED") != NULL;
        bool press = strstr(state, "pressure=warn") || strstr(state, "pressure=critical");
        char v[420];
        if (frozen) snprintf(v, sizeof(v), "the app was FROZEN (main loop silent) when it ended: the system's hang watchdog killed it, or you force quit it. The freeze report and thread samples are in this log just above.");
        else if (press || (avail >= 0 && avail <= 300)) snprintf(v, sizeof(v), "LIKELY MEMORY KILL (jetsam): footprint=%dMB, only %dMB were left before the limit%s. Look at the bb MEMORY and bb stream lines for what grew.", foot, avail, press ? " and the system had already sent memory pressure" : "");
        else snprintf(v, sizeof(v), "no memory or freeze sign in the last snapshot (footprint=%dMB, %dMB left). Possible: force quit / swipe away, the device ran out of battery or rebooted, a jetsam with no warning, or the system terminated the app at an app-state change.", foot, avail);
        if (fd >= 0) SampBbLine(fd, "bb previous session verdict: %s (last snapshot was %ld s before this launch)", v, lastWall ? (long)time(NULL) - lastWall : -1L);
        SampBbNote("bb previous session verdict: %s (last snapshot was %ld s before this launch)", v, lastWall ? (long)time(NULL) - lastWall : -1L);
    }
    else
    {
        if (fd >= 0) SampCrashLine(fd, "bb previous session: no state file, it died before its first snapshot (the first second of the game)");
        SampBbNote("bb previous session: no state file, it died before its first snapshot");
    }
    if (fd >= 0) ::close(fd);
}
static void SampBbInstallAltStack()
{
    const size_t sz = 128 * 1024;
    char *stk = (char *)malloc(sz);
    stack_t ss;
    ss.ss_sp = stk;
    ss.ss_size = sz;
    ss.ss_flags = 0;
    if (stk && sigaltstack(&ss, NULL) == 0) SampBbNote("bb alternate signal stack installed (128 KB) so a stack overflow still writes a crash report");
    else SampBbNote("bb alternate signal stack FAILED (errno %d): a stack overflow will leave no report", errno);
}
static void SampBbStartup()
{
    if (g_bbOn) return;
    g_bbBootMono = SampMono();
#if defined(__APPLE__)
    const struct mach_header_64 *mh = (const struct mach_header_64 *)_dyld_get_image_header(0);
    if (mh)
    {
        unsigned long sz = 0;
        uint8_t *tx = getsegmentdata(mh, "__TEXT", &sz);
        g_bbTextLo = (uintptr_t)tx;
        g_bbTextHi = g_bbTextLo + sz;
        g_bbSlide = (long)_dyld_get_image_vmaddr_slide(0);
        char uu[40] = "?";
        const struct load_command *lc = (const struct load_command *)(mh + 1);
        for (uint32_t i = 0; i < mh->ncmds; i++)
        {
            if (lc->cmd == LC_UUID)
            {
                const uint8_t *u = ((const struct uuid_command *)lc)->uuid;
                snprintf(uu, sizeof(uu), "%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X", u[0], u[1], u[2], u[3], u[4], u[5], u[6], u[7], u[8], u[9],
                         u[10], u[11], u[12], u[13], u[14], u[15]);
                break;
            }
            lc = (const struct load_command *)((const char *)lc + lc->cmdsize);
        }
        const char *nm = _dyld_get_image_name(0);
        snprintf(g_bbImageLine, sizeof(g_bbImageLine), "bb image: %s load=%p slide=0x%lx text=%p-%p uuid=%s (offline: atos -arch arm64 -o <app binary> -l %p <addr>)", nm ? nm : "?",
                 (const void *)mh, g_bbSlide, (void *)g_bbTextLo, (void *)g_bbTextHi, uu, (const void *)mh);
    }
    g_bbMainMach = mach_thread_self();
    pthread_t self = pthread_self();
    g_bbMainStackHi = (uintptr_t)pthread_get_stackaddr_np(self);
    g_bbMainStackLo = g_bbMainStackHi - (uintptr_t)pthread_get_stacksize_np(self);
    char mach_[64], osv[64], mdl[64];
    SampBbSysctlStr("hw.machine", mdl, sizeof(mdl));
    SampBbSysctlStr("kern.osversion", osv, sizeof(osv));
    SampBbSysctlStr("kern.osrelease", mach_, sizeof(mach_));
    uint64_t memsize = 0;
    size_t ml = sizeof(memsize);
    sysctlbyname("hw.memsize", &memsize, &ml, NULL, 0);
    int ncpu = 0;
    size_t nl = sizeof(ncpu);
    sysctlbyname("hw.ncpu", &ncpu, &nl, NULL, 0);
    char cwd[200] = "?";
    if (!getcwd(cwd, sizeof(cwd))) snprintf(cwd, sizeof(cwd), "?");
    SampBbNote("bb device model=%s os_build=%s darwin=%s ram=%lluMB cpus=%d pid=%d cwd=%s", mdl, osv, mach_, (unsigned long long)(memsize >> 20), ncpu, (int)getpid(), cwd);
    SampCrumb(g_bbImageLine);
    SampBbMem m;
    SampBbReadMem(m, true);
    SampBbNote("bb start memory footprint=%dMB resident=%dMB avail_before_kill=%dMB threads=%d", m.footprintMB, m.residentMB, m.availMB, m.threads);
    dispatch_source_t src = dispatch_source_create(DISPATCH_SOURCE_TYPE_MEMORYPRESSURE, 0,
                                                   DISPATCH_MEMORYPRESSURE_NORMAL | DISPATCH_MEMORYPRESSURE_WARN | DISPATCH_MEMORYPRESSURE_CRITICAL,
                                                   dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT, 0));
    if (src)
    {
        dispatch_set_context(src, src);
        dispatch_source_set_event_handler_f(src, SampBbPressureCb);
        dispatch_resume(src);
    }
#endif
    SampBbPreviousSession();
    char fl[300];
    snprintf(fl, sizeof(fl), "started wall=%ld run=%s compiled=%s %s pid=%d\n", (long)time(NULL), SAMP_RUN, __DATE__, __TIME__, (int)getpid());
    int ff = ::open("samp_running.flag", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (ff >= 0) { ssize_t r = ::write(ff, fl, strlen(fl)); (void)r; ::close(ff); }
    g_bbStateFd = ::open("samp_last_state.log", O_RDWR | O_CREAT, 0644);
    atexit(SampBbCleanExit);
    g_bbOn = 1;
    SampBbNote("bb black box installed: 1 Hz snapshot (state file survives a kill), pool/memory/thread warnings, slow-tick and slow-phase log, phase history, freeze report with thread sampling, crash report with registers/exception decode/stack scan, previous-session verdict");
}
#endif
