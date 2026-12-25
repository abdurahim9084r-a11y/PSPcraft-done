#include "pspcraft_survival.h"
#include <stdlib.h>
#include <string.h>

extern void pspcraft_draw_rect(int x, int y, int w, int h, unsigned int rgba);
extern void pspcraft_draw_text(int x, int y, const char* text, unsigned int rgba);
extern void pspcraft_teleport_player(float x, float y, float z);

const PspItemDef g_psp_items[ITEM_COUNT] = {
    [ITEM_NONE]           = {ITEM_NONE, "Air", CAT_BLOCK, 0, 0, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_DIRT]           = {ITEM_DIRT, "Dirt", CAT_BLOCK, 64, 0, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_STONE]          = {ITEM_STONE, "Stone", CAT_BLOCK, 64, 0, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_COBBLESTONE]    = {ITEM_COBBLESTONE, "Cobble", CAT_BLOCK, 64, 0, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_WOOD_PLANKS]    = {ITEM_WOOD_PLANKS, "Planks", CAT_BLOCK, 64, 0, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_STICK]          = {ITEM_STICK, "Stick", CAT_MATERIAL, 64, 0, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_WOOD_PICKAXE]   = {ITEM_WOOD_PICKAXE, "Wood Pick", CAT_TOOL, 1, 60, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 2.0f, 2.0f},
    [ITEM_STONE_PICKAXE]  = {ITEM_STONE_PICKAXE, "Stone Pick", CAT_TOOL, 1, 132, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 3.0f, 4.0f},
    [ITEM_IRON_PICKAXE]   = {ITEM_IRON_PICKAXE, "Iron Pick", CAT_TOOL, 1, 251, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 4.0f, 6.0f},
    [ITEM_WOOD_SWORD]     = {ITEM_WOOD_SWORD, "Wood Sword", CAT_WEAPON, 1, 60, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 4.0f, 1.5f},
    [ITEM_STONE_SWORD]    = {ITEM_STONE_SWORD, "Stone Sword", CAT_WEAPON, 1, 132, 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 5.0f, 1.5f},
    [ITEM_APPLE]          = {ITEM_APPLE, "Apple", CAT_FOOD, 64, 0, 4.0f, 2.4f, 1.6f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_BREAD]          = {ITEM_BREAD, "Bread", CAT_FOOD, 64, 0, 5.0f, 6.0f, 1.6f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_RAW_MEAT]       = {ITEM_RAW_MEAT, "Raw Meat", CAT_FOOD, 64, 0, 3.0f, 1.8f, 1.6f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_COOKED_MEAT]    = {ITEM_COOKED_MEAT, "Cooked Meat", CAT_FOOD, 64, 0, 8.0f, 12.8f, 1.6f, false, 0.0f, 0.0f, 1.0f, 1.0f},
    [ITEM_ROTTEN_FLESH]   = {ITEM_ROTTEN_FLESH, "Rotten Flesh", CAT_FOOD, 64, 0, 4.0f, 0.8f, 1.6f, true, 0.8f, 0.0f, 1.0f, 1.0f},
    [ITEM_LEATHER_HELMET] = {ITEM_LEATHER_HELMET, "Cap", CAT_ARMOR, 1, 56, 0.0f, 0.0f, 0.0f, false, 0.0f, 1.0f, 1.0f, 1.0f},
    [ITEM_LEATHER_CHEST]  = {ITEM_LEATHER_CHEST, "Tunic", CAT_ARMOR, 1, 81, 0.0f, 0.0f, 0.0f, false, 0.0f, 3.0f, 1.0f, 1.0f},
    [ITEM_LEATHER_LEGS]   = {ITEM_LEATHER_LEGS, "Pants", CAT_ARMOR, 1, 76, 0.0f, 0.0f, 0.0f, false, 0.0f, 2.0f, 1.0f, 1.0f},
    [ITEM_LEATHER_BOOTS]  = {ITEM_LEATHER_BOOTS, "Boots", CAT_ARMOR, 1, 66, 0.0f, 0.0f, 0.0f, false, 0.0f, 1.0f, 1.0f, 1.0f}
};

