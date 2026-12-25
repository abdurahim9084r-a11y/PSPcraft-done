#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PSP_HOTBAR_SIZE         9
#define PSP_INV_COLS            9
#define PSP_INV_ROWS            3
#define PSP_INV_SIZE            (PSP_INV_COLS * PSP_INV_ROWS)
#define PSP_TOTAL_SLOTS         (PSP_HOTBAR_SIZE + PSP_INV_SIZE)
#define PSP_MAX_DROPS           128

#define PSP_HUNGER_MAX          20.0f
#define PSP_EXHAUSTION_CAP      4.0f
#define PSP_SPRINT_MIN_HUNGER   6.0f
#define PSP_REGEN_MIN_HUNGER    18.0f

typedef enum {
    PSP_MODE_CREATIVE = 0,
    PSP_MODE_SURVIVAL = 1
} PspGameMode;

typedef enum {
    ITEM_NONE = 0,
    ITEM_DIRT,
    ITEM_STONE,
    ITEM_COBBLESTONE,
    ITEM_WOOD_PLANKS,
    ITEM_STICK,
    ITEM_WOOD_PICKAXE,
    ITEM_STONE_PICKAXE,
    ITEM_IRON_PICKAXE,
    ITEM_WOOD_SWORD,
    ITEM_STONE_SWORD,
    ITEM_APPLE,
    ITEM_BREAD,
    ITEM_RAW_MEAT,
    ITEM_COOKED_MEAT,
    ITEM_ROTTEN_FLESH,
    ITEM_LEATHER_HELMET,
    ITEM_LEATHER_CHEST,
    ITEM_LEATHER_LEGS,
    ITEM_LEATHER_BOOTS,
    ITEM_COUNT
} PspItemId;

typedef enum {
    CAT_BLOCK = 0,
    CAT_MATERIAL,
    CAT_TOOL,
    CAT_WEAPON,
    CAT_FOOD,
    CAT_ARMOR
} PspItemCategory;

typedef struct {
    PspItemId id;
    const char* name;
    PspItemCategory category;
    uint8_t max_stack;
    uint16_t max_durability;
    float food_points;
    float saturation_gain;
    float eat_duration_sec;
    bool hunger_effect;
    float effect_chance;
    float armor_points;
    float attack_damage;
    float mining_speed;
} PspItemDef;

typedef struct {
    PspItemId id;
    uint8_t count;
    uint16_t durability;
} PspItemStack;

typedef struct {
    float x, y, z;
    PspItemStack stack;
    float age;
    bool active;
} PspDroppedItem;

typedef struct {
    PspGameMode mode;

    float hp;
    float max_hp;
    float hunger;
    float max_hunger;
    float saturation;
    float exhaustion;
    float air;
    float max_air;

    float regen_timer;
    float starve_timer;
    float effect_timer;
    float invuln_timer;

    bool is_eating;
    PspItemId eating_item;
    float eat_timer;

    bool is_falling;
    float fall_start_y;

    float spawn_x;
    float spawn_y;
    float spawn_z;
    bool has_custom_spawn;

    bool is_dead;
    float death_timer;

    int selected_slot;
    PspItemStack slots[PSP_TOTAL_SLOTS];
    PspDroppedItem drops[PSP_MAX_DROPS];
} PspCraftPlayer;

typedef struct {
    float sprint_exhaustion_per_sec;
    float swim_exhaustion_per_sec;
    float jump_exhaustion;
    float jump_water_exhaustion;
    float mine_exhaustion;
    float attack_exhaustion;
    float hunger_effect_exhaustion_per_sec;
    float regen_interval_sec;
    float regen_exhaustion_cost;
    float starve_interval_sec;
    float starve_damage;
    float fall_safe_height;
    float fall_damage_per_block;
    float air_drain_per_sec;
    float air_regen_per_sec;
    float drown_damage_per_sec;
    float invuln_duration;
    float pickup_radius;
    float drop_lifetime_sec;
    bool drop_inventory_on_death;
    bool allow_respawn;
} PspSurvivalConfig;

extern const PspItemDef g_psp_items[ITEM_COUNT];
extern const PspSurvivalConfig g_psp_cfg;

const PspItemDef* psp_item_def(PspItemId id);

void psp_player_init(PspCraftPlayer* p, PspGameMode mode, float sx, float sy, float sz);
void psp_set_mode(PspCraftPlayer* p, PspGameMode mode);
void psp_set_spawn(PspCraftPlayer* p, float x, float y, float z);

bool psp_can_sprint(const PspCraftPlayer* p);
bool psp_can_jump(const PspCraftPlayer* p);
bool psp_hunger_shaking(const PspCraftPlayer* p);

bool psp_give_item(PspCraftPlayer* p, PspItemId id, uint8_t count);
bool psp_consume_selected(PspCraftPlayer* p, uint8_t count);
bool psp_damage_selected_tool(PspCraftPlayer* p, uint16_t amount);
PspItemStack* psp_selected_stack(PspCraftPlayer* p);

bool psp_start_eating(PspCraftPlayer* p);
void psp_cancel_eating(PspCraftPlayer* p);
void psp_add_exhaustion(PspCraftPlayer* p, float amount);
void psp_on_jump(PspCraftPlayer* p, bool in_water);
void psp_on_block_mined(PspCraftPlayer* p, bool effective_tool);
void psp_on_attack(PspCraftPlayer* p, float* out_damage);

float psp_armor_points(const PspCraftPlayer* p);
void psp_apply_damage(PspCraftPlayer* p, float raw_amount, bool bypass_armor);
void psp_apply_fall_damage(PspCraftPlayer* p, float y, bool on_ground, bool in_water);

void psp_spawn_drop(PspCraftPlayer* p, float x, float y, float z, PspItemStack stack);
void psp_drop_inventory(PspCraftPlayer* p, float x, float y, float z);
void psp_update_drops(PspCraftPlayer* p, float dt, float px, float py, float pz);

void psp_kill(PspCraftPlayer* p, float x, float y, float z);
void psp_respawn(PspCraftPlayer* p, float* out_x, float* out_y, float* out_z);

void psp_update(
    PspCraftPlayer* p,
    float dt,
    float* px, float* py, float* pz,
    bool sprint_input,
    bool on_ground,
    bool in_water,
    bool eat_held,
    bool respawn_pressed
);

void psp_draw_hud(const PspCraftPlayer* p);

#ifdef __cplusplus
}
#endif
