// sites.h - the generated site tables (x87 windows, CRT dispatchers, large-argument exits) of each
// known Conviction_game.exe build. Shared by the ASI and the test harness.
#pragma once
#include "x87_sites.h"
#include "crt_sites.h"
#include "x87_sites_ubi2015.h"
#include "crt_sites_ubi2015.h"
#include "scc.h"

struct SiteTables {
    const X87Site* x87; int x87Count, x87Trig;
    uint32_t useSse2MathFcns;
    const CrtSite* crt; int crtCount;
    const CrtBackJump* back; int backCount;
};

// Steam translates the Ubisoft tables through the shared generated map. Original byte guards
// remain intact: changed instruction windows are skipped by the patcher.
static const SiteTables* SitesFor(int build) {
    static const SiteTables retail = { kX87Sites, kX87SiteCount, kX87TrigTotal, kUseSse2MathFcns,
                                       kCrtSites, kCrtSiteCount, kCrtBackJumps, kCrtBackJumpCount };
    static const SiteTables ubi = { kX87Sites_ubi2015, kX87SiteCount_ubi2015, kX87TrigTotal_ubi2015,
                                    kUseSse2MathFcns_ubi2015, kCrtSites_ubi2015, kCrtSiteCount_ubi2015,
                                    kCrtBackJumps_ubi2015, kCrtBackJumpCount_ubi2015 };
    if (build == scc::BUILD_STEAM) {
        static X87Site x87[kX87SiteCount_ubi2015];
        static CrtSite crt[kCrtSiteCount_ubi2015];
        static CrtBackJump back[kCrtBackJumpCount_ubi2015];
        static SiteTables steam = {x87, 0, kX87TrigTotal_ubi2015, 0, crt, 0, back, 0};
        static bool ready = false;
        if (!ready) {
            for (const X87Site& source : kX87Sites_ubi2015) {
                X87Site s = source;
                s.va = scc::SteamVA(s.va);
                scc::SteamExpectedBytes(s.va, s.bytes, s.len);
                if (s.cave) s.cave = scc::SteamVA(s.cave);
                bool mapped = s.va && (!source.cave || s.cave);
                for (int i = 0; i < s.nins; ++i) {
                    if (s.ins[i].kind < 2) continue; // raw / trig args aren't addresses
                    s.ins[i].arg = scc::SteamVA(s.ins[i].arg);
                    mapped = mapped && s.ins[i].arg;
                }
                if (mapped) x87[steam.x87Count++] = s;
            }
            steam.useSse2MathFcns = scc::SteamVA(kUseSse2MathFcns_ubi2015);
            for (const CrtSite& source : kCrtSites_ubi2015) {
                CrtSite s = source;
                s.dispatcher = scc::SteamVA(s.dispatcher);
                s.jne = scc::SteamVA(s.jne);
                scc::SteamExpectedBytes(s.jne, s.bytes, s.len);
                if (s.dispatcher && s.jne) crt[steam.crtCount++] = s;
            }
            for (const CrtBackJump& source : kCrtBackJumps_ubi2015) {
                CrtBackJump s = source;
                s.va = scc::SteamVA(s.va);
                s.target = scc::SteamVA(s.target);
                if (s.va && s.target) back[steam.backCount++] = s;
            }
            ready = true;
        }
        return &steam;
    }
    return build == scc::BUILD_RETAIL ? &retail : build == scc::BUILD_UBI2015 ? &ubi : nullptr;
}