const PspSurvivalConfig g_psp_cfg = {
    .sprint_exhaustion_per_sec = 0.6f,
    .swim_exhaustion_per_sec = 0.15f,
    .jump_exhaustion = 0.2f,
    .jump_water_exhaustion = 0.05f,
    .mine_exhaustion = 0.05f,
    .attack_exhaustion = 0.3f,
    .hunger_effect_exhaustion_per_sec = 0.5f,
    .regen_interval_sec = 4.0f,
    .regen_exhaustion_cost = 6.0f,
    .starve_interval_sec = 4.0f,
    .starve_damage = 1.0f,
    .fall_safe_height = 3.0f,
    .fall_damage_per_block = 1.0f,
    .air_drain_per_sec = 1.0f,
    .air_regen_per_sec = 3.0f,
    .drown_damage_per_sec = 2.0f,
    .invuln_duration = 0.5f,
    .pickup_radius = 1.6f,
    .drop_lifetime_sec = 300.0f,
    .drop_inventory_on_death = true,
    .allow_respawn = true
};

const PspItemDef* psp_item_def(PspItemId id) {
    if (id < 0 || id >= ITEM_COUNT) return &g_psp_items[ITEM_NONE];
    return &g_psp_items[id];
}

static void reset_vitals(PspCraftPlayer* p) {
    p->hp = 20.0f;
    p->max_hp = 20.0f;
    p->hunger = PSP_HUNGER_MAX;
    p->max_hunger = PSP_HUNGER_MAX;
    p->saturation = 5.0f;
    p->exhaustion = 0.0f;
    p->air = 10.0f;
    p->max_air = 10.0f;
    p->regen_timer = 0.0f;
    p->starve_timer = 0.0f;
    p->effect_timer = 0.0f;
    p->invuln_timer = 0.0f;
    p->is_eating = false;
    p->eating_item = ITEM_NONE;
    p->eat_timer = 0.0f;
    p->is_falling = false;
    p->fall_start_y = 0.0f;
    p->is_dead = false;
    p->death_timer = 0.0f;
}

void psp_player_init(PspCraftPlayer* p, PspGameMode mode, float sx, float sy, float sz) {
    memset(p, 0, sizeof(*p));
    p->mode = mode;
    p->spawn_x = sx;
    p->spawn_y = sy;
    p->spawn_z = sz;
    p->selected_slot = 0;
    reset_vitals(p);
}

void psp_set_mode(PspCraftPlayer* p, PspGameMode mode) {
    p->mode = mode;
    if (mode == PSP_MODE_CREATIVE) {
        psp_cancel_eating(p);
        p->is_dead = false;
        p->is_falling = false;
        p->air = p->max_air;
    }
}

void psp_set_spawn(PspCraftPlayer* p, float x, float y, float z) {
    p->spawn_x = x;
    p->spawn_y = y;
    p->spawn_z = z;
    p->has_custom_spawn = true;
}

bool psp_can_sprint(const PspCraftPlayer* p) {
    return p->mode == PSP_MODE_CREATIVE || p->hunger > PSP_SPRINT_MIN_HUNGER;
}

bool psp_can_jump(const PspCraftPlayer* p) {
    return p->mode == PSP_MODE_CREATIVE || p->hunger > 0.0f;
}

bool psp_hunger_shaking(const PspCraftPlayer* p) {
    return p->mode == PSP_MODE_SURVIVAL && (p->hunger <= 0.0f || p->effect_timer > 0.0f);
}

PspItemStack* psp_selected_stack(PspCraftPlayer* p) {
    if (p->selected_slot < 0 || p->selected_slot >= PSP_HOTBAR_SIZE) return NULL;
    return &p->slots[p->selected_slot];
}

