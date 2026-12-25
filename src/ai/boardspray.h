#ifndef AI_BOARDSPRAY_H
#define AI_BOARDSPRAY_H

// Descriptive file name: the rider's effects object, whose allocation is called "BoardSpray" (ai/boarderrender),
// and its parts (_Unknown/tu_0012C0E8 and on).

#include "bxassert.h"
#include "ai/boarderhandler.h"
#include "math/vector.h"
#include "math/vector2.h"
#include "render/bxps2tex.h"
#include "render/particle.h"

// SSX Tricky's names; only the values this game's code was seen to share.
enum  {
    kMaxStrips = 5,
    kMaxBursts = 30,
    kMaxEmitters = 40,
    kMaxPuffs = 64,
    kMaxPoints = 75,
    kMaxRecords = 100,
};

class cBoarder;
class cBoarderHandler;

// The parts of the rider's effects object below. Unnamed; each is called after its offset in the object.
// One particle of the first ring (unnamed). Size 0x70.
struct tBoardSprayParticle0 {
    /* 0x00 */ float Unknown00; // its age
    /* 0x04 */ t2Vector Unknown04[2]; // the texture corners
    /* 0x14 */ char Unknown14[0xC];
    /* 0x20 */ t4Vector Unknown20; // where it started
    /* 0x30 */ t4Vector Unknown30; // its velocity
    /* 0x40 */ int Unknown40; // the texture, from 24 on
    /* 0x44 */ float Unknown44; // the most opaque it gets
    /* 0x48 */ tBoarderRenderVector Unknown48; // the colour, alpha first
    /* 0x58 */ float Unknown58; // the age it has faded in at
    /* 0x5C */ float Unknown5C; // the age it ends at
    /* 0x60 */ float Unknown60; // its smallest size
    /* 0x64 */ float Unknown64; // its size at the end
    /* 0x68 */ char Unknown68[8];
};

class cSnowPuffs {
public:
    cSnowPuffs();
    ~cSnowPuffs();
    void reset(); // empties the ring
    void update(cBoarder* boarder);
    void render();

    /* 0x0000 */ t4Vector LastPosition; // where the last particle was made
    /* 0x0010 */ tBoardSprayParticle0 Puffs[64];
    /* 0x1C10 */ int NumPuffs; // the particles in use
    /* 0x1C14 */ int OldestPuff; // the oldest one
    /* 0x1C18 */ char Unknown1C18[8];
};

// Descriptive name: whether the trail starts again at a particle. An enum: retail stores it past loads of ints.
enum tCarveBreak { kCarveJoined, kCarveBroken };

// One particle of the second ring (unnamed). Size 0xA0.
struct tBoardSprayParticle1C20 {
    /* 0x00 */ t4Vector Unknown00[4]; // the points across the trail
    /* 0x40 */ t4Vector Unknown40[4]; // their velocities
    /* 0x80 */ tBoarderRenderVector Unknown80; // the colour, alpha first
    /* 0x90 */ float Unknown90; // where its texture is along the trail
    /* 0x94 */ float Unknown94; // its age
    /* 0x98 */ char Unknown98[4];
    /* 0x9C */ tCarveBreak Unknown9C;
};

class cCarveSpray {
public:
    cCarveSpray();
    void reset(); // empties the ring
    void update(cBoarder* boarder);
    void render();
    // Adds a particle of about this colour.
    void addParticle(const tBoarderRenderVector& colour, int arg);
    // Lays out the points and velocities of the next particle.
    void placeNewest(const t4Vector& position, const t4Vector& across, const t4Vector& direction,
                       const t4Vector& velocity, float width, float alpha);

    /* 0x0000 */ int IsActive; // whether the trail is being made
    /* 0x0004 */ int NumAdded;
    /* 0x0008 */ char Unknown0008[8];
    /* 0x0010 */ t4Vector LastPosition; // where the last particle was added
    /* 0x0020 */ t4Vector FrontPosition;
    /* 0x0030 */ float Jitter; // wanders between -0.3 and 0.3
    /* 0x0034 */ float Width; // the trail's width
    /* 0x0038 */ float Alpha; // and its strength
    /* 0x003C */ char Unknown003C[4];
    /* 0x0040 */ t4Vector Direction; // the way the spray goes
    /* 0x0050 */ int NumPoints;
    /* 0x0054 */ int NewestPoint;
    /* 0x0058 */ char Unknown0058[8];
    /* 0x0060 */ tBoardSprayParticle1C20 Points[75];
};

// One particle of the third ring (unnamed). Size 0x150.
struct tBoardSprayParticle4B60 {
    tBoardSprayParticle4B60() {}

