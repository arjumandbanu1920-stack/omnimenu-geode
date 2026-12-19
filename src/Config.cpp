#include "Config.hpp"
#include <Geode/Geode.hpp>
using namespace geode::prelude;

namespace omnimenu {
static std::vector<FeatureDef> s_features = {
    {"player.noclip", "Noclip", "Player", "Pass through obstacles without dying.", false, false, 0, 1, 0},
    {"player.noclip_deaths", "Noclip Death Counter", "Player", "Tracks collisions while Noclip is enabled.", false, false, 0, 1, 0},
    {"player.instant_complete", "Instant Complete", "Player", "Jumps to level completion on start.", false, false, 0, 1, 0},
    {"player.safe_mode", "Auto Safe Mode", "Player", "Prevents saving progress while cheats are active.", true, false, 0, 1, 0},
    {"player.jump_hack", "Jump Hack", "Player", "Allow jumping at any time in mid-air.", false, false, 0, 1, 0},
    {"player.infinite_jumps", "Infinite Jumps", "Player", "Unlimited consecutive robot/ufo/cube jumps.", false, false, 0, 1, 0},
    {"player.freeze", "Freeze Player", "Player", "Freezes player velocity and position.", false, false, 0, 1, 0},
    {"player.no_hitbox_rot", "No Hitbox Rotation", "Player", "Keeps player collision box unrotated.", false, false, 0, 1, 0},
    {"player.force_mini", "Force Mini Mode", "Player", "Starts and locks player at mini scale.", false, false, 0, 1, 0},
    {"player.force_upside_down", "Force Upside Down", "Player", "Locks player gravity inverted.", false, false, 0, 1, 0},
    {"player.dual_mode", "Force Dual Mode", "Player", "Enables dual-player mode toggle.", false, false, 0, 1, 0},
    {"player.instant_reset", "Instant Reset On Death", "Player", "Skips death animation delay.", false, false, 0, 1, 0},
    {"phys.speedhack_enabled", "Speedhack", "Physics", "Enables custom game speed multiplier.", false, false, 0, 1, 0},
    {"phys.speed_value", "Speed Multiplier", "Physics", "Adjusts gameplay speed from 0.1x to 4.0x.", false, true, 0.1, 4, 1},
    {"phys.no_transition", "No Transition Delay", "Physics", "Removes scene fade transition wait.", false, false, 0, 1, 0},
    {"phys.practice_music", "Practice Music Hack", "Physics", "Plays normal level music in practice mode.", true, false, 0, 1, 0},
    {"phys.no_respawn_flash", "No Respawn Flash", "Physics", "Disables bright flash on respawn.", false, false, 0, 1, 0},
    {"phys.solid_wave", "Solid Wave Trail", "Physics", "Renders wave trail without blending fade.", false, false, 0, 1, 0},
    {"phys.force_platformer", "Force Platformer", "Physics", "Toggles platformer physics via Edit Player.", false, false, 0, 1, 0},
    {"phys.force_classic", "Force Classic Mode", "Physics", "Forces classic auto-scroll movement.", false, false, 0, 1, 0},
    {"phys.reverse_dir", "Reverse Direction", "Physics", "Reverses horizontal movement direction.", false, false, 0, 1, 0},
    {"phys.toggle_portals", "Bypass Portals", "Physics", "Ignores gamemode/speed/gravity portals.", false, false, 0, 1, 0},
    {"phys.no_cam_shake", "No Camera Shake", "Physics", "Disables screen shake triggers.", false, false, 0, 1, 0},
    {"phys.smooth_camera", "Smooth Camera", "Physics", "Smooths sudden vertical camera jumps.", false, false, 0, 1, 0},
    {"vis.show_fps", "Show FPS Counter", "Visual", "Displays live frames per second.", true, false, 0, 1, 0},
    {"vis.show_cps", "Show CPS Counter", "Visual", "Displays live clicks per second.", false, false, 0, 1, 0},
    {"vis.show_attempts", "Show Attempt Overlay", "Visual", "Shows compact attempt count in HUD.", false, false, 0, 1, 0},
    {"vis.show_best", "Show Best % Label", "Visual", "Displays current level best percentage.", false, false, 0, 1, 0},
    {"vis.show_accuracy", "Show Noclip Accuracy", "Visual", "Shows hit-free % when using Noclip.", false, false, 0, 1, 0},
    {"vis.hide_progress_bar", "Hide Progress Bar", "Visual", "Hides the top progress bar in-game.", false, false, 0, 1, 0},
    {"vis.hide_percent", "Hide Percent Label", "Visual", "Hides percentage text above level.", false, false, 0, 1, 0},
    {"vis.hide_attempts", "Hide Attempt Text", "Visual", "Hides floating 'Attempt X' text.", false, false, 0, 1, 0},
    {"vis.show_hitboxes", "Show Hitboxes", "Visual", "Draws basic player/object hitbox overlay.", false, false, 0, 1, 0},
    {"vis.hitbox_on_death", "Show Hitboxes On Death", "Visual", "Briefly reveals hitboxes on crash.", false, false, 0, 1, 0},
    {"vis.crosshair", "Show Center Crosshair", "Visual", "Draws a subtle aiming guide crosshair.", false, false, 0, 1, 0},
    {"vis.no_pulse", "Disable Object Pulse", "Visual", "Reduces audio-reactive scaling flashes.", false, false, 0, 1, 0},
    {"lvl.unlock_icons", "Unlock All Icons", "Level", "Unlocks cube/ship/ball/ufo/wave/robot/spider/swing.", false, false, 0, 1, 0},
    {"lvl.unlock_colors", "Unlock All Colors", "Level", "Unlocks primary, secondary, and glow colors.", false, false, 0, 1, 0},
    {"lvl.unlock_levels", "Unlock Main Levels", "Level", "Allows opening locked official levels.", false, false, 0, 1, 0},
    {"lvl.verify_hack", "Verify Hack", "Level", "Marks editor levels ready to upload.", false, false, 0, 1, 0},
    {"lvl.copy_hack", "Copy Hack", "Level", "Allows copying any online level locally.", false, false, 0, 1, 0},
    {"lvl.no_song_limit", "No Song Limit", "Level", "Removes custom song ID validation caps.", false, false, 0, 1, 0},
    {"lvl.no_obj_limit", "No Object Limit", "Level", "Removes editor object placement cap.", false, false, 0, 1, 0},
    {"lvl.text_length_bypass", "Text Length Bypass", "Level", "Allows longer text in editor/comments.", false, false, 0, 1, 0},
    {"lvl.char_filter_bypass", "Char Filter Bypass", "Level", "Relaxes input character restrictions.", false, false, 0, 1, 0},
    {"lvl.slider_limit_bypass", "Slider Limit Bypass", "Level", "Allows typing beyond slider min/max.", false, false, 0, 1, 0},
    {"lvl.default_song_bypass", "Default Song Bypass", "Level", "Unlocks hidden official level songs.", false, false, 0, 1, 0},
    {"lvl.free_copy_pass", "Free Copy Password", "Level", "Skips copy passcode prompt on levels.", false, false, 0, 1, 0},
    {"prac.instant_cp", "Instant Checkpoint", "Practice", "Places checkpoints with zero lag.", false, false, 0, 1, 0},
    {"prac.auto_cp", "Auto Checkpoint", "Practice", "Places checkpoints periodically on a timer.", false, false, 0, 1, 0},
    {"prac.cp_delay", "Auto CP Interval (s)", "Practice", "Seconds between auto checkpoints.", false, true, 0.5, 10, 2.5},
    {"prac.hide_cp_gems", "Hide Checkpoint Gems", "Practice", "Makes practice diamond markers invisible.", false, false, 0, 1, 0},
    {"prac.show_bar", "Show Practice Status", "Practice", "Shows active checkpoint count in HUD.", false, false, 0, 1, 0},
    {"prac.respawn_start", "Respawn At Start", "Practice", "Overrides checkpoint to restart from 0%.", false, false, 0, 1, 0},
    {"prac.zero_delay", "Zero Respawn Delay", "Practice", "Instant restart from last checkpoint.", false, false, 0, 1, 0},
    {"prac.hitbox_preview", "Practice Hitbox Preview", "Practice", "Enables hitbox overlay only in practice.", false, false, 0, 1, 0},
    {"prac.save_state", "Save Checkpoint State", "Practice", "Preserves speed/mode across respawn.", false, false, 0, 1, 0},
    {"prac.quick_reset", "Quick Checkpoint Clear", "Practice", "Shortcut to clear all practice markers.", false, false, 0, 1, 0},
    {"prac.no_death_fx", "No Practice Death FX", "Practice", "Hides explosion particles in practice.", false, false, 0, 1, 0},
    {"prac.freeze_music", "Freeze Music On Pause", "Practice", "Pauses audio cleanly in practice mode.", false, false, 0, 1, 0},
    {"aud.no_death_sound", "No Death Sound", "Audio", "Mutes the crash sound effect.", false, false, 0, 1, 0},
    {"aud.no_portal_fx", "No Portal Effects", "Audio", "Hides flash/circle portal transition FX.", false, false, 0, 1, 0},
    {"aud.no_dash_fx", "No Dash Orb Effects", "Audio", "Reduces dash ring particles.", false, false, 0, 1, 0},
    {"aud.no_particles", "No Particle Effects", "Audio", "Disables player trail & death particles.", false, false, 0, 1, 0},
    {"aud.no_bg_pulse", "No Background Pulse", "Audio", "Prevents background color pulsing.", false, false, 0, 1, 0},
    {"aud.no_ground_pulse", "No Ground Pulse", "Audio", "Prevents ground brightness pulsing.", false, false, 0, 1, 0},
    {"aud.no_mirror", "No Mirror Effect", "Audio", "Prevents screen mirroring portals.", false, false, 0, 1, 0},
    {"aud.normal_pitch", "Lock Music Pitch", "Audio", "Keeps audio pitch 1.0x during speedhack.", true, false, 0, 1, 0},
    {"aud.volume_boost", "Volume Multiplier", "Audio", "Adjusts output gain (0.0x to 2.0x).", false, true, 0, 2, 1},
    {"aud.no_menu_music", "Mute Menu Music", "Audio", "Silences background music in menus.", false, false, 0, 1, 0},
    {"aud.mute_sfx", "Mute All SFX", "Audio", "Disables all game sound effects.", false, false, 0, 1, 0},
    {"aud.mute_music", "Mute All Music", "Audio", "Disables all level background music.", false, false, 0, 1, 0},
    {"misc.jade_coop", "Co-op With Jade Lite", "Misc", "Keeps hook priority safe for other menus.", true, false, 0, 1, 0},
    {"misc.hide_hud_btn", "Hide Floating HUD Btn", "Misc", "Hides the in-game Edit Player shortcut.", false, false, 0, 1, 0},
    {"misc.show_pause_btn", "Show Pause Shortcut", "Misc", "Displays OmniMenu + Edit Player on pause.", true, false, 0, 1, 0},
    {"misc.auto_save", "Auto-Save Settings", "Misc", "Saves every toggle immediately to disk.", true, false, 0, 1, 0},
    {"misc.compact_ui", "Compact Mod Menu UI", "Misc", "Uses tighter row height in feature list.", false, false, 0, 1, 0},
    {"misc.dim_bg", "Dim Popup Backdrop", "Misc", "Darkens background behind popups.", true, false, 0, 1, 0},
    {"misc.show_desc", "Show Descriptions", "Misc", "Shows helper line under each toggle.", true, false, 0, 1, 0},
    {"misc.lock_pos", "Lock Overlay Position", "Misc", "Prevents dragging FPS/status labels.", false, false, 0, 1, 0},
    {"misc.edit_hud_icon", "Edit Player Quick Icon", "Misc", "Enables quick-tap mode switcher icon.", true, false, 0, 1, 0},
    {"misc.no_toasts", "Silence Mod Toasts", "Misc", "Suppresses info popups from OmniMenu.", false, false, 0, 1, 0},
    {"misc.force_ldm", "Force Low Detail Mode", "Misc", "Applies LDM automatically when loading.", false, false, 0, 1, 0},
    {"misc.watermark", "Show Status Watermark", "Misc", "Shows tiny 'OmniMenu' tag when active.", false, false, 0, 1, 0},
};
static std::vector<std::string> s_categories = {"All","Player","Physics","Visual","Level","Practice","Audio","Misc"};
static EditPlayerState s_editState = { static_cast<Gamemode>(2), 1, true, false, true, true, false };
static RuntimeStats s_stats;

static const FeatureDef* findFeature(const char* id) {
    for (auto const& f : s_features) if (std::string_view(f.id) == id) return &f;
    return nullptr;
}
const std::vector<FeatureDef>& getFeatures() { return s_features; }
const std::vector<std::string>& getCategories() { return s_categories; }
bool isEnabled(const char* id) {
    auto def = findFeature(id);
    return Mod::get()->getSavedValue<bool>(id, def ? def->defaultEnabled : false);
}
void setEnabled(const char* id, bool value) {
    Mod::get()->setSavedValue<bool>(id, value);
}
double getFloat(const char* id) {
    auto def = findFeature(id);
    return Mod::get()->getSavedValue<double>(id, def ? def->defaultVal : 1.0);
}
void setFloat(const char* id, double value) {
    Mod::get()->setSavedValue<double>(id, value);
}
void resetAllDefaults() {
    for (auto const& f : s_features) {
        Mod::get()->setSavedValue<bool>(f.id, f.defaultEnabled);
        if (f.isSlider) Mod::get()->setSavedValue<double>(f.id, f.defaultVal);
    }
}
EditPlayerState& getEditState() { return s_editState; }
RuntimeStats& getStats() { return s_stats; }
}
