#include "data_loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char* trim_ws(char* s) {
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') s++;
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r' || s[n - 1] == '\n')) {
        s[--n] = '\0';
    }
    return s;
}

static PspItemId item_id_from_key(const char* k) {
    if (strcmp(k, "dirt") == 0) return ITEM_DIRT;
    if (strcmp(k, "stone") == 0) return ITEM_STONE;
    if (strcmp(k, "cobblestone") == 0) return ITEM_COBBLESTONE;
    if (strcmp(k, "planks") == 0) return ITEM_WOOD_PLANKS;
    if (strcmp(k, "stick") == 0) return ITEM_STICK;
    if (strcmp(k, "wood_pick") == 0) return ITEM_WOOD_PICKAXE;
    if (strcmp(k, "stone_pick") == 0) return ITEM_STONE_PICKAXE;
    if (strcmp(k, "iron_pick") == 0) return ITEM_IRON_PICKAXE;
    if (strcmp(k, "wood_sword") == 0) return ITEM_WOOD_SWORD;
    if (strcmp(k, "stone_sword") == 0) return ITEM_STONE_SWORD;
    if (strcmp(k, "apple") == 0) return ITEM_APPLE;
    if (strcmp(k, "bread") == 0) return ITEM_BREAD;
    if (strcmp(k, "raw_meat") == 0) return ITEM_RAW_MEAT;
    if (strcmp(k, "cooked_meat") == 0) return ITEM_COOKED_MEAT;
    if (strcmp(k, "rotten_flesh") == 0) return ITEM_ROTTEN_FLESH;
    return ITEM_NONE;
}

static PspItemId armor_id_from_key(const char* k) {
    if (strcmp(k, "leather_helmet") == 0) return ITEM_LEATHER_HELMET;
    if (strcmp(k, "leather_chest") == 0) return ITEM_LEATHER_CHEST;
    if (strcmp(k, "leather_legs") == 0) return ITEM_LEATHER_LEGS;
    if (strcmp(k, "leather_boots") == 0) return ITEM_LEATHER_BOOTS;
    return ITEM_NONE;
}

static bool load_survival_cfg(const char* path, PspSurvivalConfig* cfg, float* max_hp, float* max_air) {
    FILE* f = fopen(path, "r");
    if (!f) return false;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        char* p = trim_ws(line);
        if (!*p || *p == '#' || *p == ';') continue;
        char* eq = strchr(p, '=');
        if (!eq) continue;
        *eq = '\0';
        char* k = trim_ws(p);
        char* v = trim_ws(eq + 1);

        if (strcmp(k, "max_hp") == 0 && max_hp) *max_hp = strtof(v, NULL);
        else if (strcmp(k, "max_air") == 0 && max_air) *max_air = strtof(v, NULL);
        else if (strcmp(k, "fall_safe_height") == 0) cfg->fall_safe_height = strtof(v, NULL);
        else if (strcmp(k, "fall_damage_per_block") == 0) cfg->fall_damage_per_block = strtof(v, NULL);
        else if (strcmp(k, "air_drain_per_sec") == 0) cfg->air_drain_per_sec = strtof(v, NULL);
        else if (strcmp(k, "air_regen_per_sec") == 0) cfg->air_regen_per_sec = strtof(v, NULL);
        else if (strcmp(k, "drown_damage_per_sec") == 0) cfg->drown_damage_per_sec = strtof(v, NULL);
        else if (strcmp(k, "invuln_duration") == 0) cfg->invuln_duration = strtof(v, NULL);
        else if (strcmp(k, "pickup_radius") == 0) cfg->pickup_radius = strtof(v, NULL);
        else if (strcmp(k, "drop_lifetime_sec") == 0) cfg->drop_lifetime_sec = strtof(v, NULL);
        else if (strcmp(k, "drop_inventory_on_death") == 0) cfg->drop_inventory_on_death = atoi(v) != 0;
        else if (strcmp(k, "allow_respawn") == 0) cfg->allow_respawn = atoi(v) != 0;
    }
    fclose(f);
    return true;
}