    /* 0x000 */ tParticleEmitter Unknown000; // drawn while it has particles
    /* 0x140 */ int Unknown140;              // the texture
    /* 0x144 */ int Unknown144;              // for func_001E9418
    /* 0x148 */ char Unknown148[8];
};

class cBoardEmitters {
public:
    cBoardEmitters();
    void reset(); // empties the ring
    void update(cBoarder* boarder);
    void render();

    /* 0x0000 */ int NumEmitters;
    /* 0x0004 */ int OldestEmitter;
    /* 0x0008 */ int IsInAir;
    /* 0x000C */ float AirRate; // the particles a second thrown in the air
    /* 0x0010 */ t4Vector LastSparkPosition; // where the last sparks were thrown from
    /* 0x0020 */ int IsSparking;      // set while sparks are being thrown
    /* 0x0024 */ tBoarderRenderVector GlowLight; // the colour, alpha first
    /* 0x0034 */ char Unknown0034[0xC];
    /* 0x0040 */ tBoardSprayParticle4B60 Emitters[40];
};

// A record of the trail (unnamed): the two edges of the board. Size 0x40.
// The rider's surface type; retail's stores of it don't alias the ints beside it, so it is an enum.
enum tAIUnknownSurface { tAIUnknownSurface_0, tAIUnknownSurface_19 = 19 };

struct tAIUnknownTrail {
    tAIUnknownTrail() {}

    /* 0x00 */ t4Vector Left;
    /* 0x10 */ t4Vector Right;
    /* 0x20 */ float Unknown20; // the left edge's share of the light
    /* 0x24 */ float Unknown24; // the right edge's
    /* 0x28 */ float Unknown28; // fades the record in and out
    /* 0x2C */ float LeftAlpha;
    /* 0x30 */ float RightAlpha;
    /* 0x34 */ tAIUnknownSurface Unknown34; // the rider's Unknown290
    /* 0x38 */ bool IsEnd; // the strip stops here
    /* 0x3C */ float Width; // of the texture
};

// The trail: a ring of up to 100 records.
class cBoardTrailRing {
public:
    // Descriptive name: fades the oldest records.
    void fadeEnd(int count)
    {
        if (count > 0) {
            int index = NextRecord - NumRecords + count;
            for (int i = 0; i < count; i++, index--) {
                if (index < 0) {
                    index += 100;
                }
                ASSERT(static_cast<unsigned int>(index) < 100);
                Records[index].Unknown28 -= 0.1f;
                if (Records[index].Unknown28 < 0.0f) {
                    Records[index].Unknown28 = 0.0f;
                }
                Records[index].LeftAlpha = Records[index].Unknown20 * Records[index].Unknown28;
                Records[index].RightAlpha = Records[index].Unknown24 * Records[index].Unknown28;
            }
        }
    }
    cBoardTrailRing();
    void reset();
    float getLight(cBoarderHandler* handler, const t4Vector& direction);
    void update(cBoarder* boarder);
    void render();
    void renderSide(int side);

    /* 0x0000 */ tAIUnknownTrail Current;
    /* 0x0040 */ tAIUnknownTrail Records[100];
    /* 0x1940 */ int NextRecord; // the next record to write
    /* 0x1944 */ int NumRecords; // the number of records in use
    /* 0x1948 */ float TrailFade; // goes up to 1 while the trail is made
    /* 0x194C */ float LightSide; // the side the light is on, from -1 to 1
    /* 0x1950 */ bool HasCurrent; // whether the current record is drawn
    /* 0x1954 */ char Unknown1954[0xC];
    /* 0x1960 */ t4Vector LastPosition; // where the last record was made
    /* 0x1970 */ t4Vector LastDirection; // the direction of travel then
    /* 0x1980 */ float LastWidth; // the trail's width then
    /* 0x1984 */ char Unknown1984[0xC];
};

// A strip of 25 points along each of the board's edges, five of them (unnamed). Size 0x3C0.
struct tSnowStrip {
    tSnowStrip() {}

    /* 0x000 */ t4Vector Offsets[25]; // where the points started, from Position
    /* 0x190 */ t4Vector Velocities[25]; // their velocities
    /* 0x320 */ t4Vector Position;
    /* 0x330 */ t4Vector Velocity; // the velocity of the whole strip
    /* 0x340 */ float Unknown340[25]; // the alpha of each point
    /* 0x3A4 */ tBoarderRenderVector Colour; // the colour, alpha first
    /* 0x3B4 */ int NumPoints; // the points in use
    /* 0x3B8 */ float Age; // the strip's age
    /* 0x3BC */ float Life; // the age it ends at
};

