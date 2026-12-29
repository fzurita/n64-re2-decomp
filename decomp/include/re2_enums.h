#ifndef RE2_ENUMS_H
#define RE2_ENUMS_H

/* Canonical Resident Evil 2 (USA, Rev A, N64) enumerations and constants.
 * Pure enum/macro header (zero struct definitions) so any TU may include it
 * cleanly without typedef conflicts.
 */

/* Standard RE2 actor top-level routine states (routine_0 / r_no_0) */
typedef enum Re2ActorRoutine {
    RE2_ROUTINE_INIT   = 0,
    RE2_ROUTINE_MOVE   = 1,
    RE2_ROUTINE_DAMAGE = 2,
    RE2_ROUTINE_DEAD   = 3,
    RE2_ROUTINE_FALL   = 4,
    RE2_ROUTINE_EVENT  = 5,
    RE2_ROUTINE_SPAWN  = 6,
    RE2_ROUTINE_SPECIAL = 7
} Re2ActorRoutine;

/* Standard RE2 enemy / entity overlay IDs (em_id) */
typedef enum Re2EnemyId {
    EM_ID_ZOMBIE_COP      = 0x10,
    EM_ID_ZOMBIE_BRAD     = 0x11,
    EM_ID_ZOMBIE_GUY1     = 0x12,
    EM_ID_ZOMBIE_GIRL     = 0x13,
    EM_ID_ZOMBIE_TEST     = 0x14,
    EM_ID_ZOMBIE_GUY2     = 0x15,
    EM_ID_ZOMBIE_GUY3     = 0x16,
    EM_ID_ZOMBIE_RANDOM   = 0x17,
    EM_ID_ZOMBIE_MARVIN   = 0x18,
    EM_ID_ZOMBIE_LAB      = 0x19,
    EM_ID_ZOMBIE_NAKED    = 0x1A,
    EM_ID_ZOMBIE_BURNT    = 0x1B,
    EM_ID_ZOMBIE_1C       = 0x1C,
    EM_ID_ZOMBIE_1D       = 0x1D,
    EM_ID_ZOMBIE_ARMS     = 0x1E,
    EM_ID_ZOMBIE_1F       = 0x1F,
    EM_ID_CERBERUS        = 0x20,
    EM_ID_CROW            = 0x21,
    EM_ID_LICKER_RED      = 0x22,
    EM_ID_ALLIGATOR       = 0x23,
    EM_ID_LICKER_GREY     = 0x24,
    EM_ID_SPIDER          = 0x25,
    EM_ID_SPIDER_BABY     = 0x26,
    EM_ID_G_EMBRYO        = 0x27,
    EM_ID_G_ADULT         = 0x28,
    EM_ID_ROACH           = 0x29,
    EM_ID_TYRANT          = 0x2A,
    EM_ID_SUPER_TYRANT    = 0x2B,
    EM_ID_ZOMBIE_ARM_WALL = 0x2C,
    EM_ID_MOTH_LARVA      = 0x2D,
    EM_ID_IVY             = 0x2E,
    EM_ID_IVY_TENDRIL     = 0x2F,
    EM_ID_BIRKIN_G1       = 0x30,
    EM_ID_BIRKIN_G2       = 0x31,
    EM_ID_BIRKIN_G3       = 0x33,
    EM_ID_BIRKIN_G4       = 0x34,
    EM_ID_BIRKIN_G5       = 0x36,
    EM_ID_G5_TENTACLE     = 0x37,
    EM_ID_DUMMY           = 0x38,
    EM_ID_IVY_PURPLE      = 0x39,
    EM_ID_MOTH            = 0x3A,
    EM_ID_MAGGOT          = 0x3B,
    EM_ID_TRAIN_EVENT     = 0x3E,
    EM_ID_EVENT_ENTITY    = 0x3F
} Re2EnemyId;

