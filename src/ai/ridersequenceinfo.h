#ifndef AI_RIDERSEQUENCEINFO_H
#define AI_RIDERSEQUENCEINFO_H

// What kind of sequence it is (SSX 3's type name; the values' names are SSX Tricky's or descriptive, from the sequences in each).
enum tAIAnimCategoryID {
    kAnimCategory_None = -1,
    kAnimCategory_AirCycle = 0,
    kAnimCategory_Bump = 1, // hit by something from one side
    kAnimCategory_Cruise = 2,
    kAnimCategory_Finish = 3,
    kAnimCategory_GetUp = 5,
    kAnimCategory_Extra = 6, // on some of the joints, on top of another
    kAnimCategory_Jump = 7,
    kAnimCategory_Land = 8,
    kAnimCategory_Railslide = 10,
    kAnimCategory_RailSpin = 11,
    kAnimCategory_SpinChange = 12, // into and out of a spin or flip
    kAnimCategory_SpinCycle = 13,
    kAnimCategory_Scene = 14, // a scene before or after the race, or in the menus
    kAnimCategory_Grab = 15,
    kAnimCategory_Tweak = 16,
    kAnimCategory_WCrunched = 17, // a wipeout, rolled up
    kAnimCategory_WStretched = 18, // a wipeout, stretched out
};

