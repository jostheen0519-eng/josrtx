// Los Santos Gang Heists v1.8 Release - Native ASI plugin for GTA V Legacy / ScriptHookV
// Version 1.8 Release - English HUD, Thomson spawn recovery, isolated-guard bribery and heist ranks; session-only runtime state.
// Up to 48 distributed guards, ambient NPC dialogue and minimap-only territory overlays.
// Built against the ScriptHookV native invoker exports (scriptRegister/scriptWait/nativeInit/nativePush64/nativeCall).

// Windows SDK headers and the normal statically linked C/C++ runtime.
// WIN32_LEAN_AND_MEAN reduces header surface; NOMINMAX protects STL/math code.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstring>

using Object = int; // ScriptHookV object handles are native integer handles.

static constexpr UINT64 H_PLAYER_PED_ID                    = 0xD80958FC74E988A6ULL;
static constexpr UINT64 H_GET_ENTITY_COORDS                 = 0x3FEF770D40960D5AULL;
static constexpr UINT64 H_GET_ENTITY_ROTATION               = 0xAFBD61CC738D9EB9ULL;
static constexpr UINT64 H_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS = 0x1899F328B0E12848ULL;
static constexpr UINT64 H_GET_ENTITY_FORWARD_VECTOR         = 0x0A794A5A57F8DF91ULL;
static constexpr UINT64 H_GET_ENTITY_MODEL                  = 0x9F47B058362C84B5ULL;
static constexpr UINT64 H_DOES_ENTITY_EXIST                 = 0x7239B21A38F536BAULL;
static constexpr UINT64 H_IS_ENTITY_DEAD                    = 0x5F9532F3B5CC2551ULL;
static constexpr UINT64 H_GET_GAME_TIMER                    = 0x9CD27B0045628463ULL;
static constexpr UINT64 H_GET_FRAME_COUNT                   = 0xFC8202EFC642E6F2ULL;
static constexpr UINT64 H_GET_CLOCK_HOURS                    = 0x25223CA6B4D20B7FULL;
static constexpr UINT64 H_GET_CLOCK_MINUTES                  = 0x13D2B8ADD79640F2ULL;
static constexpr UINT64 H_GET_GROUND_Z_FOR_3D_COORD          = 0xC906A7DAB05C8D2BULL;
static constexpr UINT64 H_REQUEST_COLLISION_AT_COORD         = 0x07503F7948F491A7ULL;
static constexpr UINT64 H_IS_MODEL_IN_CDIMAGE                = 0x35B9E0803292B641ULL;
static constexpr UINT64 H_IS_MODEL_VALID                     = 0xC0296A2EDF545E92ULL;
static constexpr UINT64 H_IS_MODEL_A_PED                     = 0x75816577FEA6DAD5ULL;
static constexpr UINT64 H_GET_SAFE_COORD_FOR_PED              = 0xB61C8E878A4199CAULL;
static constexpr UINT64 H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY    = 0xFCDFF7B72D23A1ACULL;
// NativeDB: IS_PED_SHOOTING (0xE7C3405E JHash). The old 0xE7B450... value was invalid.
static constexpr UINT64 H_IS_PED_SHOOTING                   = 0x34616828CD07F1A1ULL;
static constexpr UINT64 H_IS_PED_CURRENT_WEAPON_SILENCED    = 0x65F0C5AE05943EC7ULL;
static constexpr UINT64 H_HAS_PED_GOT_WEAPON_COMPONENT       = 0x76A18844E743BF91ULL;
static constexpr UINT64 H_IS_PED_IN_VEHICLE                 = 0xA3EE4A07279BB9DBULL;
static constexpr UINT64 H_IS_PED_IN_ANY_VEHICLE             = 0x997ABD671D25CA0BULL;
static constexpr UINT64 H_IS_CONTROL_JUST_PRESSED            = 0x580417101DDB492FULL;
static constexpr UINT64 H_IS_USING_KEYBOARD_AND_MOUSE         = 0xA571D46727E2B718ULL;
static constexpr UINT64 H_IS_PLAYER_FREE_AIMING               = 0x2E397FD2ECD37C87ULL;
static constexpr UINT64 H_IS_PAUSE_MENU_ACTIVE                = 0xB0034A223497FFCBULL;
static constexpr UINT64 H_IS_PED_RUNNING_MOBILE_PHONE_TASK    = 0x2AFE52F782F25775ULL;
static constexpr UINT64 H_IS_ENTITY_PLAYING_ANIM                = 0x1F0B79228E461EC9ULL;
static constexpr UINT64 H_PLAY_SOUND_FRONTEND                 = 0x67C540AA08E4A6F5ULL;
static constexpr UINT64 H_GET_VEHICLE_PED_IS_IN               = 0x9A9112A0FE9A4713ULL;
static constexpr UINT64 H_TASK_LEAVE_VEHICLE                   = 0xD3DBCE61A490BE02ULL;
static constexpr UINT64 H_GET_PED_BONE_INDEX                  = 0x3F428D08BE5AAE31ULL;
static constexpr UINT64 H_IS_POINT_ON_ROAD                     = 0x125BF4ABFC536B09ULL;
static constexpr UINT64 H_GET_CLOSEST_OBJECT_OF_TYPE           = 0xE143FA2249364369ULL;
static constexpr UINT64 H_IS_PED_IN_COVER                      = 0x60DFD0691A170B88ULL;
static constexpr UINT64 H_GET_PED_STEALTH_MOVEMENT              = 0x7C2AC9CA66575FBFULL;
static constexpr UINT64 H_IS_ENTITY_IN_WATER                    = 0xCFB0A0D8EDD145A3ULL;
static constexpr UINT64 H_PLAY_PED_AMBIENT_SPEECH_NATIVE       = 0x8E04FEDD28D42462ULL;
static constexpr UINT64 H_IS_AMBIENT_SPEECH_PLAYING             = 0x9072C8B49907BFADULL;
static constexpr UINT64 H_TASK_GO_TO_ENTITY                    = 0x6A071245EB0D1882ULL;
static constexpr UINT64 H_TASK_GO_TO_COORD_ANY_MEANS           = 0x5BC448CB78FA3E88ULL;
static constexpr UINT64 H_TASK_PLAY_ANIM                       = 0xEA47FE3719165B94ULL;
static constexpr UINT64 H_IS_PLAYER_FREE_AIMING_AT_ENTITY      = 0x3C06B5C839B38F7BULL;
static constexpr UINT64 H_IS_PED_DUCKING                       = 0xD125AE748725C6BCULL;
static constexpr UINT64 H_IS_PED_SPRINTING                     = 0x57E457CD2C0FC168ULL;
static constexpr UINT64 H_IS_PED_RUNNING                       = 0xC5286FFC176F28A2ULL;
static constexpr UINT64 H_GET_ENTITY_HEALTH                    = 0xEEF059FAD016D209ULL;
static constexpr UINT64 H_HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY     = 0xC86D67D52A707CF8ULL;
static constexpr UINT64 H_GET_PED_CAUSE_OF_DEATH                = 0x16FFE42AB2D2DC59ULL;
static constexpr UINT64 H_CLEAR_ENTITY_LAST_DAMAGE_ENTITY       = 0xA72CD9CA74A5ECBAULL;
static constexpr UINT64 H_GET_WEAPONTYPE_GROUP                  = 0xC3287EE3050FB74CULL;
static constexpr UINT64 H_IS_ENTITY_ATTACHED                     = 0xB346476EF1A64897ULL;
static constexpr UINT64 H_IS_ENTITY_ATTACHED_TO_ANY_PED          = 0xB1632E9A5F988D11ULL;
static constexpr UINT64 H_SET_PED_CAN_SWITCH_WEAPONS            = 0xED7F7EFE9FABF340ULL;
static constexpr UINT64 H_TASK_AIM_GUN_AT_ENTITY                = 0x9B53BB6E8943AF53ULL;
static constexpr UINT64 H_TASK_SMART_FLEE_PED                  = 0x22B0D0E37CCB840DULL;
static constexpr UINT64 H_REMOVE_WEAPON_FROM_PED               = 0x4899CB088EDF59B8ULL;
static constexpr UINT64 H_SET_PED_AS_NO_LONGER_NEEDED           = 0x2595DD4236549CE3ULL;

static constexpr UINT64 H_ADD_BLIP_FOR_AREA                 = 0xCE5D0E5E315DB238ULL;
static constexpr UINT64 H_SET_BLIP_ROTATION                 = 0xF87683CDF73C3F6EULL;
static constexpr UINT64 H_ADD_BLIP_FOR_COORD                = 0x5A039BB0BCA604B6ULL;
static constexpr UINT64 H_SET_BLIP_COLOUR                   = 0x03D7FB09E75D6B7EULL;
static constexpr UINT64 H_SET_BLIP_ALPHA                    = 0x45FF974EEE1C8734ULL;
static constexpr UINT64 H_SET_BLIP_DISPLAY                  = 0x9029B2F3DA924928ULL;
static constexpr UINT64 H_SET_BLIP_SPRITE                   = 0xDF735600A4696DAFULL;
static constexpr UINT64 H_SET_BLIP_SCALE                    = 0xD38744167B2FA257ULL;
static constexpr UINT64 H_SET_BLIP_AS_SHORT_RANGE            = 0xBE8BE4FE60E27B72ULL;
static constexpr UINT64 H_BEGIN_TEXT_COMMAND_SET_BLIP_NAME   = 0xF9113A30DE5C6670ULL;
static constexpr UINT64 H_ADD_TEXT_COMPONENT_SUBSTRING      = 0x6C188BE134E074AAULL;
static constexpr UINT64 H_END_TEXT_COMMAND_SET_BLIP_NAME     = 0xBC38B49BCB83BC9BULL;
static constexpr UINT64 H_REMOVE_BLIP                        = 0x86A652570E5F25DDULL;
static constexpr UINT64 H_DRAW_RECT                           = 0x3A618A217E5154F0ULL;
static constexpr UINT64 H_DRAW_SPRITE                         = 0xE7FFAE5EBF23D890ULL;
static constexpr UINT64 H_REQUEST_STREAMED_TEXTURE_DICT       = 0xDFA2EF8E04127DD5ULL;
static constexpr UINT64 H_HAS_STREAMED_TEXTURE_DICT_LOADED    = 0x0145F696AAAAD2E4ULL;
static constexpr UINT64 H_BEGIN_TEXT_COMMAND_DISPLAY_TEXT     = 0x25FBB336DF1804CBULL;
static constexpr UINT64 H_END_TEXT_COMMAND_DISPLAY_TEXT       = 0xCD015E5BB0D96A57ULL;
static constexpr UINT64 H_SET_TEXT_FONT                       = 0x66E0276CC5F6B9DAULL;
static constexpr UINT64 H_SET_TEXT_SCALE                      = 0x07C837F9A01C34C9ULL;
static constexpr UINT64 H_SET_TEXT_COLOUR                     = 0xBE6B23FFA53FB442ULL;
static constexpr UINT64 H_SET_TEXT_WRAP                       = 0x63145D9C883A1A70ULL;
static constexpr UINT64 H_SET_TEXT_OUTLINE                    = 0x2513DFB0FB8400FEULL;
static constexpr UINT64 H_ATTACH_ENTITY_TO_ENTITY             = 0x6B9BBD38AB0796DFULL;
static constexpr UINT64 H_GET_INTERIOR_AT_COORDS                 = 0xB0F7F8663821D9C3ULL;
static constexpr UINT64 H_DISABLE_CONTROL_ACTION                 = 0xFE99B66D079CF6BCULL;
static constexpr UINT64 H_DISABLE_ALL_CONTROL_ACTIONS             = 0x5F4B6931816E599BULL;
static constexpr UINT64 H_ENABLE_CONTROL_ACTION                    = 0x351220255D64C155ULL;
static constexpr UINT64 H_SET_SYNCHRONIZED_SCENE_RATE              = 0xB6C49F8A5E295A5DULL;
static constexpr UINT64 H_STOP_SYNCHRONIZED_ENTITY_ANIM             = 0x43D3807C077261E3ULL;
static constexpr UINT64 H_FORCE_ENTITY_AI_AND_ANIMATION_UPDATE       = 0x40FDEDB72F8293B2ULL;
static constexpr UINT64 H_CLEAR_PED_TASKS_IMMEDIATELY                = 0xAAA34F8A7CB32098ULL;
static constexpr UINT64 H_DETACH_ENTITY                       = 0x961AC54BF0613F5DULL;
static constexpr UINT64 H_REQUEST_ANIM_DICT                  = 0xD3BD40951412FEF6ULL;
static constexpr UINT64 H_HAS_ANIM_DICT_LOADED               = 0xD031A9162D01088CULL;
static constexpr UINT64 H_CREATE_SYNCHRONIZED_SCENE          = 0x8C18E0F9080ADD73ULL;
static constexpr UINT64 H_TASK_SYNCHRONIZED_SCENE            = 0xEEA929141F699854ULL;
static constexpr UINT64 H_PLAY_SYNCHRONIZED_ENTITY_ANIM       = 0xC77720A12FE14A86ULL;
static constexpr UINT64 H_GET_SYNCHRONIZED_SCENE_PHASE        = 0xE4A310B1D7FA73CCULL;
static constexpr UINT64 H_IS_SYNCHRONIZED_SCENE_RUNNING          = 0x25D39B935A038A26ULL;
static constexpr UINT64 H_HAS_ANIM_EVENT_FIRED                   = 0xEAF4CD9EA3E7E922ULL;
static constexpr UINT64 H_CLEAR_PED_TASKS                     = 0xE1EF3C1216AFF2CDULL;
static constexpr UINT64 H_SET_ENTITY_COLLISION                = 0x1A9205C1B9EE827FULL;
static constexpr UINT64 H_SET_ENTITY_VISIBLE                  = 0xEA1C610A04DB6BBBULL;
static constexpr UINT64 H_GET_CURRENT_PED_WEAPON               = 0x3A87E44BB9A01D54ULL;
static constexpr UINT64 H_SET_CURRENT_PED_WEAPON               = 0xADF692B254977C0CULL;

static constexpr UINT64 H_REQUEST_MODEL                     = 0x963D27A58DF860ACULL;
static constexpr UINT64 H_HAS_MODEL_LOADED                  = 0x98A4EB5D89A0C952ULL;
static constexpr UINT64 H_SET_MODEL_NO_LONGER_NEEDED        = 0xE532F5D78798DAABULL;
static constexpr UINT64 H_CREATE_PED                        = 0xD49F9B0955C367DEULL;
static constexpr UINT64 H_CREATE_VEHICLE                    = 0xAF35D0D2583051B0ULL;
static constexpr UINT64 H_CREATE_OBJECT                     = 0x509D5878EB39E842ULL;
static constexpr UINT64 H_PLACE_OBJECT_ON_GROUND_PROPERLY    = 0x58A850EAEE20FAA3ULL;
static constexpr UINT64 H_SET_ENTITY_AS_MISSION_ENTITY      = 0xAD738C3085FE7E11ULL;
static constexpr UINT64 H_FREEZE_ENTITY_POSITION            = 0x428CA6DBD1094446ULL;
static constexpr UINT64 H_SET_ENTITY_HEADING                = 0x8E2530AA8ADA980EULL;
static constexpr UINT64 H_GET_MODEL_DIMENSIONS               = 0x03E8D3D5F549087AULL;
static constexpr UINT64 H_GET_PED_DRAWABLE_VARIATION         = 0x67F3780DD425D4FCULL;
static constexpr UINT64 H_GET_PED_TEXTURE_VARIATION          = 0x04A355E041E004E6ULL;
static constexpr UINT64 H_GET_NUMBER_OF_PED_DRAWABLE_VARIATIONS = 0x27561561732A7842ULL;
static constexpr UINT64 H_SET_PED_COMPONENT_VARIATION        = 0x262B14F48D29DE80ULL;
static constexpr UINT64 H_IS_PLAYER_BEING_ARRESTED           = 0x388A47C51ABDAC8EULL;
static constexpr UINT64 H_SET_VEHICLE_ON_GROUND_PROPERLY    = 0x49733E92263139D1ULL;
static constexpr UINT64 H_GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD = 0x8BDC7BFC57A81E76ULL;
static constexpr UINT64 H_IS_POSITION_OCCUPIED              = 0xADCDE75E1C60F32DULL;
static constexpr UINT64 H_IS_ENTITY_UPSIDEDOWN               = 0x1DBD58820FA61D71ULL;
static constexpr UINT64 H_SET_VEHICLE_DOORS_LOCKED          = 0xB664292EAECF7FA6ULL;
static constexpr UINT64 H_SET_VEHICLE_ENGINE_ON             = 0x2497C4717C8B881EULL;
static constexpr UINT64 H_SET_VEHICLE_LIGHTS                 = 0x34E710FF01247C5AULL;
static constexpr UINT64 H_SET_VEHICLE_FULLBEAM               = 0x8B7FD87F0DDB421EULL;
static constexpr UINT64 H_SET_VEHICLE_MOD_KIT                = 0x1F2AA07F00B3217AULL;
static constexpr UINT64 H_GET_NUM_VEHICLE_MODS               = 0xE38E9162A2500646ULL;
static constexpr UINT64 H_SET_VEHICLE_MOD                    = 0x6AF0636DDEDCB6DDULL;
static constexpr UINT64 H_TOGGLE_VEHICLE_MOD                 = 0x2A1F4F37F95BAD08ULL;
static constexpr UINT64 H_SET_VEHICLE_CUSTOM_PRIMARY_COLOUR  = 0x7141766F91D15BEAULL;
static constexpr UINT64 H_SET_VEHICLE_CUSTOM_SECONDARY_COLOUR= 0x36CED73BFED89754ULL;
static constexpr UINT64 H_SET_VEHICLE_MOD_COLOR_1              = 0x43FEB945EE7F85B8ULL;
static constexpr UINT64 H_SET_VEHICLE_MOD_COLOR_2              = 0x816562BADFDEC83EULL;
static constexpr UINT64 H_SET_VEHICLE_WINDOW_TINT             = 0x57C51E6BAD752696ULL;
static constexpr UINT64 H_SET_VEHICLE_NUMBER_PLATE_TEXT       = 0x95A88F0B409CDA47ULL;
static constexpr UINT64 H_SET_VEHICLE_NEON_LIGHTS_ENABLED     = 0x2AA720E4287BF269ULL;
static constexpr UINT64 H_SET_VEHICLE_NEON_LIGHTS_COLOUR      = 0x8E0A582209A62695ULL;
static constexpr UINT64 H_SET_VEHICLE_WHEEL_TYPE              = 0x487EB21CC7295BA1ULL;
static constexpr UINT64 H_SET_VEHICLE_DIRT_LEVEL               = 0x79D3B596FE44EE8BULL;
static constexpr UINT64 H_DELETE_ENTITY                     = 0xAE3CBE5BF394C9C9ULL;
static constexpr UINT64 H_DELETE_OBJECT                     = 0x539E0AE3E6634B9FULL;
static constexpr UINT64 H_GIVE_WEAPON_TO_PED                = 0xBF0FD6E56C964FCBULL;
static constexpr UINT64 H_SET_PED_ACCURACY                  = 0x7AEFB85C1D49DEB6ULL;
static constexpr UINT64 H_SET_PED_REL_GROUP                 = 0xC80A74AC829DDD92ULL;
static constexpr UINT64 H_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS = 0x9F8AA94D6D97DBF4ULL;
static constexpr UINT64 H_SET_PED_ALERTNESS                  = 0xDBA71115ED9941A6ULL;
static constexpr UINT64 H_DECOR_REGISTER                     = 0x9FD90732F56403CEULL;
static constexpr UINT64 H_DECOR_SET_INT                      = 0x0CE3AA5E1CA19E10ULL;
static constexpr UINT64 H_GET_PED_REL_GROUP                 = 0x7DBDD04862D95F04ULL;
static constexpr UINT64 H_ADD_RELATIONSHIP_GROUP             = 0xF372BC22FCB88606ULL;
static constexpr UINT64 H_SET_RELATIONSHIP_BETWEEN_GROUPS    = 0xBF25EB89375A37ADULL;
static constexpr UINT64 H_SET_PED_SEEING_RANGE              = 0xF29CF591C4BF6CEEULL;
static constexpr UINT64 H_SET_PED_HEARING_RANGE             = 0x33A8F7F7D5F7F33CULL;
static constexpr UINT64 H_SET_PED_VISUAL_FIELD_MIN_ANGLE    = 0x2DB492222FB21E26ULL;
static constexpr UINT64 H_SET_PED_VISUAL_FIELD_MAX_ANGLE    = 0x70793BDCA1E854D4ULL;
static constexpr UINT64 H_SET_PED_VISUAL_FIELD_PERIPHERAL_RANGE        = 0x9C74B0BC831B753AULL;
static constexpr UINT64 H_SET_PED_VISUAL_FIELD_CENTER_ANGLE       = 0x3B6405E8AB34A907ULL;
static constexpr UINT64 H_SET_PED_COMBAT_ABILITY            = 0xC7622C0D36B2FDA8ULL;
static constexpr UINT64 H_SET_PED_COMBAT_RANGE              = 0x3C606747B23E497BULL;
static constexpr UINT64 H_SET_PED_COMBAT_MOVEMENT           = 0x4D9CA1009AFBD057ULL;
static constexpr UINT64 H_SET_PED_KEEP_TASK                 = 0x971D38760FBC02EFULL;
static constexpr UINT64 H_TASK_WANDER_IN_AREA               = 0xE054346CA3A0F315ULL;
static constexpr UINT64 H_TASK_CHAT_TO_PED                   = 0x8C338E0263E4FD19ULL;
static constexpr UINT64 H_TASK_START_SCENARIO               = 0x142A02425FF02BD9ULL;
static constexpr UINT64 H_TASK_COMBAT_PED                   = 0xF166E48407BAC484ULL;
static constexpr UINT64 H_IS_PED_IN_COMBAT                  = 0x4859F1FC66A6278EULL;
static constexpr UINT64 H_TASK_TURN_PED_TO_FACE_ENTITY       = 0x5AD23D40115353ACULL;
static constexpr UINT64 H_TASK_COWER                         = 0x3EB1FE9E8E908E15ULL;

static constexpr UINT64 H_STAT_GET_INT                      = 0x767FBC2AC802EF3DULL;
static constexpr UINT64 H_STAT_SET_INT                      = 0xB3271D7AB655B441ULL;
static constexpr UINT64 H_BEGIN_HELP                         = 0x8509B634FBE7DA11ULL;
static constexpr UINT64 H_BEGIN_TEXT_COMMAND_PRINT             = 0xB87A37EEB7FAA67DULL;
static constexpr UINT64 H_END_TEXT_COMMAND_PRINT               = 0x9D77056A530643F6ULL;
static constexpr UINT64 H_CLEAR_PRINTS                          = 0xCC33FA791322B9D9ULL;
static constexpr UINT64 H_STOP_PED_SPEAKING                    = 0x9D64D7405520E3D3ULL;
static constexpr UINT64 H_GET_PED_LAST_DAMAGE_BONE             = 0xD75960F6BD9EA49CULL;
static constexpr UINT64 H_HAS_BULLET_IMPACTED_IN_AREA          = 0x9870ACFB89A90995ULL;
static constexpr UINT64 H_GET_PED_LAST_WEAPON_IMPACT_COORD      = 0x6C4D0409BA1A2BC2ULL;

static constexpr UINT64 H_END_HELP                           = 0x238FFE5C7B0498A6ULL;

using TScriptWait = void(WINAPI*)(DWORD);
using TScriptRegister = void(WINAPI*)(HMODULE, void(*)());
using TNativeInit = void(WINAPI*)(UINT64);
using TNativePush64 = void(WINAPI*)(UINT64);
using TNativeCall = UINT64*(WINAPI*)();
using TGetGameVersion = INT32(WINAPI*)();

static TScriptWait g_scriptWait = nullptr;
static TScriptRegister g_scriptRegister = nullptr;
static TNativeInit g_nativeInit = nullptr;
static TNativePush64 g_nativePush64 = nullptr;
static TNativeCall g_nativeCall = nullptr;
static TGetGameVersion g_getGameVersion = nullptr;
static HMODULE g_module = nullptr;
static BOOL g_started = FALSE;
static DWORD g_nextLootPromptAt = 0;
static BOOL g_cashAnimReady = FALSE;
static const char* CASH_ANIM_DICT = "anim@heists@ornate_bank@grab_cash";
static constexpr int MAX_GUARDS = 48;
static constexpr int LEGACY_ZONE_COUNT = 7;
static constexpr int ZONE_COUNT = 11;
static constexpr int DOMINATOR_ZONE_INDEX = 9;
static constexpr int FBI_ZONE_INDEX = 10;
static constexpr int CASH_STACKS = 30;             // thirty individually collectible cash bundles per territory
static constexpr int MAX_CASH_PILES_PER_TABLE = 24; // risk-tier capacity: yellow 4-6, orange 8-12, red 16-24
static constexpr int MAX_CASH_TABLES = 5;
static constexpr int MAX_LUXURY_CARS = 5;
static constexpr int MAX_ZONE_SHAPE_PARTS = 2; // render pieces of ONE Zone record; joined rectangles never create a second territory
static constexpr int ZONE_COOLDOWN_GAME_MINUTES = 300; // five in-game hours, per territory
static constexpr float ZONE_EXIT_GRACE_METERS = 55.0f; // exit/cleanup buffer only; does not change map shape or NPC spawn bounds
static constexpr int ZONE_COOLDOWN_AREA_ALPHA = 42; // faint territory footprint while unavailable
static constexpr int ZONE_COOLDOWN_RADAR_ALPHA = 36; // faint minimap footprint while unavailable
static constexpr int MAX_PERSISTENT_PURSUERS = MAX_GUARDS * ZONE_COUNT;
static constexpr float PURSUER_CLEANUP_DISTANCE = 350.0f; // cleanup only when the player is far from pursuers/bodies
static constexpr float GUARD_VISION_ON_FOOT_METERS = 20.5f;
static constexpr float GUARD_VISION_IN_VEHICLE_METERS = 25.0f;
static constexpr float GUARD_VISION_CROUCHED_METERS = 15.0f;
static constexpr float GUARD_GUNSHOT_HEARING_METERS = 58.0f;
static constexpr float GUARD_SUPPRESSED_GUNSHOT_MULTIPLIER = 0.20689656f; // 12m / 58m
static constexpr DWORD GUARD_DETECTION_SCAN_INTERVAL_MS = 120u;
static constexpr DWORD GUARD_PASSIVE_POLICY_INTERVAL_MS = 500u;
static constexpr DWORD GUARD_PREWAR_COMBAT_RESET_COOLDOWN_MS = 3000u;
static constexpr DWORD CASH_GRAB_NO_PROGRESS_TIMEOUT_MS = 7000u;
static constexpr DWORD CASH_GRAB_STAGE_TIMEOUT_MS = 20000u;

// Reusable right-side notification panel: all zones share the same layout,
// easing and fade timing; only the message text changes.
static char g_toastText[224] = {};
static DWORD g_toastStartedAt = 0;
static DWORD g_toastDuration = 0;
static char g_toastQueue[4][224] = {};
static DWORD g_toastQueueDuration[4] = {};
static int g_toastQueueCount = 0;
// Remember the last displayed message for its full lifetime plus a small guard.
// This prevents a repeated gameplay notification from restarting the fade-in
// immediately after the previous copy expires.
static char g_toastLastStartedText[224] = {};
static DWORD g_toastLastStartedAt = 0;
static DWORD g_toastLastDuration = 0;
// HUD rendering is owned by the additional script thread. Keep a per-frame
// guard so a fallback/main-loop draw cannot double-composite the same panel.
static DWORD g_toastLastDrawFrame = 0;
static BOOL g_toastHasDrawnFrame = FALSE;
static int g_heistRankType = -1; // 0 ghost, 1 silent saboteur, 2 gang psychopath, 3 gang hit
static int g_heistRankBonus = 0;
static int g_heistRankPercent = 50;
static DWORD g_heistRankStartedAt = 0;
static DWORD g_heistRankLastDrawFrame = 0;
static BOOL g_heistRankHasDrawnFrame = FALSE;
static int g_heistRankZone = -1;

struct Vec3 { float x, y, z; };
// ScriptHookV's native vector ABI uses three 64-bit slots (0x18 bytes) for
// Vector3 values AND Vector3* output parameters. The native invoker's FixVectors
// step expands/reads components at offsets 0, 8 and 16. Passing a packed 12-byte
// CVector to an output native can overwrite the caller's stack when the native
// writes into those slots. This exact 0x18 layout is retained from v2.8.1.
struct alignas(8) NativeVector3Out
{
    float x; UINT32 padX;
    float y; UINT32 padY;
    float z; UINT32 padZ;
};
static_assert(sizeof(float) == 4 && sizeof(UINT32) == 4, "GTA native Vector3 components must be 32-bit");
static_assert(alignof(NativeVector3Out) == 8, "NativeVector3Out components must be 64-bit-slot aligned");
static_assert(sizeof(NativeVector3Out) == 0x18, "NativeVector3Out must match ScriptHookV's 0x18 ABI");
static_assert(__builtin_offsetof(NativeVector3Out, x) == 0x00, "NativeVector3Out X offset mismatch");
static_assert(__builtin_offsetof(NativeVector3Out, y) == 0x08, "NativeVector3Out Y offset mismatch");
static_assert(__builtin_offsetof(NativeVector3Out, z) == 0x10, "NativeVector3Out Z offset mismatch");
static Vec3 ToVec3(const NativeVector3Out& v) { return Vec3{v.x, v.y, v.z}; }

struct SalePointState
{
    Vec3 point;
    Vec3 mechanicPos;
    float mechanicHeading;
    int blip;
    int mechanicPed;
    int resolvedVehicle;
    DWORD nextMechanicAttemptAt;
    DWORD nextPromptAt;
};
static SalePointState g_sale = {};
static int g_salePendingVehicle = 0;
static int g_salePendingZone = -1;
static int g_salePendingSlot = -1;
static DWORD g_salePendingStartedAt = 0;
static int g_saleSelection = 0; // 0=sell, 1=keep; confirm both with INPUT_CONTEXT (E / Xbox A)
static DWORD g_nextCooldownSampleAt = 0;
static int g_lastCooldownNoticeZone = -1;
static DWORD g_lastCooldownNoticeAt = 0;

static UINT64 Pack(bool v) { return v ? 1ULL : 0ULL; }
static UINT64 Pack(float v) { union { float f; UINT32 u; } x; x.f = v; return (UINT64)x.u; }
static UINT64 Pack(const char* v) { return (UINT64)(UINT_PTR)v; }
static UINT64 Pack(UINT32 v) { return (UINT64)v; }
static UINT64 Pack(INT32 v) { return (UINT64)(INT64)v; }

template <typename T> static UINT64 Pack(T* p) { return (UINT64)(UINT_PTR)p; }

static UINT64* NativeRaw(UINT64 hash, const UINT64* args, int count)
{
    if (!g_nativeInit || !g_nativePush64 || !g_nativeCall) return nullptr;
    g_nativeInit(hash);
    for (int i = 0; i < count; ++i) g_nativePush64(args[i]);
    return g_nativeCall();
}

template <typename... T> static UINT64 Native(UINT64 hash, T... values)
{
    if constexpr (sizeof...(values) == 0)
    {
        UINT64* r = NativeRaw(hash, nullptr, 0);
        return r ? r[0] : 0ULL;
    }
    else
    {
        const UINT64 args[] = { Pack(values)... };
        UINT64* r = NativeRaw(hash, args, (int)(sizeof...(values)));
        return r ? r[0] : 0ULL;
    }
}

static UINT64 Native0(UINT64 hash)
{
    UINT64* r = NativeRaw(hash, nullptr, 0);
    return r ? r[0] : 0ULL;
}

static float NativeFloatResult(UINT64 hash, const UINT64* args, int count)
{
    UINT64* r = NativeRaw(hash, args, count);
    if (!r) return 0.0f;
    union { UINT32 bits; float value; } result{};
    result.bits = (UINT32)r[0];
    return result.value;
}

static BOOL NBool(UINT64 hash, UINT64* args, int count)
{
    UINT64* r = NativeRaw(hash, args, count);
    return r && (r[0] != 0);
}

static Vec3 NativeVec3(UINT64 hash, UINT64* args, int count)
{
    Vec3 out{0.0f, 0.0f, 0.0f};
    UINT64* r = NativeRaw(hash, args, count);
    if (r)
    {
        const float* f = (const float*)r;
        // ScriptHookV native Vector3 results are 0x18 bytes: X at 0x00,
        // Y at 0x08 and Z at 0x10 (one 64-bit return slot per component).
        out.x = f[0]; out.y = f[2]; out.z = f[4];
    }
    return out;
}

static Vec3 EntityCoords(INT32 entity)
{
    UINT64 a[] = { Pack(entity), Pack(true) };
    return NativeVec3(H_GET_ENTITY_COORDS, a, 2);
}

static Vec3 EntityForward(INT32 entity)
{
    UINT64 a[] = { Pack(entity) };
    return NativeVec3(H_GET_ENTITY_FORWARD_VECTOR, a, 1);
}

static float DistSq(Vec3 a, Vec3 b)
{
    const float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

static UINT32 Joaat(const char* text)
{
    UINT32 h = 0;
    if (!text) return 0;
    while (*text)
    {
        UINT8 c = (UINT8)*text++;
        if (c >= 'A' && c <= 'Z') c = (UINT8)(c + 32);
        h += c; h += (h << 10); h ^= (h >> 6);
    }
    h += (h << 3); h ^= (h >> 11); h += (h << 15);
    return h;
}

static UINT32 RandomState = 0x5A17C3D9u;
static UINT32 FastRand()
{
    RandomState ^= RandomState << 13;
    RandomState ^= RandomState >> 17;
    RandomState ^= RandomState << 5;
    return RandomState;
}
static float RandRange(float lo, float hi)
{
    const float v = (float)(FastRand() & 0x00FFFFFFu) / 16777215.0f;
    return lo + (hi - lo) * v;
}

static void LogLine(const char* message);
static void DrawToast();
static void DrawHeistRankBanner();
// Preserve the exact ScriptHookV wait duration and yield count used by gameplay.
// ScriptHookV resumes inside the function that called scriptWait, so redraw the
// frame-scoped notification immediately after each yield instead of registering
// a second script thread (which some ScriptHookV builds reject as an unknown script).
static void WaitMs(DWORD ms)
{
    if (!g_scriptWait) return;
    g_scriptWait(ms);
    DrawToast();
}
static DWORD GameTimer() { return (DWORD)Native0(H_GET_GAME_TIMER); }
static BOOL EntityExists(INT32 h) { return h != 0 && Native(H_DOES_ENTITY_EXIST, h) != 0; }
static BOOL EntityDead(INT32 h) { return !EntityExists(h) || Native(H_IS_ENTITY_DEAD, h, false) != 0; }

static void ShowHelp(const char* message)
{
    Native(H_BEGIN_HELP, "STRING");
    Native(H_ADD_TEXT_COMPONENT_SUBSTRING, message);
    Native(H_END_HELP, 0, FALSE, TRUE, -1);
}

static BOOL SameText(const char* a, const char* b)
{
    if (!a || !b) return FALSE;
    int i = 0;
    while (a[i] && b[i] && a[i] == b[i]) ++i;
    return a[i] == b[i];
}

static void CopyToastText(char* destination, const char* source)
{
    int i = 0;
    while (source && source[i] && i < 223) { destination[i] = source[i]; ++i; }
    destination[i] = 0;
}

static void StartToast(const char* message, DWORD duration, DWORD now)
{
    CopyToastText(g_toastText, message);
    g_toastStartedAt = now;
    g_toastDuration = duration < 900 ? 900 : duration;
    CopyToastText(g_toastLastStartedText, message);
    g_toastLastStartedAt = now;
    g_toastLastDuration = g_toastDuration;
}

static void PopToastQueue(DWORD now)
{
    if (g_toastQueueCount <= 0) return;
    StartToast(g_toastQueue[0], g_toastQueueDuration[0], now);
    for (int i = 1; i < g_toastQueueCount; ++i)
    {
        CopyToastText(g_toastQueue[i - 1], g_toastQueue[i]);
        g_toastQueueDuration[i - 1] = g_toastQueueDuration[i];
    }
    --g_toastQueueCount;
    g_toastQueue[g_toastQueueCount][0] = 0;
    g_toastQueueDuration[g_toastQueueCount] = 0;
}

static void Notify(const char* message, DWORD duration = 4500, BOOL priority = FALSE)
{
    if (!message || !message[0]) return;
    const DWORD now = GameTimer();
    const BOOL currentActive = g_toastText[0] && g_toastDuration &&
        (DWORD)(now - g_toastStartedAt) < g_toastDuration;

    // Several gameplay conditions are polled repeatedly. Keep the same event
    // from restarting its entrance/exit animation while it is still being
    // reported; the 60-second guard is intentionally message-specific.
    if (SameText(g_toastLastStartedText, message) &&
        (DWORD)(now - g_toastLastStartedAt) < 60000u) return;
    if (currentActive && SameText(g_toastText, message)) return;
    for (int q = 0; q < g_toastQueueCount; ++q)
        if (SameText(g_toastQueue[q], message)) return;

    if (!currentActive && g_toastQueueCount == 0)
    {
        StartToast(message, duration, now);
        return;
    }

    // Never replace a panel while it is animating. Even priority messages wait
    // for the current card to finish, then enter first in the bounded queue.
    // This preserves the original artwork/easing while eliminating restarts.
    if (priority)
    {
        int newCount = g_toastQueueCount;
        if (newCount >= 4) newCount = 3; // discard the oldest low-priority tail
        for (int q = newCount; q > 0; --q)
        {
            CopyToastText(g_toastQueue[q], g_toastQueue[q - 1]);
            g_toastQueueDuration[q] = g_toastQueueDuration[q - 1];
        }
        CopyToastText(g_toastQueue[0], message);
        g_toastQueueDuration[0] = duration < 900 ? 900 : duration;
        if (g_toastQueueCount < 4) ++g_toastQueueCount;
        else g_toastQueueCount = 4;
        return;
    }

    // Keep at most one ordinary status card pending. Many are emitted by
    // per-zone polling; stacking all of them made the panel cycle continuously.
    // Important events still use the full bounded priority queue above.
    if (!priority)
    {
        if (g_toastQueueCount == 0)
        {
            CopyToastText(g_toastQueue[0], message);
            g_toastQueueDuration[0] = duration < 900 ? 900 : duration;
            g_toastQueueCount = 1;
        }
        return;
    }

    if (g_toastQueueCount < 4)
    {
        CopyToastText(g_toastQueue[g_toastQueueCount], message);
        g_toastQueueDuration[g_toastQueueCount] = duration < 900 ? 900 : duration;
        ++g_toastQueueCount;
    }
}

static void DrawToast()
{
    DrawHeistRankBanner();
    if (!g_toastText[0] || !g_toastDuration) return;

    const DWORD now = GameTimer();
    const DWORD frame = (DWORD)Native0(H_GET_FRAME_COUNT);
    // Draw natives are frame-scoped. The main loop and a nested WaitMs return
    // can both reach this function during one frame; draw only once to avoid
    // double alpha blending or apparent pulsing.
    if (g_toastHasDrawnFrame && g_toastLastDrawFrame == frame) return;
    g_toastLastDrawFrame = frame;
    g_toastHasDrawnFrame = TRUE;

    const DWORD age = now - g_toastStartedAt;
    if (age >= g_toastDuration)
    {
        g_toastText[0] = 0;
        g_toastDuration = 0;
        PopToastQueue(now);
        return;
    }

    float fadeIn = age < 360 ? (float)age / 360.0f : 1.0f;
    const DWORD fadeOutStart = g_toastDuration > 800 ? g_toastDuration - 800 : 0;
    float fadeOut = age > fadeOutStart ? (float)(g_toastDuration - age) / (float)(g_toastDuration - fadeOutStart) : 1.0f;
    if (fadeIn < 0.0f) fadeIn = 0.0f;
    if (fadeIn > 1.0f) fadeIn = 1.0f;
    if (fadeOut < 0.0f) fadeOut = 0.0f;
    if (fadeOut > 1.0f) fadeOut = 1.0f;
    // Smoothstep easing avoids alpha/position jumps between game frames.
    fadeIn = fadeIn * fadeIn * (3.0f - 2.0f * fadeIn);
    fadeOut = fadeOut * fadeOut * (3.0f - 2.0f * fadeOut);
    float alphaF = fadeIn * fadeOut;
    int alpha = (int)(alphaF * 238.0f);
    if (alpha < 0) alpha = 0;
    if (alpha > 238) alpha = 238;
    const float slide = fadeIn;
    const float panelX = 0.826f + (1.0f - slide) * 0.105f;

    // DRAW_RECT requires its ninth BOOL p8 argument. Passing it explicitly
    // avoids leaving a native parameter unspecified on every rendered frame.
    Native(H_DRAW_RECT, panelX, 0.204f, 0.306f, 0.105f, 8, 13, 20, alpha, false);
    Native(H_DRAW_RECT, panelX, 0.157f, 0.306f, 0.026f, 24, 34, 45, alpha, false);
    Native(H_DRAW_RECT, panelX - 0.149f, 0.204f, 0.008f, 0.105f, 210, 164, 61, alpha, false);

    Native(H_SET_TEXT_FONT, 4);
    Native(H_SET_TEXT_SCALE, 0.0f, 0.255f);
    Native(H_SET_TEXT_COLOUR, 224, 184, 92, alpha);
    Native(H_SET_TEXT_WRAP, panelX - 0.142f, panelX + 0.145f);
    Native(H_SET_TEXT_OUTLINE);
    Native(H_BEGIN_TEXT_COMMAND_DISPLAY_TEXT, "STRING");
    Native(H_ADD_TEXT_COMPONENT_SUBSTRING, "LOS SANTOS  /  GANG OPERATION");
    Native(H_END_TEXT_COMMAND_DISPLAY_TEXT, panelX - 0.139f, 0.146f, 0);

    Native(H_SET_TEXT_FONT, 0);
    Native(H_SET_TEXT_SCALE, 0.0f, 0.285f);
    Native(H_SET_TEXT_COLOUR, 245, 245, 245, alpha);
    Native(H_SET_TEXT_WRAP, panelX - 0.142f, panelX + 0.145f);
    Native(H_SET_TEXT_OUTLINE);
    Native(H_BEGIN_TEXT_COMMAND_DISPLAY_TEXT, "STRING");
    Native(H_ADD_TEXT_COMPONENT_SUBSTRING, g_toastText);
    Native(H_END_TEXT_COMMAND_DISPLAY_TEXT, panelX - 0.139f, 0.174f, 0);
}

static void SetBlipName(INT32 blip, const char* name)
{
    if (!blip) return;
    Native(H_BEGIN_TEXT_COMMAND_SET_BLIP_NAME, "STRING");
    Native(H_ADD_TEXT_COMPONENT_SUBSTRING, name);
    Native(H_END_TEXT_COMMAND_SET_BLIP_NAME, blip);
}

static DWORD GameTimer();
static UINT32 FastRand();
struct Zone;
static void ClearLocalAlert(Zone& z);
static UINT32 GuardWeaponForZone(const Zone& z);
static DWORD g_lastGuardSubtitleAt = 0;
static BOOL g_allowGuardSubtitleOverride = FALSE;

static void ShowGuardSubtitle(const char* text, int durationMs)
{
    if (!text || !text[0]) return;
    const DWORD now = GameTimer();
    if (!g_allowGuardSubtitleOverride && g_lastGuardSubtitleAt &&
        (DWORD)(now - g_lastGuardSubtitleAt) < 3600u)
        return;

    int displayMs = durationMs;
    if (displayMs < 1800) displayMs = 1800;
    if (displayMs > 5000) displayMs = 5000;
    Native(H_CLEAR_PRINTS);
    Native(H_BEGIN_TEXT_COMMAND_PRINT, "STRING");
    Native(H_ADD_TEXT_COMPONENT_SUBSTRING, text);
    Native(H_END_TEXT_COMMAND_PRINT, displayMs, true);
    g_lastGuardSubtitleAt = now ? now : 1u;
}

enum GuardSubtitleKind
{
    SubtitleSuspicion = 0,
    SubtitleWhistle,
    SubtitleWarning,
    SubtitleFinalAim,
    SubtitlePartner,
    SubtitleMissedShot,
    SubtitleWounded,
    SubtitleBodyFound,
    SubtitleSearch,
    SubtitleSurrender,
    SubtitleWar
};

static void ShowRandomGuardSubtitle(GuardSubtitleKind kind)
{
    static int g_lastSubtitleIndex[11] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
    static const char* suspicion[] = {
        "~y~GUARD:~s~ Hey... who the hell is over there?",
        "~y~GUARD:~s~ Hold up. You are not supposed to be in this area.",
        "~y~GUARD:~s~ Check out that guy by the wall.",
        "~y~GUARD:~s~ Something feels off... keep your eyes open.",
        "~y~GUARD:~s~ I swear I have not seen you around here before.",
        "~y~GUARD:~s~ Stay sharp. We have company.",
        "~y~GUARD:~s~ That move looks pretty suspicious to me."
    };
    static const char* whistle[] = {
        "~y~PATROLLER:~s~ Huh? What was that noise?",
        "~y~PATROLLER:~s~ Did somebody just whistle over there?",
        "~y~PATROLLER:~s~ I am going to check that corner.",
        "~y~PATROLLER:~s~ That did not sound right.",
        "~y~PATROLLER:~s~ Stay here. I will take a look.",
        "~y~PATROLLER:~s~ I thought I heard something in the bushes.",
        "~y~PATROLLER:~s~ Did you hear that? I am going to check it out."
    };
    static const char* warning[] = {
        "~o~GUARD:~s~ Back off! This territory belongs to us.",
        "~o~GUARD:~s~ Get out now, before this gets ugly.",
        "~o~GUARD:~s~ Do not come any closer. I warned you.",
        "~o~GUARD:~s~ You have no business being here. Get out.",
        "~o~GUARD:~s~ Last chance. Turn around.",
        "~o~GUARD:~s~ Do not make me repeat myself. Get out of here.",
        "~o~GUARD:~s~ You are too close. Back up."
    };
    static const char* finalAim[] = {
        "~r~GUARD:~s~ Last warning! Put your hands up!",
        "~r~GUARD:~s~ Do not even think about moving!",
        "~r~GUARD:~s~ Drop what you are carrying and do not move!",
        "~r~GUARD:~s~ Keep your hands where I can see them! Now!",
        "~r~GUARD:~s~ Freeze right there! I will not warn you again.",
        "~r~GUARD:~s~ Get down! Do not make a move!",
        "~r~GUARD:~s~ This is over! Put your hands up!"
    };
    static const char* partner[] = {
        "~o~GUARD:~s~ Yo, bro... why did you go quiet?",
        "~o~GUARD:~s~ You good? ...Damn, we have a man down!",
        "~o~GUARD:~s~ Answer me! I do not like this silence.",
        "~o~GUARD:~s~ Where did you go? Answer me already!",
        "~o~GUARD:~s~ Buddy! ...Something is very wrong here.",
        "~o~GUARD:~s~ I cannot hear you over there. I am checking it out.",
        "~o~GUARD:~s~ Hey! I need you to answer me!"
    };
    static const char* missed[] = {
        "~o~GUARD:~s~ What the hell was that? Get down!",
        "~o~GUARD:~s~ Something just hit the wall! Stay sharp!",
        "~o~GUARD:~s~ I heard an impact! Check the surroundings!",
        "~o~GUARD:~s~ Where did that come from? Cover the area!",
        "~o~GUARD:~s~ Watch out! Something just went past us.",
        "~o~GUARD:~s~ Stay alert! Someone may be armed!",
        "~o~GUARD:~s~ Check the corners! That was no accident!"
    };
    static const char* wounded[] = {
        "~r~GUARD:~s~ I am hit! I need help!",
        "~r~GUARD:~s~ I have been hit! Someone is shooting!",
        "~r~GUARD:~s~ Damn, they got me! Cover me!",
        "~r~GUARD:~s~ I am wounded! Get over here!",
        "~r~GUARD:~s~ I have been hit in the arm! I need backup!",
        "~r~GUARD:~s~ Shots fired! I am hit, cover me!",
        "~r~GUARD:~s~ I cannot keep going! I need backup!"
    };
    static const char* body[] = {
        "~r~PATROLLER:~s~ What happened here? Somebody took him out!",
        "~r~PATROLLER:~s~ We have a body! Search the yard!",
        "~r~PATROLLER:~s~ He is dead! Check the bushes and alleys!",
        "~r~PATROLLER:~s~ I found one! I need backup over here!",
        "~r~PATROLLER:~s~ He is not responding! Search the area!",
        "~r~PATROLLER:~s~ One of ours is down! Cover the entrances!",
        "~r~PATROLLER:~s~ Come check this out! Someone is down!"
    };
    static const char* search[] = {
        "~r~GUARD:~s~ Pair up! Cover the stash and every corner!",
        "~r~GUARD:~s~ Whoever did this is still here! Search everything!",
        "~r~GUARD:~s~ Watch the tables! Do not let him get away!",
        "~r~GUARD:~s~ Check the alleys and the bushes!",
        "~r~GUARD:~s~ Team A take the yard! Team B take the perimeter!",
        "~r~GUARD:~s~ Stay together! Search sector by sector!",
        "~r~GUARD:~s~ Hold formation and check every piece of cover!"
    };
    static const char* surrender[] = {
        "~y~GUARD:~s~ Easy! My hands are up!",
        "~y~GUARD:~s~ Okay, okay. I am not going to do anything!",
        "~y~GUARD:~s~ Do not shoot! I am surrendering!",
        "~y~GUARD:~s~ All right! I do not want to fight!",
        "~y~GUARD:~s~ Calm down! I am not looking for trouble!",
        "~y~GUARD:~s~ That is enough! I give up, do not shoot!",
        "~y~GUARD:~s~ Fine! I will do what you say!"
    };
    static const char* war[] = {
        "~r~GANG:~s~ There he is! Do not let him escape!",
        "~r~GANG:~s~ He is right there! Stop him!",
        "~r~GANG:~s~ Everyone alert! We have an intruder!",
        "~r~GANG:~s~ Lock down the exits! Do not lose him!",
        "~r~GANG:~s~ Get after him! Protect the territory!",
        "~r~GANG:~s~ He found us! Fight back!",
        "~r~GANG:~s~ Do not let him near the stash!"
    };

    const char** bank = suspicion;
    int count = 7;
    int bankIndex = (int)kind;
    switch (kind)
    {
    case SubtitleWhistle: bank = whistle; break;
    case SubtitleWarning: bank = warning; break;
    case SubtitleFinalAim: bank = finalAim; break;
    case SubtitlePartner: bank = partner; break;
    case SubtitleMissedShot: bank = missed; break;
    case SubtitleWounded: bank = wounded; break;
    case SubtitleBodyFound: bank = body; break;
    case SubtitleSearch: bank = search; break;
    case SubtitleSurrender: bank = surrender; break;
    case SubtitleWar: bank = war; break;
    default: bankIndex = SubtitleSuspicion; break;
    }
    if (bankIndex < 0 || bankIndex >= 11) bankIndex = SubtitleSuspicion;
    int selected = (int)(FastRand() % (UINT32)count);
    if (count > 1 && selected == g_lastSubtitleIndex[bankIndex])
        selected = (selected + 1 + (int)(FastRand() % (UINT32)(count - 1))) % count;
    g_lastSubtitleIndex[bankIndex] = selected;
    ShowGuardSubtitle(bank[selected], 3200);
}

static BOOL FiniteWorldValue(float v);

static BOOL IsPublicRoadPoint(Vec3 point)
{
    UINT64 args[] = { Pack(point.x), Pack(point.y), Pack(point.z), Pack(0) };
    return NBool(H_IS_POINT_ON_ROAD, args, 4);
}

// A point can be off the road surface while still being so close that a spawned
// ped or vehicle blocks traffic. Probe the surrounding yard margin as well.
static BOOL IsNearPublicRoad(Vec3 point, float clearance)
{
    if (IsPublicRoadPoint(point)) return TRUE;
    if (clearance <= 0.0f) return FALSE;
    static const float probes[8][2] = {
        { 1.0f, 0.0f }, { -1.0f, 0.0f }, { 0.0f, 1.0f }, { 0.0f, -1.0f },
        { 0.70710678f, 0.70710678f }, { -0.70710678f, 0.70710678f },
        { 0.70710678f, -0.70710678f }, { -0.70710678f, -0.70710678f }
    };
    for (int i = 0; i < 8; ++i)
    {
        const Vec3 sample{ point.x + probes[i][0] * clearance,
            point.y + probes[i][1] * clearance, point.z };
        if (IsPublicRoadPoint(sample)) return TRUE;
    }
    return FALSE;
}

static BOOL TryGroundZ(float x, float y, float zHint, float& groundOut)
{
    // Query close to the known property-yard elevation. Large upward probes can
    // hit a low roof or an upper deck and incorrectly classify it as ground.
    Native(H_REQUEST_COLLISION_AT_COORD, x, y, zHint + 3.5f);
    const float probes[4] = { zHint + 2.5f, zHint + 1.65f, zHint + 0.95f, zHint + 0.45f };
    for (int i = 0; i < 4; ++i)
    {
        float ground = zHint;
        UINT64 args[] = { Pack(x), Pack(y), Pack(probes[i]), Pack(&ground), Pack(false), Pack(false) };
        if (!NBool(H_GET_GROUND_Z_FOR_3D_COORD, args, 6)) continue;
        const float delta = ground - zHint;
        // All six anchors are exterior yard/forecourt ground levels. Reject
        // rooftops and raised building decks instead of using them as spawn floors.
        if (ground < -100.0f || ground > 2000.0f || delta < -3.0f || delta > 1.20f) continue;
        groundOut = ground;
        return TRUE;
    }
    return FALSE;
}

static BOOL TryGroundZForAssets(float x, float y, float zHint, float& groundOut)
{
    // Props and cars may be requested while the collision grid is still streaming.
    // Start with the proven close probe, then query from higher points after explicitly
    // requesting collision. Unlike pedestrian placement, asset placement has a safe
    // fallback coordinate and must not silently suppress every prop/car on one miss.
    if (TryGroundZ(x, y, zHint, groundOut)) return TRUE;
    Native(H_REQUEST_COLLISION_AT_COORD, x, y, zHint + 35.0f);
    const float probes[7] = {
        zHint + 35.0f, zHint + 22.0f, zHint + 14.0f, zHint + 8.0f,
        zHint + 4.0f, zHint + 2.0f, zHint + 0.5f
    };
    for (int pass = 0; pass < 2; ++pass)
    {
        if (pass) { WaitMs(0); Native(H_REQUEST_COLLISION_AT_COORD, x, y, zHint + 35.0f); }
        for (int i = 0; i < 7; ++i)
        {
            float ground = zHint;
            UINT64 args[] = { Pack(x), Pack(y), Pack(probes[i]), Pack(&ground), Pack(false), Pack(false) };
            if (!NBool(H_GET_GROUND_Z_FOR_3D_COORD, args, 6)) continue;
            const float delta = ground - zHint;
            if (!FiniteWorldValue(ground) || delta < -18.0f || delta > 2.5f) continue;
            groundOut = ground;
            return TRUE;
        }
    }
    return FALSE;
}

static float GroundZ(float x, float y, float zHint)
{
    float ground = zHint;
    return TryGroundZ(x, y, zHint, ground) ? ground : zHint;
}

static BOOL FiniteWorldValue(float v)
{
    return (v == v) && v > -10000.0f && v < 10000.0f;
}


static BOOL IsValidPedModel(UINT32 model)
{
    return Native(H_IS_MODEL_IN_CDIMAGE, model) != 0 &&
        Native(H_IS_MODEL_VALID, model) != 0 &&
        Native(H_IS_MODEL_A_PED, model) != 0;
}

struct Zone
{
    const char* name;
    const char* colourName;
    const char* vehicleModel;
    const char* vehicleLabel;
    const char* gangName;
    const char* gangModels[3];
    const char* locationDetail;
    Vec3 center;
    Vec3 stashPos;
    Vec3 carPos;
    float stashHeading;
    float areaWidth;
    float areaHeight;
    int areaRotation;
    float patrolRadius;
    int colour;
    int guards;
    int cash;
    int vehicleValue;
    int remaining;
    int cashTaken;
    int cashCollected; // value of physical bundles already picked up, not yet necessarily paid
    int cashPaid;      // value already credited when leaving the territory
    int cashStacksCollected;
    UINT32 cashStackCollectedMask; // v8: each of the 30 physical bills can be collected in any order
    int carTaken;
    int carSold;
    int warStarted;
    int stealthKillsCount;
    int totalKillsCount;
    int everSpottedOrWarned;
    int heistBonusPaid;
    int heistBonusAmount;
    int warningActive;
    int warningGuardPed;
    DWORD warningStartedAt;
    DWORD warningGraceMs;
    float suspicionLevel;
    DWORD suspicionLastUpdatedAt;
    DWORD nextJudgementSpeechAt;
    int suspicionGuardPed;
    int warningAnimationStarted;
    int warningGuardWasBeyondTwoMeters;
    DWORD warningNextMessageAt;
    int warningGuards[3];
    int warningGuardCount;
    DWORD warningGuardNextActionAt[3];
    DWORD warningGuardNextSpeechAt[3];
    int warningGuardAnimPhase[3]; // 0=approach init, 5=approach running, 1=turn, 2=gesture delay, 3=playing, 4=complete
    DWORD warningGuardAnimAt[3];
    int warningGuardGestureIndex[3];
    int warningGestureCursor;
    int warningGestureActiveIndex;
    DWORD warningGestureActiveSince;
    int finalAimActive;
    DWORD finalAimStartedAt;
    DWORD finalAimNextAimAt;
    DWORD finalAimNextSpeechAt;
    int lootWitnessedHold;
    int lootWitnessedPendingWar;
    DWORD lootWitnessedStartedAt;
    Vec3 lootWitnessedTablePosition;
    int guardReturningHome[MAX_GUARDS];
    // Runtime-only corpse inspection/search state; none of these fields are serialized.
    int bodyInspectActive; // 1 while a body is being inspected or searched
    int bodyInspectGuard;
    Vec3 bodyInspectPos;
    DWORD bodyInspectStartedAt;
    int bodyInspectAnimStarted;
    int bodyInspectSearching;
    DWORD bodyInspectSearchUntil;
    int highAlertResidual; // remains active until this robbery session is reset
    int localAlertActive;
    DWORD localAlertStartedAt;
    DWORD localAlertUntil;
    int localAlertGuardCount;
    int localAlertGuards[3];
    int localAlertBodyResponse;
    int localAlertMoveIssued;
    int bodyInspectSearchRole[MAX_GUARDS]; // 1-2=stash flanks, 3-4=pair A, 5-6=pair B
    int bodyInspectSearchRouteIndex[MAX_GUARDS];
    Vec3 bodyInspectSearchTarget[MAX_GUARDS];
    int bodyInspectProcessedBodies[MAX_GUARDS];
    int bodyInspectNervousGuards[MAX_GUARDS];
    int bodyInspectSearchGuards[MAX_GUARDS];
    DWORD bodyInspectSearchMoveAt[MAX_GUARDS];
    DWORD bodyInspectSearchSpeechAt[MAX_GUARDS];
    int areaBlip;
    int areaExtraBlips[MAX_ZONE_SHAPE_PARTS - 1];
    int radarAreaBlip;                 // duplicate area overlay shown only on the minimap
    int radarAreaExtraBlips[MAX_ZONE_SHAPE_PARTS - 1];
    float shapeOffsetX[MAX_ZONE_SHAPE_PARTS];
    float shapeOffsetY[MAX_ZONE_SHAPE_PARTS];
    float shapeWidth[MAX_ZONE_SHAPE_PARTS];
    float shapeHeight[MAX_ZONE_SHAPE_PARTS];
    int infoBlip;
    int lootBlip;
    int carBlip;
    int cashTableObject; // primary table alias, retained for v1.9 compatibility
    int cashTableObjects[MAX_CASH_TABLES];
    Vec3 cashTablePositions[MAX_CASH_TABLES];
    int cashTableCount;
    int cashTablePileCollectedCount[MAX_CASH_TABLES]; // completed physical fajo cycles per trolley
    int cashTableRewardRemaining[MAX_CASH_TABLES];     // -1 = not initialized, otherwise remaining value for this trolley
    Object cashTablePiles[MAX_CASH_TABLES][MAX_CASH_PILES_PER_TABLE]; // independently spawned physical heist cash props on each empty trolley
    int cashStackTableIndex[CASH_STACKS]; // actual table used, with fallback if a particular table cannot spawn
    int lootHandProp;
    int lootBagProp; // persistent back duffel while this robbery has unpaid loot
    Vec3 lootEscapeOrigin; // robbery-zone center; escape payout requires 60m
    int cashEscapePending; // runtime flag reconstructed from cashCollected/cashPaid after load
    int lootSceneBagProp; // temporary hei_p_m_bag_var22_arm_s used by synchronized bank scenes
    int lootGrabScene;
    int cashTrolleyReplacePending[MAX_CASH_TABLES]; // 1 while full/empty replacement model streams
    int cashTrolleyDesiredEmpty[MAX_CASH_TABLES];
    int lootGrabStage; // 0 idle, 1 intro, 2 grab, 3 exit
    int lootGrabTableIndex;
    int lootGrabStackRemoved; // number of completed one-bundle grab cycles
    int lootGrabPileCount;
    int lootGrabCurrentPileDeleted;
    int lootGrabCurrentPileCredited; // prevents duplicate value on RELEASE_CASH_DESTROY
    int lootGrabCashTotal;
    int lootGrabCashEarned;
    float lootGrabRate;
    DWORD lootGrabStageStartedAt;
    UINT32 lootSavedWeapon;
    int lootWeaponStowed;
    int lootGrabPlayerFrozen;
    int lootWearableBagSet;
    int lootBagComponent; // clothing slot used by the model-specific heist duffel; -1 when not equipped
    int lootPrevBagDrawable;
    int lootPrevBagTexture;
    UINT32 lootBagPedModel;
    int lootBagSuppressed;
    int lootGrabCancelRequested;
    int carHandle; // primary luxury car alias
    int extraLuxuryCarHandles[MAX_LUXURY_CARS - 1];
    int extraLuxuryCarBlips[MAX_LUXURY_CARS - 1];
    Vec3 luxuryCarPositions[MAX_LUXURY_CARS];
    const char* luxuryCarModels[MAX_LUXURY_CARS];
    int luxuryCarCount;
    UINT32 luxuryCarTakenMask;
    UINT32 luxuryCarResolvedMask;
    int decorCarHandles[2];
    const char* decorModelNames[2];
    int fbiHelicopterHandle;       // static, non-sale Police Maverick parked in the federal yard
    DWORD nextFbiHelicopterAttemptAt;
    DWORD nextAssetDiagnosticAt;
    UINT32 relationshipGroup;
    int peds[MAX_GUARDS];
    Vec3 guardHome[MAX_GUARDS]; // cached spawn positions for low-cost separation checks
    DWORD nextSpeechAt[MAX_GUARDS];  // ambient gang dialogue cadence; never persists to save
    DWORD guardSightStartedAt[MAX_GUARDS]; // uninterrupted direct sight required before alert
    int spawnedCount;
    int spawnTarget;
    int spawnModelCursor; // rotates across valid gang ped models when one model fails to stream/create
    int spawnFailCount;
    DWORD nextSpawnDiagnosticAt;
    DWORD nextSpawnAt;
    DWORD nextDetectionAt;
    DWORD nextSaveAt;
    DWORD nextAssetAttemptAt;
    DWORD nextVehicleAttemptAt; // lower-frequency retry for validated parking spots
    DWORD nextDecorationAttemptAt; // independent retry for gang-owned vehicles
    DWORD nextPreloadAt;
    DWORD lootGrabFinishAt;
    int lootGrabPending;
    int lootGrabStackIndex; // retained for save/runtime compatibility; table-batch transactions use -1
    int cooldownMinutesRemaining;
    int cooldownLastClockMinute;
    int needsRespawn; // migration/recovery flag; cleared after a fresh cycle is prepared
    UINT32 respawnGeneration;
};

static Zone g_zones[ZONE_COUNT] = {};
// Runtime-only pursuit/corpse handles are deliberately kept outside Zone so
// the existing save-file layout and migration version remain unchanged.
static BOOL g_guardFiredAtPlayer[ZONE_COUNT][MAX_GUARDS] = {};
static DWORD g_nextGuardPolicyEnforceAt[ZONE_COUNT] = {}; // runtime-only; not serialized in v14
static DWORD g_guardPreWarCombatResetAt[ZONE_COUNT][MAX_GUARDS] = {}; // suppress repeated task resets that cause weapon aim flicker
static int g_deadGuardBodies[ZONE_COUNT][MAX_GUARDS] = {};
static int g_guardLastHealth[ZONE_COUNT][MAX_GUARDS] = {};
static DWORD g_guardDamagedAt[ZONE_COUNT][MAX_GUARDS] = {};
static BOOL g_guardDamageWasGunshot[ZONE_COUNT][MAX_GUARDS] = {};
static BOOL g_guardDamageWasSuppressed[ZONE_COUNT][MAX_GUARDS] = {};
static BOOL g_guardDamageWasHeadshot[ZONE_COUNT][MAX_GUARDS] = {};
static BOOL g_guardDamageWasMelee[ZONE_COUNT][MAX_GUARDS] = {};
static BOOL g_guardWoundReacted[ZONE_COUNT][MAX_GUARDS] = {};
static DWORD g_guardNearMissUntil[ZONE_COUNT][MAX_GUARDS] = {};
static DWORD g_guardPartnerNoticeAt[ZONE_COUNT][MAX_GUARDS] = {};
static DWORD g_guardPartnerWindowUntil[ZONE_COUNT][MAX_GUARDS] = {};
static DWORD g_guardPartnerAimAt[ZONE_COUNT][MAX_GUARDS] = {};
static DWORD g_guardPartnerCoverAt[ZONE_COUNT][MAX_GUARDS] = {};
static int g_guardPartnerBody[ZONE_COUNT][MAX_GUARDS] = {};
static BOOL g_guardPartnerNoticed[ZONE_COUNT][MAX_GUARDS] = {};

static DWORD g_guardDistractionUntil[ZONE_COUNT][MAX_GUARDS] = {};
static BOOL g_guardDistractionActive[ZONE_COUNT][MAX_GUARDS] = {};
static DWORD g_guardSurrenderStartedAt[ZONE_COUNT][MAX_GUARDS] = {};
static BOOL g_guardSurrenderActive[ZONE_COUNT][MAX_GUARDS] = {};
static BOOL g_guardSurrenderAnimStarted[ZONE_COUNT][MAX_GUARDS] = {};
static DWORD g_guardBribeTraitorUntil[ZONE_COUNT][MAX_GUARDS] = {};
static int g_bandHeat[ZONE_COUNT] = {};
static Vec3 g_bloodTrailPos[ZONE_COUNT] = {};
static DWORD g_bloodTrailExpiresAt[ZONE_COUNT] = {};
static int g_bloodTrailBody[ZONE_COUNT] = {};
static DWORD g_nextWhistleDistractionAt = 0;
// Cached foliage detection keeps guard-vision checks cheap (all guard scans share one sample).
static DWORD g_nextPlayerFoliageSampleAt = 0;
static BOOL g_cachedPlayerFoliageStealth = FALSE;
static Vec3 g_cachedPlayerFoliagePosition = { 0.0f, 0.0f, 0.0f };
static int EffectiveGuardCount(const Zone& z)
{
    int count = z.guards + (g_bandHeat[(int)(&z - g_zones)] * 2);
    if (count < 0) count = 0;
    if (count > MAX_GUARDS) count = MAX_GUARDS;
    return count;
}
static BOOL IsFirearmWeaponHash(UINT32 weapon)
{
    const UINT32 group = (UINT32)Native(H_GET_WEAPONTYPE_GROUP, weapon);
    return group == 0x18D5FA97u || group == 0xC6E9A5C5u || group == 0x39D5C192u ||
        group == 0x451B04BCu || group == 0x33431399u || group == 0xB7BBD827u;
}
static void IncreaseBandHeat(Zone& z)
{
    const int zoneIndex = (int)(&z - g_zones);
    if (zoneIndex < 0 || zoneIndex >= ZONE_COUNT || g_bandHeat[zoneIndex] >= 3) return;
    ++g_bandHeat[zoneIndex];
}
static BOOL IsAttachedCorpse(int body)
{
    if (!EntityExists(body)) return FALSE;
    if (Native(H_IS_ENTITY_ATTACHED, body) != 0) return TRUE;
    return Native(H_IS_ENTITY_ATTACHED_TO_ANY_PED, body) != 0;
}
static BOOL IsFirearmDeath(int ped)
{
    if (!EntityExists(ped)) return FALSE;
    const UINT32 weapon = (UINT32)Native(H_GET_PED_CAUSE_OF_DEATH, ped);
    if (!weapon || weapon == Joaat("WEAPON_UNARMED")) return FALSE;
    return IsFirearmWeaponHash(weapon);
}
static int g_cashGrabWatchdogZone = -1;
static int g_cashGrabWatchdogStage = -1;
static DWORD g_cashGrabWatchdogLastProgressAt = 0;
static float g_cashGrabWatchdogLastPhase = -1.0f;
static int g_persistentPursuerHandles[MAX_PERSISTENT_PURSUERS] = {};
static float AbsFloat(float value);
static UINT32 GuardWeaponForZone(const Zone& z);
static int EffectiveGuardCount(const Zone& z);
static void WorldToZoneLocal(const Zone& z, Vec3 world, float& localX, float& localY);
static BOOL IsFBIHeistZone(const Zone& z) { return (&z - g_zones) == FBI_ZONE_INDEX; }
static BOOL IsPrivateYardSpawnZone(const Zone& z)
{
    const int zoneIndex = (int)(&z - g_zones);
    // The motel and every added property compound share the private-yard rules.
    return zoneIndex >= 6 && zoneIndex < ZONE_COUNT;
}

static BOOL IsNewCompoundZone(const Zone& z)
{
    const int zoneIndex = (int)(&z - g_zones);
    return zoneIndex >= 7 && zoneIndex < ZONE_COUNT;
}

static float EffectivePatrolRadius(const Zone& z)
{
    const int zoneIndex = (int)(&z - g_zones);
    // Bound patrol selection to each actual property instead of the oversized
    // legacy search radius that could pull guards toward nearby public roads.
    if (zoneIndex == 7) return 34.0f;  // Paleto lumber yard
    if (zoneIndex == 8) return 44.0f;  // Elysian loading compound
    if (zoneIndex == 9) return 54.0f;  // central fenced Thomson yard only; keep patrol away from perimeter roads
    if (zoneIndex == 10) return 48.0f; // compact Foreclosed Farm / FIB yard
    return z.patrolRadius;
}

static float PrivateYardRoadClearance(const Zone& z)
{
    const int zoneIndex = (int)(&z - g_zones);
    // Property-specific margins: the scrapyard contains internal service lanes,
    // while the farm and depot have wider setbacks from public traffic.
    if (zoneIndex == 7) return 2.25f; // Paleto lumber yard
    if (zoneIndex == 8) return 2.75f; // Elysian loading compound
    if (zoneIndex == 9) return 0.0f; // Thomson: reject road surface only; fixed spawn pads stay inside the fenced central yard
    if (zoneIndex == 10) return 2.25f; // Foreclosed Farm / FIB
    return 3.0f;
}

static float PrivateYardGroundTolerance(const Zone& z)
{
    const int zoneIndex = (int)(&z - g_zones);
    if (zoneIndex == 9) return 8.0f;  // uneven scrap yard pads and ramps
    if (zoneIndex == 10) return 5.0f; // farm apron
    if (zoneIndex == 8) return 6.0f;  // dock loading apron
    return 4.5f;
}

// Thomson's original yard anchor is on a known outdoor lot, but GTA Legacy can
// stream the collision tile with a slightly different elevation than the authored
// anchor. This resolver performs a wider, bounded set of ground probes only for
// that salvage yard. It never accepts rooftops or large height jumps.
static BOOL TryGroundZForYardAsset(const Zone& z, float x, float y, float zHint, float& groundOut)
{
    const int zoneIndex = (int)(&z - g_zones);
    if (zoneIndex != DOMINATOR_ZONE_INDEX)
        return TryGroundZForAssets(x, y, zHint, groundOut);

    if (TryGroundZForAssets(x, y, zHint, groundOut) &&
        (groundOut - zHint) <= 2.5f && (groundOut - zHint) >= -8.0f)
        return TRUE;

    Native(H_REQUEST_COLLISION_AT_COORD, x, y, zHint + 35.0f);
    static const float probes[9] = {
        35.0f, 24.0f, 16.0f, 10.0f, 6.0f, 3.5f, 2.0f, 0.75f, -1.0f
    };
    for (int i = 0; i < 9; ++i)
    {
        float ground = zHint;
        UINT64 args[] = { Pack(x), Pack(y), Pack(zHint + probes[i]), Pack(&ground), Pack(false), Pack(false) };
        if (!NBool(H_GET_GROUND_Z_FOR_3D_COORD, args, 6)) continue;
        if (!FiniteWorldValue(ground)) continue;
        const float delta = ground - zHint;
        if (delta < -8.0f || delta > 3.5f) continue;
        groundOut = ground;
        return TRUE;
    }
    return FALSE;
}

// Keep every Thomson placement in the inner fenced apron, not at the outer
// boundary where the scrapyard meets its access track.
static BOOL ThomsonInnerYardPoint(const Zone& z, Vec3 point)
{
    if ((int)(&z - g_zones) != DOMINATOR_ZONE_INDEX) return TRUE;
    float lx = 0.0f, ly = 0.0f;
    WorldToZoneLocal(z, point, lx, ly);
    return AbsFloat(lx) <= 55.0f && AbsFloat(ly) <= 36.0f;
}

// The two tuner-owned Dominators are parked just outside the central salvage
// apron, on the private entrance shoulder. The pad remains inside the territory
// border and rejects both public-road surfaces and the immediate road verge.
static BOOL ThomsonNpcVehiclePadPoint(const Zone& z, Vec3 point)
{
    if ((int)(&z - g_zones) != DOMINATOR_ZONE_INDEX) return FALSE;
    float lx = 0.0f, ly = 0.0f;
    WorldToZoneLocal(z, point, lx, ly);
    const BOOL leftPad = lx >= -49.0f && lx <= -25.0f;
    const BOOL rightPad = lx >= 25.0f && lx <= 49.0f;
    return (leftPad || rightPad) && ly >= 37.0f && ly <= 42.5f &&
        !IsPublicRoadPoint(point) && !IsNearPublicRoad(point, 1.5f);
}

static BOOL IsRoadUnsafeYardPoint(const Zone& z, Vec3 point, float /*clearance*/)
{
    if (!IsNewCompoundZone(z)) return FALSE;
    if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX)
        return IsPublicRoadPoint(point); // internal scrap-yard apron is close to perimeter/access tracks
    return IsNearPublicRoad(point, PrivateYardRoadClearance(z));
}

static BOOL IsGuardSpawnRoadBlocked(const Zone& z, Vec3 point)
{
    const int zoneIndex = (int)(&z - g_zones);
    if (zoneIndex == 6) return IsPublicRoadPoint(point); // preserve old motel behaviour
    return IsRoadUnsafeYardPoint(z, point, PrivateYardRoadClearance(z));
}
static const char* LootPileModelName(const Zone& z)
{
    return IsFBIHeistZone(z) ? "hei_prop_heist_gold_bar" : "hei_prop_heist_cash_pile";
}
static void AbortCashGrabScene(Zone& z, int playerPed, BOOL notifyPlayer);
static void CancelGuardWarning(Zone& z);
static BOOL HasCarriedLootBag(const Zone& z);
static void RestoreLootBagWearable(Zone& z, int playerPed);
static void EnsureLootBag(Zone& z, int playerPed);
static void ClearCashGrabWatchdog();
static void ResetCashGrabWatchdog(Zone& z, int stage, float phase, DWORD now);
static BOOL CashGrabWatchdogExpired(Zone& z, int stage, float phase, DWORD now);


static UINT32 CashStackMaskLimit()
{
    return (1u << (UINT32)CASH_STACKS) - 1u;
}

static UINT32 CashStackMaskFromCount(int count)
{
    if (count <= 0) return 0u;
    if (count >= CASH_STACKS) return CashStackMaskLimit();
    return (1u << (UINT32)count) - 1u;
}

static int CashStackMaskCount(UINT32 mask)
{
    mask &= CashStackMaskLimit();
    int count = 0;
    while (mask) { count += (int)(mask & 1u); mask >>= 1; }
    return count;
}

static BOOL CashStackCollected(const Zone& z, int stack)
{
    return stack < 0 || stack >= CASH_STACKS || (z.cashStackCollectedMask & (1u << (UINT32)stack)) != 0;
}

static void SetZoneDefinition(int index, const char* name, const char* colourName,
    const char* vehicleModel, const char* vehicleLabel, const char* gangName,
    const char* gangA, const char* gangB, const char* gangC, const char* locationDetail,
    Vec3 center, Vec3 stashPos, Vec3 carPos, float heading,
    float areaWidth, float areaHeight, int rotation, float patrolRadius,
    int colour, int guards, int cash, int vehicleValue)
{
    Zone& z = g_zones[index];
    z.name = name; z.colourName = colourName; z.vehicleModel = vehicleModel;
    z.vehicleLabel = vehicleLabel; z.gangName = gangName;
    z.gangModels[0] = gangA; z.gangModels[1] = gangB; z.gangModels[2] = gangC;
    z.locationDetail = locationDetail;
    z.center = center; z.stashPos = stashPos; z.carPos = carPos; z.stashHeading = heading;
    // Larger territory footprints; centers and real-world anchor coordinates stay unchanged.
    z.areaWidth = areaWidth; z.areaHeight = areaHeight; z.areaRotation = rotation;
    z.patrolRadius = patrolRadius; z.colour = colour; z.guards = guards;
    z.cash = cash; z.vehicleValue = vehicleValue; z.remaining = guards;
    z.cashTaken = 0; z.cashCollected = 0; z.cashPaid = 0; z.cashStacksCollected = 0; z.cashStackCollectedMask = 0u;
    z.carTaken = 0; z.carSold = 0; z.warStarted = 0;
    z.stealthKillsCount = 0; z.totalKillsCount = 0; z.everSpottedOrWarned = 0;
    z.heistBonusPaid = 0; z.heistBonusAmount = 0;
    z.warningActive = 0; z.warningGuardPed = 0; z.warningStartedAt = 0;
    z.warningGraceMs = 5000u; z.suspicionLevel = 0.0f;
    z.suspicionLastUpdatedAt = 0; z.nextJudgementSpeechAt = 0;
    z.suspicionGuardPed = 0; z.warningAnimationStarted = 0;
    z.warningGuardWasBeyondTwoMeters = 0; z.warningNextMessageAt = 0;
    z.warningGuardCount = 0;
    for (int w = 0; w < 3; ++w)
    {
        z.warningGuards[w] = 0;
        z.warningGuardNextActionAt[w] = 0;
        z.warningGuardNextSpeechAt[w] = 0;
    }
    z.finalAimActive = 0; z.finalAimStartedAt = 0;
    z.finalAimNextAimAt = 0; z.finalAimNextSpeechAt = 0;
    z.lootWitnessedHold = 0; z.lootWitnessedPendingWar = 0;
    z.lootWitnessedStartedAt = 0;
    z.lootWitnessedTablePosition = z.stashPos;
    z.areaBlip = 0; z.radarAreaBlip = 0;
    for (int i = 0; i < MAX_ZONE_SHAPE_PARTS - 1; ++i)
    { z.areaExtraBlips[i] = 0; z.radarAreaExtraBlips[i] = 0; }
    z.shapeOffsetX[0] = 0.0f; z.shapeOffsetY[0] = 0.0f;
    z.shapeWidth[0] = z.areaWidth; z.shapeHeight[0] = z.areaHeight;
    for (int part = 1; part < MAX_ZONE_SHAPE_PARTS; ++part)
    {
        z.shapeOffsetX[part] = 0.0f; z.shapeOffsetY[part] = 0.0f;
        z.shapeWidth[part] = 0.0f; z.shapeHeight[part] = 0.0f;
    }
    z.infoBlip = 0; z.lootBlip = 0; z.carBlip = 0;
    z.cashTableObject = 0; z.lootHandProp = 0; z.lootBagProp = 0; z.lootSceneBagProp = 0;
    z.lootEscapeOrigin = center; z.cashEscapePending = 0;
    z.lootGrabScene = 0;
    z.lootGrabStage = 0; z.lootGrabTableIndex = -1; z.lootGrabStackRemoved = 0;
    z.lootGrabPileCount = 0; z.lootGrabCurrentPileDeleted = 0; z.lootGrabCurrentPileCredited = 0;
    z.lootGrabCashTotal = 0; z.lootGrabCashEarned = 0; z.lootGrabRate = 2.75f;
    z.lootGrabStageStartedAt = 0; z.lootSavedWeapon = 0; z.lootWeaponStowed = 0;
    z.lootGrabPlayerFrozen = 0; z.lootWearableBagSet = 0; z.lootBagComponent = -1; z.lootPrevBagDrawable = 0; z.lootPrevBagTexture = 0; z.carHandle = 0;
    z.cashTableCount = (index == 6 ? 4 : (colour == 5 ? 1 : (colour == 17 ? 3 : 5)));
    for (int t = 0; t < MAX_CASH_TABLES; ++t)
    {
        z.cashTableObjects[t] = 0;
        z.cashTablePositions[t] = Vec3{0.0f,0.0f,0.0f};
        z.cashTrolleyReplacePending[t] = 0;
        z.cashTrolleyDesiredEmpty[t] = 0;
        z.cashTablePileCollectedCount[t] = 0;
        z.cashTableRewardRemaining[t] = -1;
    }
    z.luxuryCarCount = z.cashTableCount; z.luxuryCarTakenMask = 0; z.luxuryCarResolvedMask = 0;
    for (int c = 0; c < MAX_LUXURY_CARS; ++c)
    { z.luxuryCarPositions[c] = Vec3{0.0f,0.0f,0.0f}; z.luxuryCarModels[c] = nullptr; if (c > 0) { z.extraLuxuryCarHandles[c-1] = 0; z.extraLuxuryCarBlips[c-1] = 0; } }
    z.decorCarHandles[0] = 0; z.decorCarHandles[1] = 0;
    z.decorModelNames[0] = nullptr; z.decorModelNames[1] = nullptr;
    z.fbiHelicopterHandle = 0; z.nextFbiHelicopterAttemptAt = 0; z.nextAssetDiagnosticAt = 0;
    z.relationshipGroup = 0;
    z.spawnedCount = 0; z.spawnTarget = guards; z.spawnModelCursor = 0; z.spawnFailCount = 0; z.nextSpawnDiagnosticAt = 0;
    z.nextSpawnAt = 0; z.nextDetectionAt = 0; z.nextSaveAt = 0; z.nextAssetAttemptAt = 0; z.nextVehicleAttemptAt = 0; z.nextDecorationAttemptAt = 0; z.nextPreloadAt = 0;
    z.lootGrabFinishAt = 0; z.lootGrabPending = 0; z.lootGrabStackIndex = -1;
    z.lootSceneBagProp = 0; z.lootGrabScene = 0;
    z.lootGrabStage = 0; z.lootGrabTableIndex = -1;
    z.lootGrabStackRemoved = 0; z.lootGrabPileCount = 0; z.lootGrabCurrentPileDeleted = 0; z.lootGrabCurrentPileCredited = 0;
    z.lootGrabCashTotal = 0; z.lootGrabCashEarned = 0; z.lootGrabRate = 2.75f;
    z.lootGrabStageStartedAt = 0;
    z.lootSavedWeapon = 0; z.lootWeaponStowed = 0;
    z.lootWearableBagSet = 0; z.lootBagComponent = -1; z.lootPrevBagDrawable = 0; z.lootPrevBagTexture = 0;
    z.lootBagPedModel = 0; z.lootBagSuppressed = 0; z.lootGrabCancelRequested = 0;
    z.cooldownMinutesRemaining = 0; z.cooldownLastClockMinute = 0;
    z.needsRespawn = 0; z.respawnGeneration = 0;
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        z.peds[i] = 0;
        z.guardHome[i] = Vec3{ 0.0f, 0.0f, 0.0f };
        z.nextSpeechAt[i] = 0;
        z.guardSightStartedAt[i] = 0;
        z.guardReturningHome[i] = 0;
    }
    for (int i = 0; i < CASH_STACKS; ++i) z.cashStackTableIndex[i] = -1;
    for (int t = 0; t < MAX_CASH_TABLES; ++t)
        for (int pile = 0; pile < MAX_CASH_PILES_PER_TABLE; ++pile) z.cashTablePiles[t][pile] = 0;
}

static void SetZoneShapePart(int zoneIndex, int part, float offsetX, float offsetY, float width, float height)
{
    if (zoneIndex < 0 || zoneIndex >= ZONE_COUNT || part < 1 || part >= MAX_ZONE_SHAPE_PARTS) return;
    Zone& z = g_zones[zoneIndex];
    z.shapeOffsetX[part] = offsetX;
    z.shapeOffsetY[part] = offsetY;
    z.shapeWidth[part] = width;
    z.shapeHeight[part] = height;
}

static void SetZoneCoreShape(int zoneIndex, float width, float height)
{
    if (zoneIndex < 0 || zoneIndex >= ZONE_COUNT) return;
    Zone& z = g_zones[zoneIndex];
    z.shapeOffsetX[0] = 0.0f;
    z.shapeOffsetY[0] = 0.0f;
    z.shapeWidth[0] = width;
    z.shapeHeight[0] = height;
    z.areaWidth = width;
    z.areaHeight = height;
}

// Build an L-shaped territory from the proportions of the supplied reference:
// the full-width base is 27 units long and 9 high; the side arm is 15 wide
// and 12 high. A small 2.5m overlap joins the render pieces into ONE connected
// compound territory; both pieces share one Zone index, gang, loot and save record.
// armOnRight / armOnTop let each L follow the orientation of its real property.
static void SetZoneLShape(int zoneIndex, float totalWidth, float totalHeight,
    BOOL armOnRight, BOOL armOnTop)
{
    if (zoneIndex < 0 || zoneIndex >= ZONE_COUNT || totalWidth < 20.0f || totalHeight < 20.0f) return;
    const float baseHeight = totalHeight * (9.0f / 21.0f);
    const float armWidth = totalWidth * (15.0f / 27.0f);
    const float armHeight = totalHeight * (12.0f / 21.0f);
    const float armOffsetX = (armOnRight ? 1.0f : -1.0f) * ((totalWidth - armWidth) * 0.5f);
    const float armOffsetY = (armOnTop ? 1.0f : -1.0f) *
        (baseHeight * 0.5f + armHeight * 0.5f - 2.5f);

    SetZoneCoreShape(zoneIndex, totalWidth, baseHeight);
    SetZoneShapePart(zoneIndex, 1, armOffsetX, armOffsetY, armWidth, armHeight);
}

static void InitializeZoneDefinitions()
{
    // Coordinates are anchored to existing residential yards, motel courtyards
    // and shop/building forecourts rather than broad road/highway patrol regions.
    SetZoneDefinition(0, "Chamberlain Hills", "YELLOW", "infernus", "INFERNUS", "LOS FAMILIES",
        "g_m_y_famdnf_01", "g_m_y_famca_01", "g_m_y_famfor_01", "BJ Smith Recreation Center - outdoor courtyard",
        {-250.6f,-1527.6f,30.6f}, {-247.8f,-1525.3f,30.6f}, {-241.5f,-1525.3f,30.6f}, 90.0f,
        84.0f,66.0f,0,36.0f,5,20,550000,200000);
    SetZoneDefinition(1, "Grove Street", "YELLOW", "vacca", "PEGASSI VACCA", "FAMILIES",
        "g_m_y_famdnf_01", "g_m_y_famca_01", "g_m_y_famfor_01", "Grove Street - cul-de-sac residential courtyard",
        {104.0f,-1937.0f,21.0f}, {111.0f,-1934.0f,21.0f}, {117.5f,-1934.5f,21.0f}, 0.0f,
        76.0f,70.0f,0,34.0f,5,22,650000,250000);
    SetZoneDefinition(2, "Rancho", "ORANGE", "infernus", "INFERNUS", "VAGOS",
        "g_m_y_mexgoon_01", "g_m_y_mexgoon_02", "g_m_y_mexgoon_03", "Billingsgate Motel - side courtyard",
        {550.9f,-1774.5f,28.3f}, {553.5f,-1771.6f,28.3f}, {560.0f,-1772.0f,28.3f}, 90.0f,
        90.0f,68.0f,90,38.0f,17,28,850000,350000);
    SetZoneDefinition(3, "La Mesa", "ORANGE", "vacca", "PEGASSI VACCA", "THE LOST",
        "g_m_y_lost_01", "g_m_y_lost_02", "g_m_y_lost_03", "Ammu-Nation Supply Street - rear yard",
        {830.3f,-1052.8f,27.7f}, {833.2f,-1050.3f,27.7f}, {839.7f,-1051.0f,27.7f}, 0.0f,
        94.0f,66.0f,0,39.0f,17,32,1100000,500000);
    SetZoneDefinition(4, "Cypress Flats", "RED", "infernus", "INFERNUS", "BALLAS",
        "g_m_y_ballaeast_01", "g_m_y_ballaorig_01", "g_m_y_ballasout_01", "Vitreous - outdoor yard",
        {979.5f,-1982.9f,31.1f}, {982.4f,-1980.0f,31.1f}, {989.0f,-1980.5f,31.1f}, 90.0f,
        96.0f,76.0f,90,40.0f,1,36,1550000,750000);
    SetZoneDefinition(5, "Murrieta Heights", "RED", "vacca", "PEGASSI VACCA", "CARTEL",
        "g_m_y_mexgoon_01", "g_m_y_mexgoon_02", "g_m_y_mexgoon_03", "Mom's Famous Tacos - outdoor courtyard",
        {1125.3f,-1010.2f,45.2f}, {1128.0f,-1007.0f,45.2f}, {1134.5f,-1007.0f,45.2f}, 90.0f,
        86.0f,72.0f,90,37.0f,1,40,2000000,1000000);
    // Sandy Shores / Derelict Motel. The large rectangular footprint intentionally
    // covers the motel grounds and surrounding private lots; spawn helpers below
    // reject public roads, building interiors, rooftops, slopes and blocked positions.
    SetZoneDefinition(6, "Sandy Shores - Abandoned Motel", "RED", "infernus", "PEGASSI INFERNUS", "THE LOST / MOTEL CREW",
        "g_m_y_lost_01", "g_m_y_lost_02", "g_m_y_lost_03", "Derelict Motel - Sandy Shores, outdoor courtyard and parking lot",
        {1562.8f,3574.5f,35.6f}, {1562.8f,3574.5f,35.6f}, {1562.8f,3574.5f,35.6f}, 0.0f,
        260.0f,220.0f,0,108.0f,1,40,5500000,1800000);

    // Four additional territories. Their anchors use separate outdoor facilities
    // not occupied by the seven original mod robbery blocks; existing territory
    // coordinates and footprints are intentionally untouched.
    SetZoneDefinition(7, "Paleto Forest - Lumber Yard", "YELLOW", "infernus", "INFERNUS", "PALETO LUMBER CREW",
        "g_m_y_hillbilly_01", "g_m_y_hillbilly_02", "g_m_y_salvagoon_01", "Paleto Forest Lumber Yard - outdoor yard and log area",
        {-849.99f,5410.88f,34.5f}, {-840.58f,5402.81f,33.62f}, {-860.26f,5415.54f,34.07f}, 0.0f,
        112.0f,92.0f,0,48.0f,5,22,700000,250000);
    SetZoneDefinition(8, "Elysian Island - Post OP Depot", "ORANGE", "vacca", "PEGASSI VACCA", "DOCKSIDE CREW",
        "g_m_y_korean_01", "g_m_y_korean_02", "g_m_y_korlieut_01", "Post OP Depot - Plaice Place loading yard",
        {-485.15f,-2831.42f,5.1f}, {-478.48f,-2820.92f,6.48f}, {-514.10f,-2856.78f,6.48f}, 0.0f,
        174.0f,132.0f,0,70.0f,17,32,1450000,500000);
    SetZoneDefinition(9, "Thomson Scrapyard", "RED", "dominator", "VAPID DOMINATOR", "THOMSON TUNERS",
        "g_m_y_lost_01", "g_m_y_mexgoon_01", "g_m_y_mexgoon_02", "Thomson Scrapyard - fenced central yard and inner salvage parking area",
        {2340.4f,3054.2f,47.9f}, {2346.0f,3062.0f,47.9f}, {2360.0f,3044.0f,47.9f}, 0.0f,
        178.0f,142.0f,0,82.0f,1,42,3200000,850000);
    SetZoneDefinition(10, "Great Chaparral - Abandoned FIB Farm", "RED", "stockade", "BRUTE STOCKADE", "FBI / FEDERAL UNIT",
        "s_m_m_armoured_01", "s_m_m_armoured_02", "s_m_y_swat_01", "Foreclosed Farm - fenced outdoor yard beside the farmhouse and sheds; no interiors used",
        {839.1f,2202.2f,50.5f}, {839.1f,2202.2f,50.5f}, {839.1f,2240.2f,50.5f}, 0.0f,
        200.0f,180.0f,0,125.0f,1,48,10000000,5000000);

    // Varied territory silhouettes follow the physical layout around each anchor.
    // Compact residential patios use squares; streets and loading aprons use long
    // rectangles; yards with a side lane or attached annex use a two-part L.
    // The L proportions follow the supplied 27 x 21 reference figure. One Zone owns the union.

    // Chamberlain Hills / BJ Smith patio: compact square.
    SetZoneCoreShape(0, 88.0f, 88.0f);

    // Grove Street cul-de-sac: long street-facing rectangle.
    SetZoneCoreShape(1, 116.0f, 60.0f);

    // Rancho / Billingsgate motel: L extending toward the side service lane.
    SetZoneLShape(2, 94.0f, 60.0f, TRUE, TRUE);

    // La Mesa commercial rear yard: narrow, elongated industrial rectangle.
    SetZoneCoreShape(3, 122.0f, 58.0f);

    // Cypress Flats / Vitreous warehouse: wider front apron with a short left-side annex.
    // The deeper base keeps all five original prize-car parking offsets inside the footprint.
    SetZoneCoreShape(4, 100.0f, 40.0f);
    SetZoneShapePart(4, 1, -22.0f, 32.5f, 56.0f, 28.0f);

    // Murrieta Heights / restaurant apron: compact square.
    SetZoneCoreShape(5, 88.0f, 88.0f);

    // Derelict Motel: broad L around the motel court and attached parking/side lot.
    SetZoneLShape(6, 240.0f, 140.0f, TRUE, FALSE);

    // Paleto Forest lumber yard: long rectangle following the timber-loading yard.
    SetZoneCoreShape(7, 104.0f, 64.0f);

    // Elysian Island depot: L around the loading apron and the attached side lane.
    SetZoneLShape(8, 132.0f, 90.0f, FALSE, FALSE);

    // Thomson Scrapyard: elongated single rectangle follows the enclosed salvage yard.
    // One Zone owns the full property; parking, cash and patrol anchors stay inside.
    SetZoneCoreShape(9, 128.0f, 88.0f);

    // Federal reserve at Foreclosed Farm: ONE compact rectangular territory
    // covering the usable outdoor farm yard. Both Stockades, patrol cars and
    // gold trolleys remain inside; the farm is not split into separate zones.
    SetZoneCoreShape(10, 112.0f, 72.0f);

}

// Convert world coordinates to the rectangle's local axes. Only right-angle
// rotations are used so the area geometry, AI patrol bounds and activation
// boundary stay deterministic without depending on CRT trigonometry.
static void WorldToZoneLocal(const Zone& z, Vec3 world, float& localX, float& localY)
{
    const float dx = world.x - z.center.x;
    const float dy = world.y - z.center.y;
    switch (z.areaRotation)
    {
    case 90:  localX = dy;  localY = -dx; break;
    case 180: localX = -dx; localY = -dy; break;
    case 270: localX = -dy; localY = dx; break;
    default:  localX = dx;  localY = dy; break;
    }
}

static Vec3 ZoneLocalToWorld(const Zone& z, float localX, float localY)
{
    Vec3 p = z.center;
    switch (z.areaRotation)
    {
    case 90:  p.x -= localY; p.y += localX; break;
    case 180: p.x -= localX; p.y -= localY; break;
    case 270: p.x += localY; p.y -= localX; break;
    default:  p.x += localX; p.y += localY; break;
    }
    return p;
}

static int ClockMinuteOfDay()
{
    int h = (int)Native0(H_GET_CLOCK_HOURS);
    int m = (int)Native0(H_GET_CLOCK_MINUTES);
    if (h < 0) h = 0; if (h > 23) h = 23;
    if (m < 0) m = 0; if (m > 59) m = 59;
    return h * 60 + m;
}

static int CashTablesForZone(const Zone& z)
{
    // The Sandy Shores stronghold keeps four trolleys; all other territories
    // use the original risk-tier counts (yellow 1, orange 3, red 5).
    if ((int)(&z - g_zones) == 6) return 4;
    return z.colour == 5 ? 1 : (z.colour == 17 ? 3 : 5);
}

static int CashPilesForTable(const Zone& z, int /*tableIndex*/)
{
    // Physical loot amount is fixed by territory tier: 6 / 12 / 18 bundles (cash or FIB gold).
    if (z.colour == 5) return 6;      // yellow: low risk
    if (z.colour == 17) return 12;    // orange: medium risk
    return 18;                        // red: high risk, two display levels
}

static int LuxuryCarsForZone(const Zone& z)
{
    const int zoneIndex = (int)(&z - g_zones);
    if (zoneIndex == FBI_ZONE_INDEX) return 2; // two sellable Brute Stockades
    return zoneIndex == 6 ? 3 : CashTablesForZone(z);
}

static int CashTableIndexForStack(const Zone& z, int stack)
{
    const int tables = CashTablesForZone(z);
    if (tables <= 1) return 0;
    // Proportional partition handles 30 bundles across 4 trolleys (8,8,7,7)
    // without generating an invalid table index for the final two bundles.
    const int index = (stack * tables) / CASH_STACKS;
    return index < tables ? index : tables - 1;
}

static int CashTableHandle(const Zone& z, int tableIndex)
{
    if (tableIndex < 0 || tableIndex >= CashTablesForZone(z)) return 0;
    return tableIndex == 0 ? z.cashTableObject : z.cashTableObjects[tableIndex];
}

static int ResolveCashTableForStack(Zone& z, int stack)
{
    if (stack < 0 || stack >= CASH_STACKS) return -1;
    if (CashStackCollected(z, stack)) return -1;

    // Keep reward slices attached to their deterministic physical trolley slot,
    // even while that trolley is still streaming or its ground point is resolving.
    // The former "least-loaded available trolley" fallback was sticky: if one
    // trolley failed its first ground query, its shares were permanently moved
    // to another trolley, making some carts empty and others overloaded.
    const int preferred = CashTableIndexForStack(z, stack);
    z.cashStackTableIndex[stack] = preferred;
    return preferred;
}



static int LuxuryCarHandle(const Zone& z, int slot)
{
    if (slot < 0 || slot >= LuxuryCarsForZone(z)) return 0;
    return slot == 0 ? z.carHandle : z.extraLuxuryCarHandles[slot - 1];
}

static void SetLuxuryCarHandle(Zone& z, int slot, int handle)
{
    if (slot < 0 || slot >= MAX_LUXURY_CARS) return;
    if (slot == 0) z.carHandle = handle;
    else z.extraLuxuryCarHandles[slot - 1] = handle;
}

static int LuxuryCarBlip(const Zone& z, int slot)
{
    if (slot < 0 || slot >= LuxuryCarsForZone(z)) return 0;
    return slot == 0 ? z.carBlip : z.extraLuxuryCarBlips[slot - 1];
}

static void SetLuxuryCarBlip(Zone& z, int slot, int blip)
{
    if (slot < 0 || slot >= MAX_LUXURY_CARS) return;
    if (slot == 0) z.carBlip = blip;
    else z.extraLuxuryCarBlips[slot - 1] = blip;
}

static BOOL LuxuryCarTaken(const Zone& z, int slot)
{
    return (z.luxuryCarTakenMask & (1u << (UINT32)slot)) != 0;
}

static void MarkLuxuryCarClaimed(Zone& z, int slot)
{
    if (slot < 0 || slot >= MAX_LUXURY_CARS) return;
    z.luxuryCarTakenMask |= (1u << (UINT32)slot);
    z.carTaken = (z.luxuryCarTakenMask & 1u) ? 1 : 0;
}

static void MarkLuxuryCarResolved(Zone& z, int slot)
{
    if (slot < 0 || slot >= MAX_LUXURY_CARS) return;
    z.luxuryCarTakenMask |= (1u << (UINT32)slot);
    z.luxuryCarResolvedMask |= (1u << (UINT32)slot);
    z.carTaken = (z.luxuryCarTakenMask & 1u) ? 1 : 0;
    z.carSold = (z.luxuryCarResolvedMask & 1u) ? 1 : 0;
}

static BOOL LuxuryCarResolved(const Zone& z, int slot)
{
    return (z.luxuryCarResolvedMask & (1u << (UINT32)slot)) != 0;
}

static Vec3 CashTablePosition(const Zone& z, int tableIndex)
{
    float baseX = 0.0f, baseY = 0.0f;
    WorldToZoneLocal(z, z.stashPos, baseX, baseY);
    static const float orangeOffsets[3][2] = { {0.0f,0.0f}, {-9.0f,8.0f}, {9.0f,-8.0f} };
    static const float redOffsets[5][2] = { {0.0f,0.0f}, {-11.0f,8.0f}, {11.0f,8.0f}, {-11.0f,-8.0f}, {11.0f,-8.0f} };
    // Four physical bank cash trolleys across the outdoor motel apron/courtyard.
    // Every candidate is subsequently ground-tested and rejected if it is road or roof.
    static const float motelOffsets[5][2] = {
        { -7.0f,  5.0f }, { 7.0f,  5.0f },
        { -7.0f, -5.0f }, { 7.0f, -5.0f }, { 0.0f, 0.0f }
    };
    // Thomson has a dedicated five-trolley line through the central open yard,
    // away from the low Dominator parking row and the perimeter road.
    static const float thomsonOffsets[5][2] = {
        { -14.0f, 4.0f }, { -7.0f, 4.0f }, { 0.0f, 4.0f }, { 7.0f, 4.0f }, { 14.0f, 4.0f }
    };
    float ox = 0.0f, oy = 0.0f;
    const int zoneIndex = (int)(&z - g_zones);
    if (zoneIndex == DOMINATOR_ZONE_INDEX && tableIndex < 5) { ox = thomsonOffsets[tableIndex][0]; oy = thomsonOffsets[tableIndex][1]; }
    else if (zoneIndex == 6 && tableIndex < 5) { ox = motelOffsets[tableIndex][0]; oy = motelOffsets[tableIndex][1]; }
    else if (z.colour == 17 && tableIndex < 3) { ox = orangeOffsets[tableIndex][0]; oy = orangeOffsets[tableIndex][1]; }
    else if (z.colour == 1 && tableIndex < 5) { ox = redOffsets[tableIndex][0]; oy = redOffsets[tableIndex][1]; }
    return ZoneLocalToWorld(z, baseX + ox, baseY + oy);
}

static Vec3 LuxuryCarPosition(const Zone& z, int slot)
{
    const int zoneIndex = (int)(&z - g_zones);
    if (zoneIndex == FBI_ZONE_INDEX)
    {
        // Two sellable Gruppe-6 / bank Stockades on the farm's inner parking pad.
        static const float fibTruckRow[2][2] = { {-23.0f,14.0f}, {23.0f,14.0f} };
        const int safeSlot = slot < 0 ? 0 : (slot > 1 ? 1 : slot);
        Vec3 parked = ZoneLocalToWorld(z, fibTruckRow[safeSlot][0], fibTruckRow[safeSlot][1]);
        parked.z = z.carPos.z;
        return parked;
    }
    if (zoneIndex == DOMINATOR_ZONE_INDEX)
    {
        // Five objective cars remain deep inside the fenced yard, in a row
        // beside the loot courtyard but offset far enough not to block trolley access.
        static const float thomsonRow[5][2] = {
            {-36.0f,-12.0f}, {-18.0f,-12.0f}, {0.0f,-12.0f}, {18.0f,-12.0f}, {36.0f,-12.0f}
        };
        const int safeSlot = slot < 0 ? 0 : (slot > 4 ? 4 : slot);
        Vec3 parked = ZoneLocalToWorld(z, thomsonRow[safeSlot][0], thomsonRow[safeSlot][1]);
        parked.z = z.carPos.z;
        return parked;
    }
    if (zoneIndex == 6)
    {
        // Three prize cars share the motel's outer parking apron, not the public road.
        float baseX = 0.0f, baseY = 0.0f;
        WorldToZoneLocal(z, z.carPos, baseX, baseY);
        static const float motelRow[3][2] = { { -15.0f, -24.0f }, { 0.0f, -26.0f }, { 15.0f, -24.0f } };
        const int safeSlot = slot < 0 ? 0 : (slot > 2 ? 2 : slot);
        static const float generationNudge[4][2] = { {0.0f,0.0f}, {0.8f,0.0f}, {-0.8f,0.0f}, {0.0f,0.8f} };
        const int generation = (int)(z.respawnGeneration % 4u);
        Vec3 parked = ZoneLocalToWorld(z, baseX + motelRow[safeSlot][0] + generationNudge[generation][0],
            baseY + motelRow[safeSlot][1] + generationNudge[generation][1]);
        parked.z = z.carPos.z;
        return parked;
    }
    if (zoneIndex == 3)
    {
        // Lost MC / La Mesa: park the three prize cars in one neat row beside
        // the courtyard loot, rather than scattering the outer cars into the road.
        float baseX = 0.0f, baseY = 0.0f;
        WorldToZoneLocal(z, z.carPos, baseX, baseY);
        static const float lostRow[3][2] = { {0.0f, 0.0f}, {-3.6f, -5.2f}, {3.6f, -5.2f} };
        const int safeSlot = slot < 0 ? 0 : (slot > 2 ? 2 : slot);
        static const float genNudge[4][2] = { {0.0f,0.0f}, {0.6f,0.0f}, {-0.6f,0.0f}, {0.0f,0.6f} };
        const int generation = (int)(z.respawnGeneration % 4u);
        Vec3 parked = ZoneLocalToWorld(z, baseX + lostRow[safeSlot][0] + genNudge[generation][0],
            baseY + lostRow[safeSlot][1] + genNudge[generation][1]);
        parked.z = z.carPos.z;
        return parked;
    }
    float baseX = 0.0f, baseY = 0.0f;
    WorldToZoneLocal(z, slot == 0 ? z.carPos : z.stashPos, baseX, baseY);
    // Small deterministic offsets after each cooldown keep a previously
    // claimed/kept car from overlapping a freshly respawned objective car.
    static const float generationOffsets[4][2] = {
        { 0.0f, 0.0f }, { 5.0f, -3.0f }, { -5.0f, 3.0f }, { 0.0f, 7.0f }
    };
    const int generation = (int)(z.respawnGeneration % 4u);
    const float cycleX = generationOffsets[generation][0];
    const float cycleY = generationOffsets[generation][1];
    if (slot == 0) return ZoneLocalToWorld(z, baseX + cycleX, baseY + cycleY);
    // Keep the additional prize cars around the loot courtyard instead of out on nearby streets.
    static const float orangeOffsets[3][2] = { {0.0f,0.0f}, {-13.0f,-4.0f}, {13.0f,4.0f} };
    static const float redOffsets[5][2] = { {0.0f,0.0f}, {-14.5f,0.0f}, {14.5f,0.0f}, {0.0f,-14.5f}, {0.0f,14.5f} };
    float ox = 0.0f, oy = 0.0f;
    if (z.colour == 17 && slot < 3) { ox = orangeOffsets[slot][0]; oy = orangeOffsets[slot][1]; }
    else if (z.colour == 1 && slot < 5) { ox = redOffsets[slot][0]; oy = redOffsets[slot][1]; }
    Vec3 p = ZoneLocalToWorld(z, baseX + ox + cycleX, baseY + oy + cycleY);
    p.z = z.carPos.z;
    return p;
}

static float AbsFloat(float value) { return value < 0.0f ? -value : value; }

// Returns zero while inside any rectangle that makes up the territory shape
// (a single rectangle or the union forming an L) and squared metres to the
// nearest outer edge while outside. This drives activation and unload hysteresis.
static float ZoneEdgeDistanceSq(const Zone& z, Vec3 world)
{
    float lx = 0.0f, ly = 0.0f;
    WorldToZoneLocal(z, world, lx, ly);
    float best = 1.0e30f;
    for (int part = 0; part < MAX_ZONE_SHAPE_PARTS; ++part)
    {
        if (z.shapeWidth[part] <= 0.0f || z.shapeHeight[part] <= 0.0f) continue;
        float dx = AbsFloat(lx - z.shapeOffsetX[part]) - z.shapeWidth[part] * 0.5f;
        float dy = AbsFloat(ly - z.shapeOffsetY[part]) - z.shapeHeight[part] * 0.5f;
        if (dx < 0.0f) dx = 0.0f;
        if (dy < 0.0f) dy = 0.0f;
        const float d2 = dx * dx + dy * dy;
        if (d2 < best) best = d2;
    }
    return best;
}

// Find a level, unoccupied outdoor parking point near the intended location.
// Candidates remain within the territory shape and clear the cash tables and
// already spawned cars. A failed candidate is skipped rather than leaving a
// prize vehicle tipped, buried, or intersecting another entity.
static BOOL FindSafeVehicleParkingSpot(Zone& z, Vec3 desired, int ignoredVehicle, Vec3& result, BOOL allowThomsonNpcPad = FALSE)
{
    static const float offsets[33][2] = {
        { 0.0f, 0.0f }, { 3.2f, 0.0f }, { -3.2f, 0.0f },
        { 0.0f, 3.2f }, { 0.0f, -3.2f },
        { 4.4f, 2.4f }, { -4.4f, 2.4f },
        { 4.4f, -2.4f }, { -4.4f, -2.4f },
        { 6.0f, 0.0f }, { -6.0f, 0.0f },
        { 0.0f, 6.0f }, { 0.0f, -6.0f },
        { 8.0f, 0.0f }, { -8.0f, 0.0f },
        { 0.0f, 8.0f }, { 0.0f, -8.0f },
        { 9.0f, 5.0f }, { -9.0f, 5.0f },
        { 9.0f, -5.0f }, { -9.0f, -5.0f },
        { 12.0f,0.0f }, {-12.0f,0.0f}, {0.0f,12.0f}, {0.0f,-12.0f},
        { 14.0f,6.0f }, {-14.0f,6.0f}, {14.0f,-6.0f}, {-14.0f,-6.0f},
        { 17.0f,0.0f}, {-17.0f,0.0f}, {0.0f,17.0f}, {0.0f,-17.0f}
    };
    float baseX = 0.0f, baseY = 0.0f;
    WorldToZoneLocal(z, desired, baseX, baseY);
    for (int i = 0; i < 33; ++i)
    {
        const Vec3 candidate = ZoneLocalToWorld(z, baseX + offsets[i][0], baseY + offsets[i][1]);
        if (ZoneEdgeDistanceSq(z, candidate) > 0.25f) continue;
        if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX && allowThomsonNpcPad)
        {
            if (!ThomsonNpcVehiclePadPoint(z, candidate)) continue;
        }
        else if (!ThomsonInnerYardPoint(z, candidate)) continue;
        if (IsRoadUnsafeYardPoint(z, candidate, 6.0f)) continue;

        float ground = 0.0f;
        if (!TryGroundZForYardAsset(z, candidate.x, candidate.y, z.stashPos.z, ground)) continue;
        if (IsNewCompoundZone(z) &&
            (AbsFloat(ground - z.stashPos.z) > PrivateYardGroundTolerance(z) ||
             Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, ground) != 0)) continue;
        // Normal data is a quality hint only. Legacy may return false while collision
        // is streaming even when GET_GROUND_Z_FOR_3D_COORD has already found the apron.
        float groundWithNormal = ground;
        NativeVector3Out normal{};
        UINT64 normalArgs[] = { Pack(candidate.x), Pack(candidate.y), Pack(ground + 2.5f), Pack(&groundWithNormal), Pack(&normal) };
        if (NBool(H_GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD, normalArgs, 5))
        {
            const Vec3 surfaceNormal = ToVec3(normal);
            if (FiniteWorldValue(surfaceNormal.z) && surfaceNormal.z < 0.78f) continue;
            if (FiniteWorldValue(groundWithNormal) && AbsFloat(groundWithNormal - ground) > 1.8f) continue;
        }

        const float occupiedRadius = allowThomsonNpcPad ? 2.05f : (((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX) ? 1.65f : 2.65f);
        UINT64 occupiedArgs[] = {
            Pack(candidate.x), Pack(candidate.y), Pack(ground + 0.45f), Pack(occupiedRadius),
            Pack(false), Pack(true), Pack(false), Pack(false), Pack(false), Pack(ignoredVehicle), Pack(false)
        };
        if (NBool(H_IS_POSITION_OCCUPIED, occupiedArgs, 11)) continue;

        BOOL tooClose = FALSE;
        for (int t = 0; t < CashTablesForZone(z); ++t)
        {
            const int table = CashTableHandle(z, t);
            if (!EntityExists(table)) continue;
            const Vec3 tablePos = EntityCoords(table);
            const float dx = candidate.x - tablePos.x;
            const float dy = candidate.y - tablePos.y;
            if (dx * dx + dy * dy < 3.8f * 3.8f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;

        for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
        {
            const int other = LuxuryCarHandle(z, slot);
            if (!EntityExists(other) || other == ignoredVehicle) continue;
            const Vec3 otherPos = EntityCoords(other);
            const float dx = candidate.x - otherPos.x;
            const float dy = candidate.y - otherPos.y;
            if (dx * dx + dy * dy < 5.6f * 5.6f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;

        for (int iDecor = 0; iDecor < 2; ++iDecor)
        {
            const int other = z.decorCarHandles[iDecor];
            if (!EntityExists(other) || other == ignoredVehicle) continue;
            const Vec3 otherPos = EntityCoords(other);
            const float dx = candidate.x - otherPos.x;
            const float dy = candidate.y - otherPos.y;
            if (dx * dx + dy * dy < 5.6f * 5.6f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;

        result = candidate;
        result.z = ground;
        return TRUE;
    }

    // Relaxed recovery pass. The strict pass above is best for dense city lots,
    // but Sandy Shores' motel apron has uneven collision/navmesh metadata and
    // can be reported occupied by small props. Still reject roads, steep slopes,
    // out-of-zone points, tables and all overlapping vehicles.
    static const float fallbackOffsets[33][2] = {
        {0,0}, {3,0}, {-3,0}, {0,3}, {0,-3}, {5,0}, {-5,0}, {0,5}, {0,-5},
        {7,0}, {-7,0}, {0,7}, {0,-7}, {5,5}, {-5,5}, {5,-5}, {-5,-5},
        {10,0}, {-10,0}, {0,10}, {0,-10}, {12,5}, {-12,5}, {12,-5}, {-12,-5},
        {15,0}, {-15,0}, {0,15}, {0,-15}, {18,6}, {-18,6}, {18,-6}, {-18,-6}
    };
    for (int i = 0; i < 33; ++i)
    {
        const Vec3 candidate = ZoneLocalToWorld(z, baseX + fallbackOffsets[i][0], baseY + fallbackOffsets[i][1]);
        if (ZoneEdgeDistanceSq(z, candidate) > 0.25f) continue;
        if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX && allowThomsonNpcPad)
        {
            if (!ThomsonNpcVehiclePadPoint(z, candidate)) continue;
        }
        else if (!ThomsonInnerYardPoint(z, candidate)) continue;
        if (IsRoadUnsafeYardPoint(z, candidate, 6.0f)) continue;
        float ground = 0.0f;
        if (!TryGroundZForYardAsset(z, candidate.x, candidate.y, z.stashPos.z, ground)) continue;
        if (IsNewCompoundZone(z) &&
            (AbsFloat(ground - z.stashPos.z) > PrivateYardGroundTolerance(z) ||
             Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, ground) != 0)) continue;

        float verifiedGround = ground;
        NativeVector3Out normal{};
        UINT64 normalArgs[] = { Pack(candidate.x), Pack(candidate.y), Pack(ground + 2.0f), Pack(&verifiedGround), Pack(&normal) };
        if (NBool(H_GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD, normalArgs, 5))
        {
            const Vec3 n = ToVec3(normal);
            if (FiniteWorldValue(n.z) && n.z < 0.72f) continue;
            if (FiniteWorldValue(verifiedGround) && AbsFloat(verifiedGround - ground) > 2.0f) continue;
        }

        UINT64 occupiedArgs[] = {
            Pack(candidate.x), Pack(candidate.y), Pack(ground + 0.45f), Pack(1.55f),
            Pack(false), Pack(true), Pack(false), Pack(false), Pack(false), Pack(ignoredVehicle), Pack(false)
        };
        if (NBool(H_IS_POSITION_OCCUPIED, occupiedArgs, 11)) continue;
        BOOL tooClose = FALSE;
        for (int t = 0; t < CashTablesForZone(z); ++t)
        {
            const int table = CashTableHandle(z, t);
            if (!EntityExists(table)) continue;
            const Vec3 tp = EntityCoords(table);
            const float dx = candidate.x - tp.x, dy = candidate.y - tp.y;
            if (dx * dx + dy * dy < 3.1f * 3.1f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;
        for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
        {
            const int other = LuxuryCarHandle(z, slot);
            if (!EntityExists(other) || other == ignoredVehicle) continue;
            const Vec3 op = EntityCoords(other);
            const float dx = candidate.x - op.x, dy = candidate.y - op.y;
            if (dx * dx + dy * dy < 4.2f * 4.2f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;
        for (int slot = 0; slot < 2; ++slot)
        {
            const int other = z.decorCarHandles[slot];
            if (!EntityExists(other) || other == ignoredVehicle) continue;
            const Vec3 op = EntityCoords(other);
            const float dx = candidate.x - op.x, dy = candidate.y - op.y;
            if (dx * dx + dy * dy < 4.2f * 4.2f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;
        result = candidate; result.z = ground; return TRUE;
    }

    // Last-resort placement: all authored anchors are private-yard points. If GTA's
    // occupancy/normal metadata is unavailable, use the anchor itself, request its
    // collision and let SET_VEHICLE_ON_GROUND_PROPERLY settle the vehicle after creation.
    static const float directOffsets[9][2] = {
        {0,0}, {2.8f,0}, {-2.8f,0}, {0,3.2f}, {0,-3.2f},
        {5.5f,0}, {-5.5f,0}, {0,5.5f}, {0,-5.5f}
    };
    for (int i = 0; i < 9; ++i)
    {
        const Vec3 candidate = ZoneLocalToWorld(z, baseX + directOffsets[i][0], baseY + directOffsets[i][1]);
        if (ZoneEdgeDistanceSq(z, candidate) > 0.25f) continue;
        if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX && allowThomsonNpcPad)
        {
            if (!ThomsonNpcVehiclePadPoint(z, candidate)) continue;
        }
        else if (!ThomsonInnerYardPoint(z, candidate)) continue;
        if (IsRoadUnsafeYardPoint(z, candidate, 6.0f)) continue;
        float ground = z.stashPos.z;
        if (IsNewCompoundZone(z))
        {
            if (!TryGroundZForYardAsset(z, candidate.x, candidate.y, z.stashPos.z, ground)) continue;
            if (AbsFloat(ground - z.stashPos.z) > 3.5f) continue;
            if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, ground) != 0) continue;
            UINT64 occupiedArgs[] = {
                Pack(candidate.x), Pack(candidate.y), Pack(ground + 0.45f), Pack(1.55f),
                Pack(false), Pack(true), Pack(false), Pack(false), Pack(false), Pack(ignoredVehicle), Pack(false)
            };
            if (NBool(H_IS_POSITION_OCCUPIED, occupiedArgs, 11)) continue;
            BOOL tooCloseToTable = FALSE;
            for (int t = 0; t < CashTablesForZone(z); ++t)
            {
                const int table = CashTableHandle(z, t);
                if (!EntityExists(table)) continue;
                const Vec3 tp = EntityCoords(table);
                const float dx = candidate.x - tp.x, dy = candidate.y - tp.y;
                if (dx * dx + dy * dy < 3.5f * 3.5f) { tooCloseToTable = TRUE; break; }
            }
            if (tooCloseToTable) continue;
        }
        else if (!TryGroundZForAssets(candidate.x, candidate.y, z.stashPos.z, ground))
        {
            ground = candidate.z; // preserve the legacy recovery fallback for original territories
        }
        BOOL tooClose = FALSE;
        for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
        {
            const int other = LuxuryCarHandle(z, slot);
            if (!EntityExists(other) || other == ignoredVehicle) continue;
            const Vec3 op = EntityCoords(other);
            const float dx = candidate.x - op.x, dy = candidate.y - op.y;
            if (dx * dx + dy * dy < 4.8f * 4.8f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;
        for (int slot = 0; slot < 2; ++slot)
        {
            const int other = z.decorCarHandles[slot];
            if (!EntityExists(other) || other == ignoredVehicle) continue;
            const Vec3 op = EntityCoords(other);
            const float dx = candidate.x - op.x, dy = candidate.y - op.y;
            if (dx * dx + dy * dy < 4.8f * 4.8f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;
        if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, ground) != 0) continue;
        Native(H_REQUEST_COLLISION_AT_COORD, candidate.x, candidate.y, ground + 5.0f);
        result = candidate;
        result.z = ground + 0.20f;
        return TRUE;
    }
    return FALSE;
}

// Find a real outdoor trolley position inside the same compound territory.
// A failed authored point no longer causes the cash cart to retry the identical
// bad coordinate forever: it searches a widened nearby-yard pattern, rejects roads/interiors,
// and keeps all physical tables separated. Reward ownership is independent of
// which candidate succeeds, so a delayed trolley never loses its cash slices.
static BOOL FindSafeCashTableSpot(Zone& z, int tableIndex, Vec3 desired, Vec3& result)
{
    static const float offsets[57][2] = {
        {0.0f,0.0f}, {2.4f,0.0f}, {-2.4f,0.0f}, {0.0f,2.4f}, {0.0f,-2.4f},
        {4.5f,0.0f}, {-4.5f,0.0f}, {0.0f,4.5f}, {0.0f,-4.5f},
        {3.2f,3.2f}, {-3.2f,3.2f}, {3.2f,-3.2f}, {-3.2f,-3.2f},
        {7.0f,0.0f}, {-7.0f,0.0f}, {0.0f,7.0f}, {0.0f,-7.0f},
        {6.0f,4.0f}, {-6.0f,4.0f}, {6.0f,-4.0f}, {-6.0f,-4.0f},
        {9.0f,0.0f}, {-9.0f,0.0f}, {0.0f,9.0f}, {0.0f,-9.0f},
        {12.0f,0.0f}, {-12.0f,0.0f}, {0.0f,12.0f}, {0.0f,-12.0f},
        {10.0f,8.0f}, {-10.0f,8.0f}, {10.0f,-8.0f}, {-10.0f,-8.0f},
        {14.0f,0.0f}, {-14.0f,0.0f}, {0.0f,14.0f}, {0.0f,-14.0f},
        {13.0f,9.0f}, {-13.0f,9.0f}, {13.0f,-9.0f}, {-13.0f,-9.0f},
        {17.0f,0.0f}, {-17.0f,0.0f}, {0.0f,17.0f}, {0.0f,-17.0f},
        {17.0f,10.0f}, {-17.0f,10.0f}, {17.0f,-10.0f}, {-17.0f,-10.0f},
        {20.0f,4.0f}, {-20.0f,4.0f}, {20.0f,-4.0f}, {-20.0f,-4.0f}
    };
    float baseX = 0.0f, baseY = 0.0f;
    WorldToZoneLocal(z, desired, baseX, baseY);

    for (int i = 0; i < 57; ++i)
    {
        const Vec3 candidate = ZoneLocalToWorld(z, baseX + offsets[i][0], baseY + offsets[i][1]);
        if (ZoneEdgeDistanceSq(z, candidate) > 0.25f) continue;
        if (!ThomsonInnerYardPoint(z, candidate)) continue;
        if (IsRoadUnsafeYardPoint(z, candidate, 6.0f)) continue;
        if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, candidate.z) != 0) continue;

        float ground = z.stashPos.z;
        if (!TryGroundZForYardAsset(z, candidate.x, candidate.y, z.stashPos.z, ground)) continue;
        const float maxYardGroundDelta = IsNewCompoundZone(z) ? PrivateYardGroundTolerance(z) : 5.0f;
        if (AbsFloat(ground - z.stashPos.z) > maxYardGroundDelta) continue;
        if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, ground) != 0) continue;

        float verifiedGround = ground;
        NativeVector3Out normal{};
        UINT64 normalArgs[] = { Pack(candidate.x), Pack(candidate.y), Pack(ground + 2.0f), Pack(&verifiedGround), Pack(&normal) };
        if (NBool(H_GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD, normalArgs, 5))
        {
            const Vec3 surface = ToVec3(normal);
            if (FiniteWorldValue(surface.z) && surface.z < 0.76f) continue;
            if (FiniteWorldValue(verifiedGround) && AbsFloat(verifiedGround - ground) > 1.6f) continue;
        }

        const float trolleyOccupancyRadius = ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX) ? 0.55f : 1.05f;
        UINT64 occupiedArgs[] = {
            Pack(candidate.x), Pack(candidate.y), Pack(ground + 0.45f), Pack(trolleyOccupancyRadius),
            Pack(false), Pack(true), Pack(false), Pack(false), Pack(false), Pack(0), Pack(false)
        };
        if (NBool(H_IS_POSITION_OCCUPIED, occupiedArgs, 11)) continue;

        BOOL tooClose = FALSE;
        for (int otherIndex = 0; otherIndex < CashTablesForZone(z); ++otherIndex)
        {
            if (otherIndex == tableIndex) continue;
            const int otherTable = CashTableHandle(z, otherIndex);
            if (!EntityExists(otherTable)) continue;
            const Vec3 other = EntityCoords(otherTable);
            const float dx = candidate.x - other.x, dy = candidate.y - other.y;
            if (dx * dx + dy * dy < 4.4f * 4.4f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;

        for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
        {
            const int car = LuxuryCarHandle(z, slot);
            if (!EntityExists(car)) continue;
            const Vec3 other = EntityCoords(car);
            const float dx = candidate.x - other.x, dy = candidate.y - other.y;
            if (dx * dx + dy * dy < 5.0f * 5.0f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;
        for (int slot = 0; slot < 2; ++slot)
        {
            const int car = z.decorCarHandles[slot];
            if (!EntityExists(car)) continue;
            const Vec3 other = EntityCoords(car);
            const float dx = candidate.x - other.x, dy = candidate.y - other.y;
            if (dx * dx + dy * dy < 5.0f * 5.0f) { tooClose = TRUE; break; }
        }
        if (tooClose) continue;

        result = candidate;
        result.z = ground + 0.04f;
        return TRUE;
    }

    // Last-resort Thomson-only search. The scrapyard's static wrecks and clutter
    // can make the normal spacing pattern overly conservative; this compact grid
    // uses smaller clearances but still rejects roadway, interiors and overlaps.
    if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX)
    {
        static const float recovery[25][2] = {
            {0,0}, {0,3}, {0,-3}, {3,0}, {-3,0},
            {6,0}, {-6,0}, {0,6}, {0,-6},
            {6,4}, {-6,4}, {6,-4}, {-6,-4},
            {9,0}, {-9,0}, {0,9}, {0,-9},
            {12,3}, {-12,3}, {12,-3}, {-12,-3},
            {15,0}, {-15,0}, {0,12}, {0,-12}
        };
        for (int i = 0; i < 25; ++i)
        {
            const Vec3 candidate = ZoneLocalToWorld(z, baseX + recovery[i][0], baseY + recovery[i][1]);
            if (ZoneEdgeDistanceSq(z, candidate) > 0.25f || !ThomsonInnerYardPoint(z, candidate)) continue;
            if (IsPublicRoadPoint(candidate) || Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, candidate.z) != 0) continue;
            float ground = z.stashPos.z;
            if (!TryGroundZForYardAsset(z, candidate.x, candidate.y, z.stashPos.z, ground)) continue;
            if (AbsFloat(ground - z.stashPos.z) > PrivateYardGroundTolerance(z)) continue;
            if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, ground) != 0) continue;
            UINT64 occupiedArgs[] = {
                Pack(candidate.x), Pack(candidate.y), Pack(ground + 0.45f), Pack(0.42f),
                Pack(false), Pack(true), Pack(false), Pack(false), Pack(false), Pack(0), Pack(false)
            };
            if (NBool(H_IS_POSITION_OCCUPIED, occupiedArgs, 11)) continue;
            BOOL crowded = FALSE;
            for (int otherIndex = 0; otherIndex < CashTablesForZone(z); ++otherIndex)
            {
                if (otherIndex == tableIndex) continue;
                const int otherTable = CashTableHandle(z, otherIndex);
                if (!EntityExists(otherTable)) continue;
                if (DistSq(candidate, EntityCoords(otherTable)) < 3.6f * 3.6f) { crowded = TRUE; break; }
            }
            if (crowded) continue;
            for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
            {
                const int car = LuxuryCarHandle(z, slot);
                if (EntityExists(car) && DistSq(candidate, EntityCoords(car)) < 4.5f * 4.5f)
                { crowded = TRUE; break; }
            }
            if (crowded) continue;
            for (int slot = 0; slot < 2; ++slot)
            {
                const int car = z.decorCarHandles[slot];
                if (EntityExists(car) && DistSq(candidate, EntityCoords(car)) < 4.5f * 4.5f)
                { crowded = TRUE; break; }
            }
            if (crowded) continue;
            result = candidate;
            result.z = ground + 0.04f;
            return TRUE;
        }
    }
    return FALSE;
}

static constexpr UINT32 SAVE_MAGIC = 0x48535431u; // HST1
static constexpr UINT32 SAVE_VERSION = 14u;
struct SaveHeader { UINT32 magic; UINT32 version; };
struct SaveDataV2
{
    UINT32 magic; UINT32 version;
    INT32 remaining[6];
    INT32 cashTaken[6];
    INT32 carTaken[6];
    INT32 warStarted[6];
};
struct SaveDataV3
{
    UINT32 magic; UINT32 version;
    INT32 remaining[6];
    INT32 cashTaken[6];
    INT32 carTaken[6];
    INT32 warStarted[6];
    INT32 cashCollected[6];
    INT32 cashStacksCollected[6]; // v1.8: five groups, each holding six props
};
struct SaveDataV4
{
    UINT32 magic; UINT32 version;
    INT32 remaining[6];
    INT32 cashTaken[6];
    INT32 carTaken[6];
    INT32 warStarted[6];
    INT32 cashCollected[6];
    INT32 cashStacksCollected[6];
};
struct SaveDataV5
{
    UINT32 magic; UINT32 version;
    INT32 remaining[6];
    INT32 cashTaken[6];
    INT32 carTaken[6];
    INT32 warStarted[6];
    INT32 cashCollected[6];
    INT32 cashStacksCollected[6];
    UINT32 luxuryCarTakenMask[6];
    UINT32 luxuryCarResolvedMask[6];
    INT32 cooldownMinutesRemaining[6];
    INT32 cooldownLastClockMinute[6];
};
struct SaveDataV6
{
    UINT32 magic; UINT32 version;
    INT32 remaining[6];
    INT32 cashTaken[6];
    INT32 carTaken[6];
    INT32 warStarted[6];
    INT32 cashCollected[6];
    INT32 cashStacksCollected[6];
    UINT32 luxuryCarTakenMask[6];
    UINT32 luxuryCarResolvedMask[6];
    INT32 cooldownMinutesRemaining[6];
    INT32 cooldownLastClockMinute[6];
    UINT32 respawnGeneration[6];
    INT32 needsRespawn[6];
};
struct SaveDataV7
{
    UINT32 magic; UINT32 version;
    INT32 remaining[6];
    INT32 cashTaken[6];
    INT32 carTaken[6];
    INT32 warStarted[6];
    INT32 cashCollected[6];
    INT32 cashStacksCollected[6];
    UINT32 luxuryCarTakenMask[6];
    UINT32 luxuryCarResolvedMask[6];
    INT32 cooldownMinutesRemaining[6];
    INT32 cooldownLastClockMinute[6];
    UINT32 respawnGeneration[6];
    INT32 needsRespawn[6];
};
struct SaveDataV8
{
    UINT32 magic; UINT32 version;
    INT32 remaining[6];
    INT32 cashTaken[6];
    INT32 carTaken[6];
    INT32 warStarted[6];
    INT32 cashCollected[6];
    INT32 cashStacksCollected[6];
    UINT32 cashStackCollectedMask[6];
    UINT32 luxuryCarTakenMask[6];
    UINT32 luxuryCarResolvedMask[6];
    INT32 cooldownMinutesRemaining[6];
    INT32 cooldownLastClockMinute[6];
    UINT32 respawnGeneration[6];
    INT32 needsRespawn[6];
};
struct SaveDataV9
{
    UINT32 magic; UINT32 version;
    INT32 remaining[6];
    INT32 cashTaken[6];
    INT32 carTaken[6];
    INT32 warStarted[6];
    INT32 cashCollected[6];
    INT32 cashStacksCollected[6];
    UINT32 cashStackCollectedMask[6];
    UINT32 luxuryCarTakenMask[6];
    UINT32 luxuryCarResolvedMask[6];
    INT32 cooldownMinutesRemaining[6];
    INT32 cooldownLastClockMinute[6];
    UINT32 respawnGeneration[6];
    INT32 needsRespawn[6];
    INT32 cashPaid[6]; // v9: cash picked up but not credited until the player exits the territory
};
struct SaveDataV11
{
    UINT32 magic; UINT32 version;
    INT32 remaining[LEGACY_ZONE_COUNT];
    INT32 cashTaken[LEGACY_ZONE_COUNT];
    INT32 carTaken[LEGACY_ZONE_COUNT];
    INT32 warStarted[LEGACY_ZONE_COUNT];
    INT32 cashCollected[LEGACY_ZONE_COUNT];
    INT32 cashStacksCollected[LEGACY_ZONE_COUNT];
    UINT32 cashStackCollectedMask[LEGACY_ZONE_COUNT];
    UINT32 luxuryCarTakenMask[LEGACY_ZONE_COUNT];
    UINT32 luxuryCarResolvedMask[LEGACY_ZONE_COUNT];
    INT32 cooldownMinutesRemaining[LEGACY_ZONE_COUNT];
    INT32 cooldownLastClockMinute[LEGACY_ZONE_COUNT];
    UINT32 respawnGeneration[LEGACY_ZONE_COUNT];
    INT32 needsRespawn[LEGACY_ZONE_COUNT];
    INT32 cashPaid[LEGACY_ZONE_COUNT];
};
struct SaveDataV12
{
    // Exact v12 layout: seven original zones plus physical trolley ledgers.
    UINT32 magic; UINT32 version;
    INT32 remaining[LEGACY_ZONE_COUNT];
    INT32 cashTaken[LEGACY_ZONE_COUNT];
    INT32 carTaken[LEGACY_ZONE_COUNT];
    INT32 warStarted[LEGACY_ZONE_COUNT];
    INT32 cashCollected[LEGACY_ZONE_COUNT];
    INT32 cashStacksCollected[LEGACY_ZONE_COUNT];
    UINT32 cashStackCollectedMask[LEGACY_ZONE_COUNT];
    UINT32 luxuryCarTakenMask[LEGACY_ZONE_COUNT];
    UINT32 luxuryCarResolvedMask[LEGACY_ZONE_COUNT];
    INT32 cooldownMinutesRemaining[LEGACY_ZONE_COUNT];
    INT32 cooldownLastClockMinute[LEGACY_ZONE_COUNT];
    UINT32 respawnGeneration[LEGACY_ZONE_COUNT];
    INT32 needsRespawn[LEGACY_ZONE_COUNT];
    INT32 cashPaid[LEGACY_ZONE_COUNT];
    INT32 cashTablePileCollectedCount[LEGACY_ZONE_COUNT][MAX_CASH_TABLES];
    INT32 cashTableRewardRemaining[LEGACY_ZONE_COUNT][MAX_CASH_TABLES];
};
struct SaveData
{
    // The original seven-zone progress is preserved during migration; v14 repairs
    // the v13 eleven-zone load count and deterministic trolley ledgers.
    UINT32 magic; UINT32 version;
    INT32 remaining[ZONE_COUNT];
    INT32 cashTaken[ZONE_COUNT];
    INT32 carTaken[ZONE_COUNT];
    INT32 warStarted[ZONE_COUNT];
    INT32 cashCollected[ZONE_COUNT];
    INT32 cashStacksCollected[ZONE_COUNT];
    UINT32 cashStackCollectedMask[ZONE_COUNT];
    UINT32 luxuryCarTakenMask[ZONE_COUNT];
    UINT32 luxuryCarResolvedMask[ZONE_COUNT];
    INT32 cooldownMinutesRemaining[ZONE_COUNT];
    INT32 cooldownLastClockMinute[ZONE_COUNT];
    UINT32 respawnGeneration[ZONE_COUNT];
    INT32 needsRespawn[ZONE_COUNT];
    INT32 cashPaid[ZONE_COUNT];
    INT32 cashTablePileCollectedCount[ZONE_COUNT][MAX_CASH_TABLES];
    INT32 cashTableRewardRemaining[ZONE_COUNT][MAX_CASH_TABLES];
};
static_assert(sizeof(SaveDataV6) == sizeof(SaveDataV7), "v6/v7 save migration layout must remain compatible");
static_assert(sizeof(SaveDataV8) == sizeof(SaveDataV7) + sizeof(UINT32) * 6,
    "v8 save layout must remain exactly compatible");
static_assert(sizeof(SaveDataV9) == sizeof(SaveDataV8) + sizeof(INT32) * 6,
    "v9 save layout must append one paid-cash ledger per territory");
static_assert(sizeof(SaveDataV11) == sizeof(SaveDataV9) + sizeof(INT32) * 14,
    "v10/v11 save layout must extend all fourteen per-zone arrays by one zone");
static_assert(sizeof(SaveDataV12) == sizeof(SaveDataV11) + sizeof(INT32) * LEGACY_ZONE_COUNT * MAX_CASH_TABLES * 2,
    "v12 must preserve the exact seven-zone physical trolley layout");

static void CopySaveV11ToCurrent(const SaveDataV11& from, SaveData& to)
{
    to.magic = from.magic; to.version = from.version;
    for (int i = 0; i < LEGACY_ZONE_COUNT; ++i)
    {
        to.remaining[i] = from.remaining[i]; to.cashTaken[i] = from.cashTaken[i];
        to.carTaken[i] = from.carTaken[i]; to.warStarted[i] = from.warStarted[i];
        to.cashCollected[i] = from.cashCollected[i]; to.cashStacksCollected[i] = from.cashStacksCollected[i];
        to.cashStackCollectedMask[i] = from.cashStackCollectedMask[i];
        to.luxuryCarTakenMask[i] = from.luxuryCarTakenMask[i]; to.luxuryCarResolvedMask[i] = from.luxuryCarResolvedMask[i];
        to.cooldownMinutesRemaining[i] = from.cooldownMinutesRemaining[i]; to.cooldownLastClockMinute[i] = from.cooldownLastClockMinute[i];
        to.respawnGeneration[i] = from.respawnGeneration[i]; to.needsRespawn[i] = from.needsRespawn[i];
        to.cashPaid[i] = from.cashPaid[i];
    }
}
static void CopySaveV12ToCurrent(const SaveDataV12& from, SaveData& to)
{
    to.magic = from.magic; to.version = from.version;
    for (int i = 0; i < LEGACY_ZONE_COUNT; ++i)
    {
        to.remaining[i] = from.remaining[i]; to.cashTaken[i] = from.cashTaken[i];
        to.carTaken[i] = from.carTaken[i]; to.warStarted[i] = from.warStarted[i];
        to.cashCollected[i] = from.cashCollected[i]; to.cashStacksCollected[i] = from.cashStacksCollected[i];
        to.cashStackCollectedMask[i] = from.cashStackCollectedMask[i];
        to.luxuryCarTakenMask[i] = from.luxuryCarTakenMask[i]; to.luxuryCarResolvedMask[i] = from.luxuryCarResolvedMask[i];
        to.cooldownMinutesRemaining[i] = from.cooldownMinutesRemaining[i]; to.cooldownLastClockMinute[i] = from.cooldownLastClockMinute[i];
        to.respawnGeneration[i] = from.respawnGeneration[i]; to.needsRespawn[i] = from.needsRespawn[i];
        to.cashPaid[i] = from.cashPaid[i];
        for (int t = 0; t < MAX_CASH_TABLES; ++t)
        {
            to.cashTablePileCollectedCount[i][t] = from.cashTablePileCollectedCount[i][t];
            to.cashTableRewardRemaining[i][t] = from.cashTableRewardRemaining[i][t];
        }
    }
}

static void SaveProgress()
{
    // Persistence is intentionally disabled. Territory progress is session-only.
}

static void ApplySaveV2(const SaveDataV2& s)
{
    for (int i = 0; i < 6; ++i)
    {
        if (s.remaining[i] < 0 || s.remaining[i] > g_zones[i].guards) continue;
        Zone& z = g_zones[i];
        z.remaining = s.remaining[i];
        z.cashTaken = s.cashTaken[i] ? 1 : 0;
        z.cashCollected = z.cashTaken ? z.cash : 0;
        z.cashPaid = z.cashCollected; // legacy versions credited cash at pickup
        z.cashStacksCollected = z.cashTaken ? CASH_STACKS : 0;
        z.cashStackCollectedMask = CashStackMaskFromCount(z.cashStacksCollected);
        z.carTaken = s.carTaken[i] ? 1 : 0;
        z.luxuryCarTakenMask = s.carTaken[i] ? 1u : 0u;
        z.luxuryCarResolvedMask = 0u;
        z.warStarted = s.warStarted[i] ? 1 : 0;
        z.needsRespawn = (z.remaining <= 0 || z.cashTaken) ? 1 : 0;
        z.respawnGeneration = 0;
    }
}

static void LoadProgress()
{
    // Persistence is intentionally disabled. Never create, read, or migrate a .save file.
}

static int AppendCompactMoney(char* out, int n, int value)
{
    if (value >= 1000000)
    {
        out[n++] = (char)('0' + (value / 1000000));
        out[n++] = '.';
        out[n++] = (char)('0' + ((value % 1000000) / 100000));
        out[n++] = 'M';
    }
    else
    {
        int thousands = value / 1000;
        out[n++] = (char)('0' + (thousands / 100));
        out[n++] = (char)('0' + ((thousands / 10) % 10));
        out[n++] = (char)('0' + (thousands % 10));
        out[n++] = 'K';
    }
    return n;
}

static int BonusMinimum(const Zone& z) { return z.colour == 5 ? 500000 : (z.colour == 17 ? 1000000 : 2000000); }
static int BonusMaximum(const Zone& z) { return z.colour == 5 ? 1000000 : (z.colour == 17 ? 2000000 : 3000000); }

static int AppendLiteral(char* out, int n, const char* value, int capacity = 176)
{
    while (value && *value && n < capacity) out[n++] = *value++;
    return n;
}

static void AppendSmallCount(char* out, int& n, int value, int capacity)
{
    if (value >= 10 && n < capacity - 1) out[n++] = (char)('0' + (value / 10));
    if (n < capacity - 1) out[n++] = (char)('0' + (value % 10));
}

static void StartHeistRankBanner(const Zone& z, int rankType, int bonus, int percent)
{
    g_heistRankType = rankType;
    g_heistRankBonus = bonus;
    g_heistRankPercent = percent;
    g_heistRankStartedAt = GameTimer();
    g_heistRankZone = (int)(&z - g_zones);
    g_heistRankHasDrawnFrame = FALSE;
}

static void DrawHeistRankBanner()
{
    if (g_heistRankType < 0 || !g_heistRankStartedAt) return;
    const DWORD now = GameTimer();
    const DWORD age = now - g_heistRankStartedAt;
    if (age >= 6500u)
    {
        g_heistRankType = -1;
        g_heistRankStartedAt = 0;
        g_heistRankHasDrawnFrame = FALSE;
        return;
    }
    const DWORD frame = (DWORD)Native0(H_GET_FRAME_COUNT);
    if (g_heistRankHasDrawnFrame && g_heistRankLastDrawFrame == frame) return;
    g_heistRankHasDrawnFrame = TRUE;
    g_heistRankLastDrawFrame = frame;

    float fadeIn = age < 420u ? (float)age / 420.0f : 1.0f;
    float fadeOut = age > 5700u ? (float)(6500u - age) / 800.0f : 1.0f;
    if (fadeIn < 0.0f) fadeIn = 0.0f;
    if (fadeIn > 1.0f) fadeIn = 1.0f;
    if (fadeOut < 0.0f) fadeOut = 0.0f;
    if (fadeOut > 1.0f) fadeOut = 1.0f;
    fadeIn = fadeIn * fadeIn * (3.0f - 2.0f * fadeIn);
    fadeOut = fadeOut * fadeOut * (3.0f - 2.0f * fadeOut);
    const int alpha = (int)(235.0f * fadeIn * fadeOut);

    int red = 236, green = 188, blue = 72;
    const char* dict = "commonmenu";
    const char* sprite = "shop_trevor_icon_a";
    const char* title = "HEIST RANK";
    const char* detail = "Clean getaway";
    if (g_heistRankType == 1)
    {
        red = 128; green = 208; blue = 190;
        sprite = "shop_gunclub_icon_a";
        title = "SILENT SABOTEUR";
        detail = "Clean takedowns";
    }
    else if (g_heistRankType == 2)
    {
        red = 232; green = 74; blue = 70;
        dict = "mpkilldeath"; sprite = "kill_death";
        title = "GANG PSYCHOPATH";
        detail = "Gang wiped out";
    }
    else if (g_heistRankType == 3)
    {
        red = 112; green = 185; blue = 232;
        dict = "heist"; sprite = "dollar";
        title = "GANG HEIST";
        detail = "Escape under fire";
    }
    else
    {
        title = "GHOST RAID";
        detail = "Never seen. Full loot.";
    }

    const float panelX = 0.785f;
    const float panelY = 0.112f;
    Native(H_DRAW_RECT, panelX, panelY, 0.395f, 0.095f, 8, 13, 20, alpha, false);
    Native(H_DRAW_RECT, panelX, panelY - 0.046f, 0.395f, 0.003f, red, green, blue, alpha, false);
    Native(H_DRAW_RECT, panelX - 0.194f, panelY, 0.006f, 0.095f, red, green, blue, alpha, false);

    Native(H_REQUEST_STREAMED_TEXTURE_DICT, dict, false);
    if (Native(H_HAS_STREAMED_TEXTURE_DICT_LOADED, dict))
        Native(H_DRAW_SPRITE, dict, sprite, 0.625f, panelY, 0.045f, 0.045f, 0.0f, red, green, blue, alpha, false);
    else
    {
        Native(H_REQUEST_STREAMED_TEXTURE_DICT, "commonmenu", false);
        if (Native(H_HAS_STREAMED_TEXTURE_DICT_LOADED, "commonmenu"))
            Native(H_DRAW_SPRITE, "commonmenu", "shop_new_star", 0.625f, panelY, 0.045f, 0.045f, 0.0f, red, green, blue, alpha, false);
    }

    Native(H_SET_TEXT_FONT, 4);
    Native(H_SET_TEXT_SCALE, 0.0f, 0.275f);
    Native(H_SET_TEXT_COLOUR, red, green, blue, alpha);
    Native(H_SET_TEXT_OUTLINE);
    Native(H_BEGIN_TEXT_COMMAND_DISPLAY_TEXT, "STRING");
    Native(H_ADD_TEXT_COMPONENT_SUBSTRING, title);
    Native(H_END_TEXT_COMMAND_DISPLAY_TEXT, 0.655f, panelY - 0.035f, 0);

    char detailLine[160];
    int n = 0;
    n = AppendLiteral(detailLine, n, detail, 159);
    n = AppendLiteral(detailLine, n, " | +", 159);
    AppendSmallCount(detailLine, n, g_heistRankPercent, 159);
    n = AppendLiteral(detailLine, n, "% STYLE BONUS | $", 159);
    n = AppendCompactMoney(detailLine, n, g_heistRankBonus);
    detailLine[n < 159 ? n : 159] = 0;
    Native(H_SET_TEXT_FONT, 0);
    Native(H_SET_TEXT_SCALE, 0.0f, 0.235f);
    Native(H_SET_TEXT_COLOUR, 245, 245, 245, alpha);
    Native(H_SET_TEXT_OUTLINE);
    Native(H_BEGIN_TEXT_COMMAND_DISPLAY_TEXT, "STRING");
    Native(H_ADD_TEXT_COMPONENT_SUBSTRING, detailLine);
    Native(H_END_TEXT_COMMAND_DISPLAY_TEXT, 0.655f, panelY + 0.002f, 0);
}

static void FormatBandArrival(const Zone& z, char* out, int capacity)
{
    int n = 0;
    n = AppendLiteral(out, n, z.gangName, capacity - 1);
    n = AppendLiteral(out, n, " | BONUS $", capacity - 1);
    n = AppendCompactMoney(out, n, BonusMinimum(z));
    n = AppendLiteral(out, n, "-$", capacity - 1);
    n = AppendCompactMoney(out, n, BonusMaximum(z));
    n = AppendLiteral(out, n, IsFBIHeistZone(z) ? " | GOLD BARS $" : " | CASH $", capacity - 1);
    n = AppendCompactMoney(out, n, z.cash);
    n = AppendLiteral(out, n, " | TABLES ", capacity - 1);
    AppendSmallCount(out, n, CashTablesForZone(z), capacity);
    n = AppendLiteral(out, n, " | VEHICLES ", capacity - 1);
    AppendSmallCount(out, n, LuxuryCarsForZone(z), capacity);
    n = AppendLiteral(out, n, " VALUABLE", capacity - 1);
    out[n < capacity ? n : capacity - 1] = 0;
}

static void FormatCooldown(char* out, int capacity, int remaining)
{
    if (remaining < 0) remaining = 0;
    const int hours = remaining / 60;
    const int minutes = remaining % 60;
    int n = 0;
    n = AppendLiteral(out, n, "REOPENS IN ", capacity - 1);
    if (hours < 10 && n < capacity - 1) out[n++] = '0';
    if (hours >= 10 && n < capacity - 1) out[n++] = (char)('0' + ((hours / 10) % 10));
    if (n < capacity - 1) out[n++] = (char)('0' + (hours % 10));
    if (n < capacity - 1) out[n++] = 'H';
    if (minutes < 10 && n < capacity - 1) out[n++] = '0';
    if (n < capacity - 1) out[n++] = (char)('0' + (minutes % 10));
    if (n < capacity - 1) out[n++] = 'M';
    out[n < capacity ? n : capacity - 1] = 0;
}

static int GetLuxurySaleOfferForModelName(const char* modelName)
{
    if (SameText(modelName, "infernus")) return 500000;
    if (SameText(modelName, "vacca")) return 1000000;
    if (SameText(modelName, "cheetah")) return 3000000;
    if (SameText(modelName, "adder")) return 1200000;
    if (SameText(modelName, "entityxf")) return 2000000;
    if (SameText(modelName, "ninef2")) return 500000;
    if (SameText(modelName, "stockade")) return 5000000;
    if (SameText(modelName, "dominator")) return 850000;
    return 0;
}

static const char* GetLuxuryVehicleDisplayName(const char* modelName)
{
    if (SameText(modelName, "infernus")) return "PEGASSI INFERNUS";
    if (SameText(modelName, "vacca")) return "PEGASSI VACCA";
    if (SameText(modelName, "cheetah")) return "GROTTI CHEETAH";
    if (SameText(modelName, "adder")) return "TRUFFADE ADDER";
    if (SameText(modelName, "entityxf")) return "OVERFLOD ENTITY XF";
    if (SameText(modelName, "ninef2")) return "OBEY 9F CABRIO";
    if (SameText(modelName, "stockade")) return "BRUTE STOCKADE";
    if (SameText(modelName, "dominator")) return "VAPID DOMINATOR";
    return modelName ? modelName : "VALUABLE VEHICLE";
}

static void UpdateMapLabels(Zone& z)
{
    char title[180];
    const char* status = z.cooldownMinutesRemaining > 0 ? "ZONE ON COOLDOWN" :
        (z.needsRespawn ? "READY TO RESTOCK" :
        (z.remaining <= 0 ? (z.cashTaken ? "LOOT COLLECTED" : "LOOT AVAILABLE") : (z.warStarted ? "ACTIVE WAR" : "GANG ACTIVE")));
    int n = 0;
    const char* prefix = "HEIST "; while (*prefix && n < 170) title[n++] = *prefix++;
    const char* p = z.colourName; while (*p && n < 170) title[n++] = *p++;
    const char* sep = " | "; while (*sep && n < 170) title[n++] = *sep++;
    p = z.name; while (*p && n < 170) title[n++] = *p++;
    sep = " | $"; while (*sep && n < 170) title[n++] = *sep++;
    int total = z.cash;
    for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
    {
        const char* modelName = z.luxuryCarModels[slot] ? z.luxuryCarModels[slot] :
            (slot == 0 ? z.vehicleModel : nullptr);
        const int slotValue = GetLuxurySaleOfferForModelName(modelName);
        total += slotValue > 0 ? slotValue : z.vehicleValue;
    }
    n = AppendCompactMoney(title, n, total);
    const char* sep2 = " | "; while (*sep2 && n < 170) title[n++] = *sep2++;
    int guards = z.remaining;
    if (guards >= 10) title[n++] = (char)('0' + (guards / 10));
    title[n++] = (char)('0' + (guards % 10));
    const char* en = " GUARDS | "; while (*en && n < 170) title[n++] = *en++;
    p = status; while (*p && n < 145) title[n++] = *p++;
    if (z.cooldownMinutesRemaining > 0 && n < 140)
    {
        const char* sep3 = " | "; while (*sep3 && n < 140) title[n++] = *sep3++;
        char eta[32]; FormatCooldown(eta, 32, z.cooldownMinutesRemaining);
        p = eta; while (*p && n < 170) title[n++] = *p++;
    }
    title[n] = 0;
    // Attach the zone's name/status to its area overlay now that the permanent
    // centre money point has been removed. This keeps territory information
    // available on the pause map without adding a standalone HUD/map icon.
    SetBlipName(z.infoBlip ? z.infoBlip : z.areaBlip, title);

    if (z.lootBlip)
    {
        char lootName[100]; int k = 0;
        const char* a = "LOOT ON TABLE | $"; while (*a) lootName[k++] = *a++;
        k = AppendCompactMoney(lootName, k, z.cash - z.cashCollected);
        const char* tail = z.cashTaken ? " | COLLECTED" : (IsFBIHeistZone(z) ? " | GOLD BARS" : " | CASH BUNDLES"); while (*tail) lootName[k++] = *tail++;
        lootName[k] = 0; SetBlipName(z.lootBlip, lootName);
    }
    for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
    {
        const int blip = LuxuryCarBlip(z, slot);
        if (!blip) continue;
        char carName[100]; int k = 0;
        const char* a = LuxuryCarTaken(z, slot) ? "VEHICLE CLAIMED | " : "VALUABLE VEHICLE | "; while (*a) carName[k++] = *a++;
        const char* modelName = z.luxuryCarModels[slot];
        const char* label = modelName ? GetLuxuryVehicleDisplayName(modelName) : z.vehicleLabel;
        p = label; while (*p && k < 80) carName[k++] = *p++;
        const char* price = " | $"; while (*price && k < 90) carName[k++] = *price++;
        const int modelOffer = GetLuxurySaleOfferForModelName(modelName);
        k = AppendCompactMoney(carName, k, modelOffer > 0 ? modelOffer : z.vehicleValue);
        carName[k] = 0; SetBlipName(blip, carName);
    }
}

static void ResetZoneForRespawn(Zone& z);

// Cooldown changes only the overlay opacity. Shape dimensions, zone colour,
// activation geometry and every NPC/asset spawn boundary remain untouched.
static void ApplyZoneCooldownAppearance(Zone& z)
{
    const BOOL cooling = z.cooldownMinutesRemaining > 0;
    const int normalAreaAlpha = IsFBIHeistZone(z) ? 242 : 178;
    const int normalRadarAlpha = IsFBIHeistZone(z) ? 158 : 92;
    const int areaAlpha = cooling ? ZONE_COOLDOWN_AREA_ALPHA : normalAreaAlpha;
    const int radarAlpha = cooling ? ZONE_COOLDOWN_RADAR_ALPHA : normalRadarAlpha;

    if (z.areaBlip) Native(H_SET_BLIP_ALPHA, z.areaBlip, areaAlpha);
    for (int part = 0; part < MAX_ZONE_SHAPE_PARTS - 1; ++part)
        if (z.areaExtraBlips[part]) Native(H_SET_BLIP_ALPHA, z.areaExtraBlips[part], areaAlpha);

    if (z.radarAreaBlip) Native(H_SET_BLIP_ALPHA, z.radarAreaBlip, radarAlpha);
    for (int part = 0; part < MAX_ZONE_SHAPE_PARTS - 1; ++part)
        if (z.radarAreaExtraBlips[part]) Native(H_SET_BLIP_ALPHA, z.radarAreaExtraBlips[part], radarAlpha);
}

static void StartZoneCooldown(Zone& z)
{
    if (z.cooldownMinutesRemaining > 0) return;
    z.cooldownMinutesRemaining = ZONE_COOLDOWN_GAME_MINUTES;
    z.cooldownLastClockMinute = ClockMinuteOfDay();
    z.needsRespawn = 1; // persisted even if the game closes while this sector is cooling
    ApplyZoneCooldownAppearance(z);
    UpdateMapLabels(z);
    char message[200]; int n = 0;
    n = AppendLiteral(message, n, z.gangName, 150);
    n = AppendLiteral(message, n, " | AREA CLOSED FOR 5 IN-GAME HOURS", 198);
    message[n] = 0;
    Notify(message, 6500, TRUE);
    SaveProgress();
}

static void UpdateZoneCooldowns()
{
    const DWORD now = GameTimer();
    if ((INT32)(now - g_nextCooldownSampleAt) < 0) return;
    g_nextCooldownSampleAt = now + 1000;
    const int currentMinute = ClockMinuteOfDay();
    BOOL changed = FALSE;
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        Zone& z = g_zones[i];
        if (z.cooldownMinutesRemaining <= 0) continue;
        int delta = currentMinute - z.cooldownLastClockMinute;
        if (delta < 0)
        {
            // Treat only a genuine late-night -> early-morning transition as
            // midnight. Scripted clock rewinds (missions/character changes)
            // must not instantly complete a five-hour territory cooldown.
            if (z.cooldownLastClockMinute >= 20 * 60 && currentMinute <= 4 * 60)
                delta += 1440;
            else
            {
                z.cooldownLastClockMinute = currentMinute;
                changed = TRUE;
                continue; // clock moved backwards; keep the remaining cooldown
            }
        }
        if (delta > 0)
        {
            // A large forward jump (e.g. sleeping) is enough to finish a
            // five-hour cooldown, but a backward jump is never treated as one.
            if (delta > 720) delta = ZONE_COOLDOWN_GAME_MINUTES;
            z.cooldownMinutesRemaining -= delta;
            if (z.cooldownMinutesRemaining < 0) z.cooldownMinutesRemaining = 0;
            z.cooldownLastClockMinute = currentMinute;
            changed = TRUE;
            if (z.cooldownMinutesRemaining == 0)
            {
                if (g_bandHeat[i] > 0) --g_bandHeat[i];
                // The territory becomes visually active again as soon as its
                // five in-game hours expire; world assets respawn on approach.
                ApplyZoneCooldownAppearance(z);
                // Do not announce a world respawn here: objects and NPCs are
                // streamed only when the player approaches this territory.
                // Keep the pending flag durable until BeginZone actually
                // resets the state and starts creating the scene assets.
                z.needsRespawn = 1;
            }
            UpdateMapLabels(z);
        }
    }
    if (changed) SaveProgress();
}

static int FindCoolingZoneNearPlayer(Vec3 playerPos)
{
    int best = -1; float bestD2 = 1.0e30f;
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        if (g_zones[i].cooldownMinutesRemaining <= 0) continue;
        const float d2 = ZoneEdgeDistanceSq(g_zones[i], playerPos);
        if (d2 < bestD2) { bestD2 = d2; best = i; }
    }
    return bestD2 <= 82.0f * 82.0f ? best : -1;
}

static int LoadModel(const char* modelName)
{
    // Nonblocking loader retained for pedestrians and lightweight ambient assets.
    const UINT32 model = Joaat(modelName);
    if (!Native(H_IS_MODEL_IN_CDIMAGE, model) || !Native(H_IS_MODEL_VALID, model)) return 0;
    if (Native(H_HAS_MODEL_LOADED, model)) return (int)model;
    Native(H_REQUEST_MODEL, model);
    return Native(H_HAS_MODEL_LOADED, model) ? (int)model : 0;
}

static int LoadModelReady(const char* modelName, DWORD /*timeoutMs*/)
{
    // Teleport-safe, cooperative streaming: request once per asset pass and
    // return immediately if the model is not resident yet. PreloadZoneAssets
    // starts requests on approach; CreateLootTableAndCar retries every asset
    // tick until HAS_MODEL_LOADED becomes true. Never spin/wait inside zone entry.
    const UINT32 model = Joaat(modelName);
    if (!Native(H_IS_MODEL_IN_CDIMAGE, model) || !Native(H_IS_MODEL_VALID, model))
        return 0;
    if (Native(H_HAS_MODEL_LOADED, model)) return (int)model;
    Native(H_REQUEST_MODEL, model);
    return Native(H_HAS_MODEL_LOADED, model) ? (int)model : 0;
}

static void CreateMapBlips(Zone& z)
{
    // Territory silhouettes and gang emblems are pause-map-only. The engine's
    // AREA blip uses the same HUD/radar channel as its edge marker; display 3
    // removes those dots completely while retaining the full coloured footprint
    // and the symbolic gang icon in the pause map.
    // Keep the federal overlay visually compact as well as reducing its actual boundary.
    // Other zones retain the existing pause-map scale for continuity.
    const float mapScale = IsFBIHeistZone(z) ? 1.30f : 1.85f;
    for (int part = 0; part < MAX_ZONE_SHAPE_PARTS; ++part)
    {
        if (z.shapeWidth[part] <= 0.0f || z.shapeHeight[part] <= 0.0f) continue;
        Vec3 partCenter = ZoneLocalToWorld(z,
            z.shapeOffsetX[part] * mapScale, z.shapeOffsetY[part] * mapScale);
        int blip = (int)Native(H_ADD_BLIP_FOR_AREA, partCenter.x, partCenter.y, z.center.z,
            z.shapeWidth[part] * mapScale, z.shapeHeight[part] * mapScale);
        if (!blip) continue;
        Native(H_SET_BLIP_COLOUR, blip, z.colour);
        Native(H_SET_BLIP_ALPHA, blip, z.cooldownMinutesRemaining > 0 ? ZONE_COOLDOWN_AREA_ALPHA : (IsFBIHeistZone(z) ? 242 : 178));
        Native(H_SET_BLIP_ROTATION, blip, z.areaRotation);
        Native(H_SET_BLIP_DISPLAY, blip, 3); // full territory shape on pause map only; no minimap dots
        if (part == 0) z.areaBlip = blip;
        else z.areaExtraBlips[part - 1] = blip;

        // Dedicated radar silhouette. Display 5 is minimap-only; no emblem,
        // loot marker or vehicle marker is ever routed to the HUD minimap.
        int radarBlip = (int)Native(H_ADD_BLIP_FOR_AREA, partCenter.x, partCenter.y, z.center.z,
            z.shapeWidth[part], z.shapeHeight[part]);
        if (radarBlip)
        {
            Native(H_SET_BLIP_COLOUR, radarBlip, z.colour);
            Native(H_SET_BLIP_ALPHA, radarBlip, z.cooldownMinutesRemaining > 0 ? ZONE_COOLDOWN_RADAR_ALPHA : (IsFBIHeistZone(z) ? 158 : 92));
            Native(H_SET_BLIP_ROTATION, radarBlip, z.areaRotation);
            Native(H_SET_BLIP_DISPLAY, radarBlip, 0); // enabled only by proximity policy in the main loop
            Native(H_SET_BLIP_AS_SHORT_RANGE, radarBlip, true);
            if (part == 0) z.radarAreaBlip = radarBlip;
            else z.radarAreaExtraBlips[part - 1] = radarBlip;
        }
    }

    // One symbolic gang emblem per territory on the pause map. The coloured
    // territory overlay may appear on radar only at short range; no emblem or
    // money/car objective point is drawn on the player HUD.
    z.infoBlip = (int)Native(H_ADD_BLIP_FOR_COORD, z.center.x, z.center.y, z.center.z);
    if (z.infoBlip)
    {
        Native(H_SET_BLIP_SPRITE, z.infoBlip, 268); // Gang Highlight
        Native(H_SET_BLIP_COLOUR, z.infoBlip, z.colour);
        Native(H_SET_BLIP_SCALE, z.infoBlip, 0.58f);
        Native(H_SET_BLIP_DISPLAY, z.infoBlip, 3);
        Native(H_SET_BLIP_AS_SHORT_RANGE, z.infoBlip, false);
        SetBlipName(z.infoBlip, z.gangName);
    }
    z.lootBlip = 0;
    z.carBlip = 0;
    ApplyZoneCooldownAppearance(z);
    UpdateMapLabels(z);
}

static void CreateLocalObjectiveBlips(Zone& z)
{
    // Individual money/car objective icons are pause-map-only (display 3).
    // All interactions continue to use world coordinates and physical proximity.
    if (!z.cashTaken && !z.lootBlip)
    {
        int firstTable = -1;
        for (int t = 0; t < CashTablesForZone(z); ++t)
            if (EntityExists(CashTableHandle(z, t))) { firstTable = t; break; }
        if (firstTable >= 0)
        {
        const Vec3 p = z.cashTablePositions[firstTable];
        z.lootBlip = (int)Native(H_ADD_BLIP_FOR_COORD, p.x, p.y, p.z);
        if (z.lootBlip)
        {
            Native(H_SET_BLIP_SPRITE, z.lootBlip, 434);
            Native(H_SET_BLIP_COLOUR, z.lootBlip, z.colour);
            Native(H_SET_BLIP_SCALE, z.lootBlip, 0.64f);
            Native(H_SET_BLIP_DISPLAY, z.lootBlip, 3); // pause map only; never place a point on the player radar
            Native(H_SET_BLIP_AS_SHORT_RANGE, z.lootBlip, false);
        }
        }
    }
    for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
    {
        if (LuxuryCarTaken(z, slot) || !EntityExists(LuxuryCarHandle(z, slot)) || LuxuryCarBlip(z, slot)) continue;
        const Vec3 p = z.luxuryCarPositions[slot];
        const int blip = (int)Native(H_ADD_BLIP_FOR_COORD, p.x, p.y, p.z);
        if (blip)
        {
            Native(H_SET_BLIP_SPRITE, blip, 6);
            Native(H_SET_BLIP_COLOUR, blip, 5);
            Native(H_SET_BLIP_SCALE, blip, 0.34f);
            Native(H_SET_BLIP_DISPLAY, blip, 3); // pause map only; never place a point on the player radar
            Native(H_SET_BLIP_AS_SHORT_RANGE, blip, false);
            SetLuxuryCarBlip(z, slot, blip);
        }
    }
    UpdateMapLabels(z);
}

static void EnforceBlipDisplayPolicies(Vec3 playerPos)
{
    // Keep every territory AREA blip on the pause map only. ADD_BLIP_FOR_AREA
    // draws its edge marker through the same radar channel; short-range is not
    // reliable for area blips in Legacy, so display 3 is used to remove HUD dots.
    // Gang emblems and individual targets are also pause-map-only.
    if (g_sale.blip)
    {
        Native(H_SET_BLIP_DISPLAY, g_sale.blip, 3);
        Native(H_SET_BLIP_AS_SHORT_RANGE, g_sale.blip, false);
    }
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        Zone& z = g_zones[i];
        if (z.areaBlip) Native(H_SET_BLIP_DISPLAY, z.areaBlip, 3);
        // ADD_BLIP_FOR_AREA ignores short-range rules inconsistently in Legacy.
        // Explicitly disable the radar copy outside the territory's approach radius.
        // The pause-map copy remains untouched (display 3).
        const float radarRange = (i == FBI_ZONE_INDEX) ? 180.0f : ((i == 6) ? 130.0f : 90.0f);
        const BOOL radarVisible = ZoneEdgeDistanceSq(z, playerPos) <= radarRange * radarRange;
        const int radarDisplay = radarVisible ? 5 : 0;
        if (z.radarAreaBlip)
        {
            Native(H_SET_BLIP_DISPLAY, z.radarAreaBlip, radarDisplay);
            Native(H_SET_BLIP_AS_SHORT_RANGE, z.radarAreaBlip, true);
        }
        for (int part = 0; part < MAX_ZONE_SHAPE_PARTS - 1; ++part)
        {
            if (z.areaExtraBlips[part]) Native(H_SET_BLIP_DISPLAY, z.areaExtraBlips[part], 3);
            if (z.radarAreaExtraBlips[part])
            {
                Native(H_SET_BLIP_DISPLAY, z.radarAreaExtraBlips[part], radarDisplay);
                Native(H_SET_BLIP_AS_SHORT_RANGE, z.radarAreaExtraBlips[part], true);
            }
        }
        if (z.infoBlip)
        {
            Native(H_SET_BLIP_DISPLAY, z.infoBlip, 3);
            Native(H_SET_BLIP_AS_SHORT_RANGE, z.infoBlip, false);
        }
        if (z.lootBlip)
        {
            Native(H_SET_BLIP_DISPLAY, z.lootBlip, 3);
            Native(H_SET_BLIP_AS_SHORT_RANGE, z.lootBlip, false);
        }
        if (z.carBlip)
        {
            Native(H_SET_BLIP_DISPLAY, z.carBlip, 3);
            Native(H_SET_BLIP_AS_SHORT_RANGE, z.carBlip, false);
        }
        for (int slot = 1; slot < LuxuryCarsForZone(z); ++slot)
        {
            const int blip = LuxuryCarBlip(z, slot);
            if (blip)
            {
                Native(H_SET_BLIP_DISPLAY, blip, 3);
                Native(H_SET_BLIP_AS_SHORT_RANGE, blip, false);
            }
        }
    }
}

static void LogLine(const char* message);

static void DeleteCashObjectHandle(Object& objectHandle)
{
    if (EntityExists(objectHandle)) Native(H_DELETE_OBJECT, &objectHandle);
    objectHandle = 0;
}

static void DeleteCashTablePiles(Zone& z, int tableIndex)
{
    if (tableIndex < 0 || tableIndex >= MAX_CASH_TABLES) return;
    for (int pile = 0; pile < MAX_CASH_PILES_PER_TABLE; ++pile)
    {
        DeleteCashObjectHandle(z.cashTablePiles[tableIndex][pile]);
    }
}

static BOOL CashTableHasOutstandingValue(Zone& z, int tableIndex)
{
    if (tableIndex < 0 || tableIndex >= CashTablesForZone(z)) return FALSE;
    if (z.cashTableRewardRemaining[tableIndex] == 0) return FALSE;
    if (z.cashTablePileCollectedCount[tableIndex] >= CashPilesForTable(z, tableIndex)) return FALSE;
    for (int stack = 0; stack < CASH_STACKS; ++stack)
    {
        if (CashStackCollected(z, stack)) continue;
        if (z.cashStackTableIndex[stack] == tableIndex) return TRUE;
    }
    return FALSE;
}

static BOOL CashTableHasAllPiles(const Zone& z, int tableIndex)
{
    if (tableIndex < 0 || tableIndex >= CashTablesForZone(z) || !EntityExists(CashTableHandle(z, tableIndex))) return FALSE;
    const int total = CashPilesForTable(z, tableIndex);
    const int collected = z.cashTablePileCollectedCount[tableIndex];
    if (total < 1 || total > MAX_CASH_PILES_PER_TABLE || collected < 0 || collected > total) return FALSE;
    const int remaining = total - collected;
    for (int i = 0; i < remaining; ++i)
        if (!EntityExists(z.cashTablePiles[tableIndex][i])) return FALSE;
    return TRUE;
}

static void RotateTableOffset(const Zone& z, float localX, float localY, float& worldX, float& worldY)
{
    // All table headings are cardinal (0/90/180/270), so no CRT trigonometry
    // or extra runtime dependency is needed in this native ASI.
    const int heading = (int)(z.stashHeading + 0.5f) % 360;
    switch (heading)
    {
    case 90:  worldX = -localY; worldY =  localX; break;
    case 180: worldX = -localX; worldY = -localY; break;
    case 270: worldX =  localY; worldY = -localX; break;
    default:  worldX =  localX; worldY =  localY; break;
    }
}

static void ApplyVehicleTune(Zone& z, int vehicle, BOOL featured, int styleSeed)
{
    if (!EntityExists(vehicle)) return;
    Native(H_SET_VEHICLE_MOD_KIT, vehicle, 0);

    // Body kit, performance and wheel slots are queried per vehicle, so models
    // with fewer options safely receive only the mods they actually support.
    const int zoneIndexForTune = (int)(&z - g_zones);
    const BOOL maxGangBuild = (zoneIndexForTune == 6 || zoneIndexForTune == DOMINATOR_ZONE_INDEX) && !featured;
    const BOOL maxBuild = featured || maxGangBuild;
    const int bodySlots[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 48 };
    for (int n = 0; n < 12; ++n)
    {
        const int slot = bodySlots[n];
        const int available = (int)Native(H_GET_NUM_VEHICLE_MODS, vehicle, slot);
        if (available > 0)
        {
            int choice = maxBuild ? available - 1 : (int)(FastRand() % (UINT32)available);
            Native(H_SET_VEHICLE_MOD, vehicle, slot, choice, false);
        }
    }
    const int performanceSlots[] = { 11, 12, 13, 15, 16 };
    for (int n = 0; n < 5; ++n)
    {
        const int slot = performanceSlots[n];
        const int available = (int)Native(H_GET_NUM_VEHICLE_MODS, vehicle, slot);
        if (available > 0)
        {
            int choice = maxBuild ? available - 1 : (available > 1 ? available - 1 - (int)(FastRand() % 2u) : 0);
            if (choice < 0) choice = 0;
            if (choice >= available) choice = available - 1;
            Native(H_SET_VEHICLE_MOD, vehicle, slot, choice, false);
        }
    }

    const int wheelType = maxBuild ? 7 : ((styleSeed % 3 == 0) ? 2 : ((styleSeed % 3 == 1) ? 1 : 5));
    Native(H_SET_VEHICLE_WHEEL_TYPE, vehicle, wheelType);
    const int wheelMods = (int)Native(H_GET_NUM_VEHICLE_MODS, vehicle, 23);
    if (wheelMods > 0)
        Native(H_SET_VEHICLE_MOD, vehicle, 23, maxBuild ? wheelMods - 1 : (int)(FastRand() % (UINT32)wheelMods), false);

    Native(H_TOGGLE_VEHICLE_MOD, vehicle, 18, true); // turbo
    Native(H_TOGGLE_VEHICLE_MOD, vehicle, 22, true); // xenon headlights
    Native(H_SET_VEHICLE_WINDOW_TINT, vehicle, featured ? 1 : 2);
    Native(H_SET_VEHICLE_DIRT_LEVEL, vehicle, featured ? 0.0f : 1.5f);
    Native(H_SET_VEHICLE_NUMBER_PLATE_TEXT, vehicle, featured ? "LS-VAULT" : (styleSeed % 2 ? "FAM-187" : "LS-GANG"));

    int r = 30, g = 30, b = 34;
    const int zoneIndex = (int)(&z - g_zones);
    if (zoneIndex <= 1) { r = 28; g = 88; b = 48; }        // Families green
    else if (zoneIndex == 2) { r = 222; g = 174; b = 24; } // Vagos gold
    else if (zoneIndex == 3) { r = 68; g = 68; b = 74; }  // Lost graphite
    else if (zoneIndex == 4) { r = 104; g = 35; b = 128; }// Ballas purple
    else { r = 136; g = 36; b = 28; }                     // cartel red

    if (featured)
    {
        // Native GTA V palette: metallic Classic Gold (37), pearl Race Yellow (89).
        Native(H_SET_VEHICLE_MOD_COLOR_1, vehicle, 1, 37, 89);
        Native(H_SET_VEHICLE_MOD_COLOR_2, vehicle, 1, 37);
        Native(H_SET_VEHICLE_NEON_LIGHTS_COLOUR, vehicle, 255, 184, 52);
    }
    else
    {
        if (styleSeed % 2) { r = (r + 22 > 255) ? 255 : r + 22; g = (g + 12 > 255) ? 255 : g + 12; }
        Native(H_SET_VEHICLE_CUSTOM_PRIMARY_COLOUR, vehicle, r, g, b);
        Native(H_SET_VEHICLE_CUSTOM_SECONDARY_COLOUR, vehicle, 14, 14, 18);
        Native(H_SET_VEHICLE_NEON_LIGHTS_COLOUR, vehicle, r, g, b);
    }
    for (int side = 0; side < 4; ++side)
        Native(H_SET_VEHICLE_NEON_LIGHTS_ENABLED, vehicle, side, true);
}

static void ActivateGangVehicleLights(int vehicle)
{
    if (!EntityExists(vehicle)) return;
    Native(H_SET_VEHICLE_ENGINE_ON, vehicle, true, true, false);
    Native(H_SET_VEHICLE_LIGHTS, vehicle, 2); // state 2 forces the vehicle lights on
    Native(H_SET_VEHICLE_FULLBEAM, vehicle, false); // keep regular headlights, not high beams
}

static int CreateZoneVehicle(UINT32 model, Vec3 position, float heading)
{
    int vehicle = (int)Native(H_CREATE_VEHICLE, model, position.x, position.y,
        position.z, heading, false, false);
    if (EntityExists(vehicle)) return vehicle;
    // Compatibility fallback; local/offline creation above mirrors v2.8.1.
    vehicle = (int)Native(H_CREATE_VEHICLE, model, position.x, position.y,
        position.z, heading, true, false);
    return EntityExists(vehicle) ? vehicle : 0;
}

static void CreateGangDecorationCars(Zone& z)
{
    const DWORD decorationNow = GameTimer();
    if ((INT32)(decorationNow - z.nextDecorationAttemptAt) < 0) return;
    z.nextDecorationAttemptAt = decorationNow + 900u;
    static const char* carPools[ZONE_COUNT][3] = {
        { "vigero", "buccaneer", "phoenix" },          // 0 Chamberlain Hills
        { "vigero", "buccaneer", "ruiner" },           // 1 Grove Street
        { "buccaneer", "tornado", "sabregt" },         // 2 Rancho
        { "ratloader", "ruiner", "vigero" },           // 3 La Mesa
        { "buccaneer", "vigero", "phoenix" },          // 4 Cypress Flats
        { "tornado", "phoenix", "vigero" },            // 5 Murrieta Heights
        { "dominator", "ruiner", "sabregt" },          // 6 Sandy Shores motel (original)
        { "sadler", "bison", "bobcatxl" },             // 7 Paleto lumber crew
        { "speedo", "benson", "mule" },                 // 8 Elysian Island dock crew
        { "dominator", "dominator", "dominator" },     // 9 Thomson tuner crew
        { "fbi", "fbi2", "fbi" }                       // 10 FIB federal patrol fleet
    };
    const float offsets[2][2] = {
        { -0.22f,  0.16f },
        {  0.23f, -0.17f }
    };
    for (int i = 0; i < 2; ++i)
    {
        if (EntityExists(z.decorCarHandles[i])) continue;
        if (!z.decorModelNames[i])
        {
            const int zoneIndex = (int)(&z - g_zones);
            z.decorModelNames[i] = (zoneIndex == 6 || zoneIndex == DOMINATOR_ZONE_INDEX || zoneIndex == FBI_ZONE_INDEX)
                ? carPools[zoneIndex][i] // preserve the motel pair and the tuner crew's Dominators
                : carPools[zoneIndex][FastRand() % 3u];
        }
        const char* modelName = z.decorModelNames[i];
        int model = LoadModelReady(modelName, 1400u);
        if (!model) continue;
        const int zoneIndex = (int)(&z - g_zones);
        Vec3 desired{};
        if (zoneIndex == 6)
            desired = ZoneLocalToWorld(z, i == 0 ? -23.0f : 23.0f, -39.0f);
        else if (zoneIndex == 7)
            desired = ZoneLocalToWorld(z, i == 0 ? -32.0f : 32.0f, -12.0f);
        else if (zoneIndex == 8)
            desired = ZoneLocalToWorld(z, i == 0 ? -42.0f : 42.0f, -10.0f);
        else if (zoneIndex == DOMINATOR_ZONE_INDEX)
            desired = ZoneLocalToWorld(z, i == 0 ? -36.0f : 36.0f, 40.0f);
        else if (IsFBIHeistZone(z))
            desired = ZoneLocalToWorld(z, i == 0 ? -34.0f : 34.0f, -20.0f);
        else
            desired = ZoneLocalToWorld(z, z.areaWidth * offsets[i][0], z.areaHeight * offsets[i][1]);
        if (DistSq(desired, z.stashPos) < 13.0f * 13.0f)
        {
            if (zoneIndex == DOMINATOR_ZONE_INDEX)
                desired = ZoneLocalToWorld(z, i == 0 ? -36.0f : 36.0f, 40.0f);
            else if (IsFBIHeistZone(z))
                desired = ZoneLocalToWorld(z, i == 0 ? -34.0f : 34.0f, -20.0f);
            else
                desired = ZoneLocalToWorld(z, z.areaWidth * (i == 0 ? 0.25f : -0.25f), z.areaHeight * (i == 0 ? -0.20f : 0.20f));
        }
        Vec3 pos{};
        if (!FindSafeVehicleParkingSpot(z, desired, 0, pos, zoneIndex == DOMINATOR_ZONE_INDEX))
        {
            if (IsNewCompoundZone(z))
            {
                // A rejected compound parking point must not be used raw: it
                // could put a patrol car on the road or outside the property.
                Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
                continue; // independent 900ms retry after the yard streams
            }
            float ground = desired.z;
            if (TryGroundZForAssets(desired.x, desired.y, desired.z, ground)) pos.z = ground + 0.20f;
            else pos = Vec3{desired.x, desired.y, desired.z + 0.35f};
            pos.x = desired.x; pos.y = desired.y;
            Native(H_REQUEST_COLLISION_AT_COORD, pos.x, pos.y, pos.z + 5.0f);
        }
        const float heading = z.stashHeading + (i == 0 ? 90.0f : 270.0f);
        int car = CreateZoneVehicle((UINT32)model, pos, heading);
        if (EntityExists(car))
        {
            Native(H_SET_ENTITY_HEADING, car, heading);
            Native(H_SET_VEHICLE_ON_GROUND_PROPERLY, car);
            WaitMs(0); // allow the requested collision sector to resolve
            Native(H_SET_VEHICLE_ON_GROUND_PROPERLY, car);
            const BOOL upsideDown = Native(H_IS_ENTITY_UPSIDEDOWN, car) != 0;
            if (upsideDown)
            {
                Native(H_DELETE_ENTITY, &car);
                car = 0;
            }
            else
            {
                Native(H_SET_VEHICLE_DOORS_LOCKED, car, 1);
                Native(H_SET_VEHICLE_ENGINE_ON, car, false, true, false);
                Native(H_SET_ENTITY_AS_MISSION_ENTITY, car, true, true);
                if (IsFBIHeistZone(z))
                {
                    // The fbi/fbi2 base-game models retain their federal paint and lighting.
                    Native(H_SET_VEHICLE_NUMBER_PLATE_TEXT, car, i == 0 ? "FIB-UNIT1" : "FIB-UNIT2");
                    Native(H_SET_VEHICLE_WINDOW_TINT, car, 1);
                }
                else
                {
                    ApplyVehicleTune(z, car, false, i + (int)(FastRand() % 11u));
                    ActivateGangVehicleLights(car);
                }
                z.decorCarHandles[i] = car;
            }
        }
        Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
    }
}

static void CreateFBIHelicopter(Zone& z)
{
    if (!IsFBIHeistZone(z) || EntityExists(z.fbiHelicopterHandle)) return;
    const DWORD now = GameTimer();
    if ((INT32)(now - z.nextFbiHelicopterAttemptAt) < 0) return;
    z.nextFbiHelicopterAttemptAt = now + 1800u;

    const int model = LoadModelReady("polmav", 1200u);
    if (!model)
    {
        Native(H_REQUEST_MODEL, Joaat("polmav"));
        return;
    }

    // Compact outdoor pad beside the farmhouse/loot area; candidates stay inside
    // the federal yard, clear the access road and leave rotor clearance around the loot.
    static const float padOffsets[13][2] = {
        {0.0f,0.0f}, {-3.5f,0.0f}, {3.5f,0.0f}, {0.0f,-3.5f}, {0.0f,3.5f},
        {-6.0f,-3.0f}, {6.0f,-3.0f}, {-6.0f,3.0f}, {6.0f,3.0f},
        {-9.0f,0.0f}, {9.0f,0.0f}, {0.0f,-7.0f}, {0.0f,7.0f}
    };
    BOOL spawned = FALSE;
    for (int i = 0; i < 13; ++i)
    {
        const Vec3 candidate = ZoneLocalToWorld(z, padOffsets[i][0], 25.0f + padOffsets[i][1]);
        if (ZoneEdgeDistanceSq(z, candidate) > 0.25f) continue;
        if (IsRoadUnsafeYardPoint(z, candidate, 6.0f)) continue;
        if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, candidate.z) != 0) continue;

        float ground = z.stashPos.z;
        if (!TryGroundZForYardAsset(z, candidate.x, candidate.y, z.stashPos.z, ground)) continue;
        if (AbsFloat(ground - z.stashPos.z) > PrivateYardGroundTolerance(z)) continue;
        if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, ground) != 0) continue;

        float verifiedGround = ground;
        NativeVector3Out normal{};
        UINT64 normalArgs[] = { Pack(candidate.x), Pack(candidate.y), Pack(ground + 2.5f), Pack(&verifiedGround), Pack(&normal) };
        if (NBool(H_GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD, normalArgs, 5))
        {
            const Vec3 n = ToVec3(normal);
            if (FiniteWorldValue(n.z) && n.z < 0.88f) continue;
            if (FiniteWorldValue(verifiedGround) && AbsFloat(verifiedGround - ground) > 1.2f) continue;
        }

        // Leave a rotor-safe ring around all objectives and the federal patrol cars.
        BOOL crowded = FALSE;
        for (int t = 0; t < CashTablesForZone(z); ++t)
        {
            const int table = CashTableHandle(z, t);
            if (!EntityExists(table)) continue;
            if (DistSq(candidate, EntityCoords(table)) < 13.0f * 13.0f) { crowded = TRUE; break; }
        }
        if (crowded) continue;
        for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
        {
            const int car = LuxuryCarHandle(z, slot);
            if (EntityExists(car) && DistSq(candidate, EntityCoords(car)) < 15.0f * 15.0f)
            { crowded = TRUE; break; }
        }
        if (crowded) continue;
        for (int slot = 0; slot < 2; ++slot)
        {
            const int car = z.decorCarHandles[slot];
            if (EntityExists(car) && DistSq(candidate, EntityCoords(car)) < 13.0f * 13.0f)
            { crowded = TRUE; break; }
        }
        if (crowded) continue;
        for (int pedIndex = 0; pedIndex < z.spawnedCount; ++pedIndex)
        {
            const int ped = z.peds[pedIndex];
            if (EntityExists(ped) && DistSq(candidate, EntityCoords(ped)) < 10.0f * 10.0f)
            { crowded = TRUE; break; }
        }
        if (crowded) continue;

        // Query a small clear pad for pedestrians/vehicles without treating the
        // whole nearby building footprint as a reason to reject the landing area.
        UINT64 occupiedArgs[] = {
            Pack(candidate.x), Pack(candidate.y), Pack(ground + 0.75f), Pack(3.8f),
            Pack(false), Pack(true), Pack(false), Pack(false), Pack(false), Pack(0), Pack(false)
        };
        if (NBool(H_IS_POSITION_OCCUPIED, occupiedArgs, 11)) continue;

        Vec3 parked = candidate;
        parked.z = ground + 0.35f;
        Native(H_REQUEST_COLLISION_AT_COORD, parked.x, parked.y, parked.z + 12.0f);
        int helicopter = CreateZoneVehicle((UINT32)model, parked, z.stashHeading + 90.0f);
        if (!EntityExists(helicopter)) continue;
        Native(H_SET_ENTITY_HEADING, helicopter, z.stashHeading + 90.0f);
        Native(H_SET_VEHICLE_ON_GROUND_PROPERLY, helicopter);
        WaitMs(0);
        Native(H_SET_VEHICLE_ON_GROUND_PROPERLY, helicopter);
        if (Native(H_IS_ENTITY_UPSIDEDOWN, helicopter) != 0)
        {
            Native(H_DELETE_ENTITY, &helicopter);
            continue;
        }
        Native(H_SET_VEHICLE_DOORS_LOCKED, helicopter, 2);
        Native(H_SET_VEHICLE_ENGINE_ON, helicopter, false, true, false);
        Native(H_SET_VEHICLE_NUMBER_PLATE_TEXT, helicopter, "FIB-AIR1");
        Native(H_SET_ENTITY_AS_MISSION_ENTITY, helicopter, true, true);
        Native(H_FREEZE_ENTITY_POSITION, helicopter, true);
        z.fbiHelicopterHandle = helicopter;
        LogLine("FIB asset: Police Maverick placed on the private farm landing pad.");
        spawned = TRUE;
        break;
    }
    Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
    if (!spawned && (INT32)(GameTimer() - z.nextAssetDiagnosticAt) >= 0)
    {
        LogLine("FIB asset retry: no safe outdoor helicopter pad resolved yet; will retry inside the farm yard.");
        z.nextAssetDiagnosticAt = GameTimer() + 9000u;
    }
}

static int CreateZoneObject(UINT32 model, Vec3 position)
{
    int object = (int)Native(H_CREATE_OBJECT, model, position.x, position.y, position.z,
        false, false, false);
    if (EntityExists(object)) return object;
    // Fallback for unusual ScriptHookV/Legacy sessions that reject local object
    // creation for a DLC prop. Keep the known-good offline mode first.
    object = (int)Native(H_CREATE_OBJECT, model, position.x, position.y, position.z,
        true, false, false);
    return EntityExists(object) ? object : 0;
}

static BOOL EnsureCashTrolleyBase(Zone& z, int tableIndex, Vec3 desiredPosition)
{
    if (tableIndex < 0 || tableIndex >= CashTablesForZone(z)) return FALSE;
    const UINT32 emptyHash = Joaat("hei_prop_hei_cash_trolly_03");
    const int current = CashTableHandle(z, tableIndex);
    const UINT32 currentHash = EntityExists(current) ? (UINT32)Native(H_GET_ENTITY_MODEL, current) : 0u;

    // Never move a trolley underneath an active synchronized pickup scene.
    if (EntityExists(current) && z.lootGrabPending && z.lootGrabTableIndex == tableIndex)
        return currentHash == emptyHash;

    Vec3 position = EntityExists(current) ? EntityCoords(current) : desiredPosition;
    if (!FiniteWorldValue(position.x) || !FiniteWorldValue(position.y) || !FiniteWorldValue(position.z))
        position = CashTablePosition(z, tableIndex);

    // Teleports can put the player inside a zone before the floor collision is
    // streamed. Request the exact trolley sector and wait for a real ground hit;
    // a guessed Z value is never accepted for a cash trolley.
    Native(H_REQUEST_COLLISION_AT_COORD, position.x, position.y, position.z + 35.0f);
    Native(H_REQUEST_COLLISION_AT_COORD, position.x, position.y, z.stashPos.z + 35.0f);
    float ground = z.stashPos.z;
    // TryGroundZForAssets probes from above the streamed area as well as the
    // authored elevation. This avoids a permanent miss when teleporting into a
    // sector whose terrain height differs slightly from the zone anchor.
    if (!TryGroundZForYardAsset(z, position.x, position.y, z.stashPos.z, ground)) return FALSE;
    if (IsNewCompoundZone(z) && AbsFloat(ground - z.stashPos.z) > PrivateYardGroundTolerance(z)) return FALSE;
    if (IsNewCompoundZone(z) && (ZoneEdgeDistanceSq(z, position) > 0.25f ||
        !ThomsonInnerYardPoint(z, position) || IsRoadUnsafeYardPoint(z, position, 0.0f) ||
        Native(H_GET_INTERIOR_AT_COORDS, position.x, position.y, ground) != 0)) return FALSE;
    position.z = ground + 0.04f;

    if (EntityExists(current) && currentHash == emptyHash)
    {
        const Vec3 before = EntityCoords(current);
        Native(H_FREEZE_ENTITY_POSITION, current, false);
        Native(H_SET_ENTITY_HEADING, current, z.stashHeading);
        Native(H_PLACE_OBJECT_ON_GROUND_PROPERLY, current);
        WaitMs(0);
        Native(H_SET_ENTITY_COLLISION, current, true, true);
        Native(H_FREEZE_ENTITY_POSITION, current, true);
        const Vec3 settled = EntityCoords(current);
        // Cash piles are world-space props. If the trolley's transform changes
        // after collision streaming, discard those old coordinates and rebuild
        // them on the next pass rather than leaving bundles floating in air.
        if (DistSq(before, settled) > 0.0025f)
            DeleteCashTablePiles(z, tableIndex);
        z.cashTablePositions[tableIndex] = settled;
        z.cashTrolleyReplacePending[tableIndex] = 0;
        return TRUE;
    }

    z.cashTrolleyDesiredEmpty[tableIndex] = 1;
    z.cashTrolleyReplacePending[tableIndex] = 1;
    const int model = LoadModelReady("hei_prop_hei_cash_trolly_03", 0u);
    if (!model)
    {
        Native(H_REQUEST_MODEL, emptyHash);
        return FALSE;
    }

    const int replacement = CreateZoneObject((UINT32)model, position);
    if (!EntityExists(replacement))
    {
        Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
        return FALSE;
    }

    Native(H_SET_ENTITY_HEADING, replacement, z.stashHeading);
    Native(H_PLACE_OBJECT_ON_GROUND_PROPERLY, replacement);
    WaitMs(0);
    Native(H_SET_ENTITY_COLLISION, replacement, true, true);
    Native(H_SET_ENTITY_AS_MISSION_ENTITY, replacement, true, true);
    Native(H_FREEZE_ENTITY_POSITION, replacement, true);
    Native(H_SET_ENTITY_VISIBLE, replacement, true, false);

    // A replacement always invalidates the old pile layout.
    DeleteCashTablePiles(z, tableIndex);
    z.cashTableObjects[tableIndex] = replacement;
    z.cashTablePositions[tableIndex] = EntityCoords(replacement);
    if (tableIndex == 0) z.cashTableObject = replacement;
    if (EntityExists(current) && current != replacement)
    {
        int old = current;
        Native(H_DELETE_ENTITY, &old);
    }
    z.cashTrolleyReplacePending[tableIndex] = 0;
    Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
    return TRUE;
}

static BOOL GetModelDimensions(UINT32 modelHash, Vec3& minimum, Vec3& maximum)
{
    // GET_MODEL_DIMENSIONS writes GTA's 0x18-byte Vector3 ABI (three 64-bit
    // slots). Never pass the mod's packed 12-byte Vec3 directly as an output
    // pointer, because the native would overwrite adjacent stack data.
    NativeVector3Out minimumNative{};
    NativeVector3Out maximumNative{};
    Native(H_GET_MODEL_DIMENSIONS, modelHash, &minimumNative, &maximumNative);
    minimum = ToVec3(minimumNative);
    maximum = ToVec3(maximumNative);
    return FiniteWorldValue(minimum.x) && FiniteWorldValue(minimum.y) && FiniteWorldValue(minimum.z) &&
        FiniteWorldValue(maximum.x) && FiniteWorldValue(maximum.y) && FiniteWorldValue(maximum.z) &&
        maximum.z > minimum.z;
}

static BOOL EnsureCashTablePiles(Zone& z, int tableIndex)
{
    if (tableIndex < 0 || tableIndex >= CashTablesForZone(z) || !CashTableHasOutstandingValue(z, tableIndex))
        return FALSE;
    const int trolley = CashTableHandle(z, tableIndex);
    if (!EntityExists(trolley)) return FALSE;

    // A valid handle does not guarantee the collision sector is resident after
    // a teleport. Do not calculate or create world-space money until the ground
    // directly below this exact trolley position is queryable.
    const Vec3 trolleyPosition = EntityCoords(trolley);
    Native(H_REQUEST_COLLISION_AT_COORD, trolleyPosition.x, trolleyPosition.y, trolleyPosition.z + 35.0f);
    Native(H_REQUEST_COLLISION_AT_COORD, trolleyPosition.x, trolleyPosition.y, z.stashPos.z + 35.0f);
    float verifiedGround = z.stashPos.z;
    if (!TryGroundZForYardAsset(z, trolleyPosition.x, trolleyPosition.y, z.stashPos.z, verifiedGround)) return FALSE;

    const int totalPiles = CashPilesForTable(z, tableIndex);
    const int collectedPiles = z.cashTablePileCollectedCount[tableIndex];
    if (totalPiles < 1 || totalPiles > MAX_CASH_PILES_PER_TABLE || collectedPiles < 0 || collectedPiles > totalPiles)
        return FALSE;
    const int pileCount = totalPiles - collectedPiles;
    if (pileCount <= 0) return FALSE;

    const char* pileModelName = LootPileModelName(z);
    const UINT32 pileHash = Joaat(pileModelName);
    const int pileModel = LoadModelReady(pileModelName, 0u);
    if (!pileModel)
    {
        Native(H_REQUEST_MODEL, pileHash);
        return FALSE;
    }

    Vec3 trolleyMin{}, trolleyMax{};
    const UINT32 trolleyModelHash = (UINT32)Native(H_GET_ENTITY_MODEL, trolley);
    float traySurfaceZ = 0.875f; // safe authored fallback if model dimensions are unavailable
    if (GetModelDimensions(trolleyModelHash, trolleyMin, trolleyMax))
        traySurfaceZ = trolleyMax.z - 0.045f;
    if (!FiniteWorldValue(traySurfaceZ) || traySurfaceZ < 0.20f || traySurfaceZ > 2.0f)
        traySurfaceZ = 0.875f;

    // Match the ScriptHookVDotNet reference: 3x4 first level, second level only for red.
    const int columns = 3;
    const int firstLayerCapacity = 12;
    const float startX = -0.21f;
    const float startY = -0.32f;
    const float spacingX = 0.21f;
    const float spacingY = 0.21f;
    const float layerHeight = 0.052f;
    for (int i = 0; i < pileCount; ++i)
    {
        if (EntityExists(z.cashTablePiles[tableIndex][i])) continue;
        const int layer = i / firstLayerCapacity;
        const int indexInLayer = i % firstLayerCapacity;
        const int row = indexInLayer / columns;
        const int col = indexInLayer % columns;
        const float localX = startX + (float)col * spacingX;
        const float localY = startY + (float)row * spacingY;
        const float localZ = traySurfaceZ + (float)layer * layerHeight;
        UINT64 offsetArgs[] = { Pack(trolley), Pack(localX), Pack(localY), Pack(localZ) };
        const Vec3 world = NativeVec3(H_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS, offsetArgs, 4);
        if (!FiniteWorldValue(world.x) || !FiniteWorldValue(world.y) || !FiniteWorldValue(world.z)) continue;

        const int pile = CreateZoneObject((UINT32)pileModel, world);
        if (!EntityExists(pile)) continue;
        Native(H_SET_ENTITY_HEADING, pile, z.stashHeading + 90.0f);
        Native(H_SET_ENTITY_AS_MISSION_ENTITY, pile, true, true);
        // The reference heist props are positioned as stable individual bundles;
        // they are intentionally frozen with collision disabled so they stay on the tray.
        Native(H_SET_ENTITY_COLLISION, pile, false, false);
        Native(H_FREEZE_ENTITY_POSITION, pile, true);
        Native(H_SET_ENTITY_VISIBLE, pile, true, false);
        z.cashTablePiles[tableIndex][i] = pile;
    }
    Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)pileModel);
    return CashTableHasAllPiles(z, tableIndex);
}

static void CreateLootTableAndCar(Zone& z)
{
    const int tableCount = CashTablesForZone(z);
    static const float tableNudges[13][2] = {
        { 0.0f, 0.0f }, { 2.2f, 0.0f }, { -2.2f, 0.0f }, { 0.0f, 2.2f }, { 0.0f, -2.2f },
        { 1.8f, 1.8f }, { -1.8f, 1.8f }, { 1.8f, -1.8f }, { -1.8f, -1.8f },
        { 4.0f, 0.0f }, { -4.0f, 0.0f }, { 0.0f, 4.0f }, { 0.0f, -4.0f }
    };

    // Every loot position uses the empty Rockstar trolley as a static base.
    // Physical cash is supplied only by separate hei_prop_heist_cash_pile objects.
    // Request the real floor collision before each trolley is created or
    // reconciled. A failed ground probe simply defers this table to the next
    // world tick; no guessed-height trolley or cash bundles are spawned.
    Native(H_REQUEST_MODEL, Joaat("hei_prop_hei_cash_trolly_03"));
    Native(H_REQUEST_MODEL, Joaat(LootPileModelName(z)));
    for (int t = 0; t < tableCount; ++t)
    {
        Vec3 desired = CashTablePosition(z, t);
        const int existingTable = CashTableHandle(z, t);
        if (EntityExists(existingTable))
        {
            const Vec3 existingPosition = EntityCoords(existingTable);
            const BOOL invalidYardPlacement = IsNewCompoundZone(z) &&
                (ZoneEdgeDistanceSq(z, existingPosition) > 0.25f ||
                 !ThomsonInnerYardPoint(z, existingPosition) ||
                 IsRoadUnsafeYardPoint(z, existingPosition, 6.0f) ||
                 Native(H_GET_INTERIOR_AT_COORDS, existingPosition.x, existingPosition.y, existingPosition.z) != 0);
            if (invalidYardPlacement && !(z.lootGrabPending && z.lootGrabTableIndex == t))
            {
                // Preserve table progress/reward ledger but rebuild the physical
                // trolley at a verified in-yard point. Already collected cash is
                // stored separately and is not reset by this relocation.
                DeleteCashTablePiles(z, t);
                int oldTable = existingTable;
                Native(H_DELETE_ENTITY, &oldTable);
                z.cashTableObjects[t] = 0;
                if (t == 0) z.cashTableObject = 0;
            }
            else
            {
                desired = existingPosition;
            }
        }
        if (!EntityExists(CashTableHandle(z, t)))
        {
            float offX = 0.0f, offY = 0.0f;
            RotateTableOffset(z, tableNudges[t % 13][0], tableNudges[t % 13][1], offX, offY);
            desired.x += offX; desired.y += offY;
            Vec3 safeTable{};
            if (!FindSafeCashTableSpot(z, t, desired, safeTable)) continue;
            desired = safeTable;
        }

        Native(H_REQUEST_COLLISION_AT_COORD, desired.x, desired.y, desired.z + 35.0f);
        Native(H_REQUEST_COLLISION_AT_COORD, desired.x, desired.y, z.stashPos.z + 35.0f);
        if (!EnsureCashTrolleyBase(z, t, desired)) continue;
    }
    z.cashTableObject = z.cashTableObjects[0];

    if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX)
    {
        int tablesReady = 0;
        for (int t = 0; t < tableCount; ++t) if (EntityExists(CashTableHandle(z, t))) ++tablesReady;
        if (tablesReady == 0)
        {
            const DWORD diagnosticNow = GameTimer();
            if ((INT32)(diagnosticNow - z.nextAssetDiagnosticAt) >= 0)
            {
                LogLine("THOMSON DIAGNOSTIC: no cash trolley has resolved yet; the yard solver is retrying ground/collision candidates.");
                z.nextAssetDiagnosticAt = diagnosticNow + 9000u;
            }
        }
    }

    // Preserve the existing 30-slice save/reward mapping across each territory's
    // physical trolley count. Each trolley's individual pile count is tier-based.
    for (int i = 0; i < CASH_STACKS; ++i)
        if (!CashStackCollected(z, i)) ResolveCashTableForStack(z, i);

    for (int t = 0; t < tableCount; ++t)
    {
        if (!CashTableHasOutstandingValue(z, t))
        {
            DeleteCashTablePiles(z, t);
            continue;
        }
        // While the player is in a synchronized grab transaction, missing pile
        // handles are intentional: never respawn the cash being put into the bag.
        if (z.lootGrabPending && z.lootGrabTableIndex == t) continue;
        if (!EntityExists(CashTableHandle(z, t))) continue;
        if (!CashTableHasAllPiles(z, t)) EnsureCashTablePiles(z, t);
    }

    // Band-owned vehicles retry independently of the luxury-car timer, but
    // after tables exist so the parking solver can keep them clear of the loot.
    CreateGangDecorationCars(z);
    // Federal patrol helicopter is a separate static asset, never a sale objective.
    if (IsFBIHeistZone(z)) CreateFBIHelicopter(z);
    if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX)
    {
        int sellCarsReady = 0;
        for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot) if (EntityExists(LuxuryCarHandle(z, slot))) ++sellCarsReady;
        int decorCarsReady = 0;
        for (int slot = 0; slot < 2; ++slot) if (EntityExists(z.decorCarHandles[slot])) ++decorCarsReady;
        if (sellCarsReady == 0 && decorCarsReady == 0)
        {
            const DWORD diagnosticNow = GameTimer();
            if ((INT32)(diagnosticNow - z.nextAssetDiagnosticAt) >= 0)
            {
                LogLine("THOMSON DIAGNOSTIC: no vehicles resolved yet; safe in-yard parking candidates remain queued for retry.");
                z.nextAssetDiagnosticAt = diagnosticNow + 9000u;
            }
        }
    }

    // Vehicle placement performs ground-normal and overlap queries. Throttle
    // retries separately from cash/table streaming so failed spots stay cheap.
    const DWORD vehicleAttemptNow = GameTimer();
    if ((INT32)(vehicleAttemptNow - z.nextVehicleAttemptAt) < 0) return;
    z.nextVehicleAttemptAt = vehicleAttemptNow + 850;

    // Original Infernus/Vacca selection remains the standard pool. A Cheetah
    // is a rare red-tier bonus spawn only (5% per red-zone respawn cycle).
    const int carCount = LuxuryCarsForZone(z);
    for (int slot = 0; slot < carCount; ++slot)
    {
        if (LuxuryCarTaken(z, slot) || EntityExists(LuxuryCarHandle(z, slot))) continue;
        const int zoneIndex = (int)(&z - g_zones);
        const char* modelName = z.luxuryCarModels[slot];
        if (!modelName)
        {
            // The Ballas and Cartel red territories can rarely stock one of
            // three additional high-end vehicles. Every roll uses the same
            // five existing parking slots and the same safe-placement solver.
            if (zoneIndex == 4 || zoneIndex == 5)
            {
                const UINT32 redLuxuryRoll = FastRand() % 100u;
                if (redLuxuryRoll < 10u) modelName = "adder";
                else if (redLuxuryRoll < 20u) modelName = "entityxf";
                else if (redLuxuryRoll < 30u) modelName = "ninef2";
            }
            if (!modelName)
            {
                if (IsFBIHeistZone(z))
                    modelName = "stockade";
                else if (slot == 0 && z.colour == 1 && (FastRand() % 20u) == 0u)
                    modelName = "cheetah"; // rare: 1 in 20 red-territory cycles only
                else if (zoneIndex == 6 && slot == 0)
                    modelName = "infernus"; // motel keeps its original Infernus as the normal roll
                else if (zoneIndex == DOMINATOR_ZONE_INDEX)
                    modelName = "dominator";
                else if (slot == 0)
                    modelName = z.vehicleModel;
                else
                    modelName = (((slot + zoneIndex) & 1) ? "infernus" : "vacca");
            }
            z.luxuryCarModels[slot] = modelName;
        }
        Vec3 desired = LuxuryCarPosition(z, slot);
        const int model = LoadModelReady(modelName, 1600u);
        if (!model) continue;
        Vec3 p{};
        if (!FindSafeVehicleParkingSpot(z, desired, 0, p))
        {
            if (IsNewCompoundZone(z))
            {
                // Keep new-compound objectives pending until a legal in-yard
                // parking point exists; never create a car on the adjacent road.
                Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
                continue; // retried by the next vehicle asset pass
            }
            float ground = desired.z;
            if (TryGroundZForAssets(desired.x, desired.y, desired.z, ground)) p.z = ground + 0.20f;
            else p.z = desired.z + 0.35f;
            p.x = desired.x; p.y = desired.y;
            Native(H_REQUEST_COLLISION_AT_COORD, p.x, p.y, p.z + 5.0f);
        }
        const float carHeading = ((int)(&z - g_zones) == 3) ? z.stashHeading :
            z.stashHeading + (slot == 0 ? 0.0f : (slot % 2 ? 90.0f : 270.0f));
        int car = CreateZoneVehicle((UINT32)model, p, carHeading);
        if (EntityExists(car))
        {
            Native(H_SET_ENTITY_HEADING, car, carHeading);
            Native(H_SET_VEHICLE_ON_GROUND_PROPERLY, car);
            WaitMs(0); // allow the requested collision sector to resolve
            Native(H_SET_VEHICLE_ON_GROUND_PROPERLY, car);
            const BOOL upsideDown = Native(H_IS_ENTITY_UPSIDEDOWN, car) != 0;
            if (upsideDown)
            {
                Native(H_DELETE_ENTITY, &car);
                car = 0;
            }
            else
            {
                Native(H_SET_VEHICLE_DOORS_LOCKED, car, 1);
                Native(H_SET_VEHICLE_ENGINE_ON, car, false, true, false);
                Native(H_SET_ENTITY_AS_MISSION_ENTITY, car, true, true);
                ApplyVehicleTune(z, car, IsFBIHeistZone(z) ? FALSE : TRUE, slot);
                if (!IsFBIHeistZone(z)) ActivateGangVehicleLights(car);
                if (IsFBIHeistZone(z))
                {
                    Native(H_SET_VEHICLE_NUMBER_PLATE_TEXT, car, slot == 0 ? "FIB-VAULT" : "FIB-SEC");
                    Native(H_SET_VEHICLE_CUSTOM_PRIMARY_COLOUR, car, 20, 24, 30);
                    Native(H_SET_VEHICLE_CUSTOM_SECONDARY_COLOUR, car, 12, 16, 22);
                }
                SetLuxuryCarHandle(z, slot, car);
                z.luxuryCarPositions[slot] = p;
            }
        }
        Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
    }
    // Gang decoration cars were attempted independently at function entry.

}

static BOOL LoadCashGrabAnimation()
{
    if (g_cashAnimReady) return TRUE;
    Native(H_REQUEST_ANIM_DICT, CASH_ANIM_DICT);
    g_cashAnimReady = Native(H_HAS_ANIM_DICT_LOADED, CASH_ANIM_DICT) ? TRUE : FALSE;
    return g_cashAnimReady; // nonblocking: never stall a zone's first guard wave
}

static void ConfigureGangRelationship(Zone& z, int playerPed)
{
    if (!z.relationshipGroup)
    {
        char groupName[40]; int n = 0;
        const char* prefix = "LSH_"; while (*prefix) groupName[n++] = *prefix++;
        const char* p = z.name;
        while (*p && n < 37)
        {
            char c = *p++;
            groupName[n++] = (c == ' ' || c == '-' ) ? '_' : c;
        }
        groupName[n] = 0;
        UINT32 groupHash = 0;
        Native(H_ADD_RELATIONSHIP_GROUP, groupName, &groupHash);
        if (!groupHash) groupHash = Joaat(groupName);
        z.relationshipGroup = groupHash;
    }
    UINT32 playerGroup = (UINT32)Native(H_GET_PED_REL_GROUP, playerPed);
    const int relation = z.warStarted ? 5 : 3; // neutral until the mod's detection system starts the war
    Native(H_SET_RELATIONSHIP_BETWEEN_GROUPS, relation, z.relationshipGroup, playerGroup);
    Native(H_SET_RELATIONSHIP_BETWEEN_GROUPS, relation, playerGroup, z.relationshipGroup);
}

static BOOL IsStealthApproachLane(const Zone& z, float localX, float localY)
{
    // Leave four narrow, connected approach corridors open around the stash:
    // players can enter from any side while guards are distributed in the
    // surrounding yards/house fronts. These are patrol-spawn exclusions only.
    float stashX = 0.0f, stashY = 0.0f;
    WorldToZoneLocal(z, z.stashPos, stashX, stashY);
    const float halfW = z.shapeWidth[0] * 0.5f;
    const float halfH = z.shapeHeight[0] * 0.5f;
    const BOOL verticalLane = AbsFloat(localX - stashX) <= 6.5f &&
        AbsFloat(localY) <= halfH + 2.0f;
    const BOOL horizontalLane = AbsFloat(localY - stashY) <= 6.5f &&
        AbsFloat(localX) <= halfW + 2.0f;
    return verticalLane || horizontalLane;
}

static int DesiredMobilePatrolCount(const Zone& z)
{
    int count = (z.spawnTarget + 3) / 4;
    if (count < 5) count = 5;
    if (count > 12) count = 12;
    // Keep every non-lookout, non-mobile slot in a complete pair. When the
    // remaining roster is odd (for example 48 total guards), trade one patrol
    // slot for one additional complete pair; the mobile count remains 5-12.
    if (((z.spawnTarget - 1 - count) & 1) != 0 && count > 5) --count;
    return count;
}

static int PairedGuardSlotCount(const Zone& z)
{
    int count = z.spawnTarget - 1 - DesiredMobilePatrolCount(z);
    if (count < 0) count = 0;
    count &= ~1;
    return count;
}

static BOOL IsGuardPairSlot(const Zone& z, int index)
{
    return index >= 1 && index <= PairedGuardSlotCount(z);
}

static BOOL IsGuardMobilePatrolSlot(const Zone& z, int index)
{
    const int first = PairedGuardSlotCount(z) + 1;
    return index >= first && index < first + DesiredMobilePatrolCount(z);
}

static BOOL GuardPointCrowded(const Zone& z, Vec3 candidate)
{
    const int slot = z.spawnedCount;
    const float minGap = 5.8f;
    const float gapSq = minGap * minGap;
    for (int i = 0; i < z.spawnedCount; ++i)
    {
        if (z.guardHome[i].z == 0.0f) continue;
        if ((slot & 1) == 0 && IsGuardPairSlot(z, slot) && i == slot - 1)
            continue; // the second member of a stable pair is intentionally 1.6m from its partner
        if (DistSq(candidate, z.guardHome[i]) < gapSq) return TRUE;
    }
    if (IsGuardPairSlot(z, slot))
    {
        // Keep every newly placed member at least 14m from the previous pair
        // groups; only its own 1.6m partner is exempt from the spacing rule.
        for (int other = 1; other < slot; ++other)
        {
            if ((slot & 1) == 0 && other == slot - 1) continue;
            if (!IsGuardPairSlot(z, other) || z.guardHome[other].z == 0.0f) continue;
            if (DistSq(candidate, z.guardHome[other]) < 14.0f * 14.0f) return TRUE;
        }
    }
    return FALSE;
}

static BOOL ThomsonGuardClearOfAssets(const Zone& z, Vec3 candidate)
{
    if ((int)(&z - g_zones) != DOMINATOR_ZONE_INDEX) return TRUE;
    for (int t = 0; t < CashTablesForZone(z); ++t)
    {
        const int table = CashTableHandle(z, t);
        if (EntityExists(table) && DistSq(candidate, EntityCoords(table)) < 3.8f * 3.8f) return FALSE;
    }
    for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
    {
        const int car = LuxuryCarHandle(z, slot);
        if (EntityExists(car) && DistSq(candidate, EntityCoords(car)) < 5.0f * 5.0f) return FALSE;
    }
    for (int slot = 0; slot < 2; ++slot)
    {
        const int car = z.decorCarHandles[slot];
        if (EntityExists(car) && DistSq(candidate, EntityCoords(car)) < 5.0f * 5.0f) return FALSE;
    }
    return TRUE;
}

static BOOL GuardPointInsidePatrolRules(const Zone& z, Vec3 point, Vec3 playerPos, float minimumPlayerGap = 22.0f)
{
    if (ZoneEdgeDistanceSq(z, point) > 25.0f) return FALSE; // keep guard anchors within 5m of the territory edge
    const float stashD2 = DistSq(z.stashPos, point);
    const float patrolLimit = EffectivePatrolRadius(z) + 8.0f;
    if (stashD2 < 8.5f * 8.5f || stashD2 > patrolLimit * patrolLimit) return FALSE;
    if (DistSq(point, playerPos) < minimumPlayerGap * minimumPlayerGap) return FALSE;
    float lx = 0.0f, ly = 0.0f;
    WorldToZoneLocal(z, point, lx, ly);
    if (IsStealthApproachLane(z, lx, ly)) return FALSE;
    if (GuardPointCrowded(z, point)) return FALSE;
    return TRUE;
}

static BOOL TryResolveGuardPoint(Zone& z, Vec3 candidate, Vec3 playerPos, Vec3& resolved, BOOL stashLookout = FALSE)
{
    candidate.z = z.stashPos.z;
    Native(H_REQUEST_COLLISION_AT_COORD, candidate.x, candidate.y, candidate.z + 3.5f);

    // Ground is authoritative. Resolve it before asking the pedestrian navmesh;
    // this prevents an on-roof navmesh node from becoming a legal spawn point.
    float ground = 0.0f;
    BOOL groundFound = TryGroundZ(candidate.x, candidate.y, z.stashPos.z, ground);
    if (!groundFound && IsNewCompoundZone(z))
        groundFound = TryGroundZForYardAsset(z, candidate.x, candidate.y, z.stashPos.z, ground);
    if (!groundFound) return FALSE;
    if (IsGuardSpawnRoadBlocked(z, Vec3{candidate.x,candidate.y,ground})) return FALSE;
    if (!ThomsonInnerYardPoint(z, Vec3{candidate.x,candidate.y,ground})) return FALSE;
    const float allowedGroundDelta = IsNewCompoundZone(z) ? PrivateYardGroundTolerance(z) : 2.0f;
    if (AbsFloat(ground - z.stashPos.z) > allowedGroundDelta) return FALSE;
    // These gang patrols are deliberately restricted to outdoor yards/sidewalks.
    if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, ground) != 0) return FALSE;
    candidate.z = ground;
    const float minimumPlayerGap = stashLookout ? 7.5f :
        (((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX) ? 16.0f : 22.0f);
    if (!GuardPointInsidePatrolRules(z, candidate, playerPos, minimumPlayerGap)) return FALSE;
    if (!ThomsonGuardClearOfAssets(z, candidate)) return FALSE;

    // Require a valid outdoor pedestrian navmesh node (including yard paths),
    // excluding isolated, interior and water polygons and preferring flat ground.
    // The real ground is queried again at the snapped XY; rooftop/floor-height
    // outliers are rejected instead of being passed to CREATE_PED.
    NativeVector3Out safeNative{};
    UINT64 safeArgs[] = {
        Pack(candidate.x), Pack(candidate.y), Pack(ground + 1.25f),
        Pack(false), Pack(&safeNative), Pack(28)
    };
    if (NBool(H_GET_SAFE_COORD_FOR_PED, safeArgs, 6))
    {
        Vec3 safe = ToVec3(safeNative);
        const float dx = safe.x - candidate.x;
        const float dy = safe.y - candidate.y;
        const float horizontalSq = dx * dx + dy * dy;
        float safeGround = 0.0f;
        BOOL safeGroundFound = TryGroundZ(safe.x, safe.y, safe.z, safeGround);
        if (!safeGroundFound && IsNewCompoundZone(z))
            safeGroundFound = TryGroundZForYardAsset(z, safe.x, safe.y, safe.z, safeGround);
        if ((safe.x != 0.0f || safe.y != 0.0f || safe.z != 0.0f) &&
            horizontalSq <= 4.5f * 4.5f && AbsFloat(safe.z - ground) <= 0.85f &&
            safeGroundFound && AbsFloat(safe.z - safeGround) <= 0.85f &&
            AbsFloat(safeGround - z.stashPos.z) <= allowedGroundDelta &&
            Native(H_GET_INTERIOR_AT_COORDS, safe.x, safe.y, safeGround) == 0 &&
            !(IsGuardSpawnRoadBlocked(z, Vec3{safe.x,safe.y,safeGround})) &&
            GuardPointInsidePatrolRules(z, safe, playerPos, minimumPlayerGap) && ThomsonInnerYardPoint(z, safe) &&
            ThomsonGuardClearOfAssets(z, safe))
        {
            safe.z = safeGround;
            resolved = safe;
            return TRUE;
        }
    }

    // Private yards may have collision but no usable navmesh node. Keep the
    // verified ground candidate instead of failing the entire spawn slot; added
    // compounds can use the streaming-aware ground probe before reaching this point.
    resolved = candidate;
    return TRUE;
}

static Vec3 PatrolPoint(Zone& z, Vec3 playerPos)
{
    // Keep a small pool of geometrically valid candidates and resolve their
    // ground/navmesh positions in order. This avoids the old bug where the
    // first random point failed GET_GROUND_Z and aborted the whole spawn tick.
    Vec3 candidates[24];
    float scores[24];
    int candidateCount = 0;
    for (int i = 0; i < 24; ++i) scores[i] = 1.0e30f;

    const float patrolLimit = EffectivePatrolRadius(z) + 8.0f;
    float totalArea = 0.0f;
    for (int part = 0; part < MAX_ZONE_SHAPE_PARTS; ++part)
        if (z.shapeWidth[part] > 0.0f && z.shapeHeight[part] > 0.0f)
            totalArea += z.shapeWidth[part] * z.shapeHeight[part];
    if (totalArea <= 1.0f) return Vec3{0.0f,0.0f,-9999.0f};

    for (int attempt = 0; attempt < 420; ++attempt)
    {
        float roll = RandRange(0.0f, totalArea);
        int part = 0;
        for (int k = 0; k < MAX_ZONE_SHAPE_PARTS; ++k)
        {
            const float partArea = z.shapeWidth[k] * z.shapeHeight[k];
            if (partArea <= 0.0f) continue;
            if (roll <= partArea) { part = k; break; }
            roll -= partArea;
        }
        const float marginX = z.shapeWidth[part] > 24.0f ? 7.0f : 3.0f;
        const float marginY = z.shapeHeight[part] > 24.0f ? 7.0f : 3.0f;
        const float lx = z.shapeOffsetX[part] + RandRange(-z.shapeWidth[part] * 0.5f + marginX, z.shapeWidth[part] * 0.5f - marginX);
        const float ly = z.shapeOffsetY[part] + RandRange(-z.shapeHeight[part] * 0.5f + marginY, z.shapeHeight[part] * 0.5f - marginY);
        Vec3 candidate = ZoneLocalToWorld(z, lx, ly);
        candidate.z = z.stashPos.z;
        if (ZoneEdgeDistanceSq(z, candidate) > 0.25f) continue;
        if (IsPrivateYardSpawnZone(z) && IsRoadUnsafeYardPoint(z, candidate, 6.0f)) continue;
        if (DistSq(z.stashPos, candidate) < 8.5f * 8.5f) continue;
        if (DistSq(z.stashPos, candidate) > patrolLimit * patrolLimit) continue;
        if (DistSq(candidate, playerPos) < 22.0f * 22.0f) continue;
        if (GuardPointCrowded(z, candidate)) continue;
        if (IsStealthApproachLane(z, lx, ly)) continue;

        const float playerDistanceSq = DistSq(candidate, playerPos);
        const float stashDistanceSq = DistSq(candidate, z.stashPos);
        // Favor a compact patrol ring around the loot while retaining the safe
        // 22m minimum gap to the player during incremental approach spawns.
        const BOOL motelZone = ((int)(&z - g_zones) == 6);
        const float desiredPlayerDistance = motelZone ? 78.0f : 62.0f;
        const float desiredStashDistance = motelZone ? 72.0f : 22.0f;
        const float desiredPlayerSq = desiredPlayerDistance * desiredPlayerDistance;
        const float desiredStashSq = desiredStashDistance * desiredStashDistance;
        float score = AbsFloat(playerDistanceSq - desiredPlayerSq) * 0.016f +
            AbsFloat(stashDistanceSq - desiredStashSq) * 0.010f + RandRange(0.0f, 4.0f);
        if (candidateCount >= 24 && score >= scores[23]) continue;
        int insert = candidateCount < 24 ? candidateCount : 23;
        while (insert > 0 && score < scores[insert - 1])
        {
            if (insert < 24) { scores[insert] = scores[insert - 1]; candidates[insert] = candidates[insert - 1]; }
            --insert;
        }
        if (insert < 24)
        {
            scores[insert] = score;
            candidates[insert] = candidate;
            if (candidateCount < 24) ++candidateCount;
        }
    }

    for (int i = 0; i < candidateCount; ++i)
    {
        Vec3 resolved{0.0f,0.0f,-9999.0f};
        if (TryResolveGuardPoint(z, candidates[i], playerPos, resolved)) return resolved;
    }

    // Deterministic fallback ring around the actual residential yard. This is
    // particularly important for Chamberlain/Families, where navmesh samples
    // can land on a narrow recreation-centre path and fail the first query.
    static const float ring[32][2] = {
        { 20.0f, 20.0f }, { 28.0f, 9.0f }, { 28.0f,-9.0f }, { 20.0f,-20.0f },
        { 9.0f,-28.0f }, {-9.0f,-28.0f }, {-20.0f,-20.0f }, {-28.0f,-9.0f },
        {-28.0f, 9.0f }, {-20.0f, 20.0f }, { -9.0f,28.0f }, { 9.0f,28.0f },
        { 24.0f,24.0f }, { 33.0f,10.0f }, { -33.0f,-10.0f }, { -24.0f,24.0f },
        { 34.0f, 0.0f }, { 0.0f, 34.0f }, { -34.0f, 0.0f }, { 0.0f,-34.0f },
        { 29.0f,19.0f }, { 19.0f,29.0f }, { -19.0f,29.0f }, { -29.0f,19.0f },
        { -29.0f,-19.0f }, { -19.0f,-29.0f }, { 19.0f,-29.0f }, { 29.0f,-19.0f },
        { 38.0f, 5.0f }, { 5.0f,38.0f }, { -38.0f,-5.0f }, { -5.0f,-38.0f }
    };
    float stashX = 0.0f, stashY = 0.0f;
    WorldToZoneLocal(z, z.stashPos, stashX, stashY);
    const int first = z.spawnedCount % 32;
    for (int i = 0; i < 32; ++i)
    {
        const int index = (first + i) % 32;
        Vec3 candidate = ZoneLocalToWorld(z, stashX + ring[index][0], stashY + ring[index][1]);
        candidate.z = z.stashPos.z;
        if (ZoneEdgeDistanceSq(z, candidate) > 0.25f) continue;
        if (DistSq(z.stashPos, candidate) < 8.5f * 8.5f) continue;
        if (DistSq(z.stashPos, candidate) > patrolLimit * patrolLimit) continue;
        if (IsStealthApproachLane(z, stashX + ring[index][0], stashY + ring[index][1])) continue;
        if (GuardPointCrowded(z, candidate)) continue;
        Vec3 resolved{0.0f,0.0f,-9999.0f};
        if (TryResolveGuardPoint(z, candidate, playerPos, resolved)) return resolved;
    }

    // Thomson's scrap clutter can defeat random/navmesh candidates. A fixed
    // interior grid gives the guard roster known positions across the fenced
    // yard while preserving normal ground, road, interior and spacing checks.
    if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX)
    {
        static const float gridX[7] = { -45.0f, -30.0f, -15.0f, 0.0f, 15.0f, 30.0f, 45.0f };
        static const float gridY[7] = { -30.0f, -20.0f, -10.0f, 0.0f, 10.0f, 20.0f, 30.0f };
        const int start = z.spawnedCount % 49;
        for (int step = 0; step < 49; ++step)
        {
            const int index = (start + step) % 49;
            const int row = index / 7;
            const int col = index % 7;
            Vec3 candidate = ZoneLocalToWorld(z, gridX[col], gridY[row]);
            candidate.z = z.stashPos.z;
            if (DistSq(z.stashPos, candidate) < 8.5f * 8.5f) continue;
            if (DistSq(candidate, playerPos) < 22.0f * 22.0f) continue;
            if (GuardPointCrowded(z, candidate)) continue;
            Vec3 resolved{0.0f,0.0f,-9999.0f};
            if (TryResolveGuardPoint(z, candidate, playerPos, resolved)) return resolved;
        }
    }
    return Vec3{0.0f,0.0f,-9999.0f};
}

static Vec3 ThomsonGuardSpawnPoint(Zone& z, int guardIndex, Vec3 playerPos)
{
    // First three lookouts stay near the loot entrance; three more are placed
    // just inside the scrapyard gate. All six positions are inside the fenced yard.
    static const float lootLookoutPads[3][2] = {
        {-12.0f, 20.0f}, {14.0f, 20.0f}, {26.0f, 17.0f}
    };
    static const float entranceLookoutPads[3][2] = {
        {-26.0f, 29.0f}, {18.0f, 30.0f}, {39.0f, 27.0f}
    };
    if (guardIndex >= 0 && guardIndex < 6)
    {
        const int padIndex = guardIndex < 3 ? guardIndex : guardIndex - 3;
        const float targetX = guardIndex < 3 ? lootLookoutPads[padIndex][0] : entranceLookoutPads[padIndex][0];
        const float targetY = guardIndex < 3 ? lootLookoutPads[padIndex][1] : entranceLookoutPads[padIndex][1];
        Vec3 candidate = ZoneLocalToWorld(z, targetX, targetY);
        candidate.z = z.stashPos.z;
        Vec3 resolved{0.0f,0.0f,-9999.0f};
        if (TryResolveGuardPoint(z, candidate, playerPos, resolved, TRUE)) return resolved;
        // A blocked lookout pad is not a failed spawn slot: immediately continue
        // into the 9x9 interior grid so all 42 roster positions remain resolvable.
    }

    // A deterministic 9x9 interior grid places the rest of the roster across
    // the salvage yard. The cash-entry lanes, asset clearances and road edges
    // are rejected by TryResolveGuardPoint before a ped can be created.
    static const float gridX[9] = {-48.0f,-36.0f,-24.0f,-12.0f,0.0f,12.0f,24.0f,36.0f,48.0f};
    static const float gridY[9] = {-28.0f,-21.0f,-14.0f,-7.0f,0.0f,7.0f,14.0f,21.0f,28.0f};
    const int seedIndex = guardIndex >= 6 ? guardIndex - 6 : guardIndex;
    const int start = (seedIndex * 17) % 81;
    for (int step = 0; step < 81; ++step)
    {
        const int cell = (start + step) % 81;
        const int row = cell / 9;
        const int col = cell % 9;
        Vec3 candidate = ZoneLocalToWorld(z, gridX[col], gridY[row]);
        candidate.z = z.stashPos.z;
        Vec3 resolved{0.0f,0.0f,-9999.0f};
        if (TryResolveGuardPoint(z, candidate, playerPos, resolved)) return resolved;
    }
    return Vec3{0.0f,0.0f,-9999.0f};
}

static Vec3 ThomsonGuardGroundFallback(Zone& z, int guardIndex)
{
    // Used only after twelve consecutive failures of the normal navmesh resolver.
    // Ground, public-road and interior checks remain mandatory; navmesh is the
    // only check intentionally relaxed so one bad streaming tile cannot strand 42 slots.
    static const float gridX[9] = {-48.0f,-36.0f,-24.0f,-12.0f,0.0f,12.0f,24.0f,36.0f,48.0f};
    static const float gridY[9] = {-28.0f,-21.0f,-14.0f,-7.0f,0.0f,7.0f,14.0f,21.0f,28.0f};
    const int start = ((guardIndex < 6 ? guardIndex : guardIndex - 6) * 17) % 81;
    for (int step = 0; step < 81; ++step)
    {
        const int cell = (start + step) % 81;
        const int row = cell / 9;
        const int col = cell % 9;
        Vec3 candidate = ZoneLocalToWorld(z, gridX[col], gridY[row]);
        candidate.z = z.stashPos.z;
        if (!ThomsonInnerYardPoint(z, candidate)) continue;
        if (DistSq(candidate, z.stashPos) < 7.0f * 7.0f) continue;
        if (IsNearPublicRoad(candidate, 0.0f) || GuardPointCrowded(z, candidate)) continue;
        if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, candidate.z) != 0) continue;
        float ground = candidate.z;
        if (!TryGroundZForYardAsset(z, candidate.x, candidate.y, z.stashPos.z, ground)) continue;
        candidate.z = ground;
        if (!ThomsonInnerYardPoint(z, candidate) || IsNearPublicRoad(candidate, 0.0f)) continue;
        if (GuardPointCrowded(z, candidate)) continue;
        return candidate;
    }
    return Vec3{0.0f,0.0f,-9999.0f};
}

static Vec3 PairedGuardPoint(Zone& z, int index, Vec3 playerPos)
{
    if (!IsGuardPairSlot(z, index) || (index & 1) != 0 || index < 2)
        return Vec3{0.0f, 0.0f, -9999.0f};
    const Vec3 anchor = z.guardHome[index - 1];
    static const float offsets[12][2] = {
        {1.6f,0.0f},{-1.6f,0.0f},{0.0f,1.6f},{0.0f,-1.6f},
        {1.13f,1.13f},{-1.13f,1.13f},{1.13f,-1.13f},{-1.13f,-1.13f},
        {1.8f,0.0f},{-1.8f,0.0f},{0.0f,1.8f},{0.0f,-1.8f}
    };
    const int first = (int)(FastRand() % 12u);
    for (int n = 0; n < 12; ++n)
    {
        const int k = (first + n) % 12;
        Vec3 candidate = Vec3{anchor.x + offsets[k][0], anchor.y + offsets[k][1], anchor.z};
        Vec3 resolved{0.0f,0.0f,-9999.0f};
        if (!TryResolveGuardPoint(z, candidate, playerPos, resolved)) continue;
        const float separation = DistSq(anchor, resolved);
        if (separation >= 1.2f * 1.2f && separation <= 2.0f * 2.0f)
            return resolved;
    }
    return Vec3{0.0f,0.0f,-9999.0f};
}

static void SetGuardFacingPoint(int ped, Vec3 point)
{
    if (!EntityExists(ped) || EntityDead(ped)) return;
    const Vec3 pos = EntityCoords(ped);
    UINT64 args[] = { Pack(point.x - pos.x), Pack(point.y - pos.y) };
    const float heading = NativeFloatResult(0x2FFB6B224F4B2926ULL, args, 2);
    if (FiniteWorldValue(heading)) Native(H_SET_ENTITY_HEADING, ped, heading);
}

static int FindNearbyChatPartner(Zone& z, int newPed)
{
    if (!EntityExists(newPed)) return 0;
    const Vec3 pos = EntityCoords(newPed);
    int best = 0;
    float bestD2 = 16.0f * 16.0f;
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        const int candidate = z.peds[i];
        if (!EntityExists(candidate) || EntityDead(candidate)) continue;
        if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX && i < 6) continue;
        const Vec3 other = EntityCoords(candidate);
        if (DistSq(other, z.stashPos) < 8.5f * 8.5f) continue;
        const float d2 = DistSq(pos, other);
        if (d2 < bestD2) { bestD2 = d2; best = candidate; }
    }
    return best;
}

static void AssignGuardIdleTask(int ped, Zone& z, int index)
{
    Native(H_SET_PED_KEEP_TASK, ped, true);
    if (index == 0)
    {
        Native(H_TASK_START_SCENARIO, ped, "WORLD_HUMAN_GUARD_STAND", -1, true);
        SetGuardFacingPoint(ped, z.stashPos);
        return;
    }
    if (IsGuardMobilePatrolSlot(z, index))
    {
        const Vec3 home = z.guardHome[index];
        Native(H_TASK_WANDER_IN_AREA, ped,
            home.x, home.y, home.z, 18.0f, 2.0f, 5.0f);
        return;
    }
    if (IsGuardPairSlot(z, index))
    {
        const int partnerIndex = (index & 1) ? index + 1 : index - 1;
        const int partner = partnerIndex >= 1 && partnerIndex < MAX_GUARDS ? z.peds[partnerIndex] : 0;
        if (EntityExists(partner) && !EntityDead(partner) &&
            DistSq(EntityCoords(ped), EntityCoords(partner)) <= 3.5f * 3.5f)
        {
            const Vec3 partnerPos = EntityCoords(partner);
            Native(H_TASK_TURN_PED_TO_FACE_ENTITY, ped, partner, 900);
            Native(H_TASK_CHAT_TO_PED, ped, partner, 0,
                partnerPos.x, partnerPos.y, partnerPos.z, 0.0f, 18.0f);
            return;
        }
        Native(H_TASK_START_SCENARIO, ped,
            (index & 2) ? "WORLD_HUMAN_SMOKING" : "WORLD_HUMAN_HANG_OUT_STREET", -1, true);
        return;
    }
    // Any single remainder slot (possible with a 48-guard roster) stays social,
    // while the requested 5-12 dedicated patrol slots remain mobile.
    Native(H_TASK_START_SCENARIO, ped,
        (index & 1) ? "WORLD_HUMAN_SMOKING" : "WORLD_HUMAN_HANG_OUT_STREET", -1, true);
}

static void ConfigureGuard(int ped, Zone& z, int index)
{
    Native(H_SET_PED_REL_GROUP, ped, z.relationshipGroup);
    Native(H_DECOR_SET_INT, ped, "LSH_GUARD", 1);
    Native(H_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, ped, z.warStarted ? false : true);
    Native(H_SET_PED_ALERTNESS, ped, z.warStarted ? 3 : 0);
    Native(H_SET_PED_SEEING_RANGE, ped, GUARD_VISION_IN_VEHICLE_METERS);
    Native(H_SET_PED_HEARING_RANGE, ped, GUARD_GUNSHOT_HEARING_METERS);
    Native(H_SET_PED_VISUAL_FIELD_MIN_ANGLE, ped, -55.0f);
    Native(H_SET_PED_VISUAL_FIELD_MAX_ANGLE, ped, 55.0f); // 110-degree full visual cone
    Native(H_SET_PED_VISUAL_FIELD_PERIPHERAL_RANGE, ped, GUARD_VISION_IN_VEHICLE_METERS);
    Native(H_SET_PED_VISUAL_FIELD_CENTER_ANGLE, ped, 0.0f);
    Native(H_SET_PED_ACCURACY, ped, z.colour == 1 ? 42 : (z.colour == 17 ? 30 : 20));
    Native(H_SET_PED_COMBAT_ABILITY, ped, z.colour == 1 ? 2 : 1);
    Native(H_SET_PED_COMBAT_RANGE, ped, 2);
    Native(H_SET_PED_COMBAT_MOVEMENT, ped, 2);
    Native(H_SET_PED_KEEP_TASK, ped, true);
    UINT32 weapon = GuardWeaponForZone(z);
    Native(H_GIVE_WEAPON_TO_PED, ped, weapon, z.colour == 1 ? 180 : 90, false, false);
    if (!z.warStarted)
    {
        Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, false);
        Native(H_SET_CURRENT_PED_WEAPON, ped, Joaat("WEAPON_UNARMED"), true);
    }

    AssignGuardIdleTask(ped, z, index);

    // The first guard spawned at the stash is the lookout. Face the actual loot
    // tables in every territory (including Rancho) instead of leaving him turned away.
    if (index == 0)
        SetGuardFacingPoint(ped, z.stashPos);
}

static Vec3 StashLookoutPoint(Zone& z, Vec3 playerPos)
{
    // The first enemy is a visible lookout 3.5-5m from the cash tables. Resolve
    // only real outdoor ground and a nearby pedestrian navmesh point; never a roof/interior.
    static const float offsets[8][2] = {
        { 4.2f, 2.6f }, { -4.2f, 2.6f }, { 4.2f, -2.6f }, { -4.2f, -2.6f },
        { 5.0f, 0.0f }, { -5.0f, 0.0f }, { 0.0f, 5.0f }, { 0.0f, -5.0f }
    };
    for (int i = 0; i < 8; ++i)
    {
        float ox = 0.0f, oy = 0.0f;
        RotateTableOffset(z, offsets[i][0], offsets[i][1], ox, oy);
        Vec3 candidate{ z.stashPos.x + ox, z.stashPos.y + oy, z.stashPos.z };
        float ground = 0.0f;
        BOOL groundFound = TryGroundZ(candidate.x, candidate.y, z.stashPos.z, ground);
        if (!groundFound && IsNewCompoundZone(z))
            groundFound = TryGroundZForYardAsset(z, candidate.x, candidate.y, z.stashPos.z, ground);
        if (!groundFound) continue;
        if (ZoneEdgeDistanceSq(z, Vec3{candidate.x,candidate.y,ground}) > 0.25f) continue;
        if (IsGuardSpawnRoadBlocked(z, Vec3{candidate.x,candidate.y,ground})) continue;
        if (!ThomsonInnerYardPoint(z, Vec3{candidate.x,candidate.y,ground})) continue;
        const float allowedGroundDelta = IsNewCompoundZone(z) ? PrivateYardGroundTolerance(z) : 1.5f;
        if (AbsFloat(ground - z.stashPos.z) > allowedGroundDelta) continue;
        if (Native(H_GET_INTERIOR_AT_COORDS, candidate.x, candidate.y, ground) != 0) continue;
        candidate.z = ground;
        if (GuardPointCrowded(z, candidate)) continue;
        NativeVector3Out safeNative{};
        UINT64 safeArgs[] = { Pack(candidate.x), Pack(candidate.y), Pack(ground + 1.25f),
            Pack(false), Pack(&safeNative), Pack(28) };
        if (NBool(H_GET_SAFE_COORD_FOR_PED, safeArgs, 6))
        {
            Vec3 safe = ToVec3(safeNative);
            const float dx = safe.x - candidate.x, dy = safe.y - candidate.y;
            float safeGround = 0.0f;
            BOOL safeGroundFound = TryGroundZ(safe.x, safe.y, safe.z, safeGround);
            if (!safeGroundFound && IsNewCompoundZone(z))
                safeGroundFound = TryGroundZForYardAsset(z, safe.x, safe.y, safe.z, safeGround);
            if (dx * dx + dy * dy <= 2.5f * 2.5f && AbsFloat(safe.z - ground) <= 0.85f &&
                safeGroundFound && AbsFloat(safeGround - ground) <= 0.85f &&
                Native(H_GET_INTERIOR_AT_COORDS, safe.x, safe.y, safeGround) == 0 &&
                ZoneEdgeDistanceSq(z, Vec3{safe.x,safe.y,safeGround}) <= 0.25f &&
                !(IsRoadUnsafeYardPoint(z, Vec3{safe.x,safe.y,safeGround}, 6.0f)))
            {
                safe.z = safeGround;
                if (DistSq(safe, playerPos) < 5.5f * 5.5f) continue;
                return safe;
            }
        }
        if (DistSq(candidate, playerPos) >= 5.5f * 5.5f) return candidate;
    }
    return Vec3{ 0.0f, 0.0f, -9999.0f };
}

static BOOL SpawnOneGuard(Zone& z, Vec3 playerPos)
{
    if (z.spawnedCount >= z.spawnTarget || z.spawnedCount >= MAX_GUARDS) return FALSE;

    // Do not let one unavailable/invalid gang model permanently block the
    // roster. Cycle among all three valid gang models for every spawn attempt.
    int model = 0;
    int selectedModel = -1;
    for (int offset = 0; offset < 3; ++offset)
    {
        const int modelIndex = (z.spawnModelCursor + offset) % 3;
        const UINT32 hash = Joaat(z.gangModels[modelIndex]);
        if (!IsValidPedModel(hash)) continue;
        if (Native(H_HAS_MODEL_LOADED, hash))
        {
            model = (int)hash;
            selectedModel = modelIndex;
            break;
        }
        Native(H_REQUEST_MODEL, hash);
    }
    if (!model && SameText(z.gangModels[0], "g_m_y_famdnf_01"))
    {
        // Emergency base-game Families fallback: the three canonical male
        // variants live in update packs. If one is absent in a trimmed install,
        // retain faction presence with a Families member from the base archive.
        const UINT32 fallback = Joaat("g_f_y_families_01");
        if (IsValidPedModel(fallback))
        {
            if (Native(H_HAS_MODEL_LOADED, fallback))
            { model = (int)fallback; selectedModel = 0; }
            else Native(H_REQUEST_MODEL, fallback);
        }
    }
    if (!model)
    {
        // Every candidate is requested on each pass; the spawn slot remains
        // pending and cycles again rather than decrementing or blocking the roster.
        return FALSE;
    }

    const int zoneIndex = (int)(&z - g_zones);
    Vec3 pos = z.spawnedCount == 0
        ? StashLookoutPoint(z, playerPos)
        : Vec3{ 0.0f, 0.0f, -9999.0f };
    if (pos.z < -100.0f && IsGuardPairSlot(z, z.spawnedCount) && (z.spawnedCount & 1) == 0)
        pos = PairedGuardPoint(z, z.spawnedCount, playerPos);
    if (pos.z < -100.0f && zoneIndex == DOMINATOR_ZONE_INDEX)
        pos = ThomsonGuardSpawnPoint(z, z.spawnedCount, playerPos);
    if (pos.z < -100.0f) pos = PatrolPoint(z, playerPos);
    if (pos.z < -100.0f && zoneIndex == DOMINATOR_ZONE_INDEX && z.spawnFailCount >= 12)
        pos = ThomsonGuardGroundFallback(z, z.spawnedCount);
    if (pos.z < -100.0f)
    {
        Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
        z.spawnModelCursor = (selectedModel + 1) % 3;
        return FALSE;
    }

    const int ped = (int)Native(H_CREATE_PED, 4, (UINT32)model,
        pos.x, pos.y, pos.z, RandRange(0.0f, 359.0f), false, false);
    if (EntityExists(ped))
    {
        Native(H_SET_ENTITY_AS_MISSION_ENTITY, ped, true, true);
        g_guardPreWarCombatResetAt[zoneIndex][z.spawnedCount] = 0;
        z.guardHome[z.spawnedCount] = pos;
        ConfigureGuard(ped, z, z.spawnedCount);
        if (!z.warStarted)
        {
            // Re-apply after scenario/wander assignment so ambient GTA AI cannot
            // replace the territory ASI's pre-war neutral behavior.
            Native(H_SET_PED_REL_GROUP, ped, z.relationshipGroup);
            Native(H_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, ped, true);
            if (z.highAlertResidual)
            {
                Native(H_SET_PED_ALERTNESS, ped, 1);
                Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, true);
                Native(H_SET_CURRENT_PED_WEAPON, ped, GuardWeaponForZone(z), true);
            }
            else Native(H_SET_PED_ALERTNESS, ped, 0);
        }
        z.nextSpeechAt[z.spawnedCount] = GameTimer() + 12000u + (FastRand() % 6001u);
        z.guardSightStartedAt[z.spawnedCount] = 0;
        const int zoneIndex = (int)(&z - g_zones);
        g_guardFiredAtPlayer[zoneIndex][z.spawnedCount] = FALSE;
        g_guardDamagedAt[zoneIndex][z.spawnedCount] = 0;
        g_guardDamageWasGunshot[zoneIndex][z.spawnedCount] = FALSE;
        g_guardDamageWasSuppressed[zoneIndex][z.spawnedCount] = FALSE;
        g_guardDistractionUntil[zoneIndex][z.spawnedCount] = 0;
        g_guardDistractionActive[zoneIndex][z.spawnedCount] = FALSE;
        g_guardSurrenderStartedAt[zoneIndex][z.spawnedCount] = 0;
        g_guardSurrenderActive[zoneIndex][z.spawnedCount] = FALSE;
        g_guardSurrenderAnimStarted[zoneIndex][z.spawnedCount] = FALSE;
        g_guardBribeTraitorUntil[zoneIndex][z.spawnedCount] = 0;
        const int newGuardIndex = z.spawnedCount;
        z.peds[newGuardIndex] = ped;
        g_guardLastHealth[zoneIndex][newGuardIndex] = (int)Native(H_GET_ENTITY_HEALTH, ped);
        g_guardWoundReacted[zoneIndex][newGuardIndex] = FALSE;
        if (IsGuardPairSlot(z, newGuardIndex))
        {
            const int mateIndex = (newGuardIndex & 1) ? newGuardIndex + 1 : newGuardIndex - 1;
            if (mateIndex >= 1 && mateIndex < MAX_GUARDS && EntityExists(z.peds[mateIndex]) && !EntityDead(z.peds[mateIndex]))
            {
                AssignGuardIdleTask(z.peds[mateIndex], z, mateIndex);
                AssignGuardIdleTask(ped, z, newGuardIndex);
            }
        }
        if (z.highAlertResidual)
        {
            Native(H_SET_PED_ALERTNESS, ped, 1);
            Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, true);
            Native(H_SET_CURRENT_PED_WEAPON, ped, GuardWeaponForZone(z), true);
        }
        z.spawnedCount++;
        z.spawnFailCount = 0;
        z.spawnModelCursor = (selectedModel + 1) % 3;
        if (z.warStarted)
        {
            Native(H_TASK_COMBAT_PED, ped, (int)Native0(H_PLAYER_PED_ID), 0, 16);
        }
    }
    else
    {
        // A model may validate but still fail creation at a bad world position.
        // Rotate to the next model on the following attempt and retry elsewhere.
        z.spawnModelCursor = (selectedModel + 1) % 3;
    }
    Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
    return EntityExists(ped);
}

static BOOL GrantCashAmount(int playerPed, int amount);
static void RestoreLootBagWearable(Zone& z, int playerPed);
static void EnsureLootBag(Zone& z, int playerPed);

static void FinalizeZoneCashPayout(Zone& z, int playerPed)
{
    if (!EntityExists(playerPed)) return;
    if (DistSq(EntityCoords(playerPed), z.lootEscapeOrigin) < 60.0f * 60.0f) return;

    const int pending = z.cashCollected - z.cashPaid;
    if (pending > 0)
    {
        if (!GrantCashAmount(playerPed, pending))
        {
            z.cashEscapePending = 1;
            Notify("LOOT PENDING: cash could not be added; it has been saved for another attempt.", 6500, TRUE);
            return;
        }
        z.cashPaid = z.cashCollected;
        IncreaseBandHeat(z);
        SaveProgress();
    }

    if (z.cashCollected > 0 && !z.heistBonusPaid)
    {
        const int bonusPercent = z.colour == 5 ? 50 : (z.colour == 17 ? 60 : 70);
        const int bonusAmount = (int)(((long long)z.cashCollected * (long long)bonusPercent) / 100LL);
        if (!GrantCashAmount(playerPed, bonusAmount))
        {
            z.cashEscapePending = 1; // retry the style bonus on the next escape/payout pass
            Notify("The style bonus could not be added; it will be retried when the loot is secured.", 6000, TRUE);
            return;
        }
        z.heistBonusPaid = 1;
        z.heistBonusAmount = bonusAmount;
        int rankType = 3;
        if (!z.warStarted && z.stealthKillsCount == 0 && !z.everSpottedOrWarned) rankType = 0;
        else if (!z.warStarted && z.stealthKillsCount > 0) rankType = 1;
        else if (z.warStarted && z.totalKillsCount >= 12) rankType = 2;
        StartHeistRankBanner(z, rankType, bonusAmount, bonusPercent);
        SaveProgress();
    }

    const BOOL hadBag = z.cashEscapePending || EntityExists(z.lootBagProp) || z.lootWearableBagSet;
    RestoreLootBagWearable(z, playerPed);
    z.cashEscapePending = 0;
    z.lootBagSuppressed = 0;
    if (hadBag) Notify("You escaped the area with the loot secured!", 6000, TRUE);
}

static void UpdatePendingZoneCashEscapes(int /*activeZone*/, int playerPed, Vec3 playerPos)
{
    if (!EntityExists(playerPed)) return;
    const BOOL dead = EntityDead(playerPed);
    const BOOL arrested = Native(H_IS_PLAYER_BEING_ARRESTED, 0, true) != 0;
    if (dead || arrested)
    {
        for (int i = 0; i < ZONE_COUNT; ++i)
        {
            Zone& z = g_zones[i];
            if (z.cashEscapePending || EntityExists(z.lootBagProp) || z.lootWearableBagSet)
            {
                RestoreLootBagWearable(z, playerPed);
                z.lootBagSuppressed = 1;
                if (z.cashCollected <= z.cashPaid) z.cashEscapePending = 0;
            }
        }
        return;
    }
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        Zone& z = g_zones[i];
        if (!z.cashEscapePending) continue;
        if (DistSq(playerPos, z.lootEscapeOrigin) >= 60.0f * 60.0f)
            FinalizeZoneCashPayout(z, playerPed);
    }
}

static BOOL RegisterPersistentPursuer(int ped, int playerPed)
{
    if (!EntityExists(ped) || EntityDead(ped)) return FALSE;
    for (int i = 0; i < MAX_PERSISTENT_PURSUERS; ++i)
        if (g_persistentPursuerHandles[i] == ped) return TRUE;
    for (int i = 0; i < MAX_PERSISTENT_PURSUERS; ++i)
    {
        if (g_persistentPursuerHandles[i] != 0) continue;
        g_persistentPursuerHandles[i] = ped;
        Native(H_SET_PED_KEEP_TASK, ped, true);
        if (EntityExists(playerPed)) Native(H_TASK_COMBAT_PED, ped, playerPed, 0, 16);
        return TRUE;
    }
    return FALSE;
}

static void UpdatePersistentWorldEntities(int playerPed, Vec3 playerPos, BOOL playerEliminated)
{
    const float cleanupSq = PURSUER_CLEANUP_DISTANCE * PURSUER_CLEANUP_DISTANCE;
    for (int i = 0; i < MAX_PERSISTENT_PURSUERS; ++i)
    {
        int ped = g_persistentPursuerHandles[i];
        if (!ped) continue;
        if (!EntityExists(ped)) { g_persistentPursuerHandles[i] = 0; continue; }
        // A living pursuer remains in the world while it can still reach the
        // player. Dead pursuers are retained as bodies until the same distance
        // threshold; player death/arrest clears all pursuit remnants immediately.
        // Keep the corpse of a defeated pursuer too; it is removed only after
        // the player is beyond the cleanup radius (or is eliminated/arrested).
        if (playerEliminated || DistSq(EntityCoords(ped), playerPos) > cleanupSq)
        {
            Native(H_SET_PED_KEEP_TASK, ped, false);
            Native(H_DELETE_ENTITY, &ped);
            g_persistentPursuerHandles[i] = 0;
        }
    }

    for (int zone = 0; zone < ZONE_COUNT; ++zone)
    {
        for (int slot = 0; slot < MAX_GUARDS; ++slot)
        {
            int body = g_deadGuardBodies[zone][slot];
            if (!body) continue;
            if (!EntityExists(body)) { g_deadGuardBodies[zone][slot] = 0; continue; }
            if (playerEliminated || DistSq(EntityCoords(body), playerPos) > cleanupSq)
            {
                Native(H_DELETE_ENTITY, &body);
                g_deadGuardBodies[zone][slot] = 0;
            }
        }
    }
}


static void CleanupActiveZone(Zone& z, int playerPed, BOOL preservePursuers)
{
    AbortCashGrabScene(z, playerPed, FALSE);
    FinalizeZoneCashPayout(z, playerPed);
    if (z.lootGrabPlayerFrozen && EntityExists(playerPed))
        Native(H_FREEZE_ENTITY_POSITION, playerPed, false);
    z.lootGrabPlayerFrozen = 0;
    if (z.lootBlip) { int b = z.lootBlip; Native(H_REMOVE_BLIP, &b); z.lootBlip = 0; }
    for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
    {
        const int blip = LuxuryCarBlip(z, slot);
        if (blip) { int b = blip; Native(H_REMOVE_BLIP, &b); SetLuxuryCarBlip(z, slot, 0); }
    }
    const int zoneIndex = (int)(&z - g_zones);
    
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        int ped = z.peds[i];
        if (EntityExists(ped))
        {
            if (EntityDead(ped))
            {
                if (preservePursuers) g_deadGuardBodies[zoneIndex][i] = ped;
                else Native(H_DELETE_ENTITY, &ped);
            }
            else if (preservePursuers && z.warStarted && g_guardFiredAtPlayer[zoneIndex][i] &&
                RegisterPersistentPursuer(ped, playerPed))
            {
                // This hostile NPC has actually fired in the engagement. It is
                // detached from the territory roster and can keep pursuing.
                ped = 0;
            }
            else Native(H_DELETE_ENTITY, &ped);
        }
        z.peds[i] = 0;
        z.guardHome[i] = Vec3{ 0.0f, 0.0f, 0.0f };
        z.guardSightStartedAt[i] = 0;
        z.bodyInspectNervousGuards[i] = 0;
        z.bodyInspectSearchGuards[i] = 0;
        z.bodyInspectSearchRole[i] = 0;
        z.bodyInspectProcessedBodies[i] = 0;
        z.bodyInspectSearchMoveAt[i] = 0;
        z.bodyInspectSearchSpeechAt[i] = 0;
        g_guardPreWarCombatResetAt[zoneIndex][i] = 0;
        g_guardFiredAtPlayer[zoneIndex][i] = FALSE;
        if (!preservePursuers && g_deadGuardBodies[zoneIndex][i])
        {
            int body = g_deadGuardBodies[zoneIndex][i];
            if (EntityExists(body)) Native(H_DELETE_ENTITY, &body);
            g_deadGuardBodies[zoneIndex][i] = 0;
        }
    }
    z.bodyInspectActive = 0;
    z.bodyInspectGuard = 0;
    z.bodyInspectPos = Vec3{ 0.0f, 0.0f, 0.0f };
    z.bodyInspectStartedAt = 0;
    z.bodyInspectAnimStarted = 0;
    z.bodyInspectSearching = 0;
    z.bodyInspectSearchUntil = 0;
    z.highAlertResidual = 0;
    ClearLocalAlert(z);
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        z.bodyInspectSearchGuards[i] = 0;
        z.bodyInspectNervousGuards[i] = 0;
        z.bodyInspectSearchRole[i] = 0;
        z.bodyInspectSearchMoveAt[i] = 0;
        z.bodyInspectSearchSpeechAt[i] = 0;
    }
    z.spawnedCount = 0;
    z.stealthKillsCount = 0; z.totalKillsCount = 0; z.everSpottedOrWarned = 0;
    z.heistBonusPaid = 0; z.heistBonusAmount = 0;
    z.spawnTarget = z.remaining;
    z.nextVehicleAttemptAt = 0;
    z.nextDecorationAttemptAt = 0;
    z.spawnModelCursor = 0; z.spawnFailCount = 0; z.nextSpawnDiagnosticAt = 0;
    z.lootGrabPending = 0;
    z.lootGrabFinishAt = 0;
    z.lootGrabStackIndex = -1;
    if (EntityExists(z.lootHandProp)) DeleteCashObjectHandle(z.lootHandProp);
    z.lootHandProp = 0;
    // The empty/partially emptied table is a persistent world dressing prop.
    // Only uncollected money is streamed out; it is recreated when the sector returns.
    for (int t = 0; t < MAX_CASH_TABLES; ++t) DeleteCashTablePiles(z, t);
    for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
    {
        const int car = LuxuryCarHandle(z, slot);
        if (!EntityExists(car)) { SetLuxuryCarHandle(z, slot, 0); continue; }
        UINT64 inCarArgs[] = { Pack(playerPed), Pack(car), Pack(false) };
        if (NBool(H_IS_PED_IN_VEHICLE, inCarArgs, 3))
        {
            MarkLuxuryCarClaimed(z, slot);
            continue;
        }
        if (!LuxuryCarTaken(z, slot))
        { int handle = car; Native(H_DELETE_ENTITY, &handle); SetLuxuryCarHandle(z, slot, 0); }
    }
    for (int i = 0; i < 2; ++i)
    {
        const int car = z.decorCarHandles[i];
        if (!EntityExists(car)) { z.decorCarHandles[i] = 0; continue; }
        UINT64 inCarArgs[] = { Pack(playerPed), Pack(car), Pack(false) };
        if (NBool(H_IS_PED_IN_VEHICLE, inCarArgs, 3))
            z.decorCarHandles[i] = 0; // do not despawn a decorative car the player has entered
        else
        {
            int handle = car; Native(H_DELETE_ENTITY, &handle); z.decorCarHandles[i] = 0;
        }
    }
    if (EntityExists(z.fbiHelicopterHandle))
    {
        UINT64 inHeliArgs[] = { Pack(playerPed), Pack(z.fbiHelicopterHandle), Pack(false) };
        if (NBool(H_IS_PED_IN_VEHICLE, inHeliArgs, 3)) z.fbiHelicopterHandle = 0;
        else { int heli = z.fbiHelicopterHandle; Native(H_DELETE_ENTITY, &heli); z.fbiHelicopterHandle = 0; }
    }
    z.nextFbiHelicopterAttemptAt = 0;
    z.nextAssetDiagnosticAt = 0;
}

static void ResetZoneForRespawn(Zone& z)
{
    // This function is called only while the sector is unloaded/cooling down,
    // or once on first entry when migrating a drained v5 save from the old bug.
    const UINT32 oldTakenMask = z.luxuryCarTakenMask;

    const int zoneIndex = (int)(&z - g_zones);
    
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        int ped = z.peds[i];
        if (EntityExists(ped)) Native(H_DELETE_ENTITY, &ped);
        z.peds[i] = 0;
        z.guardHome[i] = Vec3{0.0f,0.0f,0.0f};
        z.guardSightStartedAt[i] = 0;
        g_guardPreWarCombatResetAt[zoneIndex][i] = 0;
        g_guardFiredAtPlayer[zoneIndex][i] = FALSE;
        g_guardDamagedAt[zoneIndex][i] = 0;
        g_guardDamageWasGunshot[zoneIndex][i] = FALSE;
        g_guardDamageWasSuppressed[zoneIndex][i] = FALSE;
        g_guardDamageWasHeadshot[zoneIndex][i] = FALSE;
        g_guardDamageWasMelee[zoneIndex][i] = FALSE;
        g_guardWoundReacted[zoneIndex][i] = FALSE;
        g_guardNearMissUntil[zoneIndex][i] = 0;
        g_guardPartnerNoticeAt[zoneIndex][i] = 0;
        g_guardPartnerWindowUntil[zoneIndex][i] = 0;
        g_guardPartnerAimAt[zoneIndex][i] = 0;
        g_guardPartnerCoverAt[zoneIndex][i] = 0;
        g_guardPartnerBody[zoneIndex][i] = 0;
        g_guardPartnerNoticed[zoneIndex][i] = FALSE;
        g_guardDistractionUntil[zoneIndex][i] = 0;
        g_guardDistractionActive[zoneIndex][i] = FALSE;
        g_guardSurrenderStartedAt[zoneIndex][i] = 0;
        g_guardSurrenderActive[zoneIndex][i] = FALSE;
        g_guardSurrenderAnimStarted[zoneIndex][i] = FALSE;
        g_guardBribeTraitorUntil[zoneIndex][i] = 0;
        int body = g_deadGuardBodies[zoneIndex][i];
        if (EntityExists(body)) Native(H_DELETE_ENTITY, &body);
        g_deadGuardBodies[zoneIndex][i] = 0;
    }
    z.spawnedCount = 0;
    z.stealthKillsCount = 0; z.totalKillsCount = 0; z.everSpottedOrWarned = 0;
    z.heistBonusPaid = 0; z.heistBonusAmount = 0;
    z.spawnTarget = EffectiveGuardCount(z);
    z.spawnModelCursor = 0;
    z.remaining = EffectiveGuardCount(z);
    z.warStarted = 0;
    z.warningActive = 0; z.warningGuardPed = 0; z.warningStartedAt = 0;
    z.warningGraceMs = 5000u; z.warningAnimationStarted = 0;
    z.warningGuardWasBeyondTwoMeters = 0; z.warningNextMessageAt = 0;
    z.warningGuardCount = 0;
    for (int w = 0; w < 3; ++w)
    {
        z.warningGuards[w] = 0;
        z.warningGuardNextActionAt[w] = 0;
        z.warningGuardNextSpeechAt[w] = 0;
    }
    z.finalAimActive = 0; z.finalAimStartedAt = 0;
    z.finalAimNextAimAt = 0; z.finalAimNextSpeechAt = 0;
    z.lootWitnessedHold = 0; z.lootWitnessedPendingWar = 0;
    z.lootWitnessedStartedAt = 0; z.lootWitnessedTablePosition = z.stashPos;
    z.suspicionLevel = 0.0f; z.suspicionLastUpdatedAt = 0;
    z.suspicionGuardPed = 0; z.nextJudgementSpeechAt = 0;
    z.highAlertResidual = 0;
    ClearLocalAlert(z);

    if (EntityExists(z.lootHandProp)) DeleteCashObjectHandle(z.lootHandProp);
    z.lootHandProp = 0;
    RestoreLootBagWearable(z, (int)Native0(H_PLAYER_PED_ID));
    z.lootBagSuppressed = 0;
    if (EntityExists(z.lootSceneBagProp)) { int bag = z.lootSceneBagProp; Native(H_DELETE_ENTITY, &bag); }
    z.lootSceneBagProp = 0;
    z.lootGrabPending = 0;
    z.lootGrabPlayerFrozen = 0;
    z.lootGrabFinishAt = 0;
    z.lootGrabStackIndex = -1;
    z.lootGrabScene = 0;
    z.lootGrabStage = 0; z.lootGrabTableIndex = -1;
    z.lootGrabStackRemoved = 0; z.lootGrabPileCount = 0; z.lootGrabCurrentPileDeleted = 0; z.lootGrabCurrentPileCredited = 0;
    z.lootGrabCashTotal = 0; z.lootGrabCashEarned = 0; z.lootGrabRate = 2.75f;
    z.lootGrabStageStartedAt = 0;
    z.lootSavedWeapon = 0; z.lootWeaponStowed = 0;
    for (int stack = 0; stack < CASH_STACKS; ++stack) z.cashStackTableIndex[stack] = -1;
    for (int table = 0; table < MAX_CASH_TABLES; ++table)
    {
        DeleteCashTablePiles(z, table);
        z.cashTrolleyReplacePending[table] = 0;
        z.cashTrolleyDesiredEmpty[table] = 0;
    }

    // Cash trolleys are persistent scene dressing. Keep valid table entities, but
    // clear stale handles so missing tables are recreated on the next activation.
    for (int t = 0; t < MAX_CASH_TABLES; ++t)
    {
        if (!EntityExists(z.cashTableObjects[t]))
        {
            z.cashTableObjects[t] = 0;
            z.cashTablePositions[t] = Vec3{0.0f,0.0f,0.0f};
        }
    }
    z.cashTableObject = z.cashTableObjects[0];

    if (z.lootBlip)
    {
        int b = z.lootBlip;
        Native(H_REMOVE_BLIP, &b);
        z.lootBlip = 0;
    }

    for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
    {
        const int car = LuxuryCarHandle(z, slot);
        // Claimed vehicles may belong to the player; leave those world entities
        // alone and detach them from the next cycle's objective registry.
        if (EntityExists(car) && (oldTakenMask & (1u << (UINT32)slot)) == 0)
        {
            int removeCar = car;
            Native(H_DELETE_ENTITY, &removeCar);
        }
        const int blip = LuxuryCarBlip(z, slot);
        if (blip)
        {
            int removeBlip = blip;
            Native(H_REMOVE_BLIP, &removeBlip);
        }
        SetLuxuryCarHandle(z, slot, 0);
        SetLuxuryCarBlip(z, slot, 0);
        z.luxuryCarPositions[slot] = Vec3{0.0f,0.0f,0.0f};
        z.luxuryCarModels[slot] = nullptr;
    }
    for (int i = 0; i < 2; ++i)
    {
        if (EntityExists(z.decorCarHandles[i]))
        {
            int decor = z.decorCarHandles[i];
            Native(H_DELETE_ENTITY, &decor);
        }
        z.decorCarHandles[i] = 0;
        z.decorModelNames[i] = nullptr;
    }
    if (EntityExists(z.fbiHelicopterHandle))
    {
        const int playerPed = (int)Native0(H_PLAYER_PED_ID);
        UINT64 inHeliArgs[] = { Pack(playerPed), Pack(z.fbiHelicopterHandle), Pack(false) };
        if (!NBool(H_IS_PED_IN_VEHICLE, inHeliArgs, 3))
        {
            int heli = z.fbiHelicopterHandle;
            Native(H_DELETE_ENTITY, &heli);
        }
    }
    z.fbiHelicopterHandle = 0;
    z.nextFbiHelicopterAttemptAt = 0;
    z.nextAssetDiagnosticAt = 0;

    z.cashTaken = 0;
    z.cashCollected = 0;
    z.cashPaid = 0;
    z.cashStacksCollected = 0;
    z.cashStackCollectedMask = 0u;
    z.cashEscapePending = 0; z.lootBagSuppressed = 0;
    for (int t = 0; t < MAX_CASH_TABLES; ++t)
    {
        z.cashTablePileCollectedCount[t] = 0;
        z.cashTableRewardRemaining[t] = -1;
    }
    z.carTaken = 0;
    z.carSold = 0;
    z.luxuryCarTakenMask = 0;
    z.luxuryCarResolvedMask = 0;
    z.cooldownMinutesRemaining = 0;
    z.cooldownLastClockMinute = ClockMinuteOfDay();
    z.needsRespawn = 0;
    z.nextVehicleAttemptAt = 0;
    z.nextDecorationAttemptAt = 0;
    ++z.respawnGeneration;
    ApplyZoneCooldownAppearance(z);
    z.nextSpawnAt = 0;
    z.nextDetectionAt = 0;
    z.nextAssetAttemptAt = 0;
    z.nextPreloadAt = 0;
    z.nextSaveAt = 0;
    UpdateMapLabels(z);
    SaveProgress();
    LogLine("INFO: territory cycle reset; guards, cash bundles, and luxury-car objectives will respawn.");
}

// Resolve the same heist duffel appearance for every territory. GTA uses
// different clothing slots for Story protagonists and Freemode peds:
// Story protagonists: component 9, drawable 1.
// Freemode male:       component 5, drawable 45.
// Freemode female:     component 5, drawable 82 when available (44 is the
//                      base-game female Heists duffel compatibility drawable).
// Other replacement models use the first supported equivalent; no persistent
// world prop is spawned or attached to the player's back.
static BOOL ResolveLootBagComponent(int playerPed, UINT32 playerModel,
    int& componentOut, int& drawableOut)
{
    const UINT32 storyMichael = Joaat("player_zero");
    const UINT32 storyFranklin = Joaat("player_one");
    const UINT32 storyTrevor = Joaat("player_two");
    const UINT32 freemodeMale = Joaat("mp_m_freemode_01");
    const UINT32 freemodeFemale = Joaat("mp_f_freemode_01");

    componentOut = -1;
    drawableOut = -1;

    if (playerModel == storyMichael || playerModel == storyFranklin || playerModel == storyTrevor)
    {
        componentOut = 9;
        drawableOut = 1;
    }
    else if (playerModel == freemodeMale)
    {
        componentOut = 5;
        drawableOut = 45;
    }
    else if (playerModel == freemodeFemale)
    {
        componentOut = 5;
        const int drawableCount = (int)Native(H_GET_NUMBER_OF_PED_DRAWABLE_VARIATIONS, playerPed, componentOut);
        drawableOut = (drawableCount > 82) ? 82 : 44;
    }
    else
    {
        const int bagDrawableCount = (int)Native(H_GET_NUMBER_OF_PED_DRAWABLE_VARIATIONS, playerPed, 5);
        if (bagDrawableCount > 45)
        {
            componentOut = 5;
            drawableOut = 45;
        }
        else
        {
            const int storyBagDrawableCount = (int)Native(H_GET_NUMBER_OF_PED_DRAWABLE_VARIATIONS, playerPed, 9);
            if (storyBagDrawableCount > 1)
            {
                componentOut = 9;
                drawableOut = 1;
            }
        }
    }

    if (componentOut < 0 || drawableOut < 0) return FALSE;
    const int availableDrawables = (int)Native(H_GET_NUMBER_OF_PED_DRAWABLE_VARIATIONS,
        playerPed, componentOut);
    return drawableOut < availableDrawables;
}

static void RestoreLootBagWearable(Zone& z, int playerPed)
{
    // Clean up a legacy persistent prop if one exists from an older runtime.
    if (EntityExists(z.lootBagProp))
    {
        int bag = z.lootBagProp;
        Native(H_DETACH_ENTITY, bag, true, true);
        Native(H_DELETE_ENTITY, &bag);
    }
    z.lootBagProp = 0;

    if (z.lootWearableBagSet && EntityExists(playerPed) &&
        (UINT32)Native(H_GET_ENTITY_MODEL, playerPed) == z.lootBagPedModel &&
        z.lootBagComponent >= 0 && z.lootBagComponent < 12)
    {
        Native(H_SET_PED_COMPONENT_VARIATION, playerPed, z.lootBagComponent,
            z.lootPrevBagDrawable, z.lootPrevBagTexture, 0);
    }
    z.lootWearableBagSet = 0;
    z.lootBagComponent = -1;
    z.lootPrevBagDrawable = 0;
    z.lootPrevBagTexture = 0;
    z.lootBagPedModel = 0;
}

static void EnsureLootBag(Zone& z, int playerPed)
{
    if (!EntityExists(playerPed) || z.lootBagSuppressed) return;

    const UINT32 playerModel = (UINT32)Native(H_GET_ENTITY_MODEL, playerPed);
    int bagComponent = -1;
    int bagDrawable = -1;
    if (!ResolveLootBagComponent(playerPed, playerModel, bagComponent, bagDrawable)) return;

    // Remove any persistent prop left by an older version. The new persistent
    // bag is clothing-only; CREATE_OBJECT is reserved for the temporary props
    // required by the synchronized pickup animation.
    if (EntityExists(z.lootBagProp))
    {
        int oldBag = z.lootBagProp;
        Native(H_DETACH_ENTITY, oldBag, true, true);
        Native(H_DELETE_ENTITY, &oldBag);
        z.lootBagProp = 0;
    }

    if (z.lootWearableBagSet)
    {
        if (z.lootBagPedModel == playerModel && z.lootBagComponent == bagComponent)
        {
            // Synchronized scenes or other outfit changes may clear the visual;
            // re-apply the same component without overwriting the saved outfit.
            if ((int)Native(H_GET_PED_DRAWABLE_VARIATION, playerPed, bagComponent) != bagDrawable)
                Native(H_SET_PED_COMPONENT_VARIATION, playerPed, bagComponent, bagDrawable, 0, 0);
            return;
        }

        // The player model changed while the robbery was pending. The saved
        // variation belongs to the previous model and must not be applied to
        // the replacement ped.
        z.lootWearableBagSet = 0;
        z.lootBagComponent = -1;
        z.lootPrevBagDrawable = 0;
        z.lootPrevBagTexture = 0;
        z.lootBagPedModel = 0;
    }

    z.lootPrevBagDrawable = (int)Native(H_GET_PED_DRAWABLE_VARIATION, playerPed, bagComponent);
    z.lootPrevBagTexture = (int)Native(H_GET_PED_TEXTURE_VARIATION, playerPed, bagComponent);
    z.lootBagComponent = bagComponent;
    z.lootBagPedModel = playerModel;
    Native(H_SET_PED_COMPONENT_VARIATION, playerPed, bagComponent, bagDrawable, 0, 0);

    // Validate the requested drawable before claiming ownership of the outfit
    // change. If the model rejected it, leave the player's original clothing.
    if ((int)Native(H_GET_PED_DRAWABLE_VARIATION, playerPed, bagComponent) != bagDrawable)
    {
        Native(H_SET_PED_COMPONENT_VARIATION, playerPed, bagComponent,
            z.lootPrevBagDrawable, z.lootPrevBagTexture, 0);
        z.lootBagComponent = -1;
        z.lootPrevBagDrawable = 0;
        z.lootPrevBagTexture = 0;
        z.lootBagPedModel = 0;
        return;
    }

    z.lootWearableBagSet = 1;
}

static void BeginZone(Zone& z, int playerPed)
{
    // A completed cooldown always rebuilds a flagged territory, regardless of
    // stale cash accounting. Also recover drained legacy saves whose respawn flag
    // was not persisted by an older release. Reset happens before any assets spawn.
    if (z.cooldownMinutesRemaining <= 0 &&
        (z.needsRespawn || (z.remaining <= 0 && !z.cashTaken)))
    {
        ResetZoneForRespawn(z);
        Notify("TERRITORY RESTOCKED. The gang has replenished its supplies.", 5000, TRUE);
    }
    // Pre-request all gang character assets as soon as the player is still on
    // the approach margin; actual creation remains incremental and nonblocking.
    for (int i = 0; i < 3; ++i) Native(H_REQUEST_MODEL, Joaat(z.gangModels[i]));
    Native(H_REQUEST_MODEL, Joaat(LootPileModelName(z)));
    Native(H_REQUEST_MODEL, Joaat("hei_p_m_bag_var22_arm_s")); // temporary synchronized-scene bag only
    Native(H_REQUEST_ANIM_DICT, CASH_ANIM_DICT);
    CreateLootTableAndCar(z);
    CreateLocalObjectiveBlips(z);
    ConfigureGangRelationship(z, playerPed);
    const int zoneIndex = (int)(&z - g_zones);
    g_nextGuardPolicyEnforceAt[zoneIndex] = 0;
    for (int i = 0; i < MAX_GUARDS; ++i)
        g_guardPreWarCombatResetAt[zoneIndex][i] = 0;
    z.spawnedCount = 0;
    z.spawnTarget = z.remaining;
    z.spawnModelCursor = 0; z.spawnFailCount = 0; z.nextSpawnDiagnosticAt = 0;
    z.nextSpawnAt = GameTimer() + 120;
    z.nextAssetAttemptAt = GameTimer() + 120;
    z.nextPreloadAt = GameTimer() + 900;
    z.nextDetectionAt = GameTimer() + GUARD_DETECTION_SCAN_INTERVAL_MS;
    z.suspicionLastUpdatedAt = GameTimer();
    z.lootGrabPending = 0;
    z.lootGrabStackIndex = -1;
    z.lootGrabPlayerFrozen = 0;
    z.lootGrabScene = 0;
    z.lootGrabStage = 0; z.lootGrabTableIndex = -1;
    z.lootGrabStackRemoved = 0; z.lootGrabPileCount = 0; z.lootGrabCurrentPileDeleted = 0; z.lootGrabCurrentPileCredited = 0;
    z.lootGrabCashTotal = 0; z.lootGrabCashEarned = 0; z.lootGrabRate = 2.75f;
    z.lootGrabStageStartedAt = 0;
    ClearCashGrabWatchdog();
    z.lootSavedWeapon = 0; z.lootWeaponStowed = 0;
    if (EntityExists(z.lootSceneBagProp)) { int bag = z.lootSceneBagProp; Native(H_DELETE_ENTITY, &bag); }
    z.lootSceneBagProp = 0;
    if (z.cashEscapePending && !EntityExists(z.lootBagProp) && !z.lootWearableBagSet) EnsureLootBag(z, playerPed);
    if (!g_cashAnimReady) LoadCashGrabAnimation();
    if (z.cooldownMinutesRemaining <= 0)
    {
        char arrival[224];
        FormatBandArrival(z, arrival, 224);
        Notify(arrival, 6500, TRUE);
    }
}

static int GetPlayerMoneyStat(int playerPed)
{
    UINT32 model = (UINT32)Native(H_GET_ENTITY_MODEL, playerPed);
    if (model == Joaat("player_zero")) return (int)Joaat("SP0_TOTAL_CASH");
    if (model == Joaat("player_one"))  return (int)Joaat("SP1_TOTAL_CASH");
    if (model == Joaat("player_two"))  return (int)Joaat("SP2_TOTAL_CASH");
    return 0;
}

static BOOL GrantCashAmount(int playerPed, int amount)
{
    if (amount <= 0) return FALSE;
    int stat = GetPlayerMoneyStat(playerPed);
    if (!stat) { Notify("The active character does not support Story Mode cash."); return FALSE; }
    int money = 0;
    UINT64 getArgs[] = { Pack((UINT32)stat), Pack(&money), Pack(-1) };
    if (!NBool(H_STAT_GET_INT, getArgs, 3)) { Notify("Your cash balance could not be checked; this bundle will remain on the table."); return FALSE; }
    if (money < 0 || money > 2147483647 - amount) { Notify("The cash limit has been reached; this bundle will remain on the table."); return FALSE; }
    UINT64 setArgs[] = { Pack((UINT32)stat), Pack(money + amount), Pack(true) };
    if (!NBool(H_STAT_SET_INT, setArgs, 3)) { Notify("Cash could not be added; this bundle will remain on the table."); return FALSE; }
    return TRUE;
}

static BOOL ChargeCashAmount(int playerPed, int amount)
{
    if (amount <= 0) return FALSE;
    const int stat = GetPlayerMoneyStat(playerPed);
    if (!stat) { Notify("The active character does not support Story Mode cash."); return FALSE; }
    int money = 0;
    UINT64 getArgs[] = { Pack((UINT32)stat), Pack(&money), Pack(-1) };
    if (!NBool(H_STAT_GET_INT, getArgs, 3)) { Notify("Your cash balance could not be checked."); return FALSE; }
    if (money < amount) { Notify("You need $600,000 to keep the supercar."); return FALSE; }
    UINT64 setArgs[] = { Pack((UINT32)stat), Pack(money - amount), Pack(true) };
    if (!NBool(H_STAT_SET_INT, setArgs, 3)) { Notify("The $600,000 charge could not be completed."); return FALSE; }
    return TRUE;
}

static int GetLuxurySaleOffer(int vehicle)
{
    if (!EntityExists(vehicle)) return 0;
    const UINT32 model = (UINT32)Native(H_GET_ENTITY_MODEL, vehicle);
    if (model == Joaat("infernus")) return 500000;
    if (model == Joaat("vacca")) return 1000000;
    if (model == Joaat("cheetah")) return 3000000;
    if (model == Joaat("adder")) return 1200000;
    if (model == Joaat("entityxf")) return 2000000;
    if (model == Joaat("ninef2")) return 500000;
    if (model == Joaat("stockade")) return 5000000;
    if (model == Joaat("dominator")) return 850000;
    return 0;
}

static void InitializeSalePoint()
{
    // Rural buyer yard beside Lucky Jim's Ranch, Grapeseed (base-game farm).
    // The interaction point sits on the open yard, not inside the house/barn.
    g_sale.point = Vec3{ 2252.8f, 5168.0f, 59.6f };
    g_sale.mechanicPos = Vec3{ 2257.0f, 5165.3f, 59.6f };
    g_sale.mechanicHeading = 205.0f;
    g_sale.blip = 0;
    g_sale.mechanicPed = 0;
    g_sale.resolvedVehicle = 0;
    g_sale.nextMechanicAttemptAt = 0;
    g_sale.nextPromptAt = 0;

    g_sale.blip = (int)Native(H_ADD_BLIP_FOR_COORD,
        g_sale.point.x, g_sale.point.y, g_sale.point.z);
    if (g_sale.blip)
    {
        Native(H_SET_BLIP_SPRITE, g_sale.blip, 72); // Los Santos Customs / car workshop
        Native(H_SET_BLIP_COLOUR, g_sale.blip, 5);
        Native(H_SET_BLIP_SCALE, g_sale.blip, 0.86f);
        Native(H_SET_BLIP_DISPLAY, g_sale.blip, 3); // sale point only on pause map
        Native(H_SET_BLIP_AS_SHORT_RANGE, g_sale.blip, false);
        SetBlipName(g_sale.blip, "SUPERCAR BUYER | LUCKY JIM'S RANCH");
    }
}

static void UpdateSaleMechanic(Vec3 playerPos)
{
    const float d2 = DistSq(playerPos, g_sale.mechanicPos);
    if (d2 > 220.0f * 220.0f)
    {
        if (EntityExists(g_sale.mechanicPed))
        {
            int ped = g_sale.mechanicPed;
            Native(H_DELETE_ENTITY, &ped);
            g_sale.mechanicPed = 0;
        }
        return;
    }
    if (EntityExists(g_sale.mechanicPed)) return;
    const DWORD now = GameTimer();
    if ((INT32)(now - g_sale.nextMechanicAttemptAt) < 0) return;
    const int model = LoadModel("s_m_y_xmech_02");
    if (!model)
    {
        g_sale.nextMechanicAttemptAt = now + 250;
        return;
    }
    const float gz = GroundZ(g_sale.mechanicPos.x, g_sale.mechanicPos.y, g_sale.mechanicPos.z);
    const int ped = (int)Native(H_CREATE_PED, 4, (UINT32)model,
        g_sale.mechanicPos.x, g_sale.mechanicPos.y, gz, g_sale.mechanicHeading, false, false);
    if (EntityExists(ped))
    {
        Native(H_SET_ENTITY_AS_MISSION_ENTITY, ped, true, true);
        Native(H_TASK_START_SCENARIO, ped, "WORLD_HUMAN_CLIPBOARD", -1, true);
        Native(H_SET_PED_KEEP_TASK, ped, true);
        g_sale.mechanicPed = ped;
    }
    Native(H_SET_MODEL_NO_LONGER_NEEDED, (UINT32)model);
    g_sale.nextMechanicAttemptAt = now + 1000;
}

static int FindFeaturedCarZone(int vehicle, int* outSlot)
{
    if (outSlot) *outSlot = -1;
    if (!vehicle || !EntityExists(vehicle)) return -1;
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        Zone& z = g_zones[i];
        for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
        {
            if (LuxuryCarHandle(z, slot) == vehicle && LuxuryCarTaken(z, slot) &&
                !LuxuryCarResolved(z, slot) && GetLuxurySaleOffer(vehicle) > 0)
            {
                if (outSlot) *outSlot = slot;
                return i;
            }
        }
    }
    return -1;
}

static void UpdateLuxurySale(int playerPed, Vec3 playerPos)
{
    const float saleD2 = DistSq(playerPos, g_sale.point);
    if (saleD2 > 22.0f * 22.0f)
    {
        g_sale.resolvedVehicle = 0;
        return;
    }

    const int currentVehicle = (int)Native(H_GET_VEHICLE_PED_IS_IN, playerPed, true);
    if (g_sale.resolvedVehicle && g_sale.resolvedVehicle != currentVehicle)
    { g_sale.resolvedVehicle = 0; g_saleSelection = 0; }
    if (!EntityExists(currentVehicle))
    {
        g_sale.resolvedVehicle = 0;
        if ((INT32)(GameTimer() - g_sale.nextPromptAt) >= 0)
        {
            ShowHelp("~y~RURAL BUYER~s~  Bring an Infernus, Vacca, Cheetah, Adder, Entity XF, 9F Cabrio, Dominator or Brute Stockade from a heist. [A / E] INTERACT");
            g_sale.nextPromptAt = GameTimer() + 1800;
        }
        return;
    }

    const Vec3 vehiclePos = EntityCoords(currentVehicle);
    const BOOL vehicleAtPoint = DistSq(vehiclePos, g_sale.point) <= 20.0f * 20.0f;
    const BOOL playerBeside = DistSq(playerPos, vehiclePos) <= 12.0f * 12.0f;
    if (!vehicleAtPoint || !playerBeside)
    {
        g_sale.resolvedVehicle = 0;
        if ((INT32)(GameTimer() - g_sale.nextPromptAt) >= 0)
        {
            ShowHelp("~y~RURAL BUYER~s~  Park the vehicle in the yard and get out. [A / E] INTERACT");
            g_sale.nextPromptAt = GameTimer() + 1500;
        }
        return;
    }

    if (g_sale.resolvedVehicle == currentVehicle) return;
    int carSlot = -1;
    const int zoneIndex = FindFeaturedCarZone(currentVehicle, &carSlot);
    const int offer = GetLuxurySaleOffer(currentVehicle);
    if (zoneIndex < 0 || offer <= 0)
    {
        if (g_sale.resolvedVehicle != currentVehicle)
        {
            Notify("VEHICLE NOT ACCEPTED. Only target vehicles registered to heist territories can be sold.");
            g_sale.resolvedVehicle = currentVehicle;
        }
        return;
    }
    if (g_sale.resolvedVehicle == currentVehicle) return;

    const UINT32 currentModel = (UINT32)Native(H_GET_ENTITY_MODEL, currentVehicle);
    const BOOL leftPressed = Native(H_IS_CONTROL_JUST_PRESSED, 0, 174) != 0;
    const BOOL rightPressed = Native(H_IS_CONTROL_JUST_PRESSED, 0, 175) != 0;
    if (leftPressed || rightPressed) g_saleSelection = g_saleSelection == 0 ? 1 : 0;
    if ((INT32)(GameTimer() - g_sale.nextPromptAt) >= 0)
    {
        const char* sellPrompt = "~y~PEGASSI INFERNUS~s~  ~g~SELL $500,000~s~  |  ~INPUT_CELLPHONE_RIGHT~ KEEP $600,000  |  [A / E] CONFIRM";
        const char* keepPrompt = "~y~PEGASSI INFERNUS~s~  ~INPUT_CELLPHONE_LEFT~ SELL $500,000  |  ~g~KEEP $600,000~s~  |  [A / E] CONFIRM";
        if (currentModel == Joaat("adder"))
        {
            sellPrompt = "~y~TRUFFADE ADDER~s~  ~g~SELL $1,200,000~s~  |  ~INPUT_CELLPHONE_RIGHT~ KEEP $600,000  |  [A / E] CONFIRM";
            keepPrompt = "~y~TRUFFADE ADDER~s~  ~INPUT_CELLPHONE_LEFT~ SELL $1,200,000  |  ~g~KEEP $600,000~s~  |  [A / E] CONFIRM";
        }
        else if (currentModel == Joaat("entityxf"))
        {
            sellPrompt = "~y~OVERFLOD ENTITY XF~s~  ~g~SELL $2,000,000~s~  |  ~INPUT_CELLPHONE_RIGHT~ KEEP $600,000  |  [A / E] CONFIRM";
            keepPrompt = "~y~OVERFLOD ENTITY XF~s~  ~INPUT_CELLPHONE_LEFT~ SELL $2,000,000  |  ~g~KEEP $600,000~s~  |  [A / E] CONFIRM";
        }
        else if (currentModel == Joaat("ninef2"))
        {
            sellPrompt = "~y~OBEY 9F CABRIO~s~  ~g~SELL $500,000~s~  |  ~INPUT_CELLPHONE_RIGHT~ KEEP $600,000  |  [A / E] CONFIRM";
            keepPrompt = "~y~OBEY 9F CABRIO~s~  ~INPUT_CELLPHONE_LEFT~ SELL $500,000  |  ~g~KEEP $600,000~s~  |  [A / E] CONFIRM";
        }
        else if (offer == 1000000)
        {
            sellPrompt = "~y~PEGASSI VACCA~s~  ~g~SELL $1,000,000~s~  |  ~INPUT_CELLPHONE_RIGHT~ KEEP $600,000  |  [A / E] CONFIRM";
            keepPrompt = "~y~PEGASSI VACCA~s~  ~INPUT_CELLPHONE_LEFT~ SELL $1,000,000  |  ~g~KEEP $600,000~s~  |  [A / E] CONFIRM";
        }
        else if (offer == 3000000)
        {
            sellPrompt = "~y~GROTTI CHEETAH~s~  ~g~SELL $3,000,000~s~  |  ~INPUT_CELLPHONE_RIGHT~ KEEP $600,000  |  [A / E] CONFIRM";
            keepPrompt = "~y~GROTTI CHEETAH~s~  ~INPUT_CELLPHONE_LEFT~ SELL $3,000,000  |  ~g~KEEP $600,000~s~  |  [A / E] CONFIRM";
        }
        else if (offer == 5000000)
        {
            sellPrompt = "~y~BRUTE STOCKADE~s~  ~g~SELL $5,000,000~s~  |  ~INPUT_CELLPHONE_RIGHT~ KEEP $600,000  |  [A / E] CONFIRM";
            keepPrompt = "~y~BRUTE STOCKADE~s~  ~INPUT_CELLPHONE_LEFT~ SELL $5,000,000  |  ~g~KEEP $600,000~s~  |  [A / E] CONFIRM";
        }
        else if (offer == 850000)
        {
            sellPrompt = "~y~VAPID DOMINATOR~s~  ~g~SELL $850,000~s~  |  ~INPUT_CELLPHONE_RIGHT~ KEEP $600,000  |  [A / E] CONFIRM";
            keepPrompt = "~y~VAPID DOMINATOR~s~  ~INPUT_CELLPHONE_LEFT~ SELL $850,000  |  ~g~KEEP $600,000~s~  |  [A / E] CONFIRM";
        }
        ShowHelp(g_saleSelection == 0 ? sellPrompt : keepPrompt);
        g_sale.nextPromptAt = GameTimer() + 850;
    }

    const BOOL confirmPressed = Native(H_IS_CONTROL_JUST_PRESSED, 0, 51) != 0 ||
        Native(H_IS_CONTROL_JUST_PRESSED, 0, 201) != 0 ||
        Native(H_IS_CONTROL_JUST_PRESSED, 2, 201) != 0; // keyboard E / Xbox A frontend accept
    if (!confirmPressed) return;

    Zone& z = g_zones[zoneIndex];
    if (g_saleSelection == 0)
    {
        if (GrantCashAmount(playerPed, offer))
        {
            MarkLuxuryCarResolved(z, carSlot);
            const int blip = LuxuryCarBlip(z, carSlot);
            if (blip) { int b = blip; Native(H_REMOVE_BLIP, &b); SetLuxuryCarBlip(z, carSlot, 0); }
            g_sale.resolvedVehicle = currentVehicle;
            g_salePendingVehicle = currentVehicle;
            g_salePendingZone = zoneIndex;
            g_salePendingSlot = carSlot;
            g_salePendingStartedAt = GameTimer();
            UINT64 inCarArgs[] = { Pack(playerPed), Pack(currentVehicle), Pack(false) };
            if (NBool(H_IS_PED_IN_VEHICLE, inCarArgs, 3))
                Native(H_TASK_LEAVE_VEHICLE, playerPed, currentVehicle, 0);
            UpdateMapLabels(z);
            SaveProgress();
            if (currentModel == Joaat("adder")) Notify("TRUFFADE ADDER SOLD. You received $1,200,000.");
            else if (currentModel == Joaat("entityxf")) Notify("OVERFLOD ENTITY XF SOLD. You received $2,000,000.");
            else if (currentModel == Joaat("ninef2")) Notify("OBEY 9F CABRIO SOLD. You received $500,000.");
            else if (offer == 3000000) Notify("CHEETAH SOLD. You received $3,000,000.");
            else if (offer == 5000000) Notify("BRUTE STOCKADE SOLD. You received $5,000,000.");
            else if (offer == 850000) Notify("VAPID DOMINATOR SOLD. You received $850,000.");
            else if (offer == 1000000) Notify("PEGASSI VACCA SOLD. You received $1,000,000.");
            else Notify("INFERNUS SOLD. You received $500,000.");
        }
    }
    else if (ChargeCashAmount(playerPed, 600000))
    {
        MarkLuxuryCarResolved(z, carSlot);
        const int blip = LuxuryCarBlip(z, carSlot);
        if (blip) { int b = blip; Native(H_REMOVE_BLIP, &b); SetLuxuryCarBlip(z, carSlot, 0); }
        g_sale.resolvedVehicle = currentVehicle;
        UpdateMapLabels(z);
        SaveProgress();
        Notify("YOU KEEP THE SUPERCAR. $600,000 was charged and the vehicle is still yours.");
    }
}

static void FinalizePendingCarSale(int playerPed)
{
    if (!g_salePendingVehicle) return;
    const DWORD age = GameTimer() - g_salePendingStartedAt;
    UINT64 inVehicleArgs[] = { Pack(playerPed), Pack(g_salePendingVehicle), Pack(false) };
    const BOOL stillInside = NBool(H_IS_PED_IN_VEHICLE, inVehicleArgs, 3);
    if (stillInside)
    {
        if (age >= 3000)
        {
            Native(H_TASK_LEAVE_VEHICLE, playerPed, g_salePendingVehicle, 0);
            g_salePendingStartedAt = GameTimer();
        }
        return; // never delete the car while the player is still seated in it
    }

    if (EntityExists(g_salePendingVehicle))
    {
        int car = g_salePendingVehicle;
        Native(H_DELETE_ENTITY, &car);
    }
    if (g_salePendingZone >= 0 && g_salePendingZone < ZONE_COUNT && g_salePendingSlot >= 0)
    {
        Zone& soldZone = g_zones[g_salePendingZone];
        if (LuxuryCarHandle(soldZone, g_salePendingSlot) == g_salePendingVehicle)
            SetLuxuryCarHandle(soldZone, g_salePendingSlot, 0);
    }
    g_salePendingVehicle = 0;
    g_salePendingZone = -1;
    g_salePendingSlot = -1;
    g_salePendingStartedAt = 0;
    Notify("SALE COMPLETE. The supercar payment has been added to your cash.");
}

static void CompleteCashGrab(Zone& z, int playerPed)
{
    if (!z.lootGrabPending) return;
    const int tableIndex = z.lootGrabTableIndex;
    const int tablePileCount = z.lootGrabPileCount;
    const int sessionPiles = z.lootGrabStackRemoved;
    const int sessionCash = z.lootGrabCashEarned;
    const BOOL userCancelled = z.lootGrabCancelRequested ? TRUE : FALSE;
    z.lootGrabPending = 0;
    z.lootGrabStackIndex = -1;
    if (z.lootWeaponStowed && EntityExists(playerPed))
        Native(H_SET_CURRENT_PED_WEAPON, playerPed, z.lootSavedWeapon, true);
    z.lootSavedWeapon = 0; z.lootWeaponStowed = 0;
    z.lootGrabScene = 0; z.lootGrabStage = 0;
    z.lootGrabTableIndex = -1;
    z.lootGrabStackRemoved = 0; z.lootGrabPileCount = 0;
    z.lootGrabCurrentPileDeleted = 0; z.lootGrabCurrentPileCredited = 0;
    z.lootGrabCashTotal = 0; z.lootGrabCashEarned = 0;
    z.lootGrabRate = 2.75f; z.lootGrabStageStartedAt = 0;
    z.lootGrabPlayerFrozen = 0; z.lootGrabCancelRequested = 0;
    ClearCashGrabWatchdog();
    if (EntityExists(z.lootSceneBagProp))
    {
        Native(H_STOP_SYNCHRONIZED_ENTITY_ANIM, z.lootSceneBagProp, -8.0f, true);
        int sceneBag = z.lootSceneBagProp; Native(H_DELETE_ENTITY, &sceneBag);
    }
    z.lootSceneBagProp = 0;
    if (EntityExists(playerPed)) Native(H_CLEAR_PED_TASKS_IMMEDIATELY, playerPed);
    if (EntityExists(z.lootHandProp))
    { Native(H_DETACH_ENTITY, z.lootHandProp, true, true); DeleteCashObjectHandle(z.lootHandProp); }
    z.lootHandProp = 0;

    if (tableIndex < 0 || tableIndex >= CashTablesForZone(z) || tablePileCount <= 0)
    {
        if (z.cashEscapePending && EntityExists(playerPed)) EnsureLootBag(z, playerPed);
        Notify("INCOMPLETE PICKUP. The remaining loot has been preserved.", 4000, FALSE);
        return;
    }
    const int totalPhysical = CashPilesForTable(z, tableIndex);
    const int collectedPhysical = z.cashTablePileCollectedCount[tableIndex];
    const BOOL tableComplete = collectedPhysical >= totalPhysical;
    if (tableComplete)
    {
        // Mark all logical reward slices assigned to this trolley only after its
        // last physical bundle has been placed into the bag.
        for (int stack = 0; stack < CASH_STACKS; ++stack)
            if (z.cashStackTableIndex[stack] == tableIndex)
                z.cashStackCollectedMask |= (1u << (UINT32)stack);
        z.cashTableRewardRemaining[tableIndex] = 0;
        DeleteCashTablePiles(z, tableIndex);
    }
    else
    {
        // A user cancellation or a scene interruption after an earlier completed
        // cycle leaves the remaining individual bundles on the same trolley.
        EnsureCashTablePiles(z, tableIndex);
    }
    z.cashStacksCollected = CashStackMaskCount(z.cashStackCollectedMask);
    if (z.cashStacksCollected >= CASH_STACKS || z.cashCollected >= z.cash)
    {
        z.cashStacksCollected = CASH_STACKS;
        z.cashStackCollectedMask = CashStackMaskLimit();
        z.cashCollected = z.cash;
        z.cashTaken = 1;
    }
    if (z.cashEscapePending && EntityExists(playerPed)) EnsureLootBag(z, playerPed);
    if (tableComplete)
    {
        char message[160]; int n = 0;
        n = AppendLiteral(message, n, "TABLE CLEARED: ", 150);
        n = AppendCompactMoney(message, n, sessionCash);
        n = AppendLiteral(message, n, ". Keep escaping to secure the loot.", 150);
        message[n < 159 ? n : 159] = 0;
        Notify(message, 5500, TRUE);
    }
    else if (userCancelled)
    {
        char message[120]; int n = 0;
        n = AppendLiteral(message, n, "PICKUP PAUSED: ", 116);
        n = AppendCompactMoney(message, n, sessionPiles);
        n = AppendLiteral(message, n, " bundles collected. You can return to the table.", 116);
        message[n < 119 ? n : 119] = 0;
        Notify(message, 4500, FALSE);
    }
    UpdateMapLabels(z);
    SaveProgress();
    if (z.lootWitnessedHold && HasCarriedLootBag(z))
    {
        z.lootWitnessedPendingWar = 1;
        z.lootWitnessedStartedAt = GameTimer();
    }
}

static int StartCashSynchronizedScene(Zone& z, int playerPed, const char* pedClip, const char* bagClip)
{
    if (!EntityExists(playerPed) || !EntityExists(z.lootSceneBagProp) ||
        z.lootGrabTableIndex < 0 || z.lootGrabTableIndex >= CashTablesForZone(z)) return 0;
    const int table = CashTableHandle(z, z.lootGrabTableIndex);
    if (!EntityExists(table)) return 0;
    const Vec3 origin = EntityCoords(table);
    // Use the live table rotation, not the zone's nominal heading. Every table
    // is created with a world transform and may have a small authored offset;
    // synchronized scenes must use the same rotation order (2) as the entity.
    UINT64 rotationArgs[] = { Pack(table), Pack(2) };
    Vec3 tableRotation = NativeVec3(H_GET_ENTITY_ROTATION, rotationArgs, 2);
    if (!FiniteWorldValue(tableRotation.x) || !FiniteWorldValue(tableRotation.y) ||
        !FiniteWorldValue(tableRotation.z))
        tableRotation = Vec3{ 0.0f, 0.0f, z.stashHeading };
    const int scene = (int)Native(H_CREATE_SYNCHRONIZED_SCENE,
        origin.x, origin.y, origin.z, tableRotation.x, tableRotation.y, tableRotation.z, 2);
    if (scene <= 0) return 0;
    Native(H_TASK_SYNCHRONIZED_SCENE, playerPed, scene, CASH_ANIM_DICT, pedClip,
        1.5f, -4.0f, 1, 16, 1148846080.0f, 0);
    Native(H_FORCE_ENTITY_AI_AND_ANIMATION_UPDATE, playerPed);
    const UINT64 played = Native(H_PLAY_SYNCHRONIZED_ENTITY_ANIM, z.lootSceneBagProp,
        scene, bagClip, CASH_ANIM_DICT, 4.0f, -8.0f, 0, 1148846080.0f);
    Native(H_FORCE_ENTITY_AI_AND_ANIMATION_UPDATE, z.lootSceneBagProp);
    const float sceneRate = (pedClip && pedClip[0] == 'g') ? z.lootGrabRate :
        ((pedClip && pedClip[0] == 'i') ? 1.50f : 1.60f);
    Native(H_SET_SYNCHRONIZED_SCENE_RATE, scene, sceneRate);
    if (!played)
    {
        Native(H_CLEAR_PED_TASKS, playerPed);
        return 0;
    }
    return scene;
}

static int EstimateOutstandingTableReward(const Zone& z, int tableIndex)
{
    if (tableIndex < 0 || tableIndex >= CashTablesForZone(z)) return 0;
    if (z.cashTableRewardRemaining[tableIndex] >= 0)
        return z.cashTableRewardRemaining[tableIndex];

    int logicalRemaining = CASH_STACKS - z.cashStacksCollected;
    int cashRemaining = z.cash - z.cashCollected;
    int tableReward = 0;
    // Calculate one deterministic amount for every remaining logical share.
    // Shares belonging to other trolleys still consume their slice so the total
    // cannot change depending on which physical trolley the player robs first.
    for (int stack = 0; stack < CASH_STACKS; ++stack)
    {
        if (CashStackCollected(z, stack)) continue;
        if (logicalRemaining <= 0 || cashRemaining <= 0) break;
        const int amount = (cashRemaining + logicalRemaining - 1) / logicalRemaining;
        if (z.cashStackTableIndex[stack] == tableIndex) tableReward += amount;
        cashRemaining -= amount;
        --logicalRemaining;
    }
    return tableReward;
}







static void InitializeCashTableRewardLedger(Zone& z)
{
    int calculated[MAX_CASH_TABLES] = {0,0,0,0,0};
    int logicalRemaining = CASH_STACKS - z.cashStacksCollected;
    int cashRemaining = z.cash - z.cashCollected;
    for (int stack = 0; stack < CASH_STACKS; ++stack)
    {
        if (CashStackCollected(z, stack)) continue;
        if (logicalRemaining <= 0 || cashRemaining <= 0) break;
        const int amount = (cashRemaining + logicalRemaining - 1) / logicalRemaining;
        const int tableIndex = (z.cashStackTableIndex[stack] >= 0 &&
            z.cashStackTableIndex[stack] < CashTablesForZone(z)) ?
            z.cashStackTableIndex[stack] : CashTableIndexForStack(z, stack);
        if (tableIndex >= 0 && tableIndex < MAX_CASH_TABLES)
            calculated[tableIndex] += amount;
        cashRemaining -= amount;
        --logicalRemaining;
    }
    for (int t = 0; t < MAX_CASH_TABLES; ++t)
        if (z.cashTableRewardRemaining[t] < 0)
            z.cashTableRewardRemaining[t] = (t < CashTablesForZone(z)) ? calculated[t] : 0;
}

static BOOL BeginCashSynchronizedGrab(Zone& z, int playerPed, int tableIndex, int /*stackIndex*/)
{
    const UINT32 bagModel = Joaat("hei_p_m_bag_var22_arm_s");
    if (!Native(H_HAS_MODEL_LOADED, bagModel))
    {
        Native(H_REQUEST_MODEL, bagModel);
        return FALSE;
    }
    // The hand bundle uses the same individual cash prop as the tabletop array.
    const UINT32 handPileHash = Joaat(LootPileModelName(z));
    if (!Native(H_HAS_MODEL_LOADED, handPileHash))
    {
        Native(H_REQUEST_MODEL, handPileHash);
        return FALSE;
    }
    if (tableIndex < 0 || tableIndex >= CashTablesForZone(z) || !CashTableHasAllPiles(z, tableIndex)) return FALSE;
    const int table = CashTableHandle(z, tableIndex);
    if (!EntityExists(table)) return FALSE;
    const Vec3 origin = EntityCoords(table);
    int sceneBag = (int)Native(H_CREATE_OBJECT, bagModel,
        origin.x, origin.y, origin.z, false, false, false);
    if (!EntityExists(sceneBag))
        sceneBag = (int)Native(H_CREATE_OBJECT, bagModel,
            origin.x, origin.y, origin.z, true, false, false);
    if (!EntityExists(sceneBag)) return FALSE;
    const int handProp = CreateZoneObject(handPileHash, origin);
    if (!EntityExists(handProp))
    { int failedBag = sceneBag; Native(H_DELETE_ENTITY, &failedBag); return FALSE; }
    Native(H_SET_ENTITY_AS_MISSION_ENTITY, handProp, true, true);
    Native(H_SET_ENTITY_COLLISION, handProp, false, false);
    // The supplied heist example uses bone tag 60309 with a neutral local
    // transform. Keep the cash aligned to the animated hand without an arbitrary twist.
    const int rightHandBone = (int)Native(H_GET_PED_BONE_INDEX, playerPed, 60309);
    Native(H_ATTACH_ENTITY_TO_ENTITY, handProp, playerPed, rightHandBone,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, false, false, false, false, 2, true);
    Native(H_SET_ENTITY_VISIBLE, handProp, false, false);
    Native(H_SET_ENTITY_AS_MISSION_ENTITY, sceneBag, true, true);
    Native(H_SET_ENTITY_COLLISION, sceneBag, false, false);
    Native(H_FREEZE_ENTITY_POSITION, sceneBag, false);

    // Temporarily remove the persistent clothing component while the scene bag
    // plays. EnsureLootBag restores the same model-correct bag component after exit.
    RestoreLootBagWearable(z, playerPed);
    Native(H_SET_MODEL_NO_LONGER_NEEDED, bagModel);
    z.lootSceneBagProp = sceneBag;
    z.lootHandProp = handProp;
    z.lootGrabTableIndex = tableIndex;
    z.lootGrabStackIndex = -1;
    z.lootGrabStackRemoved = 0;
    InitializeCashTableRewardLedger(z);
    z.lootGrabPileCount = CashPilesForTable(z, tableIndex) - z.cashTablePileCollectedCount[tableIndex];
    z.lootGrabCurrentPileDeleted = 0; z.lootGrabCurrentPileCredited = 0;
    z.lootGrabCancelRequested = 0;
    z.lootBagSuppressed = 0;
    z.lootEscapeOrigin = z.center;
    if (z.cashTableRewardRemaining[tableIndex] < 0)
        z.cashTableRewardRemaining[tableIndex] = EstimateOutstandingTableReward(z, tableIndex);
    z.lootGrabCashTotal = z.cashTableRewardRemaining[tableIndex];
    SaveProgress();
    z.lootGrabCashEarned = 0;
    z.lootGrabRate = 2.75f;
    z.lootGrabCancelRequested = 0;
    z.lootGrabScene = 0;
    z.lootGrabStage = 0;
    z.lootGrabPending = 1;
    z.lootGrabPlayerFrozen = 0;
    z.lootGrabFinishAt = 0;
    z.lootGrabStageStartedAt = GameTimer();
    z.lootSavedWeapon = 0;
    z.lootWeaponStowed = 0;
    Native(H_GET_CURRENT_PED_WEAPON, playerPed, &z.lootSavedWeapon, true);
    const UINT32 unarmedHash = Joaat("weapon_unarmed");
    if (z.lootSavedWeapon && z.lootSavedWeapon != unarmedHash)
    {
        Native(H_SET_CURRENT_PED_WEAPON, playerPed, unarmedHash, true);
        z.lootWeaponStowed = 1;
    }

    z.lootGrabScene = StartCashSynchronizedScene(z, playerPed, "intro", "bag_intro");
    if (!z.lootGrabScene)
    {
        z.lootGrabPending = 0;
        z.lootGrabStackIndex = -1;
        z.lootGrabTableIndex = -1;
        z.lootGrabPileCount = 0;
        z.lootGrabCurrentPileDeleted = 0; z.lootGrabCurrentPileCredited = 0;
        z.lootGrabCashTotal = 0; z.lootGrabCashEarned = 0;
        z.lootSceneBagProp = 0;
        int failedBag = sceneBag; Native(H_DELETE_ENTITY, &failedBag);
        if (EntityExists(z.lootHandProp)) DeleteCashObjectHandle(z.lootHandProp);
        z.lootHandProp = 0;
        if (z.lootWeaponStowed && EntityExists(playerPed))
            Native(H_SET_CURRENT_PED_WEAPON, playerPed, z.lootSavedWeapon, true);
        z.lootSavedWeapon = 0; z.lootWeaponStowed = 0;
        // No clothing-slot fallback: the attached duffel is created after payout.
        if (z.cashEscapePending) EnsureLootBag(z, playerPed);
        return FALSE;
    }
    z.lootGrabStage = 1;
    z.lootGrabStageStartedAt = GameTimer();
    ResetCashGrabWatchdog(z, 1, 0.0f, z.lootGrabStageStartedAt);
    return TRUE;
}

static void AbortCashGrabScene(Zone& z, int playerPed, BOOL notifyPlayer)
{
    if (!z.lootGrabPending && !EntityExists(z.lootSceneBagProp))
    {
        ClearCashGrabWatchdog();
        return;
    }
    const int tableIndex = z.lootGrabTableIndex;
    if (EntityExists(z.lootSceneBagProp)) Native(H_STOP_SYNCHRONIZED_ENTITY_ANIM, z.lootSceneBagProp, -8.0f, true);
    if (EntityExists(playerPed)) Native(H_CLEAR_PED_TASKS_IMMEDIATELY, playerPed);
    if (z.lootWeaponStowed && EntityExists(playerPed))
        Native(H_SET_CURRENT_PED_WEAPON, playerPed, z.lootSavedWeapon, true);
    z.lootSavedWeapon = 0; z.lootWeaponStowed = 0;
    if (EntityExists(z.lootSceneBagProp))
    { int bag = z.lootSceneBagProp; Native(H_DELETE_ENTITY, &bag); }
    z.lootSceneBagProp = 0;
    if (EntityExists(z.lootHandProp))
    {
        Native(H_DETACH_ENTITY, z.lootHandProp, true, true);
        DeleteCashObjectHandle(z.lootHandProp);
    }
    z.lootHandProp = 0;
    z.lootGrabPending = 0; z.lootGrabStackIndex = -1;
    z.lootGrabScene = 0; z.lootGrabStage = 0; z.lootGrabTableIndex = -1;
    z.lootGrabStackRemoved = 0; z.lootGrabPileCount = 0;
    z.lootGrabCurrentPileDeleted = 0; z.lootGrabCurrentPileCredited = 0;
    z.lootGrabCashTotal = 0; z.lootGrabCashEarned = 0;
    z.lootGrabRate = 2.75f; z.lootGrabStageStartedAt = 0;
    z.lootGrabPlayerFrozen = 0; z.lootGrabCancelRequested = 0;
    ClearCashGrabWatchdog();
    if (tableIndex >= 0 && tableIndex < CashTablesForZone(z) && CashTableHasOutstandingValue(z, tableIndex))
        EnsureCashTablePiles(z, tableIndex);
    if (z.cashEscapePending && EntityExists(playerPed)) EnsureLootBag(z, playerPed);
    if (z.lootWitnessedHold && HasCarriedLootBag(z))
    {
        z.lootWitnessedPendingWar = 1;
        z.lootWitnessedStartedAt = GameTimer();
    }
    else if (z.lootWitnessedHold && !HasCarriedLootBag(z))
    {
        z.lootWitnessedHold = 0;
        z.lootWitnessedPendingWar = 0;
        z.finalAimActive = 0;
        z.finalAimStartedAt = 0;
        CancelGuardWarning(z);
    }
    if (notifyPlayer) Notify("The animation was interrupted; the bundle you did not collect is still available.", 4000, FALSE);
}

static void CommitGrabbedCashTable(Zone& z, int playerPed, int tableIndex)
{
    if (z.lootGrabCurrentPileCredited || tableIndex < 0 || tableIndex >= CashTablesForZone(z)) return;

    const int totalPhysical = CashPilesForTable(z, tableIndex);
    const int alreadyCollected = z.cashTablePileCollectedCount[tableIndex];
    if (totalPhysical < 1 || totalPhysical > MAX_CASH_PILES_PER_TABLE ||
        alreadyCollected < 0 || alreadyCollected >= totalPhysical) return;

    // One grab clip collects the entire remaining trolley. Keep the already
    // persisted table reward as the source of truth and credit it exactly once.
    int amount = z.cashTableRewardRemaining[tableIndex];
    if (amount < 0) amount = EstimateOutstandingTableReward(z, tableIndex);
    int cashRoom = z.cash - z.cashCollected;
    if (cashRoom < 0) cashRoom = 0;
    if (amount < 0) amount = 0;
    if (amount > cashRoom) amount = cashRoom;

    z.cashTablePileCollectedCount[tableIndex] = totalPhysical;
    z.cashTableRewardRemaining[tableIndex] = 0;
    DeleteCashTablePiles(z, tableIndex);
    z.cashCollected += amount;
    z.lootGrabCashEarned += amount;
    z.cashEscapePending = 1;
    z.lootBagSuppressed = 0;
    if (amount > 0 && GrantCashAmount(playerPed, amount))
        z.cashPaid += amount;

    z.lootGrabCurrentPileCredited = 1;
    // Persist the whole trolley as one transaction, so a reload cannot pay it twice.
    SaveProgress();
}

static void ClearCashGrabWatchdog()
{
    g_cashGrabWatchdogZone = -1;
    g_cashGrabWatchdogStage = -1;
    g_cashGrabWatchdogLastProgressAt = 0;
    g_cashGrabWatchdogLastPhase = -1.0f;
}

static void ResetCashGrabWatchdog(Zone& z, int stage, float phase, DWORD now)
{
    g_cashGrabWatchdogZone = (int)(&z - g_zones);
    g_cashGrabWatchdogStage = stage;
    g_cashGrabWatchdogLastProgressAt = now ? now : 1u;
    g_cashGrabWatchdogLastPhase = phase;
}

static BOOL CashGrabWatchdogExpired(Zone& z, int stage, float phase, DWORD now)
{
    const int zoneIndex = (int)(&z - g_zones);
    if (g_cashGrabWatchdogZone != zoneIndex || g_cashGrabWatchdogStage != stage ||
        !g_cashGrabWatchdogLastProgressAt)
    {
        ResetCashGrabWatchdog(z, stage, phase, now);
    }
    else if (phase > g_cashGrabWatchdogLastPhase + 0.002f)
    {
        g_cashGrabWatchdogLastPhase = phase;
        g_cashGrabWatchdogLastProgressAt = now ? now : 1u;
    }

    const DWORD lastProgressAt = g_cashGrabWatchdogLastProgressAt;
    const DWORD noProgressMs = (DWORD)(now - lastProgressAt);
    const DWORD stageElapsedMs = z.lootGrabStageStartedAt ?
        (DWORD)(now - z.lootGrabStageStartedAt) : 0u;
    return noProgressMs >= CASH_GRAB_NO_PROGRESS_TIMEOUT_MS ||
        stageElapsedMs >= CASH_GRAB_STAGE_TIMEOUT_MS;
}

static void AdvanceCashSynchronizedGrab(Zone& z, int playerPed)
{
    if (!z.lootGrabPending) return;
    // Let the native pause menu own all frontend controls. The synchronized scene
    // and watchdog resume when gameplay resumes; game-time deadlines do not advance
    // while the game is paused.
    if (Native0(H_IS_PAUSE_MENU_ACTIVE) && EntityExists(playerPed) && !EntityDead(playerPed))
        return;
    if (!EntityExists(playerPed) || EntityDead(playerPed) || !EntityExists(z.lootSceneBagProp))
    { AbortCashGrabScene(z, playerPed, TRUE); return; }

    const DWORD now = GameTimer();
    UINT64 phaseArgs[] = { Pack(z.lootGrabScene) };
    float phase = NativeFloatResult(H_GET_SYNCHRONIZED_SCENE_PHASE, phaseArgs, 1);
    if (!FiniteWorldValue(phase) || phase < 0.0f) phase = 0.0f;
    if (phase > 1.0f) phase = 1.0f;
    if (CashGrabWatchdogExpired(z, z.lootGrabStage, phase, now))
    {
        LogLine("CASH GRAB: synchronized scene stopped making progress; aborting safely and restoring player controls.");
        AbortCashGrabScene(z, playerPed, TRUE);
        return;
    }

    if (z.lootGrabStage == 1)
    {
        if (phase < 0.95f)
        {
            UINT64 runningArgs[] = { Pack(z.lootGrabScene) };
            if (!NBool(H_IS_SYNCHRONIZED_SCENE_RUNNING, runningArgs, 1))
            { LogLine("CASH GRAB: intro scene stopped before completion; transaction safely rolled back."); AbortCashGrabScene(z, playerPed, TRUE); }
            return;
        }
        const int nextScene = StartCashSynchronizedScene(z, playerPed, "grab", "bag_grab");
        if (!nextScene) { AbortCashGrabScene(z, playerPed, TRUE); return; }
        z.lootGrabScene = nextScene;
        z.lootGrabStage = 2;
        z.lootGrabCurrentPileDeleted = 0;
        z.lootGrabCurrentPileCredited = 0;
        z.lootGrabStageStartedAt = now;
        ResetCashGrabWatchdog(z, 2, 0.0f, now);
        return;
    }

    if (z.lootGrabStage == 2)
    {
        const int tableIndex = z.lootGrabTableIndex;
        if (tableIndex < 0 || tableIndex >= CashTablesForZone(z) ||
            z.lootGrabPileCount < 1 || z.lootGrabPileCount > MAX_CASH_PILES_PER_TABLE)
        { AbortCashGrabScene(z, playerPed, TRUE); return; }

        const UINT32 cashAppearHash = Joaat("CASH_APPEAR");
        const UINT32 releaseCashHash = Joaat("RELEASE_CASH_DESTROY");
        BOOL cancelBeforePickup = FALSE;
        while (phase < 0.165f)
        {
            Native(H_DISABLE_ALL_CONTROL_ACTIONS, 0);
            Native(H_ENABLE_CONTROL_ACTION, 0, 51, true);   // E / Context
            Native(H_ENABLE_CONTROL_ACTION, 0, 201, true);  // Xbox A / Accept
            Native(H_ENABLE_CONTROL_ACTION, 2, 201, true);
            Native(H_ENABLE_CONTROL_ACTION, 0, 202, true);  // B / Frontend Cancel
            Native(H_ENABLE_CONTROL_ACTION, 0, 199, true);  // ESC / Frontend Pause
            Native(H_ENABLE_CONTROL_ACTION, 0, 200, true);  // P / Alternate Pause

            if (!EntityExists(playerPed) || EntityDead(playerPed) || !EntityExists(z.lootSceneBagProp))
            { AbortCashGrabScene(z, playerPed, TRUE); return; }

            if (Native(H_IS_CONTROL_JUST_PRESSED, 0, 202) != 0)
            {
                z.lootGrabCancelRequested = 1;
                if (!z.lootGrabCurrentPileDeleted)
                { cancelBeforePickup = TRUE; break; }
            }

            if (Native(H_IS_CONTROL_JUST_PRESSED, 0, 51) != 0 ||
                Native(H_IS_CONTROL_JUST_PRESSED, 0, 201) != 0 ||
                Native(H_IS_CONTROL_JUST_PRESSED, 2, 201) != 0)
            {
                if (z.lootGrabRate < 3.25f)
                {
                    z.lootGrabRate += 0.25f;
                    if (z.lootGrabRate > 3.25f) z.lootGrabRate = 3.25f;
                    Native(H_SET_SYNCHRONIZED_SCENE_RATE, z.lootGrabScene, z.lootGrabRate);
                }
            }

            UINT64 runningArgs[] = { Pack(z.lootGrabScene) };
            if (!NBool(H_IS_SYNCHRONIZED_SCENE_RUNNING, runningArgs, 1))
            {
                phaseArgs[0] = Pack(z.lootGrabScene);
                phase = NativeFloatResult(H_GET_SYNCHRONIZED_SCENE_PHASE, phaseArgs, 1);
                if (!FiniteWorldValue(phase) || phase < 0.165f)
                { AbortCashGrabScene(z, playerPed, TRUE); return; }
                break;
            }

            const BOOL cashAppearEvent = Native(H_HAS_ANIM_EVENT_FIRED, playerPed, cashAppearHash) != 0;
            const BOOL releaseCashEvent = Native(H_HAS_ANIM_EVENT_FIRED, playerPed, releaseCashHash) != 0;
            if (!z.lootGrabCurrentPileDeleted && (cashAppearEvent || phase >= 0.055f))
            {
                // The hand animation is played once, but the whole trolley is
                // removed at its pickup marker: no repeated grab/bag_grab loops.
                DeleteCashTablePiles(z, tableIndex);
                z.lootGrabCurrentPileDeleted = 1;
                if (EntityExists(z.lootHandProp)) Native(H_SET_ENTITY_VISIBLE, z.lootHandProp, true, false);
            }

            if (!z.lootGrabCurrentPileCredited && z.lootGrabCurrentPileDeleted &&
                (releaseCashEvent || phase >= 0.130f))
            {
                if (EntityExists(z.lootHandProp)) Native(H_SET_ENTITY_VISIBLE, z.lootHandProp, false, false);
                CommitGrabbedCashTable(z, playerPed, tableIndex);
            }

            WaitMs(0);
            phaseArgs[0] = Pack(z.lootGrabScene);
            phase = NativeFloatResult(H_GET_SYNCHRONIZED_SCENE_PHASE, phaseArgs, 1);
            if (!FiniteWorldValue(phase) || phase < 0.0f) phase = 0.0f;
            if (phase > 1.0f) phase = 1.0f;
            const DWORD watchdogNow = GameTimer();
            if (CashGrabWatchdogExpired(z, 2, phase, watchdogNow))
            {
                LogLine("CASH GRAB: grab animation stalled before its pickup marker; aborting and restoring controls.");
                AbortCashGrabScene(z, playerPed, TRUE);
                return;
            }
        }

        if (cancelBeforePickup)
        {
            // No bill has left the tray: retain every pile and close the bag cleanly.
        }
        else
        {
            // Low-FPS fallback: a tick may jump over one or both event markers.
            // Never leave a completed grab clip with an invisible/unpaid fajo.
            if (!z.lootGrabCurrentPileDeleted && !cancelBeforePickup && phase >= 0.055f)
            {
                DeleteCashTablePiles(z, tableIndex);
                z.lootGrabCurrentPileDeleted = 1;
                if (EntityExists(z.lootHandProp)) Native(H_SET_ENTITY_VISIBLE, z.lootHandProp, true, false);
            }
            if (z.lootGrabCurrentPileDeleted && !z.lootGrabCurrentPileCredited && phase >= 0.130f)
            {
                if (EntityExists(z.lootHandProp)) Native(H_SET_ENTITY_VISIBLE, z.lootHandProp, false, false);
                CommitGrabbedCashTable(z, playerPed, tableIndex);
            }
            else if (z.lootGrabCurrentPileDeleted && !z.lootGrabCurrentPileCredited)
            {
                // If the grab was interrupted before RELEASE_CASH_DESTROY, the
                // payout is not committed. Rebuild every missing pile on the
                // verified tray position before allowing another attempt.
                z.lootGrabCurrentPileDeleted = 0;
                if (EntityExists(z.lootHandProp)) Native(H_SET_ENTITY_VISIBLE, z.lootHandProp, false, false);
                EnsureCashTablePiles(z, tableIndex);
            }
        }

        if (z.lootGrabCurrentPileCredited) ++z.lootGrabStackRemoved;
        z.lootGrabCurrentPileDeleted = 0;
        z.lootGrabCurrentPileCredited = 0;
        if (EntityExists(z.lootHandProp)) Native(H_SET_ENTITY_VISIBLE, z.lootHandProp, false, false);

        const BOOL tableIsEmpty = z.cashTablePileCollectedCount[tableIndex] >= CashPilesForTable(z, tableIndex);
        if (!tableIsEmpty)
        {
            // A successful one-shot pickup empties the entire trolley. If an
            // interrupted/invalid transaction did not commit, restore the full
            // outstanding cash and close the scene instead of replaying grab.
            EnsureCashTablePiles(z, tableIndex);
            z.lootGrabCancelRequested = 1;
        }

        if (EntityExists(z.lootHandProp))
        {
            Native(H_SET_ENTITY_VISIBLE, z.lootHandProp, false, false);
            Native(H_DETACH_ENTITY, z.lootHandProp, true, true);
            DeleteCashObjectHandle(z.lootHandProp);
        }
        z.lootHandProp = 0;
        const int nextScene = StartCashSynchronizedScene(z, playerPed, "exit", "bag_exit");
        if (!nextScene) { AbortCashGrabScene(z, playerPed, TRUE); return; }
        z.lootGrabScene = nextScene;
        z.lootGrabStage = 3;
        z.lootGrabStageStartedAt = now;
        ResetCashGrabWatchdog(z, 3, 0.0f, now);
        return;
    }

    if (z.lootGrabStage == 3)
    {
        if (phase < 0.95f)
        {
            UINT64 runningArgs[] = { Pack(z.lootGrabScene) };
            if (!NBool(H_IS_SYNCHRONIZED_SCENE_RUNNING, runningArgs, 1))
            { LogLine("CASH GRAB: exit scene stopped before completion; cleaning up player state."); AbortCashGrabScene(z, playerPed, TRUE); }
            return;
        }
        if (EntityExists(z.lootHandProp))
        { Native(H_DETACH_ENTITY, z.lootHandProp, true, true); DeleteCashObjectHandle(z.lootHandProp); }
        z.lootHandProp = 0;
        if (EntityExists(z.lootSceneBagProp))
        {
            Native(H_STOP_SYNCHRONIZED_ENTITY_ANIM, z.lootSceneBagProp, -8.0f, true);
            int bag = z.lootSceneBagProp; Native(H_DELETE_ENTITY, &bag);
        }
        z.lootSceneBagProp = 0;
        Native(H_CLEAR_PED_TASKS_IMMEDIATELY, playerPed);
        if (z.cashEscapePending) EnsureLootBag(z, playerPed);
        CompleteCashGrab(z, playerPed);
        return;
    }
    AbortCashGrabScene(z, playerPed, TRUE);
}

static BOOL IsPlayerInFoliageStealth(int playerPed, Vec3 playerPos)
{
    if (!EntityExists(playerPed) || Native(H_IS_PED_DUCKING, playerPed) == 0) return FALSE;
    const DWORD now = GameTimer();
    if ((INT32)(now - g_nextPlayerFoliageSampleAt) < 0 &&
        DistSq(playerPos, g_cachedPlayerFoliagePosition) <= 3.0f * 3.0f)
        return g_cachedPlayerFoliageStealth;

    BOOL hidden = FALSE;
    if (Native(H_IS_ENTITY_IN_WATER, playerPed) == 0 &&
        Native(H_GET_PED_STEALTH_MOVEMENT, playerPed) != 0)
    {
        const BOOL inCover = Native(H_IS_PED_IN_COVER, playerPed, false) != 0;
        BOOL nearFoliage = FALSE;
        // Model hashes for common GTA V bushes, hedges and low vegetation props.
        const UINT32 foliageModels[] = {
            Joaat("prop_bush_lrg_01"), Joaat("prop_bush_med_01"), Joaat("prop_bush_neat_01"),
            Joaat("prop_bush_neat_02"), Joaat("prop_bush_neat_03"), Joaat("prop_bush_ornament_01"),
            Joaat("prop_hedge_01"), Joaat("prop_hedge_02"), Joaat("prop_hedge_03"),
            Joaat("prop_hedge_04"), Joaat("prop_hedge_05"), Joaat("prop_plant_fern_01a"),
            Joaat("prop_plant_fern_02a"), Joaat("prop_plant_01a")
        };
        if (inCover) nearFoliage = TRUE;
        else
        {
            for (int i = 0; i < (int)(sizeof(foliageModels) / sizeof(foliageModels[0])); ++i)
            {
                const int object = (int)Native(H_GET_CLOSEST_OBJECT_OF_TYPE,
                    playerPos.x, playerPos.y, playerPos.z, 2.8f, foliageModels[i], false, false, false);
                if (EntityExists(object)) { nearFoliage = TRUE; break; }
            }
        }
        const BOOL onRoad = Native(H_IS_POINT_ON_ROAD, playerPos.x, playerPos.y, playerPos.z, 0) != 0;
        hidden = nearFoliage && (!onRoad || inCover);
    }

    g_cachedPlayerFoliageStealth = hidden;
    g_cachedPlayerFoliagePosition = playerPos;
    g_nextPlayerFoliageSampleAt = now + 400u;
    return hidden;
}

static BOOL IsGuardVisionOnPlayer(int ped, int playerPed, Vec3 playerPos, BOOL playerInVehicle, BOOL playerIsDucking)
{
    if (!EntityExists(ped) || EntityDead(ped) || !EntityExists(playerPed)) return FALSE;
    const Vec3 guardPos = EntityCoords(ped);
    const float normalRange = playerIsDucking ? GUARD_VISION_CROUCHED_METERS :
        (playerInVehicle ? GUARD_VISION_IN_VEHICLE_METERS : GUARD_VISION_ON_FOOT_METERS);
    const BOOL foliageHidden = IsPlayerInFoliageStealth(playerPed, playerPos);
    float range = foliageHidden ? 5.5f : normalRange;
    for (int zi = 0; zi < ZONE_COUNT; ++zi)
    {
        BOOL belongsToZone = FALSE;
        for (int gi = 0; gi < MAX_GUARDS; ++gi)
            if (g_zones[zi].peds[gi] == ped) { belongsToZone = TRUE; break; }
        if (belongsToZone && g_zones[zi].highAlertResidual) { range *= 1.25f; break; }
    }
    if (DistSq(guardPos, playerPos) > range * range) return FALSE;
    UINT64 losArgs[] = { Pack(ped), Pack(playerPed), Pack(17) };
    if (!NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, losArgs, 3)) return FALSE;
    const Vec3 forward = EntityForward(ped);
    const float dx = playerPos.x - guardPos.x;
    const float dy = playerPos.y - guardPos.y;
    const float dot = forward.x * dx + forward.y * dy;
    const float planarSq = dx * dx + dy * dy;
    // 110-degree full visual cone (55 degrees to either side).
    if (planarSq <= 0.0001f || dot <= 0.0f || dot * dot < planarSq * 0.329f) return FALSE;
    return TRUE;
}

static void StartWar(Zone& z, int playerPed);

static BOOL IsGuardFacingPointWithin18m(int guardPed, int targetPed)
{
    if (!EntityExists(guardPed) || EntityDead(guardPed) || !EntityExists(targetPed)) return FALSE;
    const Vec3 guardPos = EntityCoords(guardPed);
    const Vec3 targetPos = EntityCoords(targetPed);
    const float dx = targetPos.x - guardPos.x;
    const float dy = targetPos.y - guardPos.y;
    const float planarSq = dx * dx + dy * dy;
    if (planarSq <= 0.0001f || planarSq > 18.0f * 18.0f) return FALSE;
    const Vec3 forward = EntityForward(guardPed);
    const float dot = forward.x * dx + forward.y * dy;
    if (dot <= 0.0f || (dot * dot) < (planarSq * 0.329f)) return FALSE;
    UINT64 losArgs[] = { Pack(guardPed), Pack(targetPed), Pack(17) };
    return NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, losArgs, 3);
}

static void ClearLocalAlert(Zone& z)
{
    z.localAlertActive = 0;
    z.localAlertStartedAt = 0;
    z.localAlertUntil = 0;
    z.localAlertGuardCount = 0;
    z.localAlertBodyResponse = 0;
    z.localAlertMoveIssued = 0;
    for (int i = 0; i < 3; ++i) z.localAlertGuards[i] = 0;
}

static BOOL BeginLocalAlertPhase(Zone& z, int playerPed, Vec3 playerPos, int fallenGuard, DWORD now)
{
    if (z.warStarted || z.localAlertActive || !EntityExists(playerPed)) return FALSE;
    z.everSpottedOrWarned = 1;
    ClearLocalAlert(z);
    float bestDistance[3] = { 1.0e30f, 1.0e30f, 1.0e30f };
    int bestGuards[3] = { 0, 0, 0 };
    const BOOL isBodyResponse = EntityExists(fallenGuard);
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        const int guard = z.peds[i];
        if (!EntityExists(guard) || EntityDead(guard)) continue;
        BOOL qualifies = FALSE;
        if (isBodyResponse)
            qualifies = IsGuardFacingPointWithin18m(guard, fallenGuard);
        else
        {
            const float d2 = DistSq(EntityCoords(guard), playerPos);
            qualifies = d2 <= 17.0f * 17.0f &&
                IsGuardVisionOnPlayer(guard, playerPed, playerPos,
                    Native(H_IS_PED_IN_ANY_VEHICLE, playerPed, false) != 0,
                    Native(H_IS_PED_DUCKING, playerPed) != 0);
        }
        if (!qualifies) continue;
        const float d2 = DistSq(EntityCoords(guard), isBodyResponse ? EntityCoords(fallenGuard) : playerPos);
        int insert = -1;
        for (int k = 0; k < 3; ++k)
            if (!bestGuards[k] || d2 < bestDistance[k]) { insert = k; break; }
        if (insert < 0) continue;
        for (int k = 2; k > insert; --k)
        {
            bestGuards[k] = bestGuards[k - 1];
            bestDistance[k] = bestDistance[k - 1];
        }
        bestGuards[insert] = guard;
        bestDistance[insert] = d2;
    }
    for (int i = 0; i < 3; ++i)
    {
        if (!bestGuards[i]) continue;
        const int guard = bestGuards[i];
        z.localAlertGuards[z.localAlertGuardCount++] = guard;
        Native(H_SET_PED_CAN_SWITCH_WEAPONS, guard, true);
        Native(H_SET_CURRENT_PED_WEAPON, guard, GuardWeaponForZone(z), true);
        Native(H_CLEAR_PED_TASKS, guard);
        if (isBodyResponse)
        {
            // First react and turn to the body; the movement task is issued once
            // the 800ms reaction phase has elapsed (never stack contradictory tasks).
            Native(H_TASK_TURN_PED_TO_FACE_ENTITY, guard, fallenGuard, 800);
        }
        else
        {
            Native(H_TASK_TURN_PED_TO_FACE_ENTITY, guard, playerPed, 800);
            Native(H_TASK_AIM_GUN_AT_ENTITY, guard, playerPed, 3200, false);
        }
        Native(H_SET_PED_KEEP_TASK, guard, true);
    }
    if (z.localAlertGuardCount == 0) return FALSE;
    z.localAlertActive = 1;
    z.localAlertStartedAt = now;
    z.localAlertUntil = now + 3000u;
    z.localAlertBodyResponse = isBodyResponse ? 1 : 0;
    z.localAlertMoveIssued = 0;
    ShowRandomGuardSubtitle(isBodyResponse ? SubtitleSearch : SubtitleFinalAim);
    return TRUE;
}

static void UpdateLocalAlertPhase(Zone& z, int playerPed, DWORD now)
{
    if (!z.localAlertActive || z.warStarted) return;
    int survivors = 0;
    for (int i = 0; i < z.localAlertGuardCount; ++i)
    {
        const int guard = z.localAlertGuards[i];
        if (EntityExists(guard) && !EntityDead(guard)) ++survivors;
    }
    if (survivors > 0 && z.localAlertBodyResponse && !z.localAlertMoveIssued &&
        (DWORD)(now - z.localAlertStartedAt) >= 800u)
    {
        for (int i = 0; i < z.localAlertGuardCount; ++i)
        {
            const int guard = z.localAlertGuards[i];
            if (!EntityExists(guard) || EntityDead(guard)) continue;
            Native(H_TASK_GO_TO_COORD_ANY_MEANS, guard,
                z.bodyInspectPos.x, z.bodyInspectPos.y, z.bodyInspectPos.z, 2.0f, 0, false, 0, 1.0f);
            Native(H_SET_PED_KEEP_TASK, guard, true);
        }
        z.localAlertMoveIssued = 1;
    }
    if (survivors == 0)
    {
        ClearLocalAlert(z); // all local witnesses were neutralized; no territory-wide escalation
        return;
    }
    if ((INT32)(now - z.localAlertUntil) >= 0)
    {
        ClearLocalAlert(z);
        StartWar(z, playerPed);
    }
}

static DWORD GetWarningGraceMs(const Zone& z)
{
    DWORD base = z.colour == 5 ? 20000u : (z.colour == 1 ? 10000u : 13000u);
    const int heat = g_bandHeat[(int)(&z - g_zones)];
    const float multiplier = 1.0f - (0.15f * (float)(heat < 0 ? 0 : (heat > 3 ? 3 : heat)));
    return (DWORD)((float)base * multiplier);
}

static UINT32 GuardWeaponForZone(const Zone& z)
{
    const int heat = g_bandHeat[(int)(&z - g_zones)];
    if (z.colour == 1 || heat >= 3) return Joaat("WEAPON_SMG");
    if (z.colour == 17 || heat >= 2) return Joaat("WEAPON_MICROSMG");
    return Joaat("WEAPON_PISTOL");
}

static BOOL GuardHasBeenDamagedByPlayer(int guardPed, int playerPed)
{
    if (!EntityExists(guardPed) || !EntityExists(playerPed)) return FALSE;
    UINT64 args[] = { Pack(guardPed), Pack(playerPed), Pack(true) };
    return NBool(H_HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY, args, 3);
}

static void ClearWarningGuardRoster(Zone& z)
{
    z.warningGuardCount = 0;
    z.warningGuardPed = 0;
    for (int i = 0; i < 3; ++i)
    {
        z.warningGuards[i] = 0;
        z.warningGuardNextActionAt[i] = 0;
        z.warningGuardNextSpeechAt[i] = 0;
    }
}

static void SelectNearestWarningGuards(Zone& z, Vec3 playerPos, DWORD now)
{
    ClearWarningGuardRoster(z);
    const float maxDistanceSq = 26.0f * 26.0f;
    for (int slot = 0; slot < 3; ++slot)
    {
        int bestPed = 0;
        float bestDistanceSq = maxDistanceSq;
        for (int i = 0; i < MAX_GUARDS; ++i)
        {
            const int candidate = z.peds[i];
            if (!EntityExists(candidate) || EntityDead(candidate)) continue;
            BOOL alreadySelected = FALSE;
            for (int k = 0; k < z.warningGuardCount; ++k)
                if (z.warningGuards[k] == candidate) { alreadySelected = TRUE; break; }
            if (alreadySelected) continue;
            const float d2 = DistSq(EntityCoords(candidate), playerPos);
            if (d2 < bestDistanceSq)
            {
                bestDistanceSq = d2;
                bestPed = candidate;
            }
        }
        if (!bestPed) break;
        const int index = z.warningGuardCount++;
        z.warningGuards[index] = bestPed;
        z.warningGuardNextActionAt[index] = now;
        z.warningGuardNextSpeechAt[index] = now + 300u + (FastRand() % 500u);
    }
    z.warningGuardPed = z.warningGuardCount > 0 ? z.warningGuards[0] : 0;
}

static void EquipWarningGuard(Zone& z, int guardPed, BOOL equip)
{
    if (!EntityExists(guardPed) || EntityDead(guardPed)) return;
    Native(H_SET_PED_CAN_SWITCH_WEAPONS, guardPed, false);
    if (equip)
        Native(H_SET_CURRENT_PED_WEAPON, guardPed, GuardWeaponForZone(z), true);
    else
        Native(H_SET_CURRENT_PED_WEAPON, guardPed, Joaat("WEAPON_UNARMED"), true);
}

static void StartWar(Zone& z, int playerPed)
{
    if (z.warStarted) return;
    g_allowGuardSubtitleOverride = TRUE;
    ShowRandomGuardSubtitle(SubtitleWar);
    g_allowGuardSubtitleOverride = FALSE;
    ClearLocalAlert(z);

    z.bodyInspectActive = 0;
    z.bodyInspectSearching = 0;
    z.bodyInspectSearchUntil = 0;
    for (int searchIndex = 0; searchIndex < MAX_GUARDS; ++searchIndex)
    {
        z.bodyInspectSearchGuards[searchIndex] = 0;
        z.bodyInspectNervousGuards[searchIndex] = 0;
        z.bodyInspectSearchMoveAt[searchIndex] = 0;
        z.bodyInspectSearchSpeechAt[searchIndex] = 0;
        z.bodyInspectSearchRouteIndex[searchIndex] = -1;
        z.bodyInspectSearchTarget[searchIndex] = Vec3{ 0.0f, 0.0f, 0.0f };
    }
    z.warningGestureCursor = 0;
    z.warningGestureActiveIndex = -1;
    z.warningGestureActiveSince = 0;
    const int oldHeatRoster = EffectiveGuardCount(z);
    IncreaseBandHeat(z);
    if (EffectiveGuardCount(z) > oldHeatRoster)
    {
        const int added = EffectiveGuardCount(z) - oldHeatRoster;
        z.remaining += added;
        z.spawnTarget = EffectiveGuardCount(z);
    }
    z.warStarted = 1;
    z.everSpottedOrWarned = 1;
    z.warningActive = 0; z.warningGuardPed = 0; z.warningStartedAt = 0;
    z.warningAnimationStarted = 0; z.warningGuardWasBeyondTwoMeters = 0;
    z.finalAimActive = 0; z.finalAimStartedAt = 0;
    z.finalAimNextAimAt = 0; z.finalAimNextSpeechAt = 0;
    z.lootWitnessedHold = 0; z.lootWitnessedPendingWar = 0;
    z.lootWitnessedStartedAt = 0;
    ClearWarningGuardRoster(z);
    z.suspicionLevel = 0.0f; z.suspicionGuardPed = 0;
    z.nextJudgementSpeechAt = 0;
    ConfigureGangRelationship(z, playerPed);
    SaveProgress();
    UpdateMapLabels(z);
    const int zoneIndex = (int)(&z - g_zones);
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        g_guardPreWarCombatResetAt[zoneIndex][i] = 0;
        int ped = z.peds[i];
        if (EntityExists(ped) && !EntityDead(ped))
        {
            Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, true);
            Native(H_SET_CURRENT_PED_WEAPON, ped, GuardWeaponForZone(z), true);
            Native(H_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, ped, false);
            Native(H_SET_PED_ALERTNESS, ped, 3);
            Native(H_TASK_COMBAT_PED, ped, playerPed, 0, 16);
        }
    }
    Notify("TE HAN DETECTADO. LA BANDA AHORA ES HOSTIL.", 5200, TRUE);
}

static BOOL IsPedInCombatWithPlayerNative(int ped, int playerPed)
{
    if (!EntityExists(ped) || !EntityExists(playerPed)) return FALSE;
    UINT64 args[] = { Pack(ped), Pack(playerPed) };
    return NBool(H_IS_PED_IN_COMBAT, args, 2);
}

static void EnforcePreWarGuardPolicy(Zone& z, int playerPed, DWORD now)
{
    if (z.warStarted) return;
    const int zoneIndex = (int)(&z - g_zones);
    g_nextGuardPolicyEnforceAt[zoneIndex] = now + GUARD_PASSIVE_POLICY_INTERVAL_MS;

    // Reassert neutral relationships before any native combat query. This is
    // deliberately performed on every guard update rather than on a timer.
    ConfigureGangRelationship(z, playerPed);
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        const int ped = z.peds[i];
        if (!EntityExists(ped) || EntityDead(ped)) continue;
        Native(H_SET_PED_REL_GROUP, ped, z.relationshipGroup);
        Native(H_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, ped, true);
        BOOL localAlertGuard = FALSE;
        if (z.localAlertActive)
        {
            for (int localIndex = 0; localIndex < z.localAlertGuardCount; ++localIndex)
                if (z.localAlertGuards[localIndex] == ped) { localAlertGuard = TRUE; break; }
        }
        const BOOL partnerAlertGuard = g_guardPartnerNoticed[zoneIndex][i];
        if (localAlertGuard || partnerAlertGuard)
        {
            Native(H_SET_PED_ALERTNESS, ped, 2);
            Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, true);
            if (Native(0x475768A975D5AD17ULL, ped, 7) == 0)
                Native(H_SET_CURRENT_PED_WEAPON, ped, GuardWeaponForZone(z), true);
            continue;
        }
        if (z.highAlertResidual)
        {
            Native(H_SET_PED_ALERTNESS, ped, 1);
            Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, true);
            if (Native(0x475768A975D5AD17ULL, ped, 7) == 0)
                Native(H_SET_CURRENT_PED_WEAPON, ped, GuardWeaponForZone(z), true);
            continue;
        }
        if (z.bodyInspectNervousGuards[i])
        {
            Native(H_SET_PED_ALERTNESS, ped, 2);
            Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, true);
            if (Native(0x475768A975D5AD17ULL, ped, 7) == 0)
                Native(H_SET_CURRENT_PED_WEAPON, ped, GuardWeaponForZone(z), true);
            continue;
        }
        Native(H_SET_PED_ALERTNESS, ped, 0);
        Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, false);
        if (!z.finalAimActive)
            Native(H_SET_CURRENT_PED_WEAPON, ped, Joaat("WEAPON_UNARMED"), true);
    }
}

static void ReturnGuardToPost(Zone& z, int guardPed)
{
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        if (z.peds[i] != guardPed || !EntityExists(guardPed) || EntityDead(guardPed)) continue;
        Native(H_SET_PED_CAN_SWITCH_WEAPONS, guardPed, false);
        Native(H_SET_CURRENT_PED_WEAPON, guardPed, Joaat("WEAPON_UNARMED"), true);
        Native(H_CLEAR_PED_TASKS, guardPed);
        const Vec3 home = z.guardHome[i];
        Native(H_TASK_GO_TO_COORD_ANY_MEANS, guardPed,
            home.x, home.y, home.z, 1.0f, 0, false, 0, 0.0f);
        z.guardReturningHome[i] = 1;
        z.nextSpeechAt[i] = GameTimer() + 12000u + (FastRand() % 6001u);
        return;
    }
}

static void BeginGuardJudgement(Zone& z, int guardPed, int playerPed, DWORD now)
{
    if (!EntityExists(guardPed) || EntityDead(guardPed)) return;
    if (z.suspicionGuardPed != guardPed)
    {
        if (EntityExists(z.suspicionGuardPed) && !EntityDead(z.suspicionGuardPed))
            ReturnGuardToPost(z, z.suspicionGuardPed);
        z.suspicionGuardPed = guardPed;
        for (int i = 0; i < MAX_GUARDS; ++i)
            if (z.peds[i] == guardPed) { z.guardReturningHome[i] = 0; break; }
        Native(H_CLEAR_PED_TASKS, guardPed);
        Native(H_TASK_TURN_PED_TO_FACE_ENTITY, guardPed, playerPed, 1200);
        z.nextJudgementSpeechAt = now;
        ShowRandomGuardSubtitle(SubtitleSuspicion);
    }
    if ((INT32)(now - z.nextJudgementSpeechAt) >= 0 && !Native(H_IS_AMBIENT_SPEECH_PLAYING, guardPed))
    {
        const char* line = (FastRand() & 1u) ? "GENERIC_INSULT_MED" : "GENERIC_CURIOUS";
        Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guardPed, line, "SPEECH_PARAMS_STANDARD", 0);
        z.nextJudgementSpeechAt = now + 3000u + (FastRand() % 2001u);
    }
}

static void BeginGuardWarning(Zone& z, int guardPed, int playerPed, DWORD now)
{
    if (z.warningActive || z.finalAimActive || z.lootWitnessedHold || z.warStarted ||
        !EntityExists(guardPed) || EntityDead(guardPed)) return;
    z.warningActive = 1;
    z.everSpottedOrWarned = 1;
    z.warningStartedAt = now;
    z.warningGraceMs = GetWarningGraceMs(z);
    ShowRandomGuardSubtitle(SubtitleWarning);
    z.warningAnimationStarted = 0;
    z.warningGuardWasBeyondTwoMeters = 0;
    z.warningNextMessageAt = 0; // retained for layout compatibility; no warning text is displayed
    z.finalAimActive = 0;
    z.finalAimStartedAt = 0;
    z.suspicionLevel = 1.0f;
    if (EntityExists(z.suspicionGuardPed) && z.suspicionGuardPed != guardPed)
        ReturnGuardToPost(z, z.suspicionGuardPed);
    z.suspicionGuardPed = 0;

    SelectNearestWarningGuards(z, EntityCoords(playerPed), now);
    if (z.warningGuardCount == 0)
        SelectNearestWarningGuards(z, EntityCoords(guardPed), now);

    z.warningGestureCursor = 0;
    z.warningGestureActiveIndex = -1;
    z.warningGestureActiveSince = 0;
    for (int i = 0; i < z.warningGuardCount; ++i)
    {
        const int guard = z.warningGuards[i];
        z.warningGuardAnimPhase[i] = 0;
        z.warningGuardAnimAt[i] = now;
        z.warningGuardGestureIndex[i] = -1;
        if (!EntityExists(guard) || EntityDead(guard)) continue;
        EquipWarningGuard(z, guard, FALSE);
        Native(H_CLEAR_PED_TASKS, guard);
        z.warningGuardAnimPhase[i] = 0;
        z.warningGuardAnimAt[i] = now;
        z.warningGuardGestureIndex[i] = -1;
        z.warningGuardNextActionAt[i] = now;
        z.warningGuardNextSpeechAt[i] = now + 2500u + (FastRand() % 1001u);
        Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard,
            "GENERIC_FUCK_YOU", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
    }
}

static void CancelGuardWarning(Zone& z)
{
    const int oldCount = z.warningGuardCount;
    int oldGuards[3] = { z.warningGuards[0], z.warningGuards[1], z.warningGuards[2] };
    z.warningActive = 0;
    z.finalAimActive = 0;
    z.warningGuardPed = 0;
    z.warningStartedAt = 0;
    z.warningAnimationStarted = 0;
    z.warningGuardWasBeyondTwoMeters = 0;
    z.warningNextMessageAt = 0;
    z.warningGestureCursor = 0;
    z.warningGestureActiveIndex = -1;
    z.warningGestureActiveSince = 0;
    for (int wi = 0; wi < 3; ++wi)
    { z.warningGuardAnimPhase[wi] = 0; z.warningGuardAnimAt[wi] = 0; z.warningGuardGestureIndex[wi] = -1; }
    z.finalAimStartedAt = 0;
    z.finalAimNextAimAt = 0;
    z.finalAimNextSpeechAt = 0;
    z.suspicionLevel = 0.0f;
    z.suspicionGuardPed = 0;
    z.nextJudgementSpeechAt = 0;
    ClearWarningGuardRoster(z);
    for (int i = 0; i < oldCount && i < 3; ++i)
        if (oldGuards[i]) ReturnGuardToPost(z, oldGuards[i]);
}

static void BeginFinalAimPhase(Zone& z, int playerPed, DWORD now)
{
    if (z.finalAimActive || z.warStarted) return;
    z.finalAimActive = 1;
    z.everSpottedOrWarned = 1;
    z.finalAimStartedAt = now;
    ShowRandomGuardSubtitle(SubtitleFinalAim);
    z.finalAimNextAimAt = now;
    z.finalAimNextSpeechAt = now;
    for (int i = 0; i < z.warningGuardCount; ++i)
    {
        const int guard = z.warningGuards[i];
        if (!EntityExists(guard) || EntityDead(guard)) continue;
        EquipWarningGuard(z, guard, TRUE);
        Native(H_TASK_AIM_GUN_AT_ENTITY, guard, playerPed, 6000, false);
        Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard,
            "GENERIC_INSULT_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
    }
    z.finalAimNextAimAt = now + 4200u;
    z.finalAimNextSpeechAt = now + 1400u + (FastRand() % 601u);
}

static BOOL IsGuardWarningGesturePlaying(int guardPed)
{
    static const char* gestureNames[4] = {
        "gesture_no_way", "bring_it_on", "shrug_hard", "gesture_hand_down"
    };
    const char* gestureDict = "gestures@m@standing@casual";
    if (!EntityExists(guardPed) || EntityDead(guardPed)) return FALSE;
    for (int i = 0; i < 4; ++i)
    {
        UINT64 args[] = { Pack(guardPed), Pack(gestureDict), Pack(gestureNames[i]), Pack(3) };
        if (NBool(H_IS_ENTITY_PLAYING_ANIM, args, 4)) return TRUE;
    }
    return FALSE;
}

static void UpdateGuardWarning(Zone& z, int playerPed, Vec3 playerPos, DWORD now)
{
    if ((!z.warningActive && !z.finalAimActive) || z.warStarted || z.lootWitnessedHold) return;
    if (ZoneEdgeDistanceSq(z, playerPos) > 0.01f)
    {
        CancelGuardWarning(z);
        return;
    }

    if (!z.finalAimActive)
    {
        static const char* gestureNames[4] = {
            "gesture_no_way", "bring_it_on", "shrug_hard", "gesture_hand_down"
        };
        const char* gestureDict = "gestures@m@standing@casual";
        for (int i = 0; i < z.warningGuardCount; ++i)
        {
            const int guard = z.warningGuards[i];
            if (!EntityExists(guard) || EntityDead(guard))
            {
                if (z.warningGestureActiveIndex == i) z.warningGestureActiveIndex = -1;
                if (z.warningGestureCursor == i && z.warningGuardCount > 0)
                    z.warningGestureCursor = (i + 1) % z.warningGuardCount;
                continue;
            }
            const float d2 = DistSq(EntityCoords(guard), playerPos);
            int phase = z.warningGuardAnimPhase[i];

            if (phase == 0 && (INT32)(now - z.warningGuardNextActionAt[i]) >= 0)
            {
                if (IsGuardWarningGesturePlaying(guard))
                {
                    z.warningGuardNextActionAt[i] = now + 100u;
                    continue;
                }
                if (d2 > 1.8f * 1.8f)
                {
                    Native(H_TASK_GO_TO_ENTITY, guard, playerPed, -1,
                        1.35f + ((float)(FastRand() % 51u) * 0.01f), 1.0f, -1.0f, 0);
                    z.warningGuardAnimPhase[i] = 5; // approach task is issued once, not restarted every tick
                    z.warningGuardNextActionAt[i] = now + 250u;
                }
                else
                {
                    Native(H_TASK_TURN_PED_TO_FACE_ENTITY, guard, playerPed, 600);
                    z.warningGuardAnimPhase[i] = 1;
                    z.warningGuardAnimAt[i] = now + 600u;
                    z.warningGuardNextActionAt[i] = now + 600u;
                }
            }
            else if (phase == 5 && d2 <= 1.8f * 1.8f &&
                (INT32)(now - z.warningGuardNextActionAt[i]) >= 0)
            {
                if (IsGuardWarningGesturePlaying(guard))
                {
                    z.warningGuardNextActionAt[i] = now + 100u;
                    continue;
                }
                Native(H_TASK_TURN_PED_TO_FACE_ENTITY, guard, playerPed, 600);
                z.warningGuardAnimPhase[i] = 1;
                z.warningGuardAnimAt[i] = now + 600u;
                z.warningGuardNextActionAt[i] = now + 600u;
            }
            else if (phase == 1 && (INT32)(now - z.warningGuardAnimAt[i]) >= 0)
            {
                z.warningGuardAnimPhase[i] = 2;
                z.warningGuardAnimAt[i] = now + 650u;
            }
            else if (phase == 2 && (INT32)(now - z.warningGuardAnimAt[i]) >= 0 &&
                z.warningGestureActiveIndex < 0 && i == z.warningGestureCursor)
            {
                Native(H_REQUEST_ANIM_DICT, gestureDict);
                if (!Native(H_HAS_ANIM_DICT_LOADED, gestureDict))
                {
                    z.warningGuardAnimAt[i] = now + 100u;
                }
                else
                {
                    const int gestureIndex = (int)((i + (now / 700u)) % 4u);
                    const char* gesture = gestureNames[gestureIndex];
                    if (!IsGuardWarningGesturePlaying(guard))
                    {
                        Native(H_TASK_PLAY_ANIM, guard, gestureDict, gesture,
                            8.0f, -8.0f, 2200, 48, 0.0f, false, false, false);
                        z.warningGuardGestureIndex[i] = gestureIndex;
                        z.warningGuardAnimPhase[i] = 3;
                        z.warningGuardAnimAt[i] = now;
                        z.warningGestureActiveIndex = i;
                        z.warningGestureActiveSince = now;
                    }
                }
            }
            else if (phase == 3 && z.warningGestureActiveIndex == i)
            {
                const BOOL stillPlaying = IsGuardWarningGesturePlaying(guard);
                if (!stillPlaying && (DWORD)(now - z.warningGuardAnimAt[i]) >= 2200u)
                {
                    z.warningGuardAnimPhase[i] = 4;
                    z.warningGestureActiveIndex = -1;
                    z.warningGestureActiveSince = 0;
                    z.warningGestureCursor = (i + 1) % (z.warningGuardCount > 0 ? z.warningGuardCount : 1);
                }
            }

            if ((INT32)(now - z.warningGuardNextSpeechAt[i]) >= 0 &&
                !Native(H_IS_AMBIENT_SPEECH_PLAYING, guard))
            {
                const char* line = (FastRand() & 1u) ? "GENERIC_FUCK_YOU" : "GENERIC_INSULT_HIGH";
                Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard,
                    line, "SPEECH_PARAMS_FORCE_SHOUTED", 0);
                z.warningGuardNextSpeechAt[i] = now + 2500u + (FastRand() % 1001u);
            }
        }
        if ((DWORD)(now - z.warningStartedAt) >= z.warningGraceMs)
            BeginFinalAimPhase(z, playerPed, now);
        return;
    }

    // The final aim is a distinct five-second, non-firing threat display.
    if ((INT32)(now - z.finalAimNextAimAt) >= 0)
    {
        for (int i = 0; i < z.warningGuardCount; ++i)
        {
            const int guard = z.warningGuards[i];
            if (!EntityExists(guard) || EntityDead(guard)) continue;
            EquipWarningGuard(z, guard, TRUE);
            Native(H_TASK_TURN_PED_TO_FACE_ENTITY, guard, playerPed, 350);
            Native(H_TASK_AIM_GUN_AT_ENTITY, guard, playerPed, 6000, false);
        }
        z.finalAimNextAimAt = now + 4200u;
    }
    if ((INT32)(now - z.finalAimNextSpeechAt) >= 0)
    {
        for (int i = 0; i < z.warningGuardCount; ++i)
        {
            const int guard = z.warningGuards[i];
            if (!EntityExists(guard) || EntityDead(guard)) continue;
            if (!Native(H_IS_AMBIENT_SPEECH_PLAYING, guard))
                Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard,
                    "GENERIC_INSULT_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
        }
        z.finalAimNextSpeechAt = now + 1400u + (FastRand() % 601u);
    }
    if ((DWORD)(now - z.finalAimStartedAt) >= 5000u)
        StartWar(z, playerPed);
}

static void UpdateGuardSocialBehavior(Zone& z, DWORD now)
{
    if (z.warStarted || z.warningActive || z.finalAimActive || z.lootWitnessedHold) return;
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        const int ped = z.peds[i];
        if (!EntityExists(ped) || EntityDead(ped)) continue;
        if (i == 0)
        {
            SetGuardFacingPoint(ped, z.stashPos);
            continue;
        }
        if (z.bodyInspectNervousGuards[i]) continue;
        const int zoneIndex = (int)(&z - g_zones);
        if (g_guardSurrenderActive[zoneIndex][i]) continue;
        if (g_guardDistractionActive[zoneIndex][i])
        {
            if ((INT32)(now - g_guardDistractionUntil[zoneIndex][i]) >= 0)
            {
                g_guardDistractionActive[zoneIndex][i] = FALSE;
                g_guardDistractionUntil[zoneIndex][i] = 0;
                ReturnGuardToPost(z, ped);
            }
            continue;
        }
        if (z.guardReturningHome[i])
        {
            if (DistSq(EntityCoords(ped), z.guardHome[i]) <= 2.25f)
            {
                z.guardReturningHome[i] = 0;
                AssignGuardIdleTask(ped, z, i);
            }
            continue;
        }
        if (ped == z.suspicionGuardPed || z.suspicionLevel >= 0.25f) continue;
        if ((INT32)(now - z.nextSpeechAt[i]) < 0) continue;
        if (Native(H_IS_AMBIENT_SPEECH_PLAYING, ped)) continue;

        int partner = 0;
        const Vec3 ownPosition = EntityCoords(ped);
        // Stable conversation pairs: slots 1-2, 3-4, 5-6, etc. Slot 0
        // remains the dedicated stash lookout and is never pulled into a pair.
        if (IsGuardPairSlot(z, i))
        {
            const int partnerIndex = (i & 1) ? i + 1 : i - 1;
            if (partnerIndex >= 1 && partnerIndex < MAX_GUARDS &&
                !z.guardReturningHome[partnerIndex] && !z.bodyInspectNervousGuards[partnerIndex])
            {
                const int candidate = z.peds[partnerIndex];
                if (EntityExists(candidate) && !EntityDead(candidate) && candidate != z.suspicionGuardPed &&
                    DistSq(ownPosition, EntityCoords(candidate)) <= 3.5f * 3.5f)
                    partner = candidate;
            }
        }

        if (partner)
        {
            const Vec3 partnerPosition = EntityCoords(partner);
            Native(H_TASK_TURN_PED_TO_FACE_ENTITY, ped, partner, 900);
            Native(H_TASK_CHAT_TO_PED, ped, partner, 0,
                partnerPosition.x, partnerPosition.y, partnerPosition.z, 0.0f, 18.0f);
            Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, ped,
                "GENERIC_HOWS_IT_GOING", "SPEECH_PARAMS_STANDARD", 0);
            z.nextSpeechAt[i] = now + 12000u + (FastRand() % 6001u);
            for (int j = 0; j < MAX_GUARDS; ++j)
                if (z.peds[j] == partner) { z.nextSpeechAt[j] = now + 12000u + (FastRand() % 6001u); break; }
        }
        else
        {
            Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, ped,
                "GENERIC_HOWS_IT_GOING", "SPEECH_PARAMS_STANDARD", 0);
            z.nextSpeechAt[i] = now + 12000u + (FastRand() % 6001u);
        }
    }
}

static BOOL IsAnyGuardSeeingPlayer(Zone& z, int playerPed, Vec3 playerPos)
{
    if (!EntityExists(playerPed)) return FALSE;
    UINT64 inVehicleArgs[] = { Pack(playerPed), Pack(false) };
    const BOOL inVehicle = NBool(H_IS_PED_IN_ANY_VEHICLE, inVehicleArgs, 2);
    const BOOL isDucking = Native(H_IS_PED_DUCKING, playerPed) != 0;
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        const int guard = z.peds[i];
        if (!EntityExists(guard) || EntityDead(guard)) continue;
        if (IsGuardVisionOnPlayer(guard, playerPed, playerPos, inVehicle, isDucking))
            return TRUE;
    }
    return FALSE;
}

static BOOL HasCarriedLootBag(const Zone& z)
{
    return z.cashEscapePending || EntityExists(z.lootBagProp) || z.lootWearableBagSet;
}

static void BeginLootWitnessedHold(Zone& z, int playerPed, Vec3 playerPos, int tableIndex)
{
    if (z.warStarted || z.lootWitnessedHold) return;
    const DWORD now = GameTimer();
    z.lootWitnessedHold = 1;
    z.lootWitnessedPendingWar = 0;
    z.lootWitnessedStartedAt = 0;
    z.finalAimActive = 1;
    z.finalAimStartedAt = now;
    z.finalAimNextAimAt = now + 900u;
    z.finalAimNextSpeechAt = now + 1800u;
    z.warningActive = 0;
    z.warningStartedAt = 0;
    z.warningGraceMs = GetWarningGraceMs(z);
    if (tableIndex >= 0 && tableIndex < CashTablesForZone(z) &&
        EntityExists(CashTableHandle(z, tableIndex)))
        z.lootWitnessedTablePosition = EntityCoords(CashTableHandle(z, tableIndex));
    else
        z.lootWitnessedTablePosition = z.stashPos;

    SelectNearestWarningGuards(z, playerPos, now);
    for (int i = 0; i < z.warningGuardCount; ++i)
    {
        const int guard = z.warningGuards[i];
        if (!EntityExists(guard) || EntityDead(guard)) continue;
        EquipWarningGuard(z, guard, TRUE);
        const float d2 = DistSq(EntityCoords(guard), playerPos);
        if (d2 > 3.0f * 3.0f)
            Native(H_TASK_GO_TO_ENTITY, guard, playerPed, -1, 1.65f, 1.0f, -1.0f, 0);
        else
            Native(H_TASK_AIM_GUN_AT_ENTITY, guard, playerPed, 6000, false);
        Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard,
            "GENERIC_INSULT_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
        z.warningGuardNextActionAt[i] = now + 900u;
        z.warningGuardNextSpeechAt[i] = now + 1500u + (FastRand() % 501u);
    }
}

static void UpdateLootWitnessedHold(Zone& z, int playerPed, Vec3 playerPos, DWORD now)
{
    if (!z.lootWitnessedHold || z.warStarted) return;
    for (int i = 0; i < z.warningGuardCount; ++i)
    {
        const int guard = z.warningGuards[i];
        if (!EntityExists(guard) || EntityDead(guard)) continue;
        EquipWarningGuard(z, guard, TRUE);
        const float guardDistanceSq = DistSq(EntityCoords(guard), playerPos);
        if ((INT32)(now - z.warningGuardNextActionAt[i]) >= 0)
        {
            if (guardDistanceSq > 3.0f * 3.0f)
                Native(H_TASK_GO_TO_ENTITY, guard, playerPed, -1, 1.65f, 1.0f, -1.0f, 0);
            else
            {
                Native(H_TASK_TURN_PED_TO_FACE_ENTITY, guard, playerPed, 350);
                Native(H_TASK_AIM_GUN_AT_ENTITY, guard, playerPed, 6000, false);
            }
            z.warningGuardNextActionAt[i] = now + 900u;
        }
        if ((INT32)(now - z.warningGuardNextSpeechAt[i]) >= 0 &&
            !Native(H_IS_AMBIENT_SPEECH_PLAYING, guard))
        {
            Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard,
                (FastRand() & 1u) ? "GENERIC_FUCK_YOU" : "GENERIC_INSULT_HIGH",
                "SPEECH_PARAMS_FORCE_SHOUTED", 0);
            z.warningGuardNextSpeechAt[i] = now + 1500u + (FastRand() % 1001u);
        }
    }

    // If the player leaves the trolley with a carried bag, the warning ends instantly.
    if (HasCarriedLootBag(z) &&
        DistSq(playerPos, z.lootWitnessedTablePosition) > 2.2f * 2.2f)
    {
        StartWar(z, playerPed);
        return;
    }
    if (z.lootWitnessedPendingWar &&
        (DWORD)(now - z.lootWitnessedStartedAt) >= 1200u)
        StartWar(z, playerPed);
}

static BOOL IsMeleeOrUnarmedWeaponHash(UINT32 weapon)
{
    if (weapon == Joaat("WEAPON_UNARMED")) return TRUE;
    const UINT32 group = (UINT32)Native(H_GET_WEAPONTYPE_GROUP, weapon);
    return group == 0xD49321D4u || group == 0xA00FC1E4u;
}

static BOOL PlayerHasSuppressedWeapon(int playerPed)
{
    if (!EntityExists(playerPed)) return FALSE;
    UINT32 weaponHash = 0;
    Native(H_GET_CURRENT_PED_WEAPON, playerPed, &weaponHash, true);
    // Native flag first, then explicit component checks for every suppressor family.
    if (Native(H_IS_PED_CURRENT_WEAPON_SILENCED, playerPed) != 0) return TRUE;
    if (IsMeleeOrUnarmedWeaponHash(weaponHash)) return TRUE;
    const UINT32 suppressorComponents[] = {
        0xC304849Au, 0x65EA7EBBu, 0x837445AAu, 0xA73D4664u, 0xAC42DF71u,
        0xE608B35Eu, 0x9307D6FAu, 0x1E02B7E0u, 0xD2443DDCu, 0x9D2FBF29u
    };
    for (int i = 0; i < (int)(sizeof(suppressorComponents) / sizeof(suppressorComponents[0])); ++i)
    {
        UINT64 componentArgs[] = { Pack(playerPed), Pack(weaponHash), Pack(suppressorComponents[i]) };
        if (NBool(H_HAS_PED_GOT_WEAPON_COMPONENT, componentArgs, 3)) return TRUE;
    }
    return FALSE;
}

static BOOL WasGuardAttackWitnessed(Zone& z, int victimPed, int victimIndex, int playerPed, int* witnessGuard)
{
    if (witnessGuard) *witnessGuard = 0;
    if (!EntityExists(victimPed) || !EntityExists(playerPed)) return FALSE;
    const Vec3 victimPos = EntityCoords(victimPed);
    const float maxWitnessRangeSq = 18.0f * 18.0f;
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        if (i == victimIndex) continue;
        const int observer = z.peds[i];
        if (!EntityExists(observer) || EntityDead(observer)) continue;
        const Vec3 observerPos = EntityCoords(observer);
        const float dx = victimPos.x - observerPos.x;
        const float dy = victimPos.y - observerPos.y;
        const float planarSq = dx * dx + dy * dy;
        if (planarSq <= 0.0001f || planarSq > maxWitnessRangeSq) continue;
        const Vec3 forward = EntityForward(observer);
        const float dot = forward.x * dx + forward.y * dy;
        // A witness must face the victim inside the same 110-degree cone as guard vision.
        if (dot <= 0.0f || (dot * dot) < (planarSq * 0.329f)) continue;
        UINT64 losArgs[] = { Pack(observer), Pack(victimPed), Pack(17) };
        if (!NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, losArgs, 3)) continue;
        if (witnessGuard) *witnessGuard = observer;
        return TRUE;
    }
    return FALSE;
}

static BOOL IsInsideBodySearchVision(int guardPed, int playerPed, Vec3 playerPos)
{
    if (!EntityExists(guardPed) || EntityDead(guardPed) || !EntityExists(playerPed)) return FALSE;
    const Vec3 guardPos = EntityCoords(guardPed);
    const float dx = playerPos.x - guardPos.x;
    const float dy = playerPos.y - guardPos.y;
    const float planarSq = dx * dx + dy * dy;
    if (planarSq <= 0.0001f || planarSq > 17.0f * 17.0f) return FALSE;
    UINT64 losArgs[] = { Pack(guardPed), Pack(playerPed), Pack(17) };
    if (!NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, losArgs, 3)) return FALSE;
    const Vec3 forward = EntityForward(guardPed);
    const float dot = forward.x * dx + forward.y * dy;
    // 110-degree full search cone (55 degrees on each side).
    return dot > 0.0f && (dot * dot) >= (planarSq * 0.329f);
}

static BOOL IsInsideBodyInspectionCone(int guardPed, Vec3 bodyPos)
{
    if (!EntityExists(guardPed) || EntityDead(guardPed)) return FALSE;
    const Vec3 guardPos = EntityCoords(guardPed);
    const float dx = bodyPos.x - guardPos.x;
    const float dy = bodyPos.y - guardPos.y;
    const float planarSq = dx * dx + dy * dy;
    if (planarSq <= 0.0001f) return TRUE;
    const Vec3 forward = EntityForward(guardPed);
    const float dot = forward.x * dx + forward.y * dy;
    // 110-degree full cone: 55 degrees on each side of the ped's forward vector.
    return dot > 0.0f && (dot * dot) >= (planarSq * 0.329f);
}

static float BodySearchInvSqrt(float value)
{
    if (value <= 0.0001f) return 1.0f;
    union FloatBits { float f; UINT32 u; } estimate;
    estimate.f = value;
    estimate.u = (estimate.u >> 1) + 0x1FC00000u;
    float root = estimate.f;
    for (int i = 0; i < 5; ++i)
        root = 0.5f * (root + value / root);
    return 1.0f / root;
}

static Vec3 BodySearchPairPoint(const Zone& z, int routeIndex, float side)
{
    Vec3 anchor = z.bodyInspectPos;
    if (routeIndex >= 0 && routeIndex < MAX_GUARDS && z.guardHome[routeIndex].z != 0.0f)
        anchor = z.guardHome[routeIndex];
    float dx = z.bodyInspectPos.x - anchor.x;
    float dy = z.bodyInspectPos.y - anchor.y;
    float length = dx * dx + dy * dy;
    if (length < 0.0001f) { dx = 1.0f; dy = 0.0f; length = 1.0f; }
    const float inv = BodySearchInvSqrt(length);
    const float px = -dy * inv;
    const float py = dx * inv;
    return Vec3{ anchor.x + px * side, anchor.y + py * side, anchor.z };
}

static void IssueBodySearchPair(Zone& z, int roleLeader, int routeIndex, DWORD now)
{
    const int partnerRole = roleLeader + 1;
    const Vec3 leftPoint = BodySearchPairPoint(z, routeIndex, -1.0f);
    const Vec3 rightPoint = BodySearchPairPoint(z, routeIndex, 1.0f);
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        if (!z.bodyInspectSearchGuards[i]) continue;
        const int role = z.bodyInspectSearchRole[i];
        if (role != roleLeader && role != partnerRole) continue;
        const int guard = z.peds[i];
        if (!EntityExists(guard) || EntityDead(guard)) continue;
        const Vec3 target = role == roleLeader ? leftPoint : rightPoint;
        z.bodyInspectSearchRouteIndex[i] = routeIndex;
        z.bodyInspectSearchTarget[i] = target;
        Native(H_TASK_GO_TO_COORD_ANY_MEANS, guard,
            target.x, target.y, target.z, 2.45f, 0, false, 0, 1.0f);
        Native(H_SET_PED_KEEP_TASK, guard, true);
        z.bodyInspectSearchMoveAt[i] = now + 6200u + (FastRand() % 801u);
    }
}

static int NextBodySearchRouteIndex(const Zone& z, int current)
{
    int limit = z.spawnedCount;
    if (limit < 1) limit = MAX_GUARDS;
    if (limit > MAX_GUARDS) limit = MAX_GUARDS;
    for (int step = 1; step <= limit; ++step)
    {
        const int candidate = (current + step + limit) % limit;
        if (z.guardHome[candidate].z != 0.0f &&
            DistSq(z.guardHome[candidate], z.bodyInspectPos) > 1.5f * 1.5f)
            return candidate;
    }
    return current;
}

static void BeginBodySearch(Zone& z, DWORD now)
{
    z.bodyInspectActive = 1;
    z.bodyInspectSearching = 1;
    z.bodyInspectSearchUntil = now + 30000u;
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        z.bodyInspectSearchGuards[i] = 0;
        z.bodyInspectSearchRole[i] = 0;
        z.bodyInspectSearchRouteIndex[i] = -1;
        z.bodyInspectSearchTarget[i] = Vec3{ 0.0f, 0.0f, 0.0f };
        z.bodyInspectSearchMoveAt[i] = 0;
        z.bodyInspectSearchSpeechAt[i] = 0;
    }

    int selected[MAX_GUARDS] = {};
    int selectedIndices[6] = { -1, -1, -1, -1, -1, -1 };
    for (int pick = 0; pick < 6; ++pick)
    {
        int bestIndex = -1;
        float bestDistanceSq = 1.0e30f;
        for (int i = 0; i < MAX_GUARDS; ++i)
        {
            const int guard = z.peds[i];
            if (selected[i] || !EntityExists(guard) || EntityDead(guard)) continue;
            const float d2 = DistSq(EntityCoords(guard), z.bodyInspectPos);
            if (d2 < bestDistanceSq) { bestDistanceSq = d2; bestIndex = i; }
        }
        if (bestIndex < 0) break;
        selected[bestIndex] = 1;
        selectedIndices[pick] = bestIndex;
        z.bodyInspectNervousGuards[bestIndex] = 1;
        z.bodyInspectSearchGuards[bestIndex] = 1;
        z.bodyInspectSearchRole[bestIndex] = pick + 1;
        z.bodyInspectSearchRouteIndex[bestIndex] = bestIndex;
        z.bodyInspectSearchMoveAt[bestIndex] = now;
        z.bodyInspectSearchSpeechAt[bestIndex] = now + 5000u + (FastRand() % 2001u);
        const int guard = z.peds[bestIndex];
        Native(H_SET_PED_ALERTNESS, guard, 2);
        Native(H_SET_PED_COMBAT_MOVEMENT, guard, 1);
        Native(H_SET_PED_CAN_SWITCH_WEAPONS, guard, true);
        Native(H_SET_CURRENT_PED_WEAPON, guard, GuardWeaponForZone(z), true);
        Native(H_CLEAR_PED_TASKS, guard);
        Native(H_SET_PED_KEEP_TASK, guard, true);
    }

    // Two guards take opposite flanks of the cash carts.
    float dx = z.bodyInspectPos.x - z.stashPos.x;
    float dy = z.bodyInspectPos.y - z.stashPos.y;
    float lenSq = dx * dx + dy * dy;
    if (lenSq < 0.0001f) { dx = 1.0f; dy = 0.0f; lenSq = 1.0f; }
    const float invLen = BodySearchInvSqrt(lenSq);
    const float flankX = -dy * invLen * 4.0f;
    const float flankY = dx * invLen * 4.0f;
    for (int n = 0; n < 2; ++n)
    {
        const int idx = selectedIndices[n];
        if (idx < 0) continue;
        const int guard = z.peds[idx];
        Vec3 target = Vec3{ z.stashPos.x + (n == 0 ? flankX : -flankX),
            z.stashPos.y + (n == 0 ? flankY : -flankY), z.stashPos.z };
        z.bodyInspectSearchTarget[idx] = target;
        Native(H_TASK_GO_TO_COORD_ANY_MEANS, guard,
            target.x, target.y, target.z, 2.45f, 0, false, 0, 1.0f);
        z.bodyInspectSearchMoveAt[idx] = now + 6500u;
    }

    // Two independent pairs advance through different cached guard-home sectors.
    const int groupARoute = selectedIndices[2] >= 0 ? selectedIndices[2] : 0;
    const int groupBRoute = selectedIndices[4] >= 0 ? selectedIndices[4] : (groupARoute + 1) % MAX_GUARDS;
    if (selectedIndices[2] >= 0 && selectedIndices[3] >= 0)
        IssueBodySearchPair(z, 3, groupARoute, now);
    else if (selectedIndices[2] >= 0)
    {
        const int idx = selectedIndices[2];
        z.bodyInspectSearchRole[idx] = 3;
        IssueBodySearchPair(z, 3, groupARoute, now);
    }
    if (selectedIndices[4] >= 0 && selectedIndices[5] >= 0)
        IssueBodySearchPair(z, 5, groupBRoute, now);
    else if (selectedIndices[4] >= 0)
    {
        const int idx = selectedIndices[4];
        z.bodyInspectSearchRole[idx] = 5;
        IssueBodySearchPair(z, 5, groupBRoute, now);
    }
    ShowRandomGuardSubtitle(SubtitleSearch);
}

static void UpdateBodySearchPatrols(Zone& z, int playerPed, Vec3 playerPos, DWORD now)
{
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        if (!z.bodyInspectSearchGuards[i]) continue;
        const int guard = z.peds[i];
        if (!EntityExists(guard) || EntityDead(guard)) continue;
        int role = z.bodyInspectSearchRole[i];
        if (role == 4 || role == 6)
        {
            BOOL leaderAlive = FALSE;
            for (int other = 0; other < MAX_GUARDS; ++other)
            {
                if (z.bodyInspectSearchRole[other] == role - 1 && z.bodyInspectSearchGuards[other] &&
                    EntityExists(z.peds[other]) && !EntityDead(z.peds[other]))
                { leaderAlive = TRUE; break; }
            }
            if (!leaderAlive)
            {
                role = role - 1;
                z.bodyInspectSearchRole[i] = role;
            }
        }

        if ((role == 3 || role == 5) && (INT32)(now - z.bodyInspectSearchMoveAt[i]) >= 0)
        {
            const int route = NextBodySearchRouteIndex(z, z.bodyInspectSearchRouteIndex[i]);
            IssueBodySearchPair(z, role, route, now);
        }
        // Roles 1 and 2 keep their original one-shot flank task; reissuing it
        // periodically would restart the walk and create visible stop-start motion.
        if ((INT32)(now - z.bodyInspectSearchSpeechAt[i]) >= 0 &&
            !Native(H_IS_AMBIENT_SPEECH_PLAYING, guard))
        {
            const char* line = (FastRand() & 1u) ? "GENERIC_INSULT_HIGH" : "GENERIC_FUCK_YOU";
            Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard, line, "SPEECH_PARAMS_FORCE_SHOUTED", 0);
            ShowRandomGuardSubtitle(SubtitleSearch);
            z.bodyInspectSearchSpeechAt[i] = now + 5000u + (FastRand() % 2001u);
        }
        if (IsInsideBodySearchVision(guard, playerPed, playerPos))
        {
            z.bodyInspectActive = 0;
            z.bodyInspectSearching = 0;
            z.bodyInspectSearchUntil = 0;
            z.warningActive = 0;
            z.warningStartedAt = 0;
            for (int reset = 0; reset < MAX_GUARDS; ++reset)
            {
                z.bodyInspectNervousGuards[reset] = 0;
                z.bodyInspectSearchGuards[reset] = 0;
                z.bodyInspectSearchRole[reset] = 0;
                z.bodyInspectSearchRouteIndex[reset] = -1;
                z.bodyInspectSearchTarget[reset] = Vec3{ 0.0f, 0.0f, 0.0f };
                z.bodyInspectSearchMoveAt[reset] = 0;
                z.bodyInspectSearchSpeechAt[reset] = 0;
            }
            BeginLocalAlertPhase(z, playerPed, playerPos, 0, now);
            return;
        }
    }
}

static void TryStartWhistleDistraction(Zone& z, int playerPed, Vec3 playerPos, DWORD now)
{
    if (z.warStarted || z.warningActive || z.finalAimActive || !EntityExists(playerPed)) return;
    if (ZoneEdgeDistanceSq(z, playerPos) > 82.0f * 82.0f) return;
    if (g_nextWhistleDistractionAt && (INT32)(now - g_nextWhistleDistractionAt) < 0) return;

    const BOOL controllerWhistle = Native(H_IS_CONTROL_JUST_PRESSED, 0, 74) != 0;
    const BOOL keyboardWhistle = Native(H_IS_USING_KEYBOARD_AND_MOUSE, 0) != 0 &&
        Native(H_IS_CONTROL_JUST_PRESSED, 0, 47) != 0;
    if (!controllerWhistle && !keyboardWhistle) return;

    UINT64 vehicleArgs[] = { Pack(playerPed), Pack(false) };
    if (NBool(H_IS_PED_IN_ANY_VEHICLE, vehicleArgs, 2) || Native(H_IS_PAUSE_MENU_ACTIVE) != 0 ||
        Native(H_IS_PED_RUNNING_MOBILE_PHONE_TASK, playerPed) != 0 ||
        Native(H_IS_PLAYER_FREE_AIMING, 0) != 0 || Native(H_IS_PED_SHOOTING, playerPed) != 0)
        return;
    const BOOL ducking = Native(H_IS_PED_DUCKING, playerPed) != 0;
    const BOOL armed = Native(0x475768A975D5AD17ULL, playerPed, 7) != 0;
    if (armed && !ducking) return;

    int bestGuard = -1;
    int bestIndex = -1;
    float bestDistanceSq = 18.0f * 18.0f;
    const Vec3 forward = EntityForward(playerPed);
    const Vec3 investigate = Vec3{ playerPos.x + forward.x * 8.0f, playerPos.y + forward.y * 8.0f, playerPos.z };
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        const int guard = z.peds[i];
        if (!EntityExists(guard) || EntityDead(guard) || z.bodyInspectNervousGuards[i] ||
            g_guardSurrenderActive[(int)(&z - g_zones)][i]) continue;
        float d2 = DistSq(EntityCoords(guard), playerPos);
        const float investigateD2 = DistSq(EntityCoords(guard), investigate);
        if (investigateD2 < d2) d2 = investigateD2;
        if (d2 < bestDistanceSq) { bestDistanceSq = d2; bestGuard = guard; bestIndex = i; }
    }
    if (bestGuard < 0) return;

    Native(H_PLAY_SOUND_FRONTEND, -1, "WHISTLE", "HUD_FRONTEND_DEFAULT_SOUNDSET", false);
    Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, playerPed, "WHISTLE", "SPEECH_PARAMS_FORCE", 0);
    Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, bestGuard, "GENERIC_CURIOUS", "SPEECH_PARAMS_FORCE", 0);
    ShowRandomGuardSubtitle(SubtitleWhistle);
    Native(H_CLEAR_PED_TASKS, bestGuard);
    Native(H_TASK_GO_TO_COORD_ANY_MEANS, bestGuard,
        investigate.x, investigate.y, investigate.z, 1.15f, 0, false, 0, 1.1f);
    Native(H_SET_PED_KEEP_TASK, bestGuard, true);
    const int zoneIndex = (int)(&z - g_zones);
    g_guardDistractionActive[zoneIndex][bestIndex] = TRUE;
    g_guardDistractionUntil[zoneIndex][bestIndex] = now + 7000u;
    g_nextWhistleDistractionAt = now + 4000u;
    z.guardReturningHome[bestIndex] = 0;
}

static BOOL IsGuardIsolatedFromOtherGuards(Zone& z, int targetIndex, int playerPed, int targetPed)
{
    const Vec3 targetPos = EntityCoords(targetPed);
    const Vec3 playerPos = EntityCoords(playerPed);
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        if (i == targetIndex) continue;
        const int other = z.peds[i];
        if (!EntityExists(other) || EntityDead(other)) continue;
        if (DistSq(EntityCoords(other), targetPos) > 20.0f * 20.0f) continue;
        UINT64 playerLos[] = { Pack(other), Pack(playerPed), Pack(17) };
        UINT64 targetLos[] = { Pack(other), Pack(targetPed), Pack(17) };
        if (NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, playerLos, 3) ||
            NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, targetLos, 3)) return FALSE;
    }
    (void)playerPos;
    return TRUE;
}

static void UpdateSurrenderedGuards(Zone& z, int playerPed, DWORD now)
{
    const int zoneIndex = (int)(&z - g_zones);
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        if (!g_guardSurrenderActive[zoneIndex][i]) continue;
        const int target = z.peds[i];
        if (!EntityExists(target) || EntityDead(target))
        {
            g_guardSurrenderActive[zoneIndex][i] = FALSE;
            g_guardSurrenderStartedAt[zoneIndex][i] = 0;
            g_guardSurrenderAnimStarted[zoneIndex][i] = FALSE;
            g_guardBribeTraitorUntil[zoneIndex][i] = 0;
            continue;
        }
        // A clean knockdown/neutralization cancels the surrender completely.
        if (Native(0x47E4E977581C5B55ULL, target) != 0)
        {
            g_guardSurrenderActive[zoneIndex][i] = FALSE;
            g_guardSurrenderStartedAt[zoneIndex][i] = 0;
            g_guardSurrenderAnimStarted[zoneIndex][i] = FALSE;
            g_guardBribeTraitorUntil[zoneIndex][i] = 0;
            continue;
        }
        if (g_guardBribeTraitorUntil[zoneIndex][i])
        {
            if ((INT32)(now - g_guardBribeTraitorUntil[zoneIndex][i]) >= 0)
            {
                g_guardBribeTraitorUntil[zoneIndex][i] = 0;
                StartWar(z, playerPed);
                return;
            }
            continue; // the guard keeps the 2.2-second betrayal aim task uninterrupted
        }
        if (!IsGuardIsolatedFromOtherGuards(z, i, playerPed, target))
        {
            StartWar(z, playerPed);
            return;
        }
        if (!g_guardSurrenderAnimStarted[zoneIndex][i])
        {
            Native(H_REQUEST_ANIM_DICT, "random@mugging3");
            if (Native(H_HAS_ANIM_DICT_LOADED, "random@mugging3"))
            {
                Native(H_TASK_PLAY_ANIM, target, "random@mugging3", "handsup_standing_base",
                    8.0f, -8.0f, -1, 49, 0.0f, false, false, false);
                g_guardSurrenderAnimStarted[zoneIndex][i] = TRUE;
            }
        }
        // No automatic surrender timeout. The player may bribe, disarm, knock out,
        // or silently eliminate this isolated guard without a delayed global alert.
    }
}

static void UpdateBodyInspection(Zone& z, int playerPed, Vec3 playerPos, DWORD now)
{
    if (z.warStarted || !EntityExists(playerPed)) return;

    if (!z.bodyInspectActive)
    {
        UINT64 vehicleArgs[] = { Pack(playerPed), Pack(false) };
        const BOOL playerInVehicle = NBool(H_IS_PED_IN_ANY_VEHICLE, vehicleArgs, 2);
        const BOOL playerIsDucking = Native(H_IS_PED_DUCKING, playerPed) != 0;
        const int zoneIndex = (int)(&z - g_zones);
        if (g_bloodTrailExpiresAt[zoneIndex] && (INT32)(now - g_bloodTrailExpiresAt[zoneIndex]) >= 0)
        { g_bloodTrailExpiresAt[zoneIndex] = 0; g_bloodTrailBody[zoneIndex] = 0; }
        const int trailBody = g_bloodTrailBody[zoneIndex];
        if (g_bloodTrailExpiresAt[zoneIndex] && EntityExists(trailBody) && EntityDead(trailBody) && !IsAttachedCorpse(trailBody))
        {
            for (int guardIndex = 0; guardIndex < MAX_GUARDS; ++guardIndex)
            {
                const int guard = z.peds[guardIndex];
                if (!EntityExists(guard) || EntityDead(guard) || z.bodyInspectNervousGuards[guardIndex] ||
                    g_guardDistractionActive[zoneIndex][guardIndex] || g_guardSurrenderActive[zoneIndex][guardIndex]) continue;
                if (DistSq(EntityCoords(guard), g_bloodTrailPos[zoneIndex]) >= 9.0f * 9.0f) continue;
                UINT64 trailLosArgs[] = { Pack(guard), Pack(trailBody), Pack(17) };
                if (!NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, trailLosArgs, 3)) continue;
                if (IsGuardVisionOnPlayer(guard, playerPed, playerPos, playerInVehicle, playerIsDucking)) continue;
                z.bodyInspectActive = 1; z.bodyInspectGuard = guard; z.bodyInspectPos = g_bloodTrailPos[zoneIndex];
                z.bodyInspectStartedAt = now; z.bodyInspectAnimStarted = 0; z.bodyInspectSearching = 0;
                z.bodyInspectSearchUntil = 0; g_bloodTrailExpiresAt[zoneIndex] = 0;
                for (int b = 0; b < MAX_GUARDS; ++b) if (g_deadGuardBodies[zoneIndex][b] == trailBody) z.bodyInspectProcessedBodies[b] = trailBody;
                Native(H_CLEAR_PED_TASKS, guard);
                Native(H_TASK_GO_TO_COORD_ANY_MEANS, guard, g_bloodTrailPos[zoneIndex].x, g_bloodTrailPos[zoneIndex].y, g_bloodTrailPos[zoneIndex].z, 2.2f, 0, false, 0, 1.1f);
                Native(H_REQUEST_ANIM_DICT, "amb@medic@standing@tendtodead@idle_a");
                Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard, "GENERIC_CURIOUS", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
                ShowRandomGuardSubtitle(SubtitleBodyFound);
                return;
            }
        }
        for (int bodyIndex = 0; bodyIndex < MAX_GUARDS; ++bodyIndex)
        {
            const int body = g_deadGuardBodies[(int)(&z - g_zones)][bodyIndex];
            if (!EntityExists(body) || !EntityDead(body) || IsAttachedCorpse(body) ||
                z.bodyInspectProcessedBodies[bodyIndex] == body) continue;
            const Vec3 bodyPos = EntityCoords(body);

            for (int guardIndex = 0; guardIndex < MAX_GUARDS; ++guardIndex)
            {
                const int guard = z.peds[guardIndex];
                if (!EntityExists(guard) || EntityDead(guard) ||
                    g_guardDistractionActive[(int)(&z - g_zones)][guardIndex] ||
                    g_guardSurrenderActive[(int)(&z - g_zones)][guardIndex]) continue;
                const float bodyDistanceSq = DistSq(EntityCoords(guard), bodyPos);
                if (bodyDistanceSq >= 20.0f * 20.0f) continue;
                UINT64 bodyLosArgs[] = { Pack(guard), Pack(body), Pack(17) };
                if (!NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, bodyLosArgs, 3)) continue;
                if (bodyDistanceSq > 9.0f * 9.0f && !IsInsideBodyInspectionCone(guard, bodyPos)) continue;
                if (IsGuardVisionOnPlayer(guard, playerPed, playerPos, playerInVehicle, playerIsDucking))
                    continue;

                z.bodyInspectActive = 1;
                z.bodyInspectGuard = guard;
                z.bodyInspectPos = bodyPos;
                z.bodyInspectStartedAt = now;
                z.bodyInspectProcessedBodies[bodyIndex] = body;
                z.bodyInspectAnimStarted = 0;
                z.bodyInspectSearching = 0;
                z.bodyInspectSearchUntil = 0;
                Native(H_CLEAR_PED_TASKS, guard);
                Native(H_TASK_GO_TO_COORD_ANY_MEANS, guard,
                    bodyPos.x, bodyPos.y, bodyPos.z, 2.2f, 0, false, 0, 1.1f);
                Native(H_REQUEST_ANIM_DICT, "amb@medic@standing@tendtodead@idle_a");
                Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard,
                    "GENERIC_SHOCKED_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
                ShowRandomGuardSubtitle(SubtitleBodyFound);
                return;
            }
        }
        return;
    }

    if (!z.bodyInspectSearching)
    {
        const int inspectingGuard = z.bodyInspectGuard;
        if (!EntityExists(inspectingGuard) || EntityDead(inspectingGuard))
        {
            BeginBodySearch(z, now);
            return;
        }

        if (!z.bodyInspectAnimStarted)
        {
            Native(H_REQUEST_ANIM_DICT, "amb@medic@standing@tendtodead@idle_a");
            const float distanceSq = DistSq(EntityCoords(inspectingGuard), z.bodyInspectPos);
            if (distanceSq <= 2.0f * 2.0f &&
                Native(H_HAS_ANIM_DICT_LOADED, "amb@medic@standing@tendtodead@idle_a"))
            {
                Native(H_TASK_PLAY_ANIM, inspectingGuard,
                    "amb@medic@standing@tendtodead@idle_a", "idle_a",
                    8.0f, -8.0f, 3000, 1, 0.0f, false, false, false);
                z.bodyInspectAnimStarted = 1;
                z.bodyInspectStartedAt = now;
            }
            else if ((DWORD)(now - z.bodyInspectStartedAt) >= 12000u)
            {
                BeginBodySearch(z, now);
                return;
            }
        }
        else if ((DWORD)(now - z.bodyInspectStartedAt) >= 3000u)
        {
            BeginBodySearch(z, now);
            return;
        }
        return;
    }

    // Search mode: hidden on the minimap; guards sweep the corpse/stash yard using native tasks.
    if ((INT32)(now - z.bodyInspectSearchUntil) >= 0)
    {
        
        z.bodyInspectActive = 0;
        z.bodyInspectSearching = 0;
        z.bodyInspectGuard = 0;
        z.bodyInspectAnimStarted = 0;
        z.bodyInspectStartedAt = 0;
        z.bodyInspectSearchUntil = 0;
        z.highAlertResidual = 1;
        for (int i = 0; i < MAX_GUARDS; ++i)
        {
            if (EntityExists(z.peds[i]) && !EntityDead(z.peds[i]))
            {
                Native(H_SET_PED_ALERTNESS, z.peds[i], 1);
                Native(H_SET_PED_CAN_SWITCH_WEAPONS, z.peds[i], true);
                Native(H_SET_CURRENT_PED_WEAPON, z.peds[i], GuardWeaponForZone(z), true);
                if (z.bodyInspectSearchGuards[i])
                {
                    Native(H_TASK_WANDER_IN_AREA, z.peds[i],
                        z.guardHome[i].x, z.guardHome[i].y, z.guardHome[i].z, 18.0f, 2.0f, 5.0f);
                    Native(H_SET_PED_KEEP_TASK, z.peds[i], true);
                }
            }
            z.bodyInspectSearchGuards[i] = 0;
            z.bodyInspectSearchRole[i] = 0;
            z.bodyInspectSearchRouteIndex[i] = -1;
            z.bodyInspectSearchTarget[i] = Vec3{ 0.0f, 0.0f, 0.0f };
            z.bodyInspectSearchMoveAt[i] = 0;
            z.bodyInspectSearchSpeechAt[i] = 0;
        }
        return;
    }


    UpdateBodySearchPatrols(z, playerPed, playerPos, now);
}

static void UpdateGuards(Zone& z, int playerPed, Vec3 playerPos)
{
    BOOL rosterChanged = FALSE;
    BOOL sectorJustCleared = FALSE;
    BOOL guardWasHurt = FALSE;
    const int zoneIndex = (int)(&z - g_zones);
    DWORD now = GameTimer();

    // This must run before any native combat-state query so native gang hostility
    // cannot start a firefight before the territory's own state machine does.
    if (!z.warStarted)
        EnforcePreWarGuardPolicy(z, playerPed, now);

    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        const int ped = z.peds[i];
        if (g_guardPartnerNoticeAt[zoneIndex][i] && !z.warStarted)
        {
            if (!EntityExists(ped) || EntityDead(ped))
            {
                g_guardPartnerNoticeAt[zoneIndex][i] = 0;
                g_guardPartnerWindowUntil[zoneIndex][i] = 0;
                g_guardPartnerBody[zoneIndex][i] = 0;
                g_guardPartnerNoticed[zoneIndex][i] = FALSE;
            }
            else if (!g_guardPartnerNoticed[zoneIndex][i] &&
                (INT32)(now - g_guardPartnerNoticeAt[zoneIndex][i]) >= 0)
            {
                const int body = g_guardPartnerBody[zoneIndex][i];
                if (!EntityExists(body) || !EntityDead(body))
                {
                    g_guardPartnerNoticeAt[zoneIndex][i] = 0;
                }
                else
                {
                    Native(H_CLEAR_PED_TASKS, ped);
                    Native(H_TASK_TURN_PED_TO_FACE_ENTITY, ped, body, 800);
                    Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, ped,
                        "GENERIC_SHOCKED_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
                    ShowRandomGuardSubtitle(SubtitlePartner);
                    g_guardPartnerNoticed[zoneIndex][i] = TRUE;
                    g_guardPartnerWindowUntil[zoneIndex][i] = now + 3000u;
                }
            }
            else if (g_guardPartnerNoticed[zoneIndex][i] &&
                !g_guardPartnerAimAt[zoneIndex][i] &&
                (DWORD)(now - (g_guardPartnerWindowUntil[zoneIndex][i] - 3000u)) >= 800u)
            {
                Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, true);
                Native(H_SET_CURRENT_PED_WEAPON, ped, GuardWeaponForZone(z), true);
                Native(H_TASK_AIM_GUN_AT_ENTITY, ped, playerPed, 900, false);
                g_guardPartnerAimAt[zoneIndex][i] = now ? now : 1u;
            }
            else if (g_guardPartnerNoticed[zoneIndex][i] &&
                g_guardPartnerAimAt[zoneIndex][i] && !g_guardPartnerCoverAt[zoneIndex][i] &&
                (DWORD)(now - g_guardPartnerAimAt[zoneIndex][i]) >= 900u)
            {
                Native(0x84D32B3BEC531324ULL, ped, playerPed, 1200, false);
                g_guardPartnerCoverAt[zoneIndex][i] = now ? now : 1u;
            }
            else if (g_guardPartnerNoticed[zoneIndex][i] &&
                (INT32)(now - g_guardPartnerWindowUntil[zoneIndex][i]) >= 0)
            {
                StartWar(z, playerPed);
                return;
            }
        }
        if (ped && EntityExists(ped) && !EntityDead(ped) && !z.warStarted &&
            Native(H_IS_PED_SHOOTING, playerPed) != 0 && PlayerHasSuppressedWeapon(playerPed) &&
            !g_guardDamagedAt[zoneIndex][i] && !g_guardNearMissUntil[zoneIndex][i])
        {
            const Vec3 nearMissPos = EntityCoords(ped);
            UINT64 impactArgs[] = {
                Pack(nearMissPos.x), Pack(nearMissPos.y), Pack(nearMissPos.z),
                Pack(3.5f), Pack(true), Pack(true)
            };
            if (NBool(H_HAS_BULLET_IMPACTED_IN_AREA, impactArgs, 6))
            {
                Native(H_CLEAR_PED_TASKS, ped);
                NativeVector3Out impactNative{};
                UINT64 lastImpactArgs[] = { Pack(playerPed), Pack(&impactNative) };
                Vec3 impactPos = playerPos;
                if (NBool(H_GET_PED_LAST_WEAPON_IMPACT_COORD, lastImpactArgs, 2))
                    impactPos = ToVec3(impactNative);
                SetGuardFacingPoint(ped, impactPos);
                Native(H_TASK_COWER, ped, 2000);
                Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, ped,
                    "GENERIC_SHOCKED_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
                ShowRandomGuardSubtitle(SubtitleMissedShot);
                g_guardNearMissUntil[zoneIndex][i] = now + 2000u;
            }
        }
        if (g_guardNearMissUntil[zoneIndex][i] && !z.warStarted &&
            (INT32)(now - g_guardNearMissUntil[zoneIndex][i]) >= 0)
        {
            g_guardNearMissUntil[zoneIndex][i] = 0;
            if (EntityExists(ped) && !EntityDead(ped))
            {
                // If another local response is already active, let its original
                // three-second window finish instead of escalating on a second
                // near-miss timer from the same burst.
                if (!z.localAlertActive &&
                    !BeginLocalAlertPhase(z, playerPed, playerPos, 0, now))
                    StartWar(z, playerPed);
                return;
            }
        }
        if (ped && EntityExists(ped) && !z.warStarted)
        {
            if (!g_guardDamagedAt[zoneIndex][i] && GuardHasBeenDamagedByPlayer(ped, playerPed))
            {
                g_guardDamagedAt[zoneIndex][i] = now ? now : 1u;
                UINT32 damageWeapon = 0;
                Native(H_GET_CURRENT_PED_WEAPON, playerPed, &damageWeapon, true);
                const BOOL firearmSelected = IsFirearmWeaponHash(damageWeapon);
                g_guardDamageWasGunshot[zoneIndex][i] =
                    Native(H_IS_PED_SHOOTING, playerPed) != 0 || firearmSelected;
                g_guardDamageWasSuppressed[zoneIndex][i] =
                    g_guardDamageWasGunshot[zoneIndex][i] && PlayerHasSuppressedWeapon(playerPed);
                UINT32 lastDamageBone = 0;
                UINT64 boneArgs[] = { Pack(ped), Pack(&lastDamageBone) };
                g_guardDamageWasHeadshot[zoneIndex][i] =
                    NBool(H_GET_PED_LAST_DAMAGE_BONE, boneArgs, 2) && lastDamageBone == 31086u;
                g_guardDamageWasMelee[zoneIndex][i] = !firearmSelected &&
                    IsMeleeOrUnarmedWeaponHash(damageWeapon);
                g_guardWoundReacted[zoneIndex][i] = FALSE;
                // Consume the native damage edge; preserve the first-hit timestamp for the delayed survival check.
                Native(H_CLEAR_ENTITY_LAST_DAMAGE_ENTITY, ped);
            }
            if (g_guardDamagedAt[zoneIndex][i] && g_guardDamageWasSuppressed[zoneIndex][i] &&
                !g_guardWoundReacted[zoneIndex][i] && !EntityDead(ped) &&
                (DWORD)(now - g_guardDamagedAt[zoneIndex][i]) >= 250u)
            {
                Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, ped,
                    "GENERIC_PAIN_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
                ShowRandomGuardSubtitle(SubtitleWounded);
                g_guardWoundReacted[zoneIndex][i] = TRUE;
                guardWasHurt = TRUE;
            }
            if (g_guardDamagedAt[zoneIndex][i])
            {
                int witnessGuard = 0;
                const BOOL witnessed = WasGuardAttackWitnessed(z, ped, i, playerPed, &witnessGuard);
                if (witnessed)
                {
                    const BOOL playerVisibleToWitness = IsGuardVisionOnPlayer(witnessGuard, playerPed,
                        playerPos, Native(H_IS_PED_IN_ANY_VEHICLE, playerPed, false) != 0,
                        Native(H_IS_PED_DUCKING, playerPed) != 0);
                    if (playerVisibleToWitness)
                    {
                        if (g_guardDamageWasGunshot[zoneIndex][i] && !EntityDead(ped) &&
                            (DWORD)(now - g_guardDamagedAt[zoneIndex][i]) >= 250u &&
                            !g_guardWoundReacted[zoneIndex][i])
                        {
                            Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, ped,
                                "GENERIC_PAIN_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
                            ShowRandomGuardSubtitle(SubtitleWounded);
                            g_guardWoundReacted[zoneIndex][i] = TRUE;
                        }
                        // Seeing the shooter during any stealth attack starts a
                        // bounded local response, including a clean suppressed kill.
                        guardWasHurt = TRUE;
                    }
                    else if (EntityDead(ped))
                    {
                        // A distant witness saw the victim fall but did not see the shooter:
                        // start a local search around the body, never reveal player coordinates.
                        z.bodyInspectPos = EntityCoords(ped);
                        z.bodyInspectGuard = witnessGuard;
                        z.bodyInspectStartedAt = now;
                        z.bodyInspectAnimStarted = 0;
                        z.bodyInspectSearching = 0;
                        z.bodyInspectSearchUntil = 0;
                        z.bodyInspectProcessedBodies[i] = ped;
                        if (!BeginLocalAlertPhase(z, playerPed, playerPos, ped, now))
                            BeginBodySearch(z, now);
                        // Damage metadata is consumed by the death branch below;
                        // preserve it until silent-kill classification has completed.
                    }
                }
                else if (g_guardDamageWasGunshot[zoneIndex][i] &&
                    !EntityDead(ped) && (DWORD)(now - g_guardDamagedAt[zoneIndex][i]) >= 250u)
                {
                    if (!g_guardWoundReacted[zoneIndex][i])
                    {
                        Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, ped,
                            "GENERIC_PAIN_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
                        ShowRandomGuardSubtitle(SubtitleWounded);
                        g_guardWoundReacted[zoneIndex][i] = TRUE;
                    }
                    guardWasHurt = TRUE;
                }
                else if (!EntityDead(ped) && (DWORD)(now - g_guardDamagedAt[zoneIndex][i]) >= 1600u)
                {
                    g_guardDamagedAt[zoneIndex][i] = 0;
                    g_guardDamageWasGunshot[zoneIndex][i] = FALSE;
                    g_guardDamageWasSuppressed[zoneIndex][i] = FALSE;
                    g_guardDamageWasHeadshot[zoneIndex][i] = FALSE;
                    g_guardDamageWasMelee[zoneIndex][i] = FALSE;
                    g_guardWoundReacted[zoneIndex][i] = FALSE;
                }
            }
            // Melee and suppressed hits cannot escalate from a transient alive flag; only a frontal witness matters.
        }

        if (ped && EntityDead(ped))
        {
            ++z.totalKillsCount;
            if (!z.warStarted) ++z.stealthKillsCount;
            g_guardBribeTraitorUntil[zoneIndex][i] = 0;
            g_guardLastHealth[zoneIndex][i] = 0;
            if (EntityExists(ped))
            {
                if ((g_guardDamageWasSuppressed[zoneIndex][i] && g_guardDamageWasHeadshot[zoneIndex][i]) ||
                    g_guardDamageWasMelee[zoneIndex][i])
                    Native(H_STOP_PED_SPEAKING, ped, true);
                g_deadGuardBodies[zoneIndex][i] = ped;
                if (IsFirearmDeath(ped))
                {
                    g_bloodTrailPos[zoneIndex] = EntityCoords(ped);
                    g_bloodTrailBody[zoneIndex] = ped;
                    g_bloodTrailExpiresAt[zoneIndex] = now + 45000u;
                }
            }
            g_guardDamagedAt[zoneIndex][i] = 0;
            g_guardDamageWasGunshot[zoneIndex][i] = FALSE;
            g_guardDamageWasSuppressed[zoneIndex][i] = FALSE;
            g_guardDamageWasHeadshot[zoneIndex][i] = FALSE;
            g_guardDamageWasMelee[zoneIndex][i] = FALSE;
            g_guardWoundReacted[zoneIndex][i] = FALSE;
            g_guardNearMissUntil[zoneIndex][i] = 0;
            g_guardPartnerNoticeAt[zoneIndex][i] = 0;
            g_guardPartnerWindowUntil[zoneIndex][i] = 0;
            g_guardPartnerAimAt[zoneIndex][i] = 0;
            g_guardPartnerCoverAt[zoneIndex][i] = 0;
            g_guardPartnerBody[zoneIndex][i] = 0;
            g_guardPartnerNoticed[zoneIndex][i] = FALSE;
            // Pairing is stable by roster slot: (1,2), (3,4), ...; the stash
            // lookout at slot 0 is intentionally not part of a conversation pair.
            if (i > 0)
            {
                const int partnerIndex = (i & 1) ? i + 1 : i - 1;
                if (partnerIndex >= 0 && partnerIndex < MAX_GUARDS)
                {
                    const int partner = z.peds[partnerIndex];
                    if (EntityExists(partner) && !EntityDead(partner))
                    {
                        const Vec3 partnerPos = EntityCoords(partner);
                        const Vec3 bodyPos = EntityCoords(ped);
                        const Vec3 partnerForward = EntityForward(partner);
                        const float dx = bodyPos.x - partnerPos.x;
                        const float dy = bodyPos.y - partnerPos.y;
                        const float dot = partnerForward.x * dx + partnerForward.y * dy;
                        const float planarSq = dx * dx + dy * dy;
                        UINT64 partnerLos[] = { Pack(partner), Pack(ped), Pack(17) };
                        const BOOL sawFall = planarSq > 0.0001f && planarSq <= 18.0f * 18.0f &&
                            dot > 0.0f && dot * dot >= planarSq * 0.329f &&
                            NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, partnerLos, 3);
                        if (!sawFall)
                        {
                            g_guardPartnerNoticeAt[zoneIndex][partnerIndex] = now + 2200u;
                            g_guardPartnerBody[zoneIndex][partnerIndex] = ped;
                            g_guardPartnerNoticed[zoneIndex][partnerIndex] = FALSE;
                            g_guardPartnerWindowUntil[zoneIndex][partnerIndex] = 0;
                            g_guardPartnerAimAt[zoneIndex][partnerIndex] = 0;
                            g_guardPartnerCoverAt[zoneIndex][partnerIndex] = 0;
                        }
                    }
                }
            }
            g_guardDistractionActive[zoneIndex][i] = FALSE;
            g_guardSurrenderActive[zoneIndex][i] = FALSE;
            g_guardSurrenderStartedAt[zoneIndex][i] = 0;
            g_guardSurrenderAnimStarted[zoneIndex][i] = FALSE;
            g_guardBribeTraitorUntil[zoneIndex][i] = 0;
            z.peds[i] = 0;
            z.guardSightStartedAt[i] = 0;
            z.guardReturningHome[i] = 0;
            g_guardPreWarCombatResetAt[zoneIndex][i] = 0;
            g_guardFiredAtPlayer[zoneIndex][i] = FALSE;
            if (z.remaining > 0) z.remaining--;
            rosterChanged = TRUE;
            z.nextSaveAt = GameTimer() + 500;
            if (z.remaining == 0) sectorJustCleared = TRUE;
        }
        else if (EntityExists(ped))
        {
            const int currentHealth = (int)Native(H_GET_ENTITY_HEALTH, ped);
            g_guardLastHealth[zoneIndex][i] = currentHealth;
            if (z.warStarted && Native(H_IS_PED_SHOOTING, ped) != 0)
                g_guardFiredAtPlayer[zoneIndex][i] = TRUE;
        }
    }

    if (rosterChanged) UpdateMapLabels(z);
    UpdateLocalAlertPhase(z, playerPed, now);
    if (z.warStarted) return;
    if (z.localAlertActive) return;
    if (guardWasHurt)
    {
        if (!BeginLocalAlertPhase(z, playerPed, playerPos, 0, now))
            StartWar(z, playerPed);
        return;
    }
    if (sectorJustCleared)
    {
        Notify("AREA CLEARED. The guards no longer protect this location.");
        SaveProgress();
    }

    if (!z.warStarted)
    {
        UpdateBodyInspection(z, playerPed, playerPos, now);
        if (z.warStarted || z.localAlertActive) return;
        TryStartWhistleDistraction(z, playerPed, playerPos, now);
        UpdateSurrenderedGuards(z, playerPed, now);
        if (z.warStarted) return;
    }

    if (!z.warStarted)
    {
        for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
        {
            const int targetCar = LuxuryCarHandle(z, slot);
            if (LuxuryCarTaken(z, slot) || !EntityExists(targetCar)) continue;
            UINT64 targetCarArgs[] = { Pack(playerPed), Pack(targetCar), Pack(false) };
            if (NBool(H_IS_PED_IN_VEHICLE, targetCarArgs, 3))
            {
                StartWar(z, playerPed);
                return;
            }
        }
    }

    // Immediate escalations override every social, warning, or loot-warning phase.
    if (!z.warStarted && z.remaining > 0)
    {
        BOOL immediateWar = FALSE;
        const BOOL weaponSilenced = PlayerHasSuppressedWeapon(playerPed);
        if (Native(H_IS_PED_SHOOTING, playerPed) != 0)
        {
            const float soundRange = weaponSilenced ? 0.0f : 58.0f;
            const float soundRangeSq = soundRange * soundRange;
            const BOOL playerInVehicle = Native(H_IS_PED_IN_ANY_VEHICLE, playerPed, false) != 0;
            const BOOL playerIsDucking = Native(H_IS_PED_DUCKING, playerPed) != 0;
            for (int i = 0; i < MAX_GUARDS; ++i)
            {
                const int guard = z.peds[i];
                if (!EntityExists(guard) || EntityDead(guard)) continue;
                if (g_guardDistractionActive[zoneIndex][i] || g_guardSurrenderActive[zoneIndex][i]) continue;
                if (weaponSilenced)
                {
                    // Suppressed gunfire has no hearing radius: only a guard in its actual frontal cone sees it.
                    if (IsGuardVisionOnPlayer(guard, playerPed, playerPos, playerInVehicle, playerIsDucking))
                    { immediateWar = TRUE; break; }
                }
                else if (DistSq(EntityCoords(guard), playerPos) <= soundRangeSq)
                {
                    // Normal shots may be heard through walls and behind the player.
                    immediateWar = TRUE;
                    break;
                }
            }
        }
        if (!immediateWar && !z.bodyInspectActive)
        {
            for (int i = 0; i < MAX_GUARDS; ++i)
            {
                const int guard = z.peds[i];
                if (!EntityExists(guard) || EntityDead(guard)) continue;
                UINT64 aimArgs[] = { Pack(0), Pack(guard) };
                if (NBool(H_IS_PLAYER_FREE_AIMING_AT_ENTITY, aimArgs, 2))
                {
                    // Aiming at a ped is not itself a detection event. Require the
                    // guard to have unobstructed LOS and either native visual
                    // recognition or the explicit 22m frontal tolerance.
                    UINT64 aimLosArgs[] = { Pack(guard), Pack(playerPed), Pack(17) };
                    if (!NBool(H_HAS_ENTITY_CLEAR_LOS_TO_ENTITY, aimLosArgs, 3))
                        continue;

                    const int zoneIndex = (int)(&z - g_zones);
                    const Vec3 guardPos = EntityCoords(guard);
                    const float distanceSq = DistSq(guardPos, playerPos);
                    const BOOL playerInVehicle = Native(H_IS_PED_IN_ANY_VEHICLE, playerPed, false) != 0;
                    const BOOL playerIsDucking = Native(H_IS_PED_DUCKING, playerPed) != 0;
                    const BOOL nativeVisual = IsGuardVisionOnPlayer(guard, playerPed, playerPos,
                        playerInVehicle, playerIsDucking);
                    const Vec3 forward = EntityForward(guard);
                    const float aimDx = playerPos.x - guardPos.x;
                    const float aimDy = playerPos.y - guardPos.y;
                    const float aimPlanarSq = aimDx * aimDx + aimDy * aimDy;
                    const float aimDot = forward.x * aimDx + forward.y * aimDy;
                    const BOOL frontal22m = distanceSq <= 22.0f * 22.0f &&
                        aimPlanarSq > 0.0001f && aimDot > 0.0f &&
                        aimDot * aimDot >= aimPlanarSq * 0.329f;
                    if (!nativeVisual && !frontal22m)
                        continue;

                    if (distanceSq < 20.0f * 20.0f && IsGuardIsolatedFromOtherGuards(z, i, playerPed, guard))
                    {
                        if (!g_guardSurrenderActive[zoneIndex][i])
                        {
                            g_guardSurrenderActive[zoneIndex][i] = TRUE;
                            ShowGuardSubtitle("~y~GUARD:~s~ Please do not shoot! I have my hands up!", 3200);
                            g_guardSurrenderStartedAt[zoneIndex][i] = now;
                            g_guardSurrenderAnimStarted[zoneIndex][i] = FALSE;
                            g_guardBribeTraitorUntil[zoneIndex][i] = 0;
                            Native(H_CLEAR_PED_TASKS, guard);
                            Native(H_SET_PED_CAN_SWITCH_WEAPONS, guard, false);
                            Native(H_REMOVE_WEAPON_FROM_PED, guard, GuardWeaponForZone(z));
                            Native(H_SET_CURRENT_PED_WEAPON, guard, Joaat("WEAPON_UNARMED"), true);
                            Native(H_REQUEST_ANIM_DICT, "random@mugging3");
                            Native(H_PLAY_PED_AMBIENT_SPEECH_NATIVE, guard, "GENERIC_SHOCKED_HIGH", "SPEECH_PARAMS_FORCE_SHOUTED", 0);
                        }
                        if (!g_guardSurrenderAnimStarted[zoneIndex][i] && Native(H_HAS_ANIM_DICT_LOADED, "random@mugging3"))
                        {
                            Native(H_TASK_PLAY_ANIM, guard, "random@mugging3", "handsup_standing_base",
                                8.0f, -8.0f, -1, 49, 0.0f, false, false, false);
                            g_guardSurrenderAnimStarted[zoneIndex][i] = TRUE;
                        }
                        if (distanceSq <= 6.0f * 6.0f && !g_guardBribeTraitorUntil[zoneIndex][i])
                        {
                            ShowHelp("~y~ISOLATED GUARD~s~  [A / E] BRIBE / DEMAND LOOT");
                            const BOOL acceptBribe = Native(H_IS_CONTROL_JUST_PRESSED, 0, 51) != 0 ||
                                Native(H_IS_CONTROL_JUST_PRESSED, 0, 201) != 0 ||
                                Native(H_IS_CONTROL_JUST_PRESSED, 2, 201) != 0;
                            if (acceptBribe)
                            {
                                if ((FastRand() % 10u) < 7u)
                                {
                                    const int reward = 15000 + (int)(FastRand() % 30001u);
                                    if (GrantCashAmount(playerPed, reward))
                                    {
                                        ShowGuardSubtitle("~y~GUARD:~s~ Take everything I have. I did not see a thing!", 3200);
                                        Native(H_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, guard, false);
                                        Native(H_SET_PED_CAN_SWITCH_WEAPONS, guard, false);
                                        Native(H_SET_CURRENT_PED_WEAPON, guard, Joaat("WEAPON_UNARMED"), true);
                                        Native(H_TASK_SMART_FLEE_PED, guard, playerPed, 100.0f, 30000, true, false);
                                        Native(H_SET_PED_KEEP_TASK, guard, true);
                                        int releaseGuard = guard;
                                        Native(H_SET_PED_AS_NO_LONGER_NEEDED, &releaseGuard);
                                        z.peds[i] = 0;
                                        if (z.remaining > 0) --z.remaining;
                                        g_guardSurrenderActive[zoneIndex][i] = FALSE;
                                        g_guardSurrenderStartedAt[zoneIndex][i] = 0;
                                        g_guardSurrenderAnimStarted[zoneIndex][i] = FALSE;
                                        g_guardBribeTraitorUntil[zoneIndex][i] = 0;
                                        rosterChanged = TRUE;
                                        z.nextSaveAt = now + 500u;
                                        Notify("Bribe accepted: the guard fled and the deal is complete.", 4200, TRUE);
                                        continue;
                                    }
                                    Notify("The guard could not hand over the money. Keep aiming to try again.", 3600, TRUE);
                                }
                                else
                                {
                                    ShowGuardSubtitle("~r~GUARD:~s~ Who is surrendering now?! Help! He is right here!", 3200);
                                    Native(H_GIVE_WEAPON_TO_PED, guard, Joaat("WEAPON_PISTOL"), 120, false, true);
                                    Native(H_SET_PED_CAN_SWITCH_WEAPONS, guard, true);
                                    Native(H_SET_CURRENT_PED_WEAPON, guard, Joaat("WEAPON_PISTOL"), true);
                                    Native(H_TASK_AIM_GUN_AT_ENTITY, guard, playerPed, 2200, false);
                                    Native(H_SET_PED_KEEP_TASK, guard, true);
                                    g_guardBribeTraitorUntil[zoneIndex][i] = now + 2200u;
                                }
                            }
                        }
                        continue;
                    }
                    if (!g_guardSurrenderActive[zoneIndex][i]) { immediateWar = TRUE; break; }
                }
                else if (g_guardSurrenderActive[zoneIndex][i])
                {
                    continue;
                }
            }
        }
        if (immediateWar)
        {
            StartWar(z, playerPed);
            return;
        }
    }

    if (z.remaining > 0 && (INT32)(now - z.nextSpawnAt) >= 0 && z.spawnedCount < z.spawnTarget)
    {
        const BOOL spawned = SpawnOneGuard(z, playerPos);
        z.nextSpawnAt = now + (spawned ? 125 : 160);
        if (!spawned)
        {
            ++z.spawnFailCount;
            if (!z.nextSpawnDiagnosticAt || (INT32)(now - z.nextSpawnDiagnosticAt) >= 0)
            {
                LogLine("SPAWN RETRY: guard model/navmesh/ground was not ready; this territory will keep retrying without skipping a guard.");
                z.nextSpawnDiagnosticAt = now + 8000;
            }
        }
    }
    if ((INT32)(now - z.nextAssetAttemptAt) >= 0)
    {
        CreateLootTableAndCar(z);
        CreateLocalObjectiveBlips(z);
        z.nextAssetAttemptAt = now + 160;
    }
    if (z.nextSaveAt && (INT32)(now - z.nextSaveAt) >= 0)
    {
        SaveProgress();
        z.nextSaveAt = 0;
    }

    if (z.warStarted) return;
    if (z.bodyInspectActive) return;
    if (z.lootWitnessedHold)
    {
        UpdateLootWitnessedHold(z, playerPed, playerPos, now);
        return;
    }

    UpdateGuardWarning(z, playerPed, playerPos, now);
    if (z.warStarted || z.finalAimActive) return;
    UpdateGuardSocialBehavior(z, now);
    if (z.remaining <= 0) return;

    if ((INT32)(now - z.nextDetectionAt) < 0) return;
    z.nextDetectionAt = now + GUARD_DETECTION_SCAN_INTERVAL_MS;

    UINT64 vehicleArgs[] = { Pack(playerPed), Pack(false) };
    const BOOL inVehicle = NBool(H_IS_PED_IN_ANY_VEHICLE, vehicleArgs, 2);
    const BOOL playerIsDucking = Native(H_IS_PED_DUCKING, playerPed) != 0;
    const BOOL playerIsRunning = Native(H_IS_PED_SPRINTING, playerPed) != 0 ||
        Native(H_IS_PED_RUNNING, playerPed) != 0;

    DWORD elapsedMs = z.suspicionLastUpdatedAt ? (DWORD)(now - z.suspicionLastUpdatedAt) : GUARD_DETECTION_SCAN_INTERVAL_MS;
    z.suspicionLastUpdatedAt = now;
    if (elapsedMs > 500u) elapsedMs = 500u;
    const float deltaSeconds = (float)elapsedMs * 0.001f;

    int seeingGuard = 0;
    float closestSeeingDistanceSq = 1.0e30f;
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        const int ped = z.peds[i];
        if (!EntityExists(ped) || EntityDead(ped)) continue;
        if (IsGuardVisionOnPlayer(ped, playerPed, playerPos, inVehicle, playerIsDucking))
        {
            const float distanceSq = DistSq(EntityCoords(ped), playerPos);
            if (distanceSq < closestSeeingDistanceSq)
            {
                closestSeeingDistanceSq = distanceSq;
                seeingGuard = ped;
            }
        }
    }

    if (seeingGuard)
    {
        const float rate = playerIsDucking ? 0.35f : (playerIsRunning ? 1.25f : 0.70f);
        z.suspicionLevel += rate * deltaSeconds;
        if (z.suspicionLevel > 1.0f) z.suspicionLevel = 1.0f;
        if (z.suspicionLevel >= 0.25f && z.suspicionLevel < 1.0f)
            BeginGuardJudgement(z, seeingGuard, playerPed, now);
        else if (z.suspicionLevel >= 1.0f)
            BeginGuardWarning(z, seeingGuard, playerPed, now);
    }
    else if (z.suspicionLevel > 0.0f)
    {
        if (EntityExists(z.suspicionGuardPed) && !EntityDead(z.suspicionGuardPed))
            ReturnGuardToPost(z, z.suspicionGuardPed);
        z.suspicionGuardPed = 0;
        z.suspicionLevel -= 0.30f * deltaSeconds;
        if (z.suspicionLevel < 0.0f) z.suspicionLevel = 0.0f;
    }

    // Reassert suppression of unauthorized ambient combat after the state scan.
    for (int i = 0; i < MAX_GUARDS; ++i)
    {
        const int ped = z.peds[i];
        if (!EntityExists(ped) || EntityDead(ped))
        {
            g_guardPreWarCombatResetAt[zoneIndex][i] = 0;
            continue;
        }
        const BOOL unauthorizedCombat = IsPedInCombatWithPlayerNative(ped, playerPed);
        const DWORD lastResetAt = g_guardPreWarCombatResetAt[zoneIndex][i];
        if (!unauthorizedCombat)
        {
            if (lastResetAt && (DWORD)(now - lastResetAt) >= GUARD_PREWAR_COMBAT_RESET_COOLDOWN_MS)
                g_guardPreWarCombatResetAt[zoneIndex][i] = 0;
            continue;
        }
        Native(H_SET_PED_REL_GROUP, ped, z.relationshipGroup);
        Native(H_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, ped, true);
        Native(H_SET_PED_ALERTNESS, ped, 0);
        Native(H_SET_PED_CAN_SWITCH_WEAPONS, ped, false);
        Native(H_SET_CURRENT_PED_WEAPON, ped, Joaat("WEAPON_UNARMED"), true);
        if (lastResetAt && (DWORD)(now - lastResetAt) < GUARD_PREWAR_COMBAT_RESET_COOLDOWN_MS)
            continue;
        g_guardPreWarCombatResetAt[zoneIndex][i] = now ? now : 1u;
        Native(H_CLEAR_PED_TASKS, ped);
        AssignGuardIdleTask(ped, z, i);
    }
}

static void UpdateCashLootInteraction(Zone& z, int playerPed, Vec3 playerPos)
{
    if (z.cashTaken || z.cashStacksCollected >= CASH_STACKS) return;
    if (z.lootGrabPending)
    {
        if (!z.lootWitnessedHold && (z.warningActive || z.finalAimActive || IsAnyGuardSeeingPlayer(z, playerPed, playerPos)))
            BeginLootWitnessedHold(z, playerPed, playerPos, z.lootGrabTableIndex);
        if (z.lootWitnessedHold)
            UpdateLootWitnessedHold(z, playerPed, playerPos, GameTimer());
        AdvanceCashSynchronizedGrab(z, playerPed);
        return;
    }

    int nearestTable = -1;
    float nearestDistanceSq = 1.0e30f;
    BOOL missingTablePiles = FALSE;
    const int tableCount = CashTablesForZone(z);
    for (int t = 0; t < tableCount; ++t)
    {
        if (!CashTableHasOutstandingValue(z, t)) continue;
        const int table = CashTableHandle(z, t);
        if (!EntityExists(table)) { missingTablePiles = TRUE; continue; }
        if (!CashTableHasAllPiles(z, t)) { missingTablePiles = TRUE; continue; }
        const Vec3 tablePos = EntityCoords(table);
        const float dx = playerPos.x - tablePos.x;
        const float dy = playerPos.y - tablePos.y;
        const float dz = AbsFloat(playerPos.z - tablePos.z);
        const float horizontalSq = dx * dx + dy * dy;
        if (dz > 2.6f || horizontalSq > 2.35f * 2.35f) continue;
        if (horizontalSq < nearestDistanceSq)
        { nearestDistanceSq = horizontalSq; nearestTable = t; }
    }

    if (nearestTable < 0 && missingTablePiles)
    {
        CreateLootTableAndCar(z);
        for (int t = 0; t < tableCount; ++t)
        {
            if (!CashTableHasOutstandingValue(z, t) || !CashTableHasAllPiles(z, t)) continue;
            const int table = CashTableHandle(z, t);
            if (!EntityExists(table)) continue;
            const Vec3 tablePos = EntityCoords(table);
            const float dx = playerPos.x - tablePos.x, dy = playerPos.y - tablePos.y;
            const float dz = AbsFloat(playerPos.z - tablePos.z);
            const float d2 = dx * dx + dy * dy;
            if (dz <= 2.6f && d2 <= 2.35f * 2.35f && d2 < nearestDistanceSq)
            { nearestDistanceSq = d2; nearestTable = t; }
        }
    }
    if (nearestTable < 0) return;

    const DWORD now = GameTimer();
    if ((INT32)(now - g_nextLootPromptAt) >= 0)
    {
        if (IsFBIHeistZone(z))
            ShowHelp(z.remaining > 0 ? "~r~FEDERAL RESERVE EXPOSED~s~  [A / E] COLLECT GOLD BARS" :
                "~g~GOLD BARS AVAILABLE~s~  [A / E] COLLECT GOLD");
        else
            ShowHelp(z.remaining > 0 ? "~y~LOOT EXPOSED~s~  [A / E] COLLECT CASH" :
                "~g~LOOT AVAILABLE~s~  [A / E] COLLECT CASH");
        g_nextLootPromptAt = now + 800;
    }
    const BOOL acceptPressed = Native(H_IS_CONTROL_JUST_PRESSED, 0, 51) != 0 ||
        Native(H_IS_CONTROL_JUST_PRESSED, 0, 201) != 0 ||
        Native(H_IS_CONTROL_JUST_PRESSED, 2, 201) != 0;
    if (!acceptPressed) return;
    if (!g_cashAnimReady && !LoadCashGrabAnimation())
    { ShowHelp("Preparing the heist animation... press A / E again."); return; }

    const UINT32 animBagModel = Joaat("hei_p_m_bag_var22_arm_s");
    const UINT32 handPileModel = Joaat(LootPileModelName(z));
    BOOL assetsReady = TRUE;
    if (!Native(H_HAS_MODEL_LOADED, animBagModel)) { Native(H_REQUEST_MODEL, animBagModel); assetsReady = FALSE; }
    if (!Native(H_HAS_MODEL_LOADED, handPileModel))
    { Native(H_REQUEST_MODEL, handPileModel); assetsReady = FALSE; }
    if (!assetsReady) { ShowHelp(IsFBIHeistZone(z) ? "Preparing the bag and gold bar... press A / E again." : "Preparing the bag and cash bundle... press A / E again."); return; }

    const BOOL witnessedAtStart = z.warningActive || z.finalAimActive ||
        IsAnyGuardSeeingPlayer(z, playerPed, playerPos);
    if (!BeginCashSynchronizedGrab(z, playerPed, nearestTable, -1))
    { ShowHelp("The synchronized heist could not be started. The loot is still available."); return; }
    if (witnessedAtStart)
        BeginLootWitnessedHold(z, playerPed, playerPos, nearestTable);
    Notify(IsFBIHeistZone(z) ? "FEDERAL HEIST: COLLECTING THE GOLD BARS..." : "TABLE HEIST: COLLECTING ALL LOOT...", 3500, FALSE);
}

static int FindNearestActiveZone(Vec3 playerPos)
{
    int best = -1;
    float bestDistanceSq = 1.0e30f;
    const float activationMargin = 82.0f;
    const float activationMarginSq = activationMargin * activationMargin;
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        if (g_zones[i].cooldownMinutesRemaining > 0) continue;
        const float distanceSq = ZoneEdgeDistanceSq(g_zones[i], playerPos);
        if (distanceSq < bestDistanceSq)
        {
            bestDistanceSq = distanceSq;
            best = i;
        }
    }
    return bestDistanceSq <= activationMarginSq ? best : -1;
}

static void LogLine(const char* message);

static void InitializeWorld()
{
    Native(H_DECOR_REGISTER, "LSH_GUARD", 3);
    LogLine("Los Santos Gang Heists v1.8: eleven single logical territories; Thomson has three loot lookouts, three inside-gate lookouts, remaining guards on interior grid, tuner cars on private entrance apron, objective cars beside loot; 55m exit-only grace and five-hour translucent cooldown.");
    InitializeZoneDefinitions();
    g_nextPlayerFoliageSampleAt = 0;
    g_cachedPlayerFoliageStealth = FALSE;
    g_cachedPlayerFoliagePosition = Vec3{ 0.0f, 0.0f, 0.0f };
    g_nextWhistleDistractionAt = 0;
    // Session-only territory state: all eleven areas start peaceful and stocked.
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        Zone& z = g_zones[i];
        z.warStarted = 0;
        z.stealthKillsCount = 0; z.totalKillsCount = 0; z.everSpottedOrWarned = 0;
        z.heistBonusPaid = 0; z.heistBonusAmount = 0;
        z.warningActive = 0; z.warningGuardPed = 0; z.warningStartedAt = 0;
        z.warningGraceMs = 5000u; z.warningAnimationStarted = 0;
        z.warningGuardWasBeyondTwoMeters = 0; z.warningNextMessageAt = 0;
        ClearWarningGuardRoster(z);
        z.finalAimActive = 0; z.finalAimStartedAt = 0;
        z.finalAimNextAimAt = 0; z.finalAimNextSpeechAt = 0;
        z.lootWitnessedHold = 0; z.lootWitnessedPendingWar = 0;
        z.lootWitnessedStartedAt = 0; z.lootWitnessedTablePosition = z.stashPos;
        z.suspicionLevel = 0.0f; z.suspicionLastUpdatedAt = 0;
        z.suspicionGuardPed = 0; z.nextJudgementSpeechAt = 0;
        z.cooldownMinutesRemaining = 0; z.cooldownLastClockMinute = 0;
        g_bandHeat[i] = 0;
        z.needsRespawn = 0; z.remaining = EffectiveGuardCount(z);
        z.cashTaken = 0; z.cashCollected = 0; z.cashPaid = 0;
        z.cashStacksCollected = 0; z.cashStackCollectedMask = 0u;
        z.carTaken = 0; z.carSold = 0;
        z.luxuryCarTakenMask = 0u; z.luxuryCarResolvedMask = 0u;
        z.cashEscapePending = 0; z.lootBagSuppressed = 0;
        z.spawnedCount = 0; z.spawnTarget = EffectiveGuardCount(z);
        for (int t = 0; t < MAX_CASH_TABLES; ++t)
        {
            z.cashTablePileCollectedCount[t] = 0;
            z.cashTableRewardRemaining[t] = -1;
        }
        z.bodyInspectActive = 0; z.bodyInspectGuard = 0;
        z.bodyInspectPos = Vec3{ 0.0f, 0.0f, 0.0f };
        z.bodyInspectStartedAt = 0;
        z.bodyInspectAnimStarted = 0; z.bodyInspectSearching = 0;
        z.bodyInspectSearchUntil = 0;
        g_bloodTrailPos[i] = Vec3{ 0.0f, 0.0f, 0.0f };
        g_bloodTrailExpiresAt[i] = 0;
        g_bloodTrailBody[i] = 0;
        for (int g = 0; g < MAX_GUARDS; ++g)
        {
            z.peds[g] = 0; z.nextSpeechAt[g] = 0; z.guardSightStartedAt[g] = 0;
            z.guardReturningHome[g] = 0; z.bodyInspectNervousGuards[g] = 0;
            z.bodyInspectSearchGuards[g] = 0; z.bodyInspectSearchRole[g] = 0; z.bodyInspectProcessedBodies[g] = 0;
            z.bodyInspectSearchMoveAt[g] = 0; z.bodyInspectSearchSpeechAt[g] = 0;
            g_guardLastHealth[i][g] = 0;
            g_guardPreWarCombatResetAt[i][g] = 0;
            g_guardFiredAtPlayer[i][g] = FALSE;
            g_guardDamagedAt[i][g] = 0;
            g_guardDamageWasGunshot[i][g] = FALSE;
            g_guardDamageWasSuppressed[i][g] = FALSE;
            g_guardDistractionUntil[i][g] = 0;
            g_guardDistractionActive[i][g] = FALSE;
            g_guardSurrenderStartedAt[i][g] = 0;
            g_guardSurrenderActive[i][g] = FALSE;
            g_guardSurrenderAnimStarted[i][g] = FALSE;
            g_guardBribeTraitorUntil[i][g] = 0;
        }
    }
    LoadProgress();
    // Defensive clean-session reset: persistence is disabled; never inherit stale war/suspicion state.
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        g_zones[i].warStarted = 0;
        g_zones[i].suspicionLevel = 0.0f;
        g_zones[i].suspicionLastUpdatedAt = 0;
        g_zones[i].nextDetectionAt = GameTimer() + 900u;
    }
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        Zone& z = g_zones[i];
        CreateMapBlips(z);
    }
    InitializeSalePoint();
    Notify("All 11 heist territories and the vehicle buyer have been marked on the map.", 6500);
}

static void PreloadZoneAssets(Zone& z, Vec3 playerPos)
{
    const DWORD now = GameTimer();
    if ((INT32)(now - z.nextPreloadAt) < 0) return;

    // Warm streaming assets on approach, before any ped or prop is instantiated.
    // This avoids the first-wave delay while keeping all creation nonblocking.
    for (int i = 0; i < 3; ++i)
    {
        const UINT32 pedModel = Joaat(z.gangModels[i]);
        if (IsValidPedModel(pedModel) && !Native(H_HAS_MODEL_LOADED, pedModel))
            Native(H_REQUEST_MODEL, pedModel);
    }
    // Base-game Families female is an emergency model fallback if a user has
    // removed/disabled a patchday Families clothing/model pack. It keeps the
    // gang roster from remaining empty while preserving the faction identity.
    if (SameText(z.gangModels[0], "g_m_y_famdnf_01"))
    {
        const UINT32 fallback = Joaat("g_f_y_families_01");
        if (IsValidPedModel(fallback) && !Native(H_HAS_MODEL_LOADED, fallback))
            Native(H_REQUEST_MODEL, fallback);
    }
    Native(H_REQUEST_COLLISION_AT_COORD, playerPos.x, playerPos.y, playerPos.z + 24.0f);
    Native(H_REQUEST_COLLISION_AT_COORD, z.center.x, z.center.y, z.center.z + 35.0f);
    Native(H_REQUEST_COLLISION_AT_COORD, z.stashPos.x, z.stashPos.y, z.stashPos.z + 35.0f);
    // Warm collision at every authored trolley coordinate before the player
    // reaches the zone. This also works after an instant teleport into range.
    static const float tableNudges[13][2] = {
        { 0.0f, 0.0f }, { 2.2f, 0.0f }, { -2.2f, 0.0f }, { 0.0f, 2.2f }, { 0.0f, -2.2f },
        { 1.8f, 1.8f }, { -1.8f, 1.8f }, { 1.8f, -1.8f }, { -1.8f, -1.8f },
        { 4.0f, 0.0f }, { -4.0f, 0.0f }, { 0.0f, 4.0f }, { 0.0f, -4.0f }
    };
    for (int t = 0; t < CashTablesForZone(z); ++t)
    {
        Vec3 tablePos = EntityExists(CashTableHandle(z, t)) ?
            EntityCoords(CashTableHandle(z, t)) : CashTablePosition(z, t);
        if (!EntityExists(CashTableHandle(z, t)))
        {
            float offX = 0.0f, offY = 0.0f;
            RotateTableOffset(z, tableNudges[t % 13][0], tableNudges[t % 13][1], offX, offY);
            tablePos.x += offX; tablePos.y += offY;
        }
        Native(H_REQUEST_COLLISION_AT_COORD, tablePos.x, tablePos.y, tablePos.z + 35.0f);
        Native(H_REQUEST_COLLISION_AT_COORD, tablePos.x, tablePos.y, z.stashPos.z + 35.0f);
    }
    Native(H_REQUEST_MODEL, Joaat(z.vehicleModel));
    if (IsFBIHeistZone(z))
    {
        Native(H_REQUEST_MODEL, Joaat("fbi"));
        Native(H_REQUEST_MODEL, Joaat("fbi2"));
        Native(H_REQUEST_MODEL, Joaat("stockade"));
        Native(H_REQUEST_MODEL, Joaat("polmav"));
    }
    Native(H_REQUEST_MODEL, Joaat("hei_prop_hei_cash_trolly_03"));
    Native(H_REQUEST_MODEL, Joaat(LootPileModelName(z)));
    Native(H_REQUEST_MODEL, Joaat("infernus"));
    Native(H_REQUEST_MODEL, Joaat("vacca"));
    if (z.colour == 1 && !IsFBIHeistZone(z)) Native(H_REQUEST_MODEL, Joaat("cheetah"));
    if ((int)(&z - g_zones) == DOMINATOR_ZONE_INDEX)
    {
        Native(H_REQUEST_MODEL, Joaat("dominator"));
        Native(H_REQUEST_MODEL, Joaat("g_m_y_lost_01"));
        Native(H_REQUEST_MODEL, Joaat("g_m_y_mexgoon_01"));
        Native(H_REQUEST_MODEL, Joaat("g_m_y_mexgoon_02"));
    }
    if (IsFBIHeistZone(z)) Native(H_REQUEST_MODEL, Joaat("stockade"));
    Native(H_REQUEST_MODEL, Joaat("ruiner"));
    if ((int)(&z - g_zones) == 7)
    {
        Native(H_REQUEST_MODEL, Joaat("sadler")); Native(H_REQUEST_MODEL, Joaat("bison")); Native(H_REQUEST_MODEL, Joaat("bobcatxl"));
    }
    if ((int)(&z - g_zones) == 8)
    {
        Native(H_REQUEST_MODEL, Joaat("speedo")); Native(H_REQUEST_MODEL, Joaat("benson")); Native(H_REQUEST_MODEL, Joaat("mule"));
    }
    Native(H_REQUEST_MODEL, Joaat("hei_p_m_bag_var22_arm_s"));
    Native(H_REQUEST_ANIM_DICT, CASH_ANIM_DICT);
    z.nextPreloadAt = now + 900;
}

static int FindZoneToPreload(Vec3 playerPos)
{
    int nearest = -1;
    float nearestD2 = 1.0e30f;
    for (int i = 0; i < ZONE_COUNT; ++i)
    {
        if (g_zones[i].cooldownMinutesRemaining > 0) continue;
        const float d2 = ZoneEdgeDistanceSq(g_zones[i], playerPos);
        if (d2 < nearestD2) { nearestD2 = d2; nearest = i; }
    }
    return nearestD2 <= 320.0f * 320.0f ? nearest : -1;
}

static void ScriptMain()
{
    WaitMs(1200);
    int playerPed = 0;
    for (int tries = 0; tries < 120; ++tries)
    {
        playerPed = (int)Native0(H_PLAYER_PED_ID);
        if (playerPed && EntityExists(playerPed)) break;
        WaitMs(500);
    }
    if (!playerPed || !EntityExists(playerPed))
    {
        LogLine("ERROR: no player ped became available within 60 seconds; script stopped.");
        return;
    }

    InitializeWorld();
    int activeZone = -1;
    BOOL activeZoneEntered = FALSE;
    DWORD lastVehicleCheck = GameTimer();
    DWORD lastBlipEnforce = GameTimer();
    DWORD lastLogicTick = GameTimer();
    DWORD playerPedMissingSince = 0;
    BOOL playerEliminationPending = FALSE;

    for (;;)
    {
        // Draw the active toast during the gameplay script's normal frame loop.
        // WaitMs also redraws immediately after nested cooperative yields.
        DrawToast();
        // Lock movement and combat during the bank synchronized scene while
        // leaving camera/look controls untouched. This runs every rendered frame.
        if (activeZone >= 0 && activeZone < ZONE_COUNT && g_zones[activeZone].lootGrabPending &&
            playerPed && EntityExists(playerPed) && !Native0(H_IS_PAUSE_MENU_ACTIVE))
        {
            Native(H_DISABLE_ALL_CONTROL_ACTIONS, 0); // lock all player controls during intro/grab/exit
            Native(H_DISABLE_CONTROL_ACTION, 0, 30, true); // movement safety for other control groups
            Native(H_DISABLE_CONTROL_ACTION, 0, 31, true); // move forward/back
            Native(H_DISABLE_CONTROL_ACTION, 0, 32, true); // move up
            Native(H_DISABLE_CONTROL_ACTION, 0, 33, true); // move down
            Native(H_DISABLE_CONTROL_ACTION, 0, 34, true); // move left
            Native(H_DISABLE_CONTROL_ACTION, 0, 35, true); // move right
            Native(H_DISABLE_CONTROL_ACTION, 0, 36, true); // Duck / stealth crouch is locked only during the synced loot animation
            Native(H_DISABLE_CONTROL_ACTION, 0, 21, true); // sprint
            Native(H_DISABLE_CONTROL_ACTION, 0, 22, true); // jump
            Native(H_DISABLE_CONTROL_ACTION, 0, 23, true); // enter vehicle
            Native(H_DISABLE_CONTROL_ACTION, 0, 24, true); // attack
            Native(H_DISABLE_CONTROL_ACTION, 0, 25, true); // aim
            Native(H_DISABLE_CONTROL_ACTION, 0, 75, true); // exit vehicle
            Native(H_DISABLE_CONTROL_ACTION, 0, 51, true); // prevent duplicate pickup during scene
            Native(H_DISABLE_CONTROL_ACTION, 0, 201, true); // frontend accept
            Native(H_DISABLE_CONTROL_ACTION, 2, 201, true); // controller A (group 2)
            Native(H_ENABLE_CONTROL_ACTION, 0, 199, true); // ESC / Frontend Pause
            Native(H_ENABLE_CONTROL_ACTION, 0, 200, true); // P / Alternate Pause
            // Duck (control 36) remains locked only while the synced animation is active.
            // It is restored automatically on the next frame after completion/abort.
            // Do not freeze the ped: TASK_SYNCHRONIZED_SCENE must drive root motion
            // so the player actually reaches into the trolley and puts cash in the bag.
            g_zones[activeZone].lootGrabPlayerFrozen = 0;
        }
        const DWORD frameNow = GameTimer();
        if ((DWORD)(frameNow - lastLogicTick) < 80u)
        {
            WaitMs(0);
            continue;
        }
        lastLogicTick = frameNow;
        playerPed = (int)Native0(H_PLAYER_PED_ID);
        if (!playerPed || !EntityExists(playerPed))
        {
            if (activeZone >= 0 && activeZoneEntered)
            {
                if (!playerPedMissingSince) playerPedMissingSince = GameTimer();
                else if ((DWORD)(GameTimer() - playerPedMissingSince) >= 1800u)
                    playerEliminationPending = TRUE;
            }
            WaitMs(250);
            continue;
        }
        if (playerPedMissingSince)
        {
            if ((DWORD)(GameTimer() - playerPedMissingSince) >= 1800u)
                playerEliminationPending = TRUE;
            playerPedMissingSince = 0;
        }
        Vec3 playerPos = EntityCoords(playerPed);
        UpdateZoneCooldowns();

        // A death/arrest after entering a territory closes that run immediately.
        // Unbanked cash is forfeited rather than paid on a failed escape; already
        // credited cash remains untouched. Cleanup removes the scene entities so
        // the next cycle starts from a clean state after the cooldown.
        const BOOL playerEliminated = playerEliminationPending || EntityDead(playerPed) ||
            Native(H_IS_PLAYER_BEING_ARRESTED, 0, true) != 0;
        if (playerEliminated) playerEliminationPending = FALSE;
        if (activeZone >= 0 && activeZone < ZONE_COUNT && activeZoneEntered && playerEliminated)
        {
            Zone& failedZone = g_zones[activeZone];
            failedZone.cashCollected = failedZone.cashPaid;
            failedZone.cashEscapePending = 0;
            failedZone.needsRespawn = 1;
            RestoreLootBagWearable(failedZone, playerPed);
            failedZone.lootBagSuppressed = 1;
            StartZoneCooldown(failedZone);
            CleanupActiveZone(failedZone, playerPed, FALSE);
            activeZone = -1;
            activeZoneEntered = FALSE;
            SaveProgress();
            Notify("HEIST INTERRUPTED. The territory will enter a 5 in-game hour cooldown.", 6000, TRUE);
        }

        UpdatePersistentWorldEntities(playerPed, playerPos, playerEliminated);

        const int coolingZone = FindCoolingZoneNearPlayer(playerPos);
        if (coolingZone >= 0 && coolingZone != g_lastCooldownNoticeZone &&
            (DWORD)(GameTimer() - g_lastCooldownNoticeAt) > 5000u)
        {
            char msg[180]; int n = 0;
            n = AppendLiteral(msg, n, g_zones[coolingZone].gangName, 120);
            n = AppendLiteral(msg, n, " | ZONE UNAVAILABLE ", 170);
            char eta[32]; FormatCooldown(eta, 32, g_zones[coolingZone].cooldownMinutesRemaining);
            n = AppendLiteral(msg, n, eta, 178); msg[n] = 0;
            Notify(msg, 5000, FALSE);
            g_lastCooldownNoticeZone = coolingZone; g_lastCooldownNoticeAt = GameTimer();
        }
        if (coolingZone < 0) g_lastCooldownNoticeZone = -1;
        const int preloadZone = FindZoneToPreload(playerPos);
        if (preloadZone >= 0) PreloadZoneAssets(g_zones[preloadZone], playerPos);
        int candidate = FindNearestActiveZone(playerPos);

        if (activeZone >= 0)
        {
            const float edgeDistanceSq = ZoneEdgeDistanceSq(g_zones[activeZone], playerPos);
            if (edgeDistanceSq <= 1.0f) activeZoneEntered = TRUE;

            // Keep a generous exit-only grace for circling the property, reaching
            // its gate, or walking around the outer fence. This value is deliberately
            // separate from the visible territory and every NPC/vehicle spawn bound.
            // Once the player is 55m beyond the map outline, end the cycle and start
            // the five-hour cooldown for this territory only.
            const BOOL leftAfterEntry = activeZoneEntered &&
                edgeDistanceSq > ZONE_EXIT_GRACE_METERS * ZONE_EXIT_GRACE_METERS;
            const BOOL abandonedApproach = !activeZoneEntered &&
                ((candidate >= 0 && candidate != activeZone) || edgeDistanceSq > 128.0f * 128.0f);
            if (leftAfterEntry || abandonedApproach)
            {
                if (activeZoneEntered) StartZoneCooldown(g_zones[activeZone]);
                CleanupActiveZone(g_zones[activeZone], playerPed, TRUE);
                activeZone = -1;
                activeZoneEntered = FALSE;
                SaveProgress();
            }
        }
        // Re-evaluate after a cooldown may have been started above. The earlier
        // candidate can refer to that same zone while it is still inside the 82m
        // approach margin; reusing it would immediately clear the new cooldown.
        if (activeZone < 0) candidate = FindNearestActiveZone(playerPos);
        if (activeZone < 0 && candidate >= 0)
        {
            activeZone = candidate;
            BeginZone(g_zones[activeZone], playerPed);
            activeZoneEntered = ZoneEdgeDistanceSq(g_zones[activeZone], playerPos) <= 1.0f;
        }
        if (activeZone >= 0)
        {
            Zone& z = g_zones[activeZone];
            UpdateGuards(z, playerPed, playerPos);
            if (z.cashEscapePending && !z.lootGrabPending && !z.lootBagSuppressed && !EntityExists(z.lootBagProp) && !z.lootWearableBagSet) EnsureLootBag(z, playerPed);
            UpdateCashLootInteraction(z, playerPed, playerPos);
        }

        UpdatePendingZoneCashEscapes(activeZone, playerPed, playerPos);
        UpdateSaleMechanic(playerPos);
        UpdateLuxurySale(playerPed, playerPos);
        FinalizePendingCarSale(playerPed);

        if ((DWORD)(GameTimer() - lastBlipEnforce) >= 500u)
        {
            lastBlipEnforce = GameTimer();
            EnforceBlipDisplayPolicies(playerPos);
        }
        if ((DWORD)(GameTimer() - lastVehicleCheck) >= 1000)
        {
            lastVehicleCheck = GameTimer();
            for (int i = 0; i < ZONE_COUNT; ++i)
            {
                Zone& z = g_zones[i];
                for (int slot = 0; slot < LuxuryCarsForZone(z); ++slot)
                {
                    const int car = LuxuryCarHandle(z, slot);
                    if (LuxuryCarTaken(z, slot) || !EntityExists(car)) continue;
                    UINT64 inCarArgs[] = { Pack(playerPed), Pack(car), Pack(false) };
                    if (NBool(H_IS_PED_IN_VEHICLE, inCarArgs, 3))
                    {
                        StartWar(z, playerPed);
                        MarkLuxuryCarClaimed(z, slot);
                        const int blip = LuxuryCarBlip(z, slot);
                        if (blip) { int b = blip; Native(H_REMOVE_BLIP, &b); SetLuxuryCarBlip(z, slot, 0); }
                        UpdateMapLabels(z);
                        SaveProgress();
                        Notify("HEIST VEHICLE CLAIMED. The target has been removed from the map.");
                    }
                }
            }
        }
        WaitMs(0);
    }
}

static void LogLine(const char* message)
{
    if (!message) return;
    HANDLE f = CreateFileA("RobosLosSantos.log", 0x00000004u, 3, nullptr, 4, 0x80u, nullptr);
    if (!f || f == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    const char crlf[] = "\r\n";
    DWORD len = 0; while (message[len]) ++len;
    WriteFile(f, message, len, &written, nullptr);
    WriteFile(f, crlf, 2, &written, nullptr);
    CloseHandle(f);
}

static DWORD WINAPI Bootstrap(LPVOID)
{
    HMODULE shv = nullptr;
    for (int i = 0; i < 90 && !shv; ++i)
    {
        shv = GetModuleHandleA("ScriptHookV.dll");
        if (!shv) { Sleep(400); }
    }
    if (!shv)
    {
        LogLine("ERROR: ScriptHookV.dll was not already loaded by GTA V after the startup wait; bootstrap aborted.");
        return 0;
    }

    // ScriptHookV exports C++-mangled x64 names from its SDK. Resolve those exact ABI names.
    g_scriptWait = (TScriptWait)GetProcAddress(shv, "?scriptWait@@YAXK@Z");
    g_scriptRegister = (TScriptRegister)GetProcAddress(shv, "?scriptRegister@@YAXPEAUHINSTANCE__@@P6AXXZ@Z");
    g_nativeInit = (TNativeInit)GetProcAddress(shv, "?nativeInit@@YAX_K@Z");
    g_nativePush64 = (TNativePush64)GetProcAddress(shv, "?nativePush64@@YAX_K@Z");
    g_nativeCall = (TNativeCall)GetProcAddress(shv, "?nativeCall@@YAPEA_KXZ");
    g_getGameVersion = (TGetGameVersion)GetProcAddress(shv, "?getGameVersion@@YAHXZ"); // optional SDK diagnostic export
    if (g_scriptWait && g_scriptRegister && g_nativeInit && g_nativePush64 && g_nativeCall && !g_started)
    {
        g_started = TRUE;
        LogLine("OK: ScriptHookV exports resolved. Registering autonomous robbery script.");
        if (g_getGameVersion) LogLine("INFO: optional ScriptHookV getGameVersion export detected.");
        // Register only the primary script. Notification rendering shares this
        // script's cooperative scheduler, avoiding the fatal unknown-script
        // error raised by the unsupported secondary registration path.
        g_scriptRegister(g_module, ScriptMain);
        LogLine("OK: primary gameplay script registered; toast rendering uses the same script thread.");
    }
    else
    {
        LogLine("ERROR: one or more required ScriptHookV x64 exports could not be resolved.");
    }
    return 0;
}

extern "C" BOOL WINAPI DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == 1) // DLL_PROCESS_ATTACH
    {
        g_module = module;
        DisableThreadLibraryCalls(module);
        CreateThread(nullptr, 0, Bootstrap, nullptr, 0, nullptr);
    }
    return TRUE;
}
