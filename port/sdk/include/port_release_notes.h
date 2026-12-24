// Single source of truth for the current PC release version and its launch MOTD popup card.
// Shown once per version on interactive main-menu launch (set HALO3_SHOW_UPDATE_TOAST=1 to preview again,
// or 0 to suppress).
#pragma once

#define PORT_RELEASE_VERSION "v0.11.4-comfy.2"
#define PORT_RELEASE_MOTD_HEADER "HALO 3 UPDATED"
#define PORT_RELEASE_MOTD_SUBTITLE "TITLE UPDATE " PORT_RELEASE_VERSION

typedef struct {
    const char *heading;
    const char *detail;
} port_release_note_item;

static const port_release_note_item k_port_release_notes[] = {
    { "Performance Shaders",
      "Restored the bundled v2 Performance shader pack from upstream v0.11.4." },
    { "Display Settings",
      "Added FOV, weapon FOV, centered crosshair, and reticle scale settings." },
    { "Main Menu Exit",
      "Added an EXIT option to close the game from the main menu." },
    { "Bot Updates",
      "Balanced bot aim and fire tolerance, and added a matching armor set per bot ID." },
    { "Armor Unlocked",
      "All Spartan and Elite armor pieces are unlocked for the player by default." },
};