// The object at 0x970 of the fifth part, named after its place in the effects object. Size 0x12E0.
class cSnowStrips {
public:
    cSnowStrips();
    void reset(); // empties it
    void addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a, const t4Vector& b);
    void render();
    void addLanding(cBoarder* boarder, float amount);
    // Two shapes of a strip: an arch and a fan.
    void shapeArch(tSnowStrip& strip, float size, const t4Vector& lean, const t4Vector& side, const t4Vector& up,
                       float jitter, float alpha, float along);
    void shapeFan(tSnowStrip& strip, float size, const t4Vector& lean, const t4Vector& side, const t4Vector& up,
                       const t4Vector& across, float width, float alpha, float along);
    // Where a point of a strip is, a time after the strip's age.
    t4Vector getPoint(const tSnowStrip* strip, int index, float time);
    void update(cBoarder* boarder);

    /* 0x0000 */ t4Vector LastPosition; // where the last strip was laid
    /* 0x0010 */ float RecentTrail;
    /* 0x0014 */ float NextStripTime; // the time to the next strip
    /* 0x0018 */ int NumStrips;   // the strips in use
    /* 0x001C */ int NewestStrip;   // the newest one
    /* 0x0020 */ tSnowStrip Strips[5];
};

// One particle of the fifth ring (unnamed). Size 0x50.
struct tBoardSprayParticle99B0 {
    /* 0x00 */ t4Vector Unknown00; // where it started
    /* 0x10 */ t4Vector Unknown10; // its velocity
    /* 0x20 */ tBoarderRenderVector Unknown20; // the colour, alpha first
    /* 0x30 */ t2Vector Unknown30[2]; // the texture corners
    /* 0x40 */ float Unknown40;       // its age
    /* 0x44 */ int Unknown44;         // the texture, from 24 on
    /* 0x48 */ float Unknown48;       // the most opaque it gets
    /* 0x4C */ char Unknown4C[4];
};

class cSnowBursts {
public:
    cSnowBursts();
    void reset(); // empties it
    void addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a, const t4Vector& b);
    void addLanding(cBoarder* boarder, float speed);
    void update(cBoarder* boarder);
    void render();
    void addParticle(const tBoarderRenderVector& colour, const t4Vector& position, const t4Vector& a,
                       const t4Vector& b, float amount);

    /* 0x0000 */ tBoardSprayParticle99B0 Bursts[30];
    /* 0x0960 */ int NumBursts;
    /* 0x0964 */ int OldestBurst;
    /* 0x0968 */ float RecentBursts;
    /* 0x096C */ float Strength;
    /* 0x0970 */ cSnowStrips Strips;
};

// One particle of the sixth ring (unnamed). Size 0x34.
struct tBoardSprayParticleB600 {
    /* 0x00 */ float Unknown00; // its age
    /* 0x04 */ t2Vector Unknown04[2]; // the texture corners
    /* 0x14 */ float Unknown14; // how far along Unknown10 of the ring it starts
    /* 0x18 */ float Unknown18; // and along Unknown20
    /* 0x1C */ int Unknown1C; // the texture, from 24 on
    /* 0x20 */ float Unknown20; // the most opaque it gets
    /* 0x24 */ float Unknown24; // the age it has faded in at
    /* 0x28 */ float Unknown28; // the age it ends at
    /* 0x2C */ float Unknown2C; // its smallest size
    /* 0x30 */ float Unknown30; // its size at the end
};

class cPowderPuffs {
public:
    cPowderPuffs();
    ~cPowderPuffs();
    void reset(); // empties the ring
    void update(cBoarder* boarder);
    void render();

    /* 0x0000 */ t4Vector Centre; // where the particles come from
    /* 0x0010 */ t4Vector Forward;
    /* 0x0020 */ t4Vector Side;
    /* 0x0030 */ t4Vector Up;
    /* 0x0040 */ tBoarderRenderVector Colour; // the colour, alpha first
    /* 0x0050 */ tBoardSprayParticleB600 Puffs[64];
    /* 0x0D50 */ int NumPuffs; // the particles in use
    /* 0x0D54 */ int OldestPuff; // the oldest one
    /* 0x0D58 */ char Unknown0D58[8];
};

// The effects object at 0x3E0 of cBoarderRender (unnamed; its allocation is called "BoardSpray"). Size 0xC360.
class cBoardSpray {
public:
    void update(cBoarder* boarder);
    void render();
    void reset();
    void addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a, const t4Vector& b);
    void addLanding(cBoarder* boarder, float speed);

    /* 0x0000 */ cSnowPuffs Puffs;
    /* 0x1C20 */ cCarveSpray Carve;
    /* 0x4B60 */ cBoardEmitters Emitters;
    /* 0x8020 */ cBoardTrailRing Trail;
    /* 0x99B0 */ cSnowBursts Bursts;
    /* 0xB600 */ cPowderPuffs Powder;
};

#endif /* AI_BOARDSPRAY_H */
