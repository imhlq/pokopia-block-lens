/* SPDX-License-Identifier: MIT */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "overlay.h"

static const MtHost *notice_host;
static MtMod *notice_mod;
static char icon_directory[4096];

int overlay_start(const MtHost *host, MtMod *mod) {
    if (!host->notify) return 0;
    notice_host = host;
    notice_mod = mod;

    const ssize_t length = readlink("/proc/self/exe", icon_directory, sizeof icon_directory - 1);
    if (length > 0 && (size_t)length < sizeof icon_directory - 1) {
        icon_directory[length] = '\0';
        char *filename = strrchr(icon_directory, '/');
        if (filename) {
            *filename = '\0';
            return 1;
        }
    }
    icon_directory[0] = '\0';
    return 1;
}

void overlay_set(const char *label, const char *details, unsigned item_id,
                 OverlayPosition position, int progress) {
    (void)position;
    (void)progress;
    if (!label) {
        notice_host->notify(notice_mod, "", 0);
        return;
    }

    char text[384];
    snprintf(text, sizeof text, "%s%s%s", label, details && *details ? "\n" : "", details ? details : "");
    if (item_id && icon_directory[0] && notice_host->notify_image) {
        char path[4096];
        const int length = snprintf(path, sizeof path, "%s/pokohex_data/images/items/item_%04u.png",
                                    icon_directory, item_id);
        if (length > 0 && (size_t)length < sizeof path && access(path, R_OK) == 0 &&
            notice_host->notify_image(notice_mod, text, 3, path) == MT_OK)
            return;
    }
    notice_host->notify(notice_mod, text, 3);
}
