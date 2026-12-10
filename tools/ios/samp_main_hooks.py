def _hook(path, head, decl, call):
    s = open(path).read()
    assert s.count(head) == 1, "hook anchor missing: " + head
    i = s.index("{", s.index(head)) + 1
    s = s[:i] + chr(10) + "    " + call + s[i:]
    s = s.replace(head, decl + chr(10) + head)
    open(path, "w").write(s)
    print("hooked", path)
_hook("src/Game/Weapons/Weapon.cpp", "void CWeapon::DoBulletImpact(",
      'extern "C" void SampBulletImpactHook(int, void *, void *, const float *, const float *, const float *);',
      "SampBulletImpactHook((int)m_eWeaponType, (void *)pEntity, (void *)pHitEntity, (const float *)pShotOrigin, (const float *)pShotTarget, pHitEntity ? (const float *)&pColPoint->GetPosition() : 0);")
_hook("src/Game/Event/Events.cpp", "void CPedDamageResponseCalculator::ComputeDamageResponse(",
      'extern "C" bool SampDamageResponseHook(const void *, float, int, int, void *);',
      "if (SampDamageResponseHook((const void *)m_pInflictor, m_fRawDamage, (int)m_eHitZone, (int)m_eWeaponUsed, (void *)pVictim)) return;")
_tp = "src/Game/Task/TaskAttack.h"
_ts = open(_tp).read()
_ta = "void SetBurstLength(int16 nBurstLength) { m_nBurstLength = nBurstLength; }"
assert _ts.count(_ta) == 1, "aim target anchor missing"
open(_tp, "w").write(_ts.replace(_ta, _ta + chr(10) + "    void SampSetTarget(const CVector &v) { m_vecCoords = v; }"))
print("aim target setter added")
p = "src/Game/Core/Main.cpp"
t = open(p).read()
a = "    CGame::Process();\n"
b = "    CHud::Draw();\n"
assert t.count(a) == 1 and t.count(b) == 1, "hook lines not unique"
t = t.replace(a, "    SampNetTick();\n" + a).replace(b, "    SampNetDraw();\n" + b)
t = "void SampNetTick();\nvoid SampNetDraw();\n" + t
t += '\n#include "../Peds/population.h"\n'
t += '#include "../Peds/copped.h"\n'
t += '#include "Pools.h"\n'
import os as _os
t += '#define SAMP_RUN ' + chr(34) + _os.environ.get('GITHUB_RUN_NUMBER', '0') + '-' + _os.environ.get('GITHUB_SHA', 'local')[:9] + chr(34) + chr(10)
t += '#include "../Control/carctrl.h"\n'
t += '#include "../Vehicles/Vehicle.h"\n'
t += '#include "../Task/TaskCar.h"\n'
t += '#include "../Task/TaskCarAccessories.h"\n'
t += '#include "../Task/TaskCarUtils.h"\n'
t += '#include "../Objects/Object.h"\n'
t += '#include "../Objects/CutsceneObject.h"\n'
t += '#include "../Control/pickups.h"\n'
t += '#include "../Renderer/Sprite.h"\n'
t += '#include "../Renderer/sprite2d.h"\n'
t += '#include "../RwStuff/TxdStore.h"\n'
t += '#include "../Peds/PedIntelligence.h"\n'
t += '#include "../Weapons/WeaponInfo.h"\n'
t += '#include "../Core/player.h"\n'
t += '#include "../Animation/AnimManager.h"\n'
t += '#include "../FrontEnd/Radar.h"\n'
t += '#include "../Renderer/weather.h"\n'
t += '#include "Clock.h"\n'
t += '#include "../Task/TaskAnims.h"\n'
t += '#include "../Event/Events.h"\n'
t += '#include "../Task/TaskJumpFall.h"\n'
t += '#include "../Task/TaskBasic.h"\n'
t += '#include "../Control/cheat.h"\n'
t += '#include "../FrontEnd/hud.h"\n'
t += '#include "SampGame.inc"\n'
open(p, "w").write(t)
h = "src/Game/Renderer/Streaming.h"
s = open(h).read()
k = "static void RequestSpecialModel(int32 index, const char *pName, int32 flags);"
assert s.count(k) == 1, "RequestSpecialModel declaration not found"
s = s.replace(k, k + " static bool SampHasExtraObject(const char *pName);")
open(h, "w").write(s)
print("Main.cpp hooked")
