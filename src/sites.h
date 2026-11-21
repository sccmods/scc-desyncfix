// sites.h - the generated site tables (x87 windows, CRT dispatchers, large-argument exits) of each
// known Conviction_game.exe build. Shared by the ASI and the test harness.
#pragma once
#include "x87_sites.h"
#include "crt_sites.h"
#include "x87_sites_ubi2015.h"
#include "crt_sites_ubi2015.h"

struct SiteTables {
    const X87Site* x87; int x87Count, x87Trig;
    uint32_t useSse2MathFcns;
    const CrtSite* crt; int crtCount;
    const CrtBackJump* back; int backCount;
};

// build: 1 = retail 1.04, 2 = Ubisoft Connect 2015 (scc::BUILD_RETAIL / BUILD_UBI2015);
// nullptr for any other build
static const SiteTables* SitesFor(int build) {
    static const SiteTables retail = { kX87Sites, kX87SiteCount, kX87TrigTotal, kUseSse2MathFcns,
                                       kCrtSites, kCrtSiteCount, kCrtBackJumps, kCrtBackJumpCount };
    static const SiteTables ubi = { kX87Sites_ubi2015, kX87SiteCount_ubi2015, kX87TrigTotal_ubi2015,
                                    kUseSse2MathFcns_ubi2015, kCrtSites_ubi2015, kCrtSiteCount_ubi2015,
                                    kCrtBackJumps_ubi2015, kCrtBackJumpCount_ubi2015 };
    return build == 1 ? &retail : build == 2 ? &ubi : nullptr;
}