bool psp_give_item(PspCraftPlayer* p, PspItemId id, uint8_t count) {
    if (id == ITEM_NONE || count == 0) return false;
    const PspItemDef* def = psp_item_def(id);

    if (def->max_stack > 1) {
        for (int i = 0; i < PSP_TOTAL_SLOTS && count > 0; ++i) {
            PspItemStack* s = &p->slots[i];
            if (s->id == id && s->count < def->max_stack) {
                uint8_t space = (uint8_t)(def->max_stack - s->count);
                uint8_t add = (count < space) ? count : space;
                s->count = (uint8_t)(s->count + add);
                count = (uint8_t)(count - add);
            }
        }
    }

    for (int i = 0; i < PSP_TOTAL_SLOTS && count > 0; ++i) {
        PspItemStack* s = &p->slots[i];
        if (s->id == ITEM_NONE || s->count == 0) {
            uint8_t put = (def->max_stack > 0 && count > def->max_stack) ? def->max_stack : count;
            s->id = id;
            s->count = put;
            s->durability = def->max_durability;
            count = (uint8_t)(count - put);
        }
    }
    return count == 0;
}

bool psp_consume_selected(PspCraftPlayer* p, uint8_t count) {
    PspItemStack* s = psp_selected_stack(p);
    if (!s || s->id == ITEM_NONE || s->count < count) return false;
    s->count = (uint8_t)(s->count - count);
    if (s->count == 0) {
        s->id = ITEM_NONE;
        s->durability = 0;
    }
    return true;
}

bool psp_damage_selected_tool(PspCraftPlayer* p, uint16_t amount) {
    if (p->mode != PSP_MODE_SURVIVAL) return false;
    PspItemStack* s = psp_selected_stack(p);
    if (!s || s->id == ITEM_NONE) return false;
    const PspItemDef* def = psp_item_def(s->id);
    if (def->max_durability == 0) return false;

    if (s->durability <= amount) {
        s->id = ITEM_NONE;
        s->count = 0;
        s->durability = 0;
        return true;
    }
    s->durability = (uint16_t)(s->durability - amount);
    return false;
}

static void spend_hunger(PspCraftPlayer* p, float amount) {
    if (amount <= 0.0f) return;
    if (p->saturation > 0.0f) {
        float used = (p->saturation < amount) ? p->saturation : amount;
        p->saturation -= used;
        amount -= used;
    }
    if (amount > 0.0f) {
        p->hunger -= amount;
        if (p->hunger < 0.0f) p->hunger = 0.0f;
        if (p->saturation > p->hunger) p->saturation = p->hunger;
    }
}

void psp_add_exhaustion(PspCraftPlayer* p, float amount) {
    if (p->mode != PSP_MODE_SURVIVAL || p->is_dead || amount <= 0.0f) return;
    p->exhaustion += amount;
    while (p->exhaustion >= PSP_EXHAUSTION_CAP) {
        p->exhaustion -= PSP_EXHAUSTION_CAP;
        spend_hunger(p, 1.0f);
    }
}

void psp_on_jump(PspCraftPlayer* p, bool in_water) {
    psp_add_exhaustion(p, in_water ? g_psp_cfg.jump_water_exhaustion : g_psp_cfg.jump_exhaustion);
}

void psp_on_block_mined(PspCraftPlayer* p, bool effective_tool) {
    psp_add_exhaustion(p, g_psp_cfg.mine_exhaustion);
    if (effective_tool) psp_damage_selected_tool(p, 1);
}

void psp_on_attack(PspCraftPlayer* p, float* out_damage) {
    PspItemStack* s = psp_selected_stack(p);
    float dmg = 1.0f;
    if (s && s->id != ITEM_NONE) {
        const PspItemDef* def = psp_item_def(s->id);
        dmg = def->attack_damage;
        if (def->category == CAT_WEAPON || def->category == CAT_TOOL) {
            psp_damage_selected_tool(p, 1);
        }
    }
    psp_add_exhaustion(p, g_psp_cfg.attack_exhaustion);
    if (out_damage) *out_damage = dmg;
}

bool psp_start_eating(PspCraftPlayer* p) {
    if (p->mode != PSP_MODE_SURVIVAL || p->is_dead || p->is_eating) return false;
    PspItemStack* s = psp_selected_stack(p);
    if (!s || s->id == ITEM_NONE || s->count == 0) return false;

    const PspItemDef* def = psp_item_def(s->id);
    if (def->category != CAT_FOOD || p->hunger >= p->max_hunger) return false;

    p->is_eating = true;
    p->eating_item = s->id;
    p->eat_timer = def->eat_duration_sec;
    return true;
}

