// mGBA chapter regression. Travel, decisions, saving and reloading use buttons.
// During trainer battles ONLY, the harness assists the lead battler in RAM.
// Position reads use SaveBlock1.pos and .location from include/global.h.
#include <mgba/core/core.h>
#include <stdio.h>
#include <stdlib.h>
#include "../../include/constants/map_groups.h"

enum { CONFIRM = 1, START_KEY = 8, EAST = 16, WEST = 32, NORTH = 64, SOUTH = 128 };
static struct mCore *gba;
static unsigned savePtr, parties, mainState, frame;
static int x, y, mapId;
static unsigned battlers;
static struct {
    unsigned flags, vars, trainer, badge1, badge2, journal, level;
    unsigned attack, spDefense, moves, pp, leafage;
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
    for (int i=0; i<27000 && !flag(won); i++) {
        if (gba->busRead16(gba, battlers)) {
            for (unsigned j=layout.attack; j<=layout.spDefense; j+=2)
                gba->busWrite16(gba,battlers+j,2000);
            gba->busWrite16(gba,battlers+layout.moves,layout.leafage);
            gba->busWrite8(gba,battlers+layout.pp,25);
        }
        tick(i%12 < 5 ? CONFIRM : 0);
    }
    expect(flag(won),name);
    // Allow scene transitions, fanfares and the longer chapter ending to finish.
    for (int i=0; i<3700; i++) tick(i%12 < 5 ? 2 : 0);
    press(0,60);
}

static void visitForest(void)
{
    walk(WEST, MAP_QUELLWALD, 19, 17);
    walk(NORTH, MAP_QUELLWALD, 19, 14);
    walk(WEST, MAP_QUELLWALD, 13, 14);
    for (int i = 0; i < 15; ++i) tick(NORTH);
}

static void bridge(void)
{
    walk(EAST, MAP_QUELLWALD, 19, 14);
    walk(SOUTH, MAP_QUELLWALD, 19, 17);
    walk(EAST, MAP_QUELLGRUND, 18, 17);
}

int main(int argc, char **argv)
{
    if (argc != 7) return 2;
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
    walk(EAST, MAP_QUELLGRUND, 25, 17);
    walk(NORTH, MAP_QUELLPFAD, 25, 51);
    status("Reached first route with partner");
    // Take a walkable path outside tall grass and trainer sight lines.
    walk(NORTH, MAP_QUELLPFAD, 25, 47);
    walk(WEST, MAP_QUELLPFAD, 23, 47);
    walk(NORTH, MAP_QUELLPFAD, 23, 43);
    walk(WEST, MAP_QUELLPFAD, 12, 43);
    walk(NORTH, MAP_QUELLPFAD, 12, 39);
    walk(EAST, MAP_QUELLPFAD, 13, 39);
    walk(NORTH, MAP_QUELLPFAD, 13, 36);
    walk(EAST, MAP_QUELLPFAD, 15, 36);
    walk(NORTH, MAP_QUELLPFAD, 15, 29);
    walk(EAST, MAP_QUELLPFAD, 20, 29);
    walk(NORTH, MAP_QUELLPFAD, 20, 26);
    walk(EAST, MAP_QUELLPFAD, 22, 26);
    walk(NORTH, MAP_QUELLPFAD, 22, 21);
    walk(EAST, MAP_QUELLPFAD, 23, 21);
    walk(NORTH, MAP_QUELLPFAD, 23, 14);
    walk(EAST, MAP_QUELLPFAD, 26, 14);
    walk(NORTH, MAP_QUELLPFAD, 26, 10);
    walk(WEST, MAP_QUELLPFAD, 22, 10);
    walk(NORTH, MAP_QUELLPFAD, 22, 4);
    walk(EAST, MAP_QUELLPFAD, 25, 4);
    walk(NORTH, MAP_QUELLPFAD, 25, 0);
    walk(NORTH, MAP_MUEHLSTEG, 25, 15);
    walk(EAST, MAP_MUEHLSTEG, 32, 15);
    walk(NORTH, MAP_MUEHLSTEG_HAUS, 5, 7);
    walk(EAST, MAP_MUEHLSTEG_HAUS, 6, 7);
    walk(NORTH, MAP_MUEHLSTEG_HAUS, 6, 5);
    talk();
    walk(SOUTH, MAP_MUEHLSTEG, 32, 11);
    walk(SOUTH, MAP_MUEHLSTEG, 32, 15);
    walk(WEST, MAP_MUEHLSTEG, 27, 15);
    walk(SOUTH, MAP_MUEHLSTEG, 27, 22);
    walk(EAST, MAP_MUEHLSTEG, 32, 22);
    walk(NORTH, MAP_MUEHLSTEG_LADEN, 5, 7);
    walk(EAST, MAP_MUEHLSTEG_LADEN, 6, 7);
    walk(NORTH, MAP_MUEHLSTEG_LADEN, 6, 5);
    walk(SOUTH, MAP_MUEHLSTEG, 32, 22);
    walk(WEST, MAP_MUEHLSTEG, 25, 22);
    walk(NORTH, MAP_MUEHLSTEG, 25, 0);
    walk(NORTH, MAP_WINDGRAT, 25, 41);
    walk(WEST, MAP_WINDGRAT, 17, 41);
    walk(NORTH, MAP_WINDGRAT, 17, 16);
    walk(WEST, MAP_WINDGRAT, 14, 16);
    walk(NORTH, MAP_WINDGRAT, 14, 12);
    walk(EAST, MAP_WINDGRAT, 15, 12);
    walk(NORTH, MAP_WINDGRAT, 15, 4);
    walk(EAST, MAP_WINDGRAT, 25, 4);
    walk(NORTH, MAP_WINDGRAT, 25, 0);
    walk(NORTH, MAP_HOHENFELS, 25, 26);
    walk(WEST, MAP_HOHENFELS, 24, 26);
    walk(NORTH, MAP_HOHENFELS, 24, 14);
    walk(WEST, MAP_HOHENFELS, 23, 14);
    walk(NORTH, MAP_HOHENFELS, 23, 12);
    walk(WEST, MAP_HOHENFELS, 21, 12);
    walk(NORTH, MAP_HOHENFELS, 21, 11);
    walk(WEST, MAP_HOHENFELS, 19, 11);
    walk(NORTH, MAP_HOHENFELS_ARENA, 9, 15);
    status("Reached the arena");
    #include "route.inc"
    status("Both badges, back outside");
    press(START_KEY,100);
    for (int i=0;i<5;i++) press(SOUTH,24);
    advance(1800,0);
    press(0,180);
    status("Save requested");
    gba->reset(gba);
    press(0,240);
    for (int i=0; i<420 && mapId!=MAP_EICHFURT; i++)
        advance(36,1);
    press(0,240);
    expect(mapId==MAP_EICHFURT && x==26 && y==12,"Continue");
    checkpoint(4);
    walk(NORTH, MAP_EICHFURT, 26, 11);
    status("OK assisted journey, both badges and reload");
    gba->deinit(gba);
    free(pixels);
    return 0;
}

