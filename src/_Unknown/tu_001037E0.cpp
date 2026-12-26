#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/riderplayer.h"
#include "bx/appman.h"
#include "main/game.h"
#include "sound/bxaudio.h"
#include "object/broadphasebox.h"
#include "intersect/worldboarder.h"
#include "ai/computer.h"
#include "bxassert.h"
#include "ui/overlaycolours.h"
#include "math/eamath.h"
#include "path/pathsys.h"
#endif

#ifdef SKIP_ASM
// The settings' part at 0x1278 of the game-data table, as far as used here (descriptive name).
struct tRaceSettingsView {
    char Unknown000[0x278];
    int Mode;
};
// The scoring state's words the ranking reads (descriptive names).
struct tScoreView {
    char Unknown00[0x44];
    int Unknown44;
    int Unknown48;
    char Unknown4C[0x24];
    int Unknown70;
};
// Descriptive names: the part of a rider from 0x8370, with the scoring words at 0x60 of it.
struct tRiderScoreState {
    char Unknown00[0x60];
    tScoreView View;
};
static inline const tRiderScoreState* getScoreState(const cBoarder* rider)
{
    return reinterpret_cast<const tRiderScoreState*>(reinterpret_cast<const char*>(rider) + 0x8370);
}
extern tRaceSettingsView gRoster;
extern cPathSys gPaths;
extern "C" void SORT_shell(int count, int* keys, int* order);