void psp_cancel_eating(PspCraftPlayer* p) {
    p->is_eating = false;
    p->eating_item = ITEM_NONE;
    p->eat_timer = 0.0f;
}

static void finish_eating(PspCraftPlayer* p) {
    const PspItemDef* def = psp_item_def(p->eating_item);
    if (def->category == CAT_FOOD && psp_consume_selected(p, 1)) {
        p->hunger += def->food_points;
        if (p->hunger > p->max_hunger) p->hunger = p->max_hunger;
        p->saturation += def->saturation_gain;
        if (p->saturation > p->hunger) p->saturation = p->hunger;

        if (def->hunger_effect) {
            float roll = (float)rand() / (float)RAND_MAX;
            if (roll < def->effect_chance && p->effect_timer < 15.0f) {
                p->effect_timer = 15.0f;
            }
        }
    }
    psp_cancel_eating(p);
}

float psp_armor_points(const PspCraftPlayer* p) {
    float total = 0.0f;
    for (int i = 0; i < PSP_TOTAL_SLOTS; ++i) {
        PspItemId id = p->slots[i].id;
        if (id != ITEM_NONE) {
            const PspItemDef* def = psp_item_def(id);
            if (def->category == CAT_ARMOR) total += def->armor_points;
        }
    }
    return (total > 20.0f) ? 20.0f : total;
}

void psp_apply_damage(PspCraftPlayer* p, float raw_amount, bool bypass_armor) {
    if (p->mode != PSP_MODE_SURVIVAL || p->is_dead || raw_amount <= 0.0f) return;
    if (!bypass_armor && p->invuln_timer > 0.0f) return;

    float dmg = raw_amount;
    if (!bypass_armor) {
        float red = psp_armor_points(p) * 0.04f;
        if (red > 0.8f) red = 0.8f;
        dmg = raw_amount * (1.0f - red);
        p->invuln_timer = g_psp_cfg.invuln_duration;
    }

    p->hp -= dmg;
    if (p->hp <= 0.0f) {
        p->hp = 0.0f;
        p->is_dead = true;
        p->death_timer = 0.0f;
        psp_cancel_eating(p);
    }
}

void psp_apply_fall_damage(PspCraftPlayer* p, float y, bool on_ground, bool in_water) {
    if (p->mode != PSP_MODE_SURVIVAL || p->is_dead) return;
    if (in_water) {
        p->is_falling = false;
        return;
    }
    if (!on_ground) {
        if (!p->is_falling || y > p->fall_start_y) {
            p->is_falling = true;
            p->fall_start_y = y;
        }
        return;
    }
    if (p->is_falling) {
        float dist = p->fall_start_y - y;
        p->is_falling = false;
        if (dist > g_psp_cfg.fall_safe_height) {
            psp_apply_damage(p, (dist - g_psp_cfg.fall_safe_height) * g_psp_cfg.fall_damage_per_block, false);
        }
    }
}

void psp_spawn_drop(PspCraftPlayer* p, float x, float y, float z, PspItemStack stack) {
    if (stack.id == ITEM_NONE || stack.count == 0) return;
    for (int i = 0; i < PSP_MAX_DROPS; ++i) {
        if (!p->drops[i].active) {
            p->drops[i].active = true;
            p->drops[i].x = x;
            p->drops[i].y = y;
            p->drops[i].z = z;
            p->drops[i].stack = stack;
            p->drops[i].age = 0.0f;
            return;
        }
    }
}

void psp_drop_inventory(PspCraftPlayer* p, float x, float y, float z) {
    for (int i = 0; i < PSP_TOTAL_SLOTS; ++i) {
        if (p->slots[i].id != ITEM_NONE && p->slots[i].count > 0) {
            psp_spawn_drop(p, x + (float)((i % 3) - 1) * 0.35f, y + 0.2f, z + (float)((i / 3) % 3 - 1) * 0.35f, p->slots[i]);
            p->slots[i].id = ITEM_NONE;
            p->slots[i].count = 0;
            p->slots[i].durability = 0;
        }
    }
}

