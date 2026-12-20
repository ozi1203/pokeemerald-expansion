// mGBA chapter regression. Travel, decisions, saving and reloading use buttons.
// Battle assistance and 1 HP of test damage are confined to the emulator.
// Position reads use SaveBlock1.pos and .location from include/global.h.
#include <mgba/core/core.h>
#include <stdio.h>
#include <stdlib.h>
#include "../../include/constants/map_groups.h"

enum { CONFIRM = 1, START_KEY = 8, EAST = 16, WEST = 32, NORTH = 64, SOUTH = 128 };
static struct mCore *gba;
static unsigned savePtr, parties, mainState, frame;
static int x, y, mapId;
static unsigned battlers, playerTeam, originalColors;
static struct {
    unsigned flags, vars, trainer, badge1, badge2, journal, level;
    unsigned attack, spDefense, moves, pp, testMove, levelOffset, hp, maxHP, partyHp, partyMax;
} layout;

static void tick(unsigned buttons)
{
    gba->setKeys(gba, buttons);
    gba->runFrame(gba);
    ++frame;
    unsigned base = gba->busRead32(gba, savePtr);
    if (base < 0x02000000 || base >= 0x02040000) {
        mapId = -1;
        return;
    }
    x = (int16_t)gba->busRead16(gba, base);
    y = (int16_t)gba->busRead16(gba, base + 2);
    mapId = (gba->busRead8(gba, base + 4) << 8) | gba->busRead8(gba, base + 5);
}

static void status(const char *event)
{
    printf("%s at frame %u, map %d, position (%d, %d), callback %08x, party %d\n",
           event, frame, mapId, x, y, gba->busRead32(gba, mainState + 4),
           gba->busRead8(gba, parties));
    fflush(stdout);
}

static void advance(int count, int naming)
{
    for (int i = 0; i < count; ++i)
        tick(naming && i % 36 == 18 ? START_KEY : (i % 12 < 5 ? CONFIRM : 0));
}

static void walk(int direction, int dest, int tx, int ty)
{
    for (int i = 0; i < 1000; ++i) {
        if (mapId == dest && x == tx && y == ty) {
            for (int j = 0; j < 74; ++j) tick(0);
            status("Reached");
            return;
        }
        // Close a repeated conversation if the last confirm pressed A again.
        tick(direction | (i % 12 == 0 ? 2 : 0));
    }
    status("Stopped");
    fprintf(stderr, "Expected map %d at (%d, %d)\n", dest, tx, ty);
    exit(1);
}

static void talk(void)
{
    // One A press, then page with B so a second conversation cannot start.
    for (int i = 0; i < 12; ++i) tick(i < 4 ? CONFIRM : 0);
    for (int i = 0; i < 1750; ++i) tick(i % 12 < 5 ? 2 : 0);
}

static void press(unsigned key, int duration)
{
    for (int i = 0; i < duration; i++) tick(i < 4 ? key : 0);
}

static void face(int direction)
{
    for (int i = 0; i < 15; ++i) tick(direction);
    press(0, 12);
}

static unsigned flag(unsigned id)
{
    unsigned addr = gba->busRead32(gba, savePtr) + layout.flags + id/8;
    return (gba->busRead8(gba,addr) >> (id%8)) & 1;
}

static unsigned var(unsigned i)
{
    return gba->busRead16(gba,gba->busRead32(gba,savePtr)+layout.vars+2*i);
}

static void expect(int condition, const char *event)
{
    status(event);
    if (!condition) {
        fprintf(stderr,"Failed %s, journal %u, locks %u, badges %u/%u\n", event,
                var(layout.journal),var(layout.level),flag(layout.badge1),flag(layout.badge2));
        exit(1);
    }
}

