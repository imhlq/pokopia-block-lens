/* SPDX-License-Identifier: MIT */
#ifndef BLOCK_LENS_GAME_LAYOUT_H
#define BLOCK_LENS_GAME_LAYOUT_H

#include <stdbool.h>
#include <stdint.h>

typedef struct GameLayout {
    const char *version;
    const char *build_id;
    bool has_v300_names;
    uint32_t game_manager, world, player_manager, camera_manager;
    uint32_t camera_accepts_input, render_view_root, part_pool, point_cell_pool;
    uint32_t table_manager, name_of, language;
    uint16_t permissions, event, local_player;
    uint16_t active_camera_table, active_camera_index, mouse_mode, mouse_hit;
    uint16_t table_count, name_table_slot;
} GameLayout;

#endif