void psp_update_drops(PspCraftPlayer* p, float dt, float px, float py, float pz) {
    float r2 = g_psp_cfg.pickup_radius * g_psp_cfg.pickup_radius;
    for (int i = 0; i < PSP_MAX_DROPS; ++i) {
        PspDroppedItem* d = &p->drops[i];
        if (!d->active) continue;
        d->age += dt;
        if (d->age >= g_psp_cfg.drop_lifetime_sec) {
            d->active = false;
            continue;
        }
        if (!p->is_dead && d->age > 0.5f) {
            float dx = d->x - px, dy = d->y - py, dz = d->z - pz;
            if (dx * dx + dy * dy + dz * dz <= r2 && psp_give_item(p, d->stack.id, d->stack.count)) {
                d->active = false;
            }
        }
    }
}

void psp_kill(PspCraftPlayer* p, float x, float y, float z) {
    if (p->mode != PSP_MODE_SURVIVAL || p->is_dead) return;
    p->hp = 0.0f;
    p->is_dead = true;
    p->death_timer = 0.0f;
    psp_cancel_eating(p);
    if (g_psp_cfg.drop_inventory_on_death) {
        psp_drop_inventory(p, x, y, z);
    }
}

void psp_respawn(PspCraftPlayer* p, float* out_x, float* out_y, float* out_z) {
    reset_vitals(p);
    if (out_x) *out_x = p->spawn_x;
    if (out_y) *out_y = p->spawn_y;
    if (out_z) *out_z = p->spawn_z;
}

void psp_update(
    PspCraftPlayer* p,
    float dt,
    float* px, float* py, float* pz,
    bool sprint_input,
    bool on_ground,
    bool in_water,
    bool eat_held,
    bool respawn_pressed
) {
    if (dt <= 0.0f) return;

    if (p->is_dead && respawn_pressed && g_psp_cfg.allow_respawn) {
        psp_respawn(p, px, py, pz);
        pspcraft_teleport_player(*px, *py, *pz);
        return;
    }

    psp_update_drops(p, dt, *px, *py, *pz);
    if (p->mode != PSP_MODE_SURVIVAL) return;

    if (p->is_dead) {
        p->death_timer += dt;
        return;
    }

    if (p->invuln_timer > 0.0f) {
        p->invuln_timer -= dt;
        if (p->invuln_timer < 0.0f) p->invuln_timer = 0.0f;
    }

    if (eat_held) {
        PspItemStack* s = psp_selected_stack(p);
        if (!p->is_eating) {
            psp_start_eating(p);
        } else if (!s || s->id != p->eating_item) {
            psp_cancel_eating(p);
        } else {
            p->eat_timer -= dt;
            if (p->eat_timer <= 0.0f) finish_eating(p);
        }
    } else if (p->is_eating) {
        psp_cancel_eating(p);
    }

    if (p->effect_timer > 0.0f) {
        p->effect_timer -= dt;
        if (p->effect_timer < 0.0f) p->effect_timer = 0.0f;
        psp_add_exhaustion(p, g_psp_cfg.hunger_effect_exhaustion_per_sec * dt);
    }

    if (sprint_input && psp_can_sprint(p)) {
        psp_add_exhaustion(p, g_psp_cfg.sprint_exhaustion_per_sec * dt);
    } else if (in_water) {
        psp_add_exhaustion(p, g_psp_cfg.swim_exhaustion_per_sec * dt);
    }

    psp_apply_fall_damage(p, *py, on_ground, in_water);

    if (in_water) {
        p->air -= g_psp_cfg.air_drain_per_sec * dt;
        if (p->air <= 0.0f) {
            p->air = 0.0f;
            psp_apply_damage(p, g_psp_cfg.drown_damage_per_sec * dt, true);
        }
    } else {
        p->air += g_psp_cfg.air_regen_per_sec * dt;
        if (p->air > p->max_air) p->air = p->max_air;
    }

    if (p->hunger <= 0.0f) {
        p->regen_timer = 0.0f;
        p->starve_timer += dt;
        if (p->starve_timer >= g_psp_cfg.starve_interval_sec) {
            p->starve_timer = 0.0f;
            psp_apply_damage(p, g_psp_cfg.starve_damage, true);
        }
    } else {
        p->starve_timer = 0.0f;
        if (p->hunger >= PSP_REGEN_MIN_HUNGER && p->hp < p->max_hp) {
            p->regen_timer += dt;
            if (p->regen_timer >= g_psp_cfg.regen_interval_sec) {
                p->regen_timer = 0.0f;
                p->hp += 1.0f;
                if (p->hp > p->max_hp) p->hp = p->max_hp;
                psp_add_exhaustion(p, g_psp_cfg.regen_exhaustion_cost);
            }
        } else {
            p->regen_timer = 0.0f;
        }
    }

    if (p->is_dead && g_psp_cfg.drop_inventory_on_death) {
        psp_drop_inventory(p, *px, *py, *pz);
    }
}