/* RE2 weapon / item IDs */
typedef enum Re2WeaponId {
    WPN_NONE            = 0x00,
    WPN_KNIFE           = 0x01,
    WPN_HANDGUN_LEON    = 0x02,
    WPN_HANDGUN_CLAIRE  = 0x03,
    WPN_HANDGUN_CUSTOM  = 0x04,
    WPN_MAGNUM          = 0x05,
    WPN_MAGNUM_CUSTOM   = 0x06,
    WPN_SHOTGUN         = 0x07,
    WPN_SHOTGUN_CUSTOM  = 0x08,
    WPN_GRENADE_EXPL    = 0x09,
    WPN_GRENADE_FLAME   = 0x0A,
    WPN_GRENADE_ACID    = 0x0B,
    WPN_BOWGUN          = 0x0C,
    WPN_COLT_SAA        = 0x0D,
    WPN_SPARK_SHOT      = 0x0E,
    WPN_SMG             = 0x0F,
    WPN_FLAMETHROWER    = 0x10,
    WPN_ROCKET_LAUNCHER = 0x11,
    WPN_GATLING_GUN     = 0x12,
    WPN_BERETTA         = 0x13
} Re2WeaponId;

/* Playable character IDs */
typedef enum Re2PlayerCharId {
    PL_CHAR_LEON   = 0,
    PL_CHAR_CLAIRE = 1,
    PL_CHAR_ADA    = 2,
    PL_CHAR_SHERRY = 3,
    PL_CHAR_HUNK   = 4,
    PL_CHAR_TOFU   = 5
} Re2PlayerCharId;

/* SCA collision geometry shape types (low nibble of sca->type) */
typedef enum Re2ScaShape {
    SCA_SHAPE_NONE        = 0x0,
    SCA_SHAPE_BOX         = 0x1,
    SCA_SHAPE_TRI_NE      = 0x2,
    SCA_SHAPE_TRI_NW      = 0x3,
    SCA_SHAPE_TRI_SE      = 0x4,
    SCA_SHAPE_TRI_SW      = 0x5,
    SCA_SHAPE_DIAMOND     = 0x6,
    SCA_SHAPE_CIRCLE      = 0x7,
    SCA_SHAPE_CAPSULE_X   = 0x8,
    SCA_SHAPE_CAPSULE_Z   = 0x9,
    SCA_SHAPE_OBB         = 0xA,
    SCA_SHAPE_SLOPE       = 0xB,
    SCA_SHAPE_STAIRS      = 0xC,
    SCA_SHAPE_CURVE       = 0xD
} Re2ScaShape;

/* Cardinal face / quadrant direction indices */
typedef enum Re2CardinalDir {
    DIR_EAST  = 0,
    DIR_SOUTH = 1,
    DIR_WEST  = 2,
    DIR_NORTH = 3
} Re2CardinalDir;

/* SCD event script VM execution return status */
typedef enum Re2ScdVmStatus {
    SCD_VM_CONTINUE = 0,
    SCD_VM_YIELD    = 1,
    SCD_VM_END      = 2
} Re2ScdVmStatus;

/* SCD comparison operators (ck / cmp) */
typedef enum Re2ScdCmpOp {
    SCD_CMP_EQ = 0,
    SCD_CMP_GT = 1,
    SCD_CMP_GE = 2,
    SCD_CMP_LT = 3,
    SCD_CMP_LE = 4,
    SCD_CMP_NE = 5,
    SCD_CMP_AND = 6
} Re2ScdCmpOp;

/* SCD arithmetic / bitwise operators (calc / calc2) */
typedef enum Re2ScdCalcOp {
    SCD_CALC_ADD = 0,
    SCD_CALC_SUB = 1,
    SCD_CALC_MUL = 2,
    SCD_CALC_DIV = 3,
    SCD_CALC_MOD = 4,
    SCD_CALC_OR  = 5,
    SCD_CALC_AND = 6,
    SCD_CALC_XOR = 7,
    SCD_CALC_NOT = 8,
    SCD_CALC_LSL = 9,
    SCD_CALC_LSR = 10,
    SCD_CALC_ASR = 11
} Re2ScdCalcOp;

/* Status / Inventory screen modes */
typedef enum Re2StatusMode {
    STATUS_MODE_MAIN     = 0,
    STATUS_MODE_ITEM     = 1,
    STATUS_MODE_MAP      = 2,
    STATUS_MODE_FILE     = 3,
    STATUS_MODE_OPTION   = 4,
    STATUS_MODE_ITEMBOX  = 5,
    STATUS_MODE_EXAMINE  = 6,
    STATUS_MODE_COMBINE  = 7
} Re2StatusMode;

#endif /* RE2_ENUMS_H */