// The riders' animation sequences, by id: rows of gRiderSequenceInfo and what cRiderAnim::play is given. The scenes' names
// are the disc's (data/camera/aninames.cam lists these numbers); the others are SSX Tricky's, whose clips stand in the same
// order. 68 is the cheer after a landing with much boost; it and 237-276 and 401-420 have no known names.
enum tAIAnimID {
    // The start.
    kAID_G_GATESTART = 0, kAID_G_GATE2BASE = 2, kAID_SG_FREERIDEGU = 3,
    // The start gate scenes (aninames.cam).
    kAID_StartGateIntoReady = 4, kAID_StartGateReadyCycle = 5, kAID_StartGateArmsCrossed = 6,
    kAID_StartGateCrouching = 7, kAID_StartGateEasyRock = 8, kAID_StartGateHandsBehindBack = 9,
    kAID_StartGateHandsOnHips = 10, kAID_StartGateLeanOnKnees = 11, kAID_StartGateWeightShift = 12,
    kAID_StartGateVisualization = 13, kAID_StartGateFreeRideAmbient = 14, kAID_StartGateArmCycle = 15,
    kAID_StartGateBreatheCycle = 16, kAID_StartGateSwayCycle = 17, kAID_StartGateBigWeightShiftCycle = 18,
    kAID_StartGateBoardSlideCycle = 19, kAID_StartGateFromBoardsSlideCycle = 20,
    kAID_StartGateHandsOnHeadSwayCycle = 21, kAID_StartGateToBoardSlideCycle = 22,
    kAID_StartGateAdjustBinding = 23, kAID_StartGateAdjustGloves = 24, kAID_StartGateClapOnce = 25,
    kAID_StartGateClick2Binding = 26, kAID_StartGateHerculesPose = 27, kAID_StartGateMilitarySalute = 28,
    kAID_StartGateSwingArms = 29, kAID_StartGateWave2Crowd = 30, kAID_StartGateWave2Hands = 31,
    kAID_StartGateArmsUpStretch = 32, kAID_StartGateBackStretch = 33, kAID_StartGateOneLegStretch = 34,
    kAID_StartGateShoulderStretch = 35, kAID_StartGateSquatStretch = 36, kAID_StartGateTwist = 37,
    kAID_StartGateTouchToes = 38, kAID_StartGateTouchToes2 = 39, kAID_StartGateChestTapTS = 40,
    kAID_StartGateGunShotTS = 41, kAID_StartGatePointTS = 42, kAID_StartGateShowMusclesHS = 43,
    kAID_StartGateWannaGoTS = 44, kAID_StartGateBrushOffHS = 45, kAID_StartGateBrushOffTS = 46,
    kAID_StartGateGetLostTS = 47, kAID_StartGateHeadShakeHS = 48, kAID_StartGateHeadShakeTS = 49,
    kAID_StartGateWhatHS = 50, kAID_StartGateWhatTS = 51,
    // Riding.
    kAID_RL_BASECYCLEFAST = 52, kAID_R_SWITCH = 53, kAID_R_UNSWITCH = 54, kAID_R_FAKIECRUISE = 55,
    kAID_R_SWITCH180HS = 56, kAID_R_SWITCH180TS = 57, kAID_R_PUSHTS = 58, kAID_R_ELBOWHS = 59,
    kAID_R_BOBBLESM = 60, kAID_R_BOBBLEM = 61, kAID_R_BOBBLEL = 62,
    // Landing, on top of the other sequence.
    kAID_L_ARMS = 63, kAID_L_TS = 64, kAID_L_HS = 65, kAID_R_HEADCHECKTS = 66, kAID_R_HEADCHECKHS = 67,
    kAID_A_LANDBOBBLE = 69,
    // Jumps.
    kAID_J_PWDFWD = 70, kAID_J_TAKEOFF = 71, kAID_J_TAKEOFFFLIPBWD = 72, kAID_J_TAKEOFFFLIPFWD = 73,
    kAID_J_TAKEOFFMISTYBS = 74, kAID_J_TAKEOFFMISTYFS = 75, kAID_J_TAKEOFFRODEOBS = 76, kAID_J_TAKEOFFRODEOFS = 77,
    kAID_J_TAKEOFFSPINBS = 78, kAID_J_TAKEOFFSPINFS = 79, kAID_J_2GO = 80,
    // In the air.
    kAID_AA_BWD = 81, kAID_J_AIRT2S = 82, kAID_A_FALLRECOVER = 83, kAID_A_FAKIETOAIR = 84, kAID_A_INTOFLIPBWD = 85,
    kAID_A_INTOFLIPFWD = 86, kAID_A_INTOMISTYBS = 87, kAID_A_INTOMISTYFS = 88, kAID_A_INTORODEOBS = 89,
    kAID_A_INTORODEOFS = 90, kAID_A_INTOSPINBS = 91, kAID_A_INTOSPINFS = 92, kAID_A_FLIPCYCLEBWD = 93,
    kAID_A_FLIPCYCLEFWD = 94, kAID_A_MISTYCYCLEBS = 95, kAID_A_MISTYCYCLEFS = 96, kAID_A_RODEOCYCLEBS = 97,
    kAID_A_RODEOCYCLEFS = 98, kAID_A_SPINCYCLEBS = 99, kAID_A_SPINCYCLEFS = 100, kAID_A_OUTOFFLIPBWD = 101,
    kAID_A_OUTOFFLIPFWD = 102, kAID_A_OUTOFMISTYBS = 103, kAID_A_OUTOFMISTYFS = 104, kAID_A_OUTOFRODEOBS = 105,
    kAID_A_OUTOFRODEOFS = 106, kAID_A_OUTOFSPINBS = 107, kAID_A_OUTOFSPINFS = 108,
    // Landing.
    kAID_L_ATOMIC = 109, kAID_L_ATOMICBWD = 110, kAID_L_FAKIE = 111, kAID_L_NORMAL = 112, kAID_L_TAIL = 113,
    kAID_L_TAILBWD = 114,
    // Bumped.
    kAID_B_BWD = 115, kAID_B_FWD = 116, kAID_B_HS = 117, kAID_B_TS = 118, kAID_B_HS2 = 119, kAID_B_TS2 = 120,
    // Wipeouts: sliding, falling, rolled up (CI) and stretched out (I) by the part that hits, and getting up.
    kAID_CC_BUTTSLIDE = 121, kAID_CC_FACESLIDE = 122, kAID_F_FALLINGCYCLE = 123, kAID_CC_CRUNCHCYCLE = 124,
    kAID_CT_CRUNCH2STRETCH = 125, kAID_CI_BUTT = 126, kAID_CI_FACE = 127, kAID_CI_FEET = 128, kAID_CI_HEAD = 129,
    kAID_CI_LEFT = 130, kAID_CI_RIGHT = 131, kAID_I_BUTT = 132, kAID_I_FACE = 133, kAID_I_FEET = 134,
    kAID_I_HEAD = 135, kAID_I_LEFT = 136, kAID_I_RIGHT = 137, kAID_CT_ROLLBWD2BASE = 138,
    kAID_GU_FROMBUTTFWD = 139, kAID_GU_FROMBUTTRIGHT = 140, kAID_GU_FROMFACEBWD = 141, kAID_GU_FROMFACEFWD = 142,
    kAID_GU_FROMFACERIGHT = 143, kAID_CT_CRUNCH2BASE = 144, kAID_CT_STRETCH2BASE = 145,
    kAID_GU_FROMBUTTRIGHT2FAKIE = 146, kAID_GU_FROMFACERIGHT2FAKIE = 147,
    // Rails.
    kAID_RS_CYCLEBASE = 148, kAID_RS_FAKIE = 149, kAID_RS_FSANTIC = 150, kAID_RS_BSANTIC = 151,
    kAID_RSR_REG2FS = 152, kAID_RSR_FAKIE2FS = 153, kAID_RSR_REG2BS = 154, kAID_RSR_FAKIE2BS = 155,
    kAID_RSR_FS2REG = 156, kAID_RSR_FS2FAKIE = 157, kAID_RSR_BS2REG = 158, kAID_RSR_BS2FAKIE = 159,
    kAID_RSJ_BSTAKEOFF = 160, kAID_RSJ_FSTAKEOFF = 161, kAID_RSJ_TOFSROT = 162, kAID_RSJ_TOBSROT = 163,
    kAID_RSJ_TOFLIPFWD = 164, kAID_RSJ_TOFLIPBWD = 165, kAID_RSJ_FS_TOFLIPFWD = 166, kAID_RSJ_FS_TOFLIPBWD = 167,
    kAID_RSJ_FS_TOFSROT = 168, kAID_RSJ_FS_TOBSROT = 169, kAID_RSJ_BS_TOFLIPFWD = 170, kAID_RSJ_BS_TOFLIPBWD = 171,
    kAID_RSJ_BS_TOFSROT = 172, kAID_RSJ_BS_TOBSROT = 173, kAID_RSA_INTOFSAIR = 174, kAID_RSA_INTOBSAIR = 175,
    kAID_RSA_FS_INTOFSROT = 176, kAID_RSA_FS_INTOBSROT = 177, kAID_RSA_FS_INTOFLIPFWD = 178,
    kAID_RSA_FS_INTOFLIPBWD = 179, kAID_RSA_BS_INTOFSROT = 180, kAID_RSA_BS_INTOBSROT = 181,
    kAID_RSA_BS_INTOFLIPFWD = 182, kAID_RSA_BS_INTOFLIPBWD = 183,
    // Grabs, and their tweaks.
    kAID_T_CANADIAN = 184, kAID_T_CHICKENSALAD = 185, kAID_T_CRAIL = 186, kAID_T_CROSS = 187,
    kAID_T_FLYINGSQUIRREL = 188, kAID_T_IGUANA = 189, kAID_T_INDY = 190, kAID_T_JAPAN = 191, kAID_T_LEIN = 192,
    kAID_T_MELANCHOLY = 193, kAID_T_METHOD = 194, kAID_T_MUTE = 195, kAID_T_NOSEGRAB = 196, kAID_T_NUCLEAR = 197,
    kAID_T_ROASTBEEF = 198, kAID_T_ROCKET = 199, kAID_T_SEATBELTAIR = 200, kAID_T_SKUNK = 201,
    kAID_T_SLOBAIR = 202, kAID_T_SPAGHETTI = 203, kAID_T_STALEFISH = 204, kAID_T_STALEMASKY = 205,
    kAID_T_STIFFY = 206, kAID_T_SWISSCHEESE = 207, kAID_T_TAILGRAB = 208, kAID_T_EXPERIMENT = 209,
    kAID_TW_CANADIAN = 210, kAID_TW_CHICKENSALAD = 211, kAID_TW_CRAIL = 212, kAID_TW_CROSS = 213,
    kAID_TW_FLYINGSQUIRREL = 214, kAID_TW_IGUANA = 215, kAID_TW_INDY = 216, kAID_TW_JAPAN = 217,
    kAID_TW_LEIN = 218, kAID_TW_MELANCHOLY = 219, kAID_TW_METHOD = 220, kAID_TW_MUTE = 221, kAID_TW_NOSEGRAB = 222,
    kAID_TW_NUCLEAR = 223, kAID_TW_ROASTBEEF = 224, kAID_TW_ROCKET = 225, kAID_TW_SEATBELTAIR = 226,
    kAID_TW_SKUNK = 227, kAID_TW_SLOBAIR = 228, kAID_TW_SPAGHETTI = 229, kAID_TW_STALEFISH = 230,
    kAID_TW_STALEMASKY = 231, kAID_TW_STIFFY = 232, kAID_TW_SWISSCHEESE = 233, kAID_TW_TAILGRAB = 234,
    kAID_TW_EXPERIMENT = 235,
    // The finish; 237 to 276, the scenes at the finish, have no names.
    kAID_R_CRUISE2FINISH = 236,
    // The riders' own scenes (aninames.cam): Fe in the menus, Sg at the start gate, Flc and Fld at the finish.
    kAID_EliseFeBeautiful = 277, kAID_EliseFeLoveMe = 278, kAID_EliseFePerfect = 279,
    kAID_EliseFeBeautifulSway = 280, kAID_EliseFeLoveMeSway = 281, kAID_EliseFePerfectSway = 282,
    kAID_EliseBigFinish = 283, kAID_EliseFlcCandy = 284, kAID_EliseFlcHaHaYeah = 285, kAID_EliseFlcImGood = 286,
    kAID_EliseFldNeverBefore = 287, kAID_EliseFldOooh = 288, kAID_EliseFldThrownAway = 289,
    kAID_EliseSgApplause = 290, kAID_EliseSgLuvThisGame = 291, kAID_EliseSgPodium = 292, kAID_HiroFeDomo = 293,
    kAID_HiroFeSaveApplause = 294, kAID_HiroFeWinning = 295, kAID_HiroFeDomoSway = 296,
    kAID_HiroFeSaveApplauseSway = 297, kAID_HiroFeWinningSway = 298, kAID_HiroBigFinish = 299,
    kAID_HiroFlcBestEquip = 300, kAID_HiroFlcNoFlash = 301, kAID_HiroFlcTech = 302, kAID_HiroFldHowCould = 303,
    kAID_HiroFldMisJudged = 304, kAID_HiroFldStupidEquip = 305, kAID_HiroSgEyesClosed = 306,
    kAID_HiroSgThankYou = 307, kAID_HiroSgUKnowBest = 308, kAID_JPFeFete = 309, kAID_JPFeGagner = 310,
    kAID_JPFeMeilleur = 311, kAID_JPFeFeteSway = 312, kAID_JPFeGagnerSway = 313, kAID_JPFeMeilleurSway = 314,
    kAID_JPBigFinish = 315, kAID_JPFlcImbatable = 316, kAID_JPFlcMonpublic = 317, kAID_JPFlcUnecoursep = 318,
    kAID_JPFldIncroyable = 319, kAID_JPFldPeupas = 320, kAID_JPFldReve = 321, kAID_JPSgAutograph = 322,
    kAID_JPSgBonneChance = 323, kAID_JPSgGagnant = 324, kAID_JurgenFeGlammapus = 325, kAID_JurgenFeWunderbar = 326,
    kAID_JurgenFeYaahHaHa = 327, kAID_JurgenFeSway = 328, kAID_JurgenBigFinish = 329,
    kAID_JurgenFlcVictoryIsMine = 330, kAID_JurgenFlcDriving = 331, kAID_JurgenFlcIAmTheMaster = 332,
    kAID_JurgenFldAauugh = 333, kAID_JurgenFldNoNoNo = 334, kAID_JurgenFldNotPossible = 335,
    kAID_JurgenSgBeGood = 336, kAID_JurgenSgNothing = 337, kAID_JurgenSgStayBack = 338,
    kAID_KaoriFeRyokairyok = 339, kAID_KaoriFeWakarimash = 340, kAID_KaoriFeYoshiikkuz = 341,
    kAID_KaoriFeRyokairyokSway = 342, kAID_KaoriFeWakarimashSway = 343, kAID_KaoriFeYoshiikkuzSway = 344,
    kAID_KaoriBigFinish = 345, kAID_KaoriFlcLaughOutLoud = 346, kAID_KaoriFlcLettingMe = 347,
    kAID_KaoriFlcThatWasGreat = 348, kAID_KaoriFldAnotherRace = 349, kAID_KaoriFldEmbarassing = 350,
    kAID_KaoriFldWhatSuppose = 351, kAID_KaoriSgHai = 352, kAID_KaoriSgThanks = 353, kAID_KaoriSgWhataBeauty = 354,
    kAID_MacFeWhatever = 355, kAID_MacFeWow = 356, kAID_MacFeYahBlah = 357, kAID_MacFeSway = 358,
    kAID_MacBigFinish = 359, kAID_MacFlcThatRocks = 360, kAID_MacFlcTimeTested = 361, kAID_MacFlcYahBoy = 362,
    kAID_MacFldAauugh = 363, kAID_MacFldAwCmon = 364, kAID_MacFldThisSucks = 365, kAID_MacSgGiveItUp = 366,
    kAID_MacSgNumberOne = 367, kAID_MacSgShowTime = 368, kAID_MobyFeBrilliant = 369, kAID_MobyFeCrazy = 370,
    kAID_MobyFeWinner = 371, kAID_MobyFeBrilliantSway = 372, kAID_MobyFeCrazySway = 373,
    kAID_MobyFeWinnerSway = 374, kAID_MobyBigFinish = 375, kAID_MobyFlcCallMeMr = 376,
    kAID_MobyFlcCheersBoys = 377, kAID_MobyFlcOhYeah = 378, kAID_MobyFldAauugh = 379, kAID_MobyFldBullocks = 380,
    kAID_MobyFldRobbed = 381, kAID_MobySgMobyMoby = 382, kAID_MobySgMrJones = 383, kAID_MobySgSuperstar = 384,
    kAID_ZoeFeGirlsKickButt = 385, kAID_ZoeFePickMe = 386, kAID_ZoeFeYouRock = 387,
    kAID_ZoeFeGirlsKickButtSway = 388, kAID_ZoeFePickMeSway = 389, kAID_ZoeFeYouRockSway = 390,
    kAID_ZoeBigFinish = 391, kAID_ZoeFlcLookWho = 392, kAID_ZoeFlcOhYeahBaby = 393, kAID_ZoeFlcWooHoo = 394,
    kAID_ZoeFldOhNo = 395, kAID_ZoeFldTotallySucks = 396, kAID_ZoeFldWontHappen = 397, kAID_ZoeSgOkClass = 398,
    kAID_ZoeSgCompetition = 399, kAID_ZoeSgLetsGetIt = 400, kAID_None = 422,
};

// A row of kPlayerClipCodes. An enum: retail loads it across stores of ints (descriptive name).
enum tAIAnimClipID { kAnimClip_None = -1 };

// How each of the riders' animation sequences is played, by its id (SSX Tricky's gRiderSequenceInfo; this game's
// record is shorter). The table is at 0x2AC2C0, defined in ai/boarderanim.
struct tRiderSequenceInfo {
    /* 0x0 */ tAIAnimClipID Anim; // a row of kPlayerClipCodes (descriptive name)
    /* 0x4 */ tAIAnimCategoryID AnimCategory;
    /* 0x8 */ unsigned int Flags; // descriptive name
};
// A record from its three numbers.
#define RIDER_SEQUENCE(clip, category, flags) \
    { static_cast<tAIAnimClipID>(clip), static_cast<tAIAnimCategoryID>(category), flags }
extern const tRiderSequenceInfo gRiderSequenceInfo[];

#endif