void psp_draw_hud(const PspCraftPlayer* p) {
    if (p->mode != PSP_MODE_SURVIVAL) return;

    int hearts = (int)(p->hp + 0.5f);
    int hunger = (int)(p->hunger + 0.5f);
    int air = (int)((p->air / p->max_air) * 20.0f + 0.5f);
    int shake_y = psp_hunger_shaking(p) ? ((int)(p->exhaustion * 10.0f) % 2 ? -1 : 1) : 0;

    for (int i = 0; i < 10; ++i) {
        unsigned int c = (hearts >= (i + 1) * 2) ? 0xFFFF2222 : (hearts == i * 2 + 1) ? 0xFFFF8888 : 0xFF333333;
        pspcraft_draw_rect(10 + i * 10, 224, 8, 8, c);
    }

    for (int i = 0; i < 10; ++i) {
        unsigned int c = (p->effect_timer > 0.0f)
            ? ((hunger >= (i + 1) * 2) ? 0xFF55BB44 : 0xFF224422)
            : ((hunger >= (i + 1) * 2) ? 0xFFCC7722 : (hunger == i * 2 + 1) ? 0xFFEEAA55 : 0xFF333333);
        pspcraft_draw_rect(372 + i * 10, 224 + shake_y, 8, 8, c);
    }

    if (air < 20) {
        for (int i = 0; i < 10; ++i) {
            unsigned int c = (air >= (i + 1) * 2) ? 0xFF33AAFF : 0xFF223344;
            pspcraft_draw_rect(10 + i * 10, 212, 6, 6, c);
        }
    }

    for (int i = 0; i < PSP_HOTBAR_SIZE; ++i) {
        int x = 150 + i * 20;
        int y = 240;
        pspcraft_draw_rect(x - 1, y - 1, 20, 20, (i == p->selected_slot) ? 0xFFFFFFFF : 0xFF666666);
        pspcraft_draw_rect(x, y, 18, 18, 0xAA222222);

        if (p->slots[i].id != ITEM_NONE) {
            const PspItemDef* def = psp_item_def(p->slots[i].id);
            pspcraft_draw_rect(x + 3, y + 3, 12, 12, 0xFF99CCFF);
            if (def->max_durability > 0) {
                int bw = (p->slots[i].durability * 14) / def->max_durability;
                pspcraft_draw_rect(x + 2, y + 15, bw, 2, 0xFF33FF33);
            }
        }
    }

    if (p->is_eating) {
        pspcraft_draw_rect(190, 198, 100, 6, 0xFF333333);
        const PspItemDef* def = psp_item_def(p->eating_item);
        float ratio = (def->eat_duration_sec > 0.0f) ? (1.0f - p->eat_timer / def->eat_duration_sec) : 1.0f;
        if (ratio < 0.0f) ratio = 0.0f;
        if (ratio > 1.0f) ratio = 1.0f;
        pspcraft_draw_rect(190, 198, (int)(100.0f * ratio), 6, 0xFFFFCC33);
    }

    if (p->is_dead && g_psp_cfg.allow_respawn) {
        pspcraft_draw_rect(0, 0, 480, 272, 0xAA550000);
        pspcraft_draw_text(180, 120, "YOU DIED", 0xFFFFFFFF);
        pspcraft_draw_text(135, 145, "Press CROSS to Respawn", 0xFFDDDDDD);
    }
}
