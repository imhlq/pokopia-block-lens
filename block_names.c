/* SPDX-License-Identifier: MIT */
#include "block_names.h"

#include "block_names_data.inc"
#include "block_names_data_v300.inc"

enum { MAX_NAME_BYTES = 200 };

static bool name_table_ready(const MtHost *host, uint64_t base, const GameLayout *layout) {
    uint64_t manager = 0;
    uint32_t count = 0;
    uint64_t table = 0;
    const unsigned slot = layout->name_table_slot;
    return host->mem_read(base + layout->table_manager, &manager, sizeof manager) == MT_OK && manager &&
           host->mem_read(manager + layout->table_count, &count, sizeof count) == MT_OK && count > slot &&
           host->mem_read(manager + 0x10 + slot * 8, &table, sizeof table) == MT_OK && table;
}

BlockItem block_item(const GameLayout *layout, uint16_t terrain_id, uint16_t part_variation) {
    if (part_variation && part_variation < sizeof part_names / sizeof part_names[0])
        return layout->has_v300_names ? part_names_v300[part_variation] : part_names[part_variation];
    if (terrain_id < sizeof terrain_names / sizeof terrain_names[0])
        return layout->has_v300_names ? terrain_names_v300[terrain_id] : terrain_names[terrain_id];
    return (BlockItem){0};
}

bool block_name(const MtHost *host, uint64_t base, const GameLayout *layout,
                uint16_t name_id, char *out, size_t capacity) {
    if (!capacity) return false;
    out[0] = '\0';

    if (!name_id || !base || !host->call_guest || !name_table_ready(host, base, layout)) return false;

    MtCall args = {0};
    args.x[0] = name_id;
    if (host->call_guest(base + layout->name_of, &args) != MT_OK || !args.x[0]) return false;

    /* The name bank includes game markup, such as capitalization and ruby
       commands. Keep the visible UTF-8 text for the HUD's plain-text label. */
    bool in_tag = false;
    size_t length = 0;
    for (size_t i = 0; i < MAX_NAME_BYTES; ++i) {
        char ch;
        if (host->mem_read(args.x[0] + i, &ch, sizeof ch) != MT_OK) break;
        if (!ch) {
            if (length && !in_tag) {
                out[length] = '\0';
                return true;
            }
            break;
        }
        if (ch == '<') in_tag = true;
        if (in_tag) {
            if (ch == '>') in_tag = false;
            continue;
        }
        if (length + 1 >= capacity) break;
        out[length++] = ch;
    }
    out[0] = '\0';
    return false;
}