// Damage only the lead's current HP in the emulator before each interaction.
// Require the real script to restore it, then measure the map palette in GBA
// palette RAM. Check the original colors as well as final hardware brightness.
static void healTest(const char *location, int count)
{
    enum { COLORS = 13 * 16 };
    unsigned before[COLORS], reference = 0, minimum = ~0u;
    unsigned hp = playerTeam + layout.partyHp;
    unsigned max = gba->busRead16(gba,playerTeam+layout.partyMax);
    press(0,100);
    expect(max>1 && max<1000,"Party HP");
    for (int n=0; n<=count; ++n) {
        if (n) {
            gba->busWrite16(gba,hp,max-1);
            talk();
            if (gba->busRead16(gba,hp)!=max) {
                fprintf(stderr,"No heal %s #%d at %d,%d\n",location,n,x,y);
                exit(1);
            }
        }
        unsigned light=0;
        for (int i=0; i<COLORS; i++) {
            unsigned c = gba->busRead16(gba,0x05000000u+2*i);
            light += (c&31)+((c>>5)&31)+((c>>10)&31);
            unsigned source = gba->busRead16(gba,originalColors+2*i);
            if (!n) before[i]=source;
            else if (before[i]!=source) {
                fprintf(stderr,"Palette changed %s #%d index %d (%04x->%04x)\n",
                        location,n,i,before[i],source);
                exit(1);
            }
        }
        if (!n) reference=light;
        if (light<minimum) minimum=light;
        unsigned blend = gba->busRead16(gba,0x04000050u);
        unsigned darkness = gba->busRead16(gba,0x04000054u)&31;
        // Tolerate a small real-time change of daylight during a long test.
        if (!light || light*100<reference*96 || ((blend&0xc0)==0xc0 && darkness)) {
            fprintf(stderr,"Dim %s #%d (%u->%u), fade %u\n",location,n,reference,light,darkness);
            exit(1);
        }
    }
    printf("Healed %s x%d base unchanged, light %u minimum %u\n",location,count,reference,minimum);
    fflush(stdout);
}

static void checkpoint(unsigned stage)
{
    expect(var(layout.journal) == stage && flag(layout.badge1) &&
           flag(layout.badge2) == (stage == 4) && (stage < 4 || var(layout.level) == 3),
           "Badge and journal check");
}

static void fight(int id, const char *name)
{
    // Do not write to the save block or set any story/trainer flags.
    unsigned won = layout.trainer + id;
    unsigned entryLevel=0;
    for (int i=0; i<27000 && !flag(won); i++) {
        if (gba->busRead16(gba, battlers)) {
            // The starter's ordinary Grass move can be absorbed on Windgrat.
            // Use one neutral test input for all mandatory encounters.
            unsigned hp = gba->busRead16(gba,battlers+layout.hp);
            unsigned maximum = gba->busRead16(gba,battlers+layout.maxHP);
            if (hp && hp < maximum) gba->busWrite16(gba,battlers+layout.hp,maximum);
            if (hp && !entryLevel) entryLevel = gba->busRead8(gba,battlers+layout.levelOffset);
            for (unsigned j=layout.attack; j<=layout.spDefense; j+=2)
                gba->busWrite16(gba,battlers+j,2000);
            gba->busWrite16(gba,battlers+layout.moves,layout.testMove);
            gba->busWrite8(gba,battlers+layout.pp,25);
        }
        tick(i%12 < 5 ? CONFIRM : 0);
    }
    printf("Trial %s, lead level %u, HP %u, move %u\n",name,entryLevel,
            gba->busRead16(gba,battlers+layout.hp),gba->busRead16(gba,battlers+layout.moves));
    expect(flag(won),name);
    // Allow scene transitions, fanfares and the longer chapter ending to finish.
    for (int i=0; i<((id == 863 || id == 242) ? 3700 : 930); i++) tick(i%12 < 5 ? 2 : 0);
    press(0,60);
}

static void visitForest(void)
{
    walk(WEST, MAP_QUELLWALD, 20, 17);
    walk(NORTH, MAP_QUELLWALD, 20, 14);
    walk(WEST, MAP_QUELLWALD, 11, 14);
    for (int i = 0; i < 15; ++i) tick(NORTH);
}

static void bridge(void)
{
    walk(EAST, MAP_QUELLWALD, 20, 14);
    walk(SOUTH, MAP_QUELLWALD, 20, 17);
    walk(EAST, MAP_QUELLGRUND, 18, 17);
}