static bool load_hunger_cfg(
    const char* path,
    PspSurvivalConfig* cfg,
    float* max_hunger,
    float* start_sat,
    float* sprint_min,
    float* regen_min,
    float* exh_cap
) {
    FILE* f = fopen(path, "r");
    if (!f) return false;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        char* p = trim_ws(line);
        if (!*p || *p == '#' || *p == ';') continue;
        char* eq = strchr(p, '=');
        if (!eq) continue;
        *eq = '\0';
        char* k = trim_ws(p);
        char* v = trim_ws(eq + 1);

        if (strcmp(k, "max_hunger") == 0 && max_hunger) *max_hunger = strtof(v, NULL);
        else if (strcmp(k, "start_saturation") == 0 && start_sat) *start_sat = strtof(v, NULL);
        else if (strcmp(k, "sprint_min_hunger") == 0 && sprint_min) *sprint_min = strtof(v, NULL);
        else if (strcmp(k, "regen_min_hunger") == 0 && regen_min) *regen_min = strtof(v, NULL);
        else if (strcmp(k, "exhaustion_cap") == 0 && exh_cap) *exh_cap = strtof(v, NULL);
        else if (strcmp(k, "sprint_exhaustion_per_sec") == 0) cfg->sprint_exhaustion_per_sec = strtof(v, NULL);
        else if (strcmp(k, "swim_exhaustion_per_sec") == 0) cfg->swim_exhaustion_per_sec = strtof(v, NULL);
        else if (strcmp(k, "jump_exhaustion") == 0) cfg->jump_exhaustion = strtof(v, NULL);
        else if (strcmp(k, "jump_water_exhaustion") == 0) cfg->jump_water_exhaustion = strtof(v, NULL);
        else if (strcmp(k, "mine_exhaustion") == 0) cfg->mine_exhaustion = strtof(v, NULL);
        else if (strcmp(k, "attack_exhaustion") == 0) cfg->attack_exhaustion = strtof(v, NULL);
        else if (strcmp(k, "hunger_effect_exhaustion_per_sec") == 0) cfg->hunger_effect_exhaustion_per_sec = strtof(v, NULL);
        else if (strcmp(k, "regen_interval_sec") == 0) cfg->regen_interval_sec = strtof(v, NULL);
        else if (strcmp(k, "regen_exhaustion_cost") == 0) cfg->regen_exhaustion_cost = strtof(v, NULL);
        else if (strcmp(k, "starve_interval_sec") == 0) cfg->starve_interval_sec = strtof(v, NULL);
        else if (strcmp(k, "starve_damage") == 0) cfg->starve_damage = strtof(v, NULL);
    }
    fclose(f);
    return true;
}

static bool load_armor_cfg(const char* path, PspArmorConfig* armor_cfg, PspItemDef* items) {
    FILE* f = fopen(path, "r");
    if (!f) return false;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        char* p = trim_ws(line);
        if (!*p || *p == '#' || *p == ';') continue;
        char* eq = strchr(p, '=');
        if (!eq) continue;
        *eq = '\0';
        char* k = trim_ws(p);
        char* v = trim_ws(eq + 1);

        if (strcmp(k, "max_armor_points") == 0 && armor_cfg) armor_cfg->max_armor_points = strtof(v, NULL);
        else if (strcmp(k, "reduction_per_point") == 0 && armor_cfg) armor_cfg->reduction_per_point = strtof(v, NULL);
        else if (strcmp(k, "max_reduction") == 0 && armor_cfg) armor_cfg->max_reduction = strtof(v, NULL);
        else {
            PspItemId id = armor_id_from_key(k);
            if (id != ITEM_NONE && items) {
                float pts = 0.0f;
                int dur = 0;
                if (sscanf(v, "%f,%d", &pts, &dur) == 2) {
                    items[id].armor_points = pts;
                    items[id].max_durability = (uint16_t)dur;
                }
            }
        }
    }
    fclose(f);
    return true;
}

static bool load_items_cfg(const char* path, PspItemDef* items) {
    FILE* f = fopen(path, "r");
    if (!f) return false;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        char* p = trim_ws(line);
        if (!*p || *p == '#' || *p == ';') continue;
        char* eq = strchr(p, '=');
        if (!eq) continue;
        *eq = '\0';
        char* k = trim_ws(p);
        char* v = trim_ws(eq + 1);

        PspItemId id = item_id_from_key(k);
        if (id == ITEM_NONE || !items) continue;

        int stack = 64, dur = 0;
        float food = 0.0f, sat = 0.0f, eat_sec = 0.0f, eff_chance = 0.0f, dmg = 1.0f, mine = 1.0f;
        if (sscanf(v, "%d,%d,%f,%f,%f,%f,%f,%f", &stack, &dur, &food, &sat, &eat_sec, &eff_chance, &dmg, &mine) == 8) {
            items[id].max_stack = (uint8_t)stack;
            items[id].max_durability = (uint16_t)dur;
            items[id].food_points = food;
            items[id].saturation_gain = sat;
            items[id].eat_duration_sec = eat_sec;
            items[id].effect_chance = eff_chance;
            items[id].hunger_effect = (eff_chance > 0.0f);
            items[id].attack_damage = dmg;
            items[id].mining_speed = mine;
        }
    }
    fclose(f);
    return true;
}

bool psp_load_all_data(
    const char* data_dir,
    PspSurvivalConfig* surv_cfg,
    PspArmorConfig* armor_cfg,
    PspItemDef* items,
    float* out_max_hp,
    float* out_max_air,
    float* out_max_hunger,
    float* out_start_saturation,
    float* out_sprint_min_hunger,
    float* out_regen_min_hunger,
    float* out_exhaustion_cap
) {
    char path[256];
    bool ok = true;

    snprintf(path, sizeof(path), "%s/survival.cfg", data_dir);
    ok &= load_survival_cfg(path, surv_cfg, out_max_hp, out_max_air);

    snprintf(path, sizeof(path), "%s/hunger.cfg", data_dir);
    ok &= load_hunger_cfg(
        path, surv_cfg, out_max_hunger, out_start_saturation,
        out_sprint_min_hunger, out_regen_min_hunger, out_exhaustion_cap
    );

    snprintf(path, sizeof(path), "%s/armor.cfg", data_dir);
    ok &= load_armor_cfg(path, armor_cfg, items);

    snprintf(path, sizeof(path), "%s/items.cfg", data_dir);
    ok &= load_items_cfg(path, items);

    return ok;
}