// Descriptive name: the middle of the rider's spheres (cBoarderSphereTree's vector at 0x10).
static inline const t4Vector& getCentre(const cBoarder* rider)
{
    return *reinterpret_cast<const t4Vector*>(reinterpret_cast<const char*>(&rider->SphereTree) + 0x10);
}
// Descriptive name: the angle of the vector (x, y), from fATan.
static inline float arcTangent(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) {
            return y;
        }
        if (0.0f <= y) {
            return 1.57079637f;
        }
        return -1.57079637f;
    }
    float angle = EA::Math::fATan(y / x);
    if (x < 0.0f) {
        if (0.0f < y) {
            angle += 3.1415927f;
        } else {
            angle -= 3.1415927f;
        }
    }
    return angle;
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", OnUpdate__21cReplayEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cReplayEndRaceHandler::OnUpdate(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", OnGainState__21cReplayEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cReplayEndRaceHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", UpdateRankingPlacement);
#ifdef SKIP_ASM
// Every sixth tick: ranks the riders by the race's mode, and tells each computer rider whom to race and how far from
// him to stay.
extern "C" void UpdateRankingPlacement(cRaceHandler* handler, cAI& ai)
{
    if (*reinterpret_cast<const int*>(reinterpret_cast<const char*>(&ai) + 0x18) % 6 != 0 || ai.NumberOfRidersAllocated < 2 || ai.NumberOfPlayersAllocated == 0) {
        return;
    }
    // One loop counter for the whole function: the match depends on it.
    int i;
    int order[6];
    int keys[6];
    int mode = gRoster.Mode;
    for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
        order[i] = i;
        const tScoreView* score = &getScoreState(ai.Boarders[i])->View;
        switch (mode) {
        case kGameModePracticeKnockdown:
            keys[i] = score->Unknown44 - score->Unknown48;
            break;
        case kGameModePracticeShowoff:
        case kGameModeCircuitShowoff:
            keys[i] = score->Unknown70;
            break;
        case kGameModeLesson:
            keys[i] = i;
            break;
        default: {
            cBoarder* rider = ai.Boarders[i];
            bool finished = rider->FinishTime >= 0;
            if (finished) {
                keys[i] = 0x7FFFFFFF - rider->FinishTime;
            } else {
                keys[i] = -EA::Math::floatToInt(rider->getDistanceLeft() + static_cast<float>(rider->RaceRanking * 20));
            }
            break;
        }
        }
    }
    SORT_shell(ai.NumberOfRidersAllocated, keys, order);
    cBoarder* leader = ai.Boarders[order[0]];
    if (leader->RaceRanking) {
        gpBXAudio->PlayFinishSound(leader);
    }
    for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[order[i]]->RaceRanking = i;
    }

    // How far the computer riders may run ahead of and behind a player, by their number.
    float ahead2[6] = { -403.714844f, -3173.94507f, -15475.6348f, -52518.0234f, -63606.4102f, -75230.2109f };
    float behind2[6] = { 70059.2891f, 55643.793f, 33994.9609f, 20096.416f, 7315.45166f, 3338.27124f };
    float ahead4[6] = { -10.1100044f, -7465.17871f, -22944.1875f, -44159.5781f, -61101.7578f, -88903.2656f };
    float behind4[6] = { 100000.0f, 81163.1953f, 52716.8945f, 21452.5566f, 3172.0747f, 893.559937f };
    switch (mode) {
    case kGameModePracticeKnockdown: {
        int first = order[0];
        int second = order[1];
        for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
            ai.Boarders[i]->LoCheckOffset = -517.343933f;
            ai.Boarders[i]->HiCheckOffset = 517.343933f;
        }
        ai.Boarders[first]->CheckID = second;
        for (i = 1; i < ai.NumberOfRidersAllocated; i++) {
            ai.Boarders[order[i]]->CheckID = order[i - 1];
        }
        break;
    }
    case kGameModePracticeRace:
    case kGameModeCircuitRace: {
        int computers[6];
        int players[4];
        int numComputers = 0;
        int numPlayers = 0;
        for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
            if (!ai.Boarders[order[i]]->Driver) {
                computers[numComputers++] = order[i];
            } else {
                players[numPlayers++] = order[i];
            }
        }
        int player = 0;
        int perPlayer = ai.NumberOfRidersAllocated / ai.NumberOfPlayersAllocated;
        float length = gPaths.getMainPath()->BaseDistanceLeft;
        if (length <= 0.0f) {
            length = 1.0f;
        }
        for (i = 0; i < ai.NumberOfComputersAllocated; i++) {
            cBoarder* rider = ai.Boarders[computers[i]];
            cBoarder* other = ai.Boarders[players[player]];
            rider->CheckID = players[player];
            float left = (length - rider->MinDistanceLeft) / length;
            rider->HiCheckOffset = length;
            rider->LoCheckOffset = -length;
            if (rider->RaceRanking < other->RaceRanking) {
                float limit = mode == kGameModePracticeRace ? behind2[computers[i]] : behind4[computers[i]];
                if (limit < 0.0f) {
                    limit = length;
                }
                rider->HiCheckOffset = limit + left * 206.383484f;
            } else {
                float limit = mode == kGameModePracticeRace ? ahead2[computers[i]] : ahead4[computers[i]];
                if (0.0f < limit) {
                    limit = -length;
                }
                rider->LoCheckOffset = limit - left * 206.383484f;
            }
            if ((i + 1) % perPlayer == 0) {
                player++;
            }
        }
        break;
    }
    default:
        for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
            ai.Boarders[i]->CheckID = -1;
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", clearTargets__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::clearTargets(cAI& ai)
{
    for (int i = 0; i < ai.NumberOfComputersAllocated; i++) {
        ai.Computers[i]->CheckID = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", UpdateGroupAI);
#ifdef SKIP_ASM
// Works out, for each pair of riders, how far apart they are on the ground and the direction from each to the other.
extern "C" void UpdateGroupAI(cRaceHandler* handler, cAI& ai)
{
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        cBoarder* rider = ai.Boarders[i];
        t4Vector position = getCentre(rider);
        for (int j = i + 1; j < ai.NumberOfRidersAllocated; j++) {
            cBoarder* rival = ai.Boarders[j];
            t4Vector other = getCentre(rival);
            t4Vector offset;
            offset = position - other;
            float x = offset.Vector.X;
            float y = offset.Vector.Y;
            float distance = EA::Math::fSqrt(x * x + y * y);
            rider->Slots[j].XYDist = distance;
            rival->Slots[i].XYDist = distance;
            float angle = arcTangent(offset.Vector.Y, offset.Vector.X);
            rider->Slots[j].Theta = angle + 3.1415927f;
            rival->Slots[i].Theta = angle;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", _GLOBAL_$I$OnUpdate__21cReplayEndRaceHandlerR3cAI);