int main(int argc, char **argv)
{
    if (argc != 9) return 2;
    playerTeam = strtoul(argv[7],NULL,16);
    originalColors = strtoul(argv[8],NULL,16);
    if (!playerTeam || !originalColors) return 2;
    FILE *probe = fopen(argv[6],"rb");
    if (!probe || fread(&layout,sizeof(layout),1,probe)!=1) return 2;
    fclose(probe);
    battlers = strtoul(argv[5], NULL, 16);
    if (!battlers) return 2;
    savePtr = strtoul(argv[2], NULL, 16);
    parties = strtoul(argv[3], NULL, 16);
    mainState = strtoul(argv[4], NULL, 16);
    if (!savePtr || !parties || !mainState) return 2;
    gba = mCoreFind(argv[1]);
    if (!gba || !gba->init(gba)) return 2;
    mCoreInitConfig(gba, NULL);
    void *pixels = calloc(240 * 160, 4);
    gba->setVideoBuffer(gba, pixels, 240);
    if (!mCoreLoadFile(gba, argv[1])) return 2;
    if (!mCoreAutoloadSave(gba)) return 2;
    gba->reset(gba);
    for (int i = 0; i < 300 && mapId != MAP_QUELLGRUND_HOME_2F; ++i)
        advance(36, 1);
    status("New game");
    if (mapId != MAP_QUELLGRUND_HOME_2F) return 1;
    advance(560, 0);
    walk(EAST, MAP_QUELLGRUND_HOME_2F, 9, 5);
    walk(NORTH, MAP_QUELLGRUND_HOME, 9, 2);
    walk(SOUTH, MAP_QUELLGRUND_HOME, 9, 7);
    walk(WEST, MAP_QUELLGRUND_HOME, 5, 7);
    walk(SOUTH, MAP_QUELLGRUND, 21, 25);
    walk(EAST, MAP_QUELLGRUND, 25, 25);
    walk(NORTH, MAP_QUELLGRUND, 25, 17);
    visitForest();
    talk();
    bridge();
    for (int i = 0; i < 15; ++i) tick(NORTH);
    talk();
    visitForest();
    for (int i = 0; i < 3000 && !gba->busRead8(gba, parties); ++i)
        tick(i % 12 < 5 ? CONFIRM : 0);
    status("Partner");
    if (gba->busRead8(gba, parties) != 1) return 1;
    // Decline nickname, then advance the closing text.
    for (int i = 0; i < 850; ++i) tick(i % 12 < 5 ? 2 : 0);
    for (int i = 0; i < 120; ++i) tick(0);
    bridge();
    status("Back from the forest with partner");
    #include "route.inc"
    status("Both badges, back outside");
    const unsigned overworld = gba->busRead32(gba,mainState+4);
    press(START_KEY,100);
    for (int i=0;i<3;i++) press(SOUTH,24);
    press(CONFIRM,60);
    press(EAST,35);
    press(CONFIRM,35);
    press(2,35);
    for (int i=0;i<2;i++) press(SOUTH,24);
    advance(1800,0);
    press(0,180);
    status("Save requested");
    gba->reset(gba);
    press(0,240);
    // Loading the title screen already fills SaveBlock1. Require the actual
    // overworld callback before accepting saved coordinates as a successful load.
    for (int i=0; i<16000 && gba->busRead32(gba,mainState+4)!=overworld; ++i)
        tick(i%12<5 ? CONFIRM : 0);
    press(0,240);
    expect(gba->busRead32(gba,mainState+4)==overworld &&
           mapId==MAP_EICHFURT && x==26 && y==12,"Continue");
    checkpoint(4);
    walk(NORTH, MAP_EICHFURT, 26, 11);
    walk(NORTH, MAP_EICHFURT_ARENA, 9, 20);
    walk(NORTH, MAP_EICHFURT_ARENA, 9, 17);
    walk(WEST, MAP_EICHFURT_ARENA, 5, 17);
    walk(NORTH, MAP_EICHFURT_ARENA, 5, 12);
    walk(EAST, MAP_EICHFURT_ARENA, 14, 12);
    walk(NORTH, MAP_EICHFURT_ARENA, 14, 9);
    walk(WEST, MAP_EICHFURT_ARENA, 13, 9);
    walk(NORTH, MAP_EICHFURT_ARENA, 13, 7);
    walk(WEST, MAP_EICHFURT_ARENA, 12, 7);
    walk(NORTH, MAP_EICHFURT_ARENA, 12, 4);
    walk(WEST, MAP_EICHFURT_ARENA, 9, 4);
    face(NORTH);
    talk();
    checkpoint(4);
    status("OK assisted run, 2 badges, reload, 3 bridges");
    gba->deinit(gba);
    free(pixels);
    return 0;
}

