// ═══════════════════════════════════════════════════════════════════
//  Zintix — generiert mit Zintix Studio
//  Benötigt Dear ImGui 1.91+ und C++17.  Aufruf:
//      ImGui::ZxApplyStyle();   // einmal nach ImGui::CreateContext()
//      zx::Render();       // jeden Frame zwischen NewFrame() und Render()
//  Schrift: "Inter" in 12.5px laden, z.B.
//      io.Fonts->AddFontFromFileTTF("Inter-Regular.ttf", 14.5f);
// ═══════════════════════════════════════════════════════════════════
#pragma once
#include "imgui.h"
#include "../../game/skeleton_config.hpp"
#include <cstdio>
#include <cstring>
#include <cfloat>
#include <type_traits>
#include <Windows.h>

namespace zx {

    // ── Sprache (0 = Deutsch, 1 = English) — umschaltbar oben rechts im Menü ──
    inline int g_lang = 0;
    inline const char* T(const char* de, const char* en) { return g_lang ? en : de; }

    // ── Einstellungen ───────────────────────────────────────────
    inline bool  b_aimbot = true;
    inline int   i_aimkey = 0;
    inline const char* const i_aimkey_items[] = { "Rechte Maustaste", "Linke Maustaste", "Maus 4", "Maus 5", "Shift" };
    inline int   i_aim_fov = 60;
    inline bool  b_draw_fov = true;
    inline int   i_aimspeed = 65;
    inline int   i_smooth = 35;
    inline int   i_rcs = 55;
    inline bool  b_ads_only = true;
    inline bool  b_aim_groups[2] = { true, true };
    inline const char* const b_aim_groups_items[] = { "Angreifer", "Verteidiger" };
    inline bool  b_vis_only = true;
    inline int   i_priority = 0;
    inline const char* const i_priority_items[] = { "Nächste zum Fadenkreuz", "Nächste Distanz", "Wenigste HP" };
    inline bool  b_bones[4] = { true, false, false, false };
    inline const char* const b_bones_items[] = { "Kopf", "Hals", "Brust", "Magen" };
    inline int   i_maxdist = 300;
    inline bool  b_vischeck = true;
    inline bool  b_ignore_team = true;
    inline bool  b_esp = true;
    inline bool  b_esp_box = true;
    inline float b_esp_box_col[4] = { 0.184f, 0.608f, 1.0f, 1.0f };
    inline bool  b_esp_skel = false;
    inline float b_esp_skel_col[4] = { 0.918f, 0.953f, 1.0f, 1.0f };
    inline bool  b_esp_name = true;
    inline float b_esp_name_col[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    inline bool  b_esp_dist = true;
    inline float b_esp_dist_col[4] = { 0.604f, 0.671f, 0.761f, 1.0f };
    inline bool  b_esp_health = true;
    inline float b_esp_health_col[4] = { 0.29f, 0.871f, 0.502f, 1.0f };
    inline bool  b_esp_snap = false;
    inline float b_esp_snap_col[4] = { 0.184f, 0.608f, 1.0f, 1.0f };
    inline bool  b_esp_attackers = true;
    inline float b_esp_attackers_col[4] = { 0.961f, 0.647f, 0.141f, 1.0f };
    inline bool  b_esp_defenders = true;
    inline float b_esp_defenders_col[4] = { 0.231f, 0.51f, 0.965f, 1.0f };
    inline bool  b_esp_operator = true;
    inline float b_esp_operator_col[4] = { 0.918f, 0.953f, 1.0f, 1.0f };
    inline bool  b_option = true;
    inline bool  b_esp_weapon = true;
    inline float b_esp_weapon_col[4] = { 0.812f, 0.89f, 0.984f, 1.0f };
    inline bool  b_esp_gadget = false;
    inline float b_esp_gadget_col[4] = { 0.91f, 0.475f, 0.976f, 1.0f };
    inline int   i_box_style = 1;
    inline const char* const i_box_style_items[] = { "2D", "Corner", "3D" };
    inline float col_visible[4] = { 0.184f, 0.608f, 1.0f, 1.0f };
    inline float col_hidden[4] = { 0.937f, 0.267f, 0.267f, 1.0f };
    inline float col_team[4] = { 0.29f, 0.871f, 0.502f, 1.0f };
    inline int   i_espdist = 500;
    inline float f_esp_thick = 1.5f;
    inline float f_skel_thick = 1.5f;
    inline bool  b_radar = true;
    inline int   i_radar_size = 220;
    inline float f_radar_zoom = 1.5f;
    inline bool  b_world = true;
    inline int   i_world_dist = 250;
    inline bool  b_world_names = true;
    inline bool  b_world_dist = true;
    inline int   i_world_font = 12;
    inline bool  b_w_objective = true;
    inline float b_w_objective_col[4] = { 0.937f, 0.267f, 0.267f, 1.0f };
    inline bool  b_w_hostage = true;
    inline float b_w_hostage_col[4] = { 0.29f, 0.871f, 0.502f, 1.0f };
    inline bool  b_w_secure = false;
    inline float b_w_secure_col[4] = { 0.984f, 0.749f, 0.141f, 1.0f };
    inline bool  b_w_drones = true;
    inline float b_w_drones_col[4] = { 0.133f, 0.827f, 0.933f, 1.0f };
    inline bool  b_w_cameras = true;
    inline float b_w_cameras_col[4] = { 0.957f, 0.247f, 0.369f, 1.0f };
    inline bool  b_w_traps = true;
    inline float b_w_traps_col[4] = { 0.976f, 0.451f, 0.086f, 1.0f };
    inline bool  b_w_nades = true;
    inline float b_w_nades_col[4] = { 0.937f, 0.267f, 0.267f, 1.0f };
    inline bool  b_w_reinforced = false;
    inline float b_w_reinforced_col[4] = { 0.604f, 0.671f, 0.761f, 1.0f };
    inline bool  b_w_hatches = false;
    inline float b_w_hatches_col[4] = { 0.659f, 0.635f, 0.62f, 1.0f };
    inline int   key_menu = 0x2D; // INSERT
    inline bool  b_watermark = true;
    inline bool  b_show_fps = false;
    inline int   i_lang = 0;
    inline const char* const i_lang_items[] = { "Deutsch", "English" };
    inline float col_accent[4] = { 0.184f, 0.608f, 1.0f, 1.0f };
    inline int   i_dma_state = 0; // Aktualisiert aus dem tatsächlichen DMA-Verbindungsstatus.
    inline const char* const i_dma_state_text[] = { "Getrennt", "Verbindet…", "Verbunden" };
    inline int   i_dma_device = 0;
    inline const char* const i_dma_device_items[] = { "Automatisch", "Captain DMA", "Screamer", "LeetDMA", "Sonstiges" };
    inline bool  b_dma_autoreconnect = true;
    inline int   i_dma_retry = 5;
    inline int   i_dma_rate = 240;
    inline int   i_aimdev_state = 0; // Kein Aim-Device-Backend im Projekt.
    inline const char* const i_aimdev_state_text[] = { "Nicht gefunden", "Verbindet…", "Verbunden" };
    inline int   i_aimdev = 0;
    inline const char* const i_aimdev_items[] = { "KMBox B+", "KMBox Net", "Makcu", "Arduino (Serial)", "Keins" };
    inline char  s_aimdev_port[64] = "COM3";
    inline int   i_aimdev_baud = 0;
    inline const char* const i_aimdev_baud_items[] = { "115200", "4000000", "9600" };
    inline int   i_overlay_monitor = 1;
    inline const char* const i_overlay_monitor_items[] = { "Monitor 1 (2560×1440)", "Monitor 2 (1920×1080)", "Monitor 3 (1920×1080)" };
    inline int   i_overlay_mode = 0;
    inline const char* const i_overlay_mode_items[] = { "Fuser", "2. Monitor", "Fenster" };
    inline int   i_fps = 144;
    inline bool  b_vsync = false;
    inline int   i_game_res = 1;
    inline const char* const i_game_res_items[] = { "2560×1440", "1920×1080", "1680×1050", "1280×960 (Stretched)" };
    inline int   i_game_fov = 90;
    inline int   i_profile = 0;
    inline const char* const i_profile_items[] = { "Default", "Legit", "Rage", "Custom" };
    inline char  s_cfgname[64] = "my_config";

    inline const char* KeyName(int vk) {
        static char b[16];
        switch (vk) {
            case 0x01: return "LMB"; case 0x02: return "RMB"; case 0x04: return "MMB"; case 0x05: return "MOUSE4"; case 0x06: return "MOUSE5";
            case 0x10: return "SHIFT"; case 0x11: return "CTRL"; case 0x12: return "ALT"; case 0x14: return "CAPS"; case 0x20: return "SPACE";
            case 0x2D: return "INSERT"; case 0x2E: return "DELETE"; case 0x24: return "HOME"; case 0x23: return "END"; case 0x09: return "TAB";
        }
        if ((vk >= '0' && vk <= '9') || (vk >= 'A' && vk <= 'Z')) { b[0] = (char)vk; b[1] = 0; return b; }
        if (vk >= 0x70 && vk <= 0x7B) { snprintf(b, sizeof(b), "F%d", vk - 0x6F); return b; }
        snprintf(b, sizeof(b), "0x%02X", vk); return b;
    }
    inline bool Keybind(const char* label, int* vk, const char* tip = nullptr) {
        static const char* waiting = nullptr;
        const bool wait = waiting == label;
        const char* txt = wait ? "..." : KeyName(*vk);
        const float w = ImGui::CalcTextSize(txt).x + 26.0f;
        ImGui::ZxLabel(label); ImGui::ZxRightAlign(w); ImGui::PushID(label);
        if (ImGui::Button(txt, ImVec2(w, 0.0f))) { waiting = label; for (int k = 1; k < 0xFF; k++) GetAsyncKeyState(k); }
        ImGui::PopID(); ImGui::ZxTip(tip);
        if (wait) for (int k = 0x02; k < 0xFF; k++) if (GetAsyncKeyState(k) & 1) { if (k != 0x1B) *vk = k; waiting = nullptr; return true; }
        return false;
    }

    // ── Tab: Aimbot ────────────────────────────────────────────
    inline void Tab0() {
        ImGui::TextDisabled("%s", T("Gesperrt: Für Aimbot fehlen verifizierte Build-Daten und ein implementiertes Aim-Backend.", "Locked: verified build data and an implemented aim backend are missing."));
        ImGui::BeginDisabled();
        if (ImGui::BeginTable("##cols0", 2, ImGuiTableFlags_None)) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::ZxBeginCard("##c0_0_0", T("Aktivierung", "Activation"));
            ImGui::ZxCheck(T("Aimbot aktiv", "Aimbot enabled"), &b_aimbot);
            { const char* it[] = { T("Rechte Maustaste", "Right mouse"), T("Linke Maustaste", "Left mouse"), T("Maus 4", "Mouse 4"), T("Maus 5", "Mouse 5"), "Shift" }; ImGui::ZxCombo(T("Aim-Taste", "Aim key"), &i_aimkey, it, IM_ARRAYSIZE(it)); }
            ImGui::ZxSlider<int>("FOV", &i_aim_fov, 1, 180, "%d °");
            ImGui::ZxCheck(T("FOV-Kreis anzeigen", "Show FOV circle"), &b_draw_fov);
            ImGui::ZxEndCard();
            ImGui::ZxBeginCard("##c0_0_1", T("Ziel", "Target"));
            { const char* it[] = { T("Nächste zum Fadenkreuz", "Closest to crosshair"), T("Nächste Distanz", "Closest distance"), T("Wenigste HP", "Lowest HP") }; ImGui::ZxCombo(T("Priorität", "Priority"), &i_priority, it, IM_ARRAYSIZE(it)); }
            { const char* it[] = { T("Kopf", "Head"), T("Hals", "Neck"), T("Brust", "Chest"), T("Magen", "Stomach") }; ImGui::ZxMultiCombo(T("Ziel-Knochen", "Target bones"), b_bones, it, IM_ARRAYSIZE(it)); }
            ImGui::ZxSlider<int>(T("Max. Distanz", "Max distance"), &i_maxdist, 0, 1000, "%d m");
            ImGui::ZxCheck(T("Nur sichtbare Ziele", "Visible targets only"), &b_vischeck);
            ImGui::ZxCheck(T("Teammates ignorieren", "Ignore teammates"), &b_ignore_team);
            ImGui::ZxEndCard();
            ImGui::TableSetColumnIndex(1);
            ImGui::ZxBeginCard("##c0_1_0", "Smoothing");
            ImGui::ZxSlider<int>("Aim Speed", &i_aimspeed, 0, 100, "%d%%");
            ImGui::ZxSlider<int>("Smoothness", &i_smooth, 1, 100, "%d%%");
            ImGui::ZxSlider<int>("Recoil Control", &i_rcs, 0, 100, "%d%%");
            ImGui::ZxCheck("Nur beim Zielen (ADS)", &b_ads_only);
            ImGui::ZxEndCard();
            ImGui::ZxBeginCard("##c0_1_1", T("Ziel-Filter", "Target filter"));
            ImGui::ZxMultiCombo(T("Ziel-Gruppen", "Target groups"), b_aim_groups, b_aim_groups_items, IM_ARRAYSIZE(b_aim_groups_items));
            ImGui::ZxCheck(T("Nur sichtbare Ziele", "Visible targets only"), &b_vis_only);
            ImGui::ZxEndCard();
            ImGui::EndTable();
        }
        ImGui::EndDisabled();
    }

    // ── Tab: Visuals ───────────────────────────────────────────
    inline void Tab1() {
        ImGui::TextDisabled("%s", T("Der Box-Zeichnungspfad ist vorhanden, bleibt aber ohne verifizierten Kamera-Resolver inaktiv.", "The box drawing path exists but remains inactive without a verified camera resolver."));
        if (ImGui::BeginTable("##cols1", 2, ImGuiTableFlags_None)) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::ZxBeginCard("##c1_0_0", T("Spieler-ESP", "Player ESP"));
            ImGui::ZxCheck(T("ESP aktiv", "ESP enabled"), &b_esp);
            ImGui::ZxCheckColor("Box", &b_esp_box, b_esp_box_col);
            ImGui::BeginDisabled(!game::skeleton::IsConfigured());
            ImGui::ZxCheckColor("Skeleton", &b_esp_skel, b_esp_skel_col);
            if (!game::skeleton::IsConfigured())
                ImGui::TextDisabled("%s", T("Gesperrt: Build-ID, PE-Zeitstempel/Image-Size, Kamera-RVA, Transformlayout und Knochen-/Parent-Map fehlen.", "Locked: build ID, PE timestamp/image size, camera RVA, transform layout, and bone/parent map are missing."));
            ImGui::ZxCheckColor("Name", &b_esp_name, b_esp_name_col);
            ImGui::ZxCheckColor(T("Distanz", "Distance"), &b_esp_dist, b_esp_dist_col);
            ImGui::ZxCheckColor("Health-Bar", &b_esp_health, b_esp_health_col);
            ImGui::ZxCheckColor("Snaplines", &b_esp_snap, b_esp_snap_col);
            ImGui::ZxEndCard();
            ImGui::ZxBeginCard("##c1_0_1", "Teams");
            ImGui::ZxCheckColor("Angreifer", &b_esp_attackers, b_esp_attackers_col);
            ImGui::ZxCheckColor("Verteidiger", &b_esp_defenders, b_esp_defenders_col);
            ImGui::ZxCheckColor("Operator-Name", &b_esp_operator, b_esp_operator_col);
            ImGui::ZxCheck("Operator-Logo", &b_option);
            ImGui::ZxCheckColor(T("Waffe", "Weapon"), &b_esp_weapon, b_esp_weapon_col);
            ImGui::ZxCheckColor("Gadget-Anzeige", &b_esp_gadget, b_esp_gadget_col);
            ImGui::ZxEndCard();
            ImGui::EndDisabled();
            ImGui::TableSetColumnIndex(1);
            ImGui::ZxBeginCard("##c1_1_0", T("Stil", "Style"));
            ImGui::ZxLabel(T("Box-Stil", "Box style")); ImGui::ZxSegment("##i_box_style", &i_box_style, i_box_style_items, IM_ARRAYSIZE(i_box_style_items));
            ImGui::BeginDisabled();
            ImGui::ZxColor(T("Sichtbar", "Visible"), col_visible);
            ImGui::ZxColor(T("Nicht sichtbar", "Not visible"), col_hidden);
            ImGui::ZxColor("Team", col_team);
            ImGui::ZxSlider<int>(T("Render-Distanz", "Render distance"), &i_espdist, 0, 1000, "%d m");
            ImGui::EndDisabled();
            ImGui::ZxSlider<float>(T("Linienstärke", "Line thickness"), &f_esp_thick, 0.5f, 4.0f, "%.1f px");
            ImGui::BeginDisabled(!game::skeleton::IsConfigured());
            ImGui::ZxSlider<float>(T("Skeleton-Dicke", "Skeleton thickness"), &f_skel_thick, 0.5f, 5.0f, "%.1f px");
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Sichtbarkeitsfarben und Render-Distanz werden nicht ausgewertet.", "Visibility colors and render distance are not evaluated."));
            ImGui::ZxEndCard();
            ImGui::ZxBeginCard("##c1_1_1", "Radar");
            ImGui::BeginDisabled();
            ImGui::ZxCheck("2D-Radar", &b_radar);
            ImGui::ZxSlider<int>(T("Radar-Größe", "Radar size"), &i_radar_size, 120, 400, "%d px");
            ImGui::ZxSlider<float>(T("Radar-Zoom", "Radar zoom"), &f_radar_zoom, 0.5f, 4.0f, "%.1f x");
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Radar-Datenquelle nicht vorhanden.", "Radar data source is not implemented."));
            ImGui::ZxEndCard();
            ImGui::EndTable();
        }
    }

    // ── Tab: World ESP ─────────────────────────────────────────
    inline void Tab2() {
        ImGui::TextDisabled("%s", T("Gesperrt: Für World-ESP fehlen verifizierte Objektklassen, Datenfelder und Kamera-Daten.", "Locked: verified object classes, data fields, and camera data for World ESP are missing."));
        ImGui::BeginDisabled();
        if (ImGui::BeginTable("##cols2", 2, ImGuiTableFlags_None)) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::ZxBeginCard("##c2_0_0", T("World-ESP", "World ESP"));
            ImGui::ZxCheck(T("World-ESP aktiv", "World ESP enabled"), &b_world);
            ImGui::ZxSlider<int>(T("Max. Distanz", "Max distance"), &i_world_dist, 10, 1000, "%d m");
            ImGui::ZxCheck(T("Item-Namen", "Item names"), &b_world_names);
            ImGui::ZxCheck(T("Distanz anzeigen", "Show distance"), &b_world_dist);
            ImGui::ZxSlider<int>(T("Textgröße", "Text size"), &i_world_font, 8, 20, "%d px");
            ImGui::ZxEndCard();
            ImGui::ZxBeginCard("##c2_0_1", "Gadgets & Geräte");
            ImGui::ZxCheckColor("Drohnen", &b_w_drones, b_w_drones_col);
            ImGui::ZxCheckColor(T("Kameras", "Cameras"), &b_w_cameras, b_w_cameras_col);
            ImGui::ZxCheckColor("Fallen", &b_w_traps, b_w_traps_col);
            ImGui::ZxCheckColor(T("Granaten", "Grenades"), &b_w_nades, b_w_nades_col);
            ImGui::ZxCheckColor("Verstärkte Wände", &b_w_reinforced, b_w_reinforced_col);
            ImGui::ZxCheckColor("Luken / Hatches", &b_w_hatches, b_w_hatches_col);
            ImGui::ZxEndCard();
            ImGui::TableSetColumnIndex(1);
            ImGui::ZxBeginCard("##c2_1_0", "Objective");
            ImGui::ZxCheckColor("Bombe / Objective", &b_w_objective, b_w_objective_col);
            ImGui::ZxCheckColor("Geisel", &b_w_hostage, b_w_hostage_col);
            ImGui::ZxCheckColor("Sicherheitsbereich", &b_w_secure, b_w_secure_col);
            ImGui::ZxEndCard();
            ImGui::EndTable();
        }
        ImGui::EndDisabled();
    }

    // ── Tab: Miscellaneous ─────────────────────────────────────
    inline void Tab3() {
        if (ImGui::BeginTable("##cols3", 2, ImGuiTableFlags_None)) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::ZxBeginCard("##c3_0_0", "Interface");
            Keybind(T("Menü-Taste", "Menu key"), &key_menu);
            ImGui::BeginDisabled();
            ImGui::ZxCheck("Watermark", &b_watermark);
            ImGui::ZxCheck(T("FPS-Anzeige", "FPS counter"), &b_show_fps);
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Watermark und FPS-Anzeige sind noch nicht gezeichnet.", "Watermark and FPS counter are not rendered yet."));
            ImGui::ZxEndCard();
            ImGui::TableSetColumnIndex(1);
            ImGui::ZxBeginCard("##c3_1_0", T("Sprache & Theme", "Language & theme"));
            ImGui::ZxCombo(T("Sprache", "Language"), &i_lang, i_lang_items, IM_ARRAYSIZE(i_lang_items));
            ImGui::BeginDisabled();
            ImGui::ZxColor(T("Akzentfarbe", "Accent color"), col_accent);
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Die Akzentfarbe ist noch nicht mit dem Theme verbunden.", "Accent color is not connected to the theme yet."));
            ImGui::ZxEndCard();
            ImGui::EndTable();
        }
    }

    // ── Tab: DMA ───────────────────────────────────────────────
    inline void Tab4() {
        if (ImGui::BeginTable("##cols4", 2, ImGuiTableFlags_None)) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::ZxBeginCard("##c4_0_0", T("DMA-Verbindung", "DMA connection"));
            { const char* tx[] = { T("Getrennt", "Disconnected"), T("Verbindet…", "Connecting…"), T("Verbunden", "Connected") }; ImGui::ZxStatus("DMA Status", i_dma_state, tx[i_dma_state < 0 ? 0 : (i_dma_state > 2 ? 2 : i_dma_state)]); }
            ImGui::BeginDisabled();
            { const char* it[] = { T("Automatisch", "Automatic"), "Captain DMA", "Screamer", "LeetDMA", T("Sonstiges", "Other") }; ImGui::ZxCombo(T("FPGA-Gerät", "FPGA device"), &i_dma_device, it, IM_ARRAYSIZE(it)); }
            ImGui::ZxCheck("Auto-Reconnect", &b_dma_autoreconnect, T("Verbindet automatisch neu, wenn sie abbricht", "Reconnects automatically when it drops"));
            ImGui::ZxSlider<int>(T("Reconnect-Intervall", "Reconnect interval"), &i_dma_retry, 1, 30, "%d s");
            ImGui::ZxSlider<int>("Update-Rate", &i_dma_rate, 30, 500, "%d Hz");
            ImGui::ZxButton(T("DMA neu verbinden", "Reconnect DMA"), 1);
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Geräteauswahl und Reconnect-Backend sind nicht implementiert.", "Device selection and reconnect backend are not implemented."));
            ImGui::ZxEndCard();
            ImGui::ZxBeginCard("##c4_0_1", "Overlay");
            ImGui::BeginDisabled();
            ImGui::ZxCombo(T("Bildschirm", "Monitor"), &i_overlay_monitor, i_overlay_monitor_items, IM_ARRAYSIZE(i_overlay_monitor_items));
            ImGui::ZxLabel(T("Overlay-Modus", "Overlay mode")); { const char* it[] = { "Fuser", "2. Monitor", T("Fenster", "Window") }; ImGui::ZxSegment("##i_overlay_mode", &i_overlay_mode, it, IM_ARRAYSIZE(it)); }
            ImGui::ZxSlider<int>("Overlay FPS", &i_fps, 30, 360, "%d");
            ImGui::ZxCheck("VSync", &b_vsync);
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Monitor, Modus, FPS und VSync sind noch nicht mit dem Overlay verbunden.", "Monitor, mode, FPS, and VSync are not connected to the overlay yet."));
            ImGui::ZxEndCard();
            ImGui::TableSetColumnIndex(1);
            ImGui::ZxBeginCard("##c4_1_0", T("Aim-Device", "Aim device"));
            { const char* tx[] = { T("Nicht gefunden", "Not found"), T("Verbindet…", "Connecting…"), T("Verbunden", "Connected") }; ImGui::ZxStatus("Device Status", i_aimdev_state, tx[i_aimdev_state < 0 ? 0 : (i_aimdev_state > 2 ? 2 : i_aimdev_state)]); }
            ImGui::BeginDisabled();
            { const char* it[] = { "KMBox B+", "KMBox Net", "Makcu", "Arduino (Serial)", T("Keins", "None") }; ImGui::ZxCombo("Aim Device", &i_aimdev, it, IM_ARRAYSIZE(it)); }
            ImGui::ZxInput(T("COM-Port / IP", "COM port / IP"), s_aimdev_port, sizeof(s_aimdev_port));
            ImGui::ZxCombo("Baudrate", &i_aimdev_baud, i_aimdev_baud_items, IM_ARRAYSIZE(i_aimdev_baud_items));
            ImGui::ZxButton(T("Device verbinden", "Connect device"));
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Aim-Device-Backend nicht vorhanden.", "Aim device backend is not implemented."));
            ImGui::ZxEndCard();
            ImGui::ZxBeginCard("##c4_1_1", T("Spiel-Auflösung", "Game resolution"));
            ImGui::BeginDisabled();
            ImGui::ZxCombo(T("Auflösung", "Resolution"), &i_game_res, i_game_res_items, IM_ARRAYSIZE(i_game_res_items));
            ImGui::ZxSlider<int>("In-Game FOV", &i_game_fov, 60, 120, "%d °");
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Auflösung und FOV werden nicht aus dem Spiel gelesen.", "Resolution and FOV are not read from the game."));
            ImGui::ZxEndCard();
            ImGui::EndTable();
        }
    }

    // ── Tab: Configuration ─────────────────────────────────────
    inline void Tab5() {
        if (ImGui::BeginTable("##cols5", 2, ImGuiTableFlags_None)) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::ZxBeginCard("##c5_0_0", "Profile");
            ImGui::ZxCombo("Profil", &i_profile, i_profile_items, IM_ARRAYSIZE(i_profile_items));
            ImGui::ZxInput(T("Config-Name", "Config name"), s_cfgname, sizeof(s_cfgname));
            ImGui::BeginDisabled();
            ImGui::ZxButton(T("Config speichern", "Save config"), 1);
            ImGui::ZxButton(T("Config laden", "Load config"));
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Config-Datei-Backend nicht vorhanden.", "Config file backend is not implemented."));
            ImGui::ZxEndCard();
            ImGui::TableSetColumnIndex(1);
            ImGui::ZxBeginCard("##c5_1_0", "Info");
            ImGui::TextDisabled("%s", T("Zintix · Rainbow Six Siege · Build-Daten fehlen", "Zintix · Rainbow Six Siege · build data missing"));
            ImGui::BeginDisabled();
            ImGui::ZxButton("Unload", 2);
            ImGui::EndDisabled();
            ImGui::TextDisabled("%s", T("Sicheres Entladen erfordert einen gemeinsamen Thread-Shutdown.", "Safe unload requires a shared thread shutdown path."));
            ImGui::ZxEndCard();
            ImGui::EndTable();
        }
    }

    // ── Menü ────────────────────────────────────────────────────
    inline void Render() {
        g_lang = i_lang;
        static int tab = 0;
        const char* const tabs[] = { "Aimbot", "Visuals", T("World-ESP", "World ESP"), "Miscellaneous", "DMA", "Configuration" };
        ImGui::SetNextWindowSize(ImVec2(1000.0f, 620.0f), ImGuiCond_FirstUseEver);
        ImGui::Begin("Zintix", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar);
        ImGui::TextUnformatted("[ZX]  Zintix");
        for (int i = 0; i < IM_ARRAYSIZE(tabs); i++) { ImGui::SameLine(); if (ImGui::ZxTabButton(tabs[i], tab == i)) tab = i; }
        ImGui::SameLine(ImGui::GetWindowWidth() - 92.0f); if (ImGui::ZxLangButton("DE", i_lang == 0)) { i_lang = 0; g_lang = 0; }
        ImGui::SameLine(0.0f, 4.0f); if (ImGui::ZxLangButton("EN", i_lang == 1)) { i_lang = 1; g_lang = 1; }
        ImGui::Separator();
        ImGui::BeginChild("##content", ImVec2(0.0f, 0.0f), ImGuiChildFlags_None);
        ImGui::SetWindowFontScale(1.5f); ImGui::TextUnformatted(tabs[tab]); ImGui::SetWindowFontScale(1.0f); ImGui::Spacing();
        switch (tab) {
            case 0: Tab0(); break;
            case 1: Tab1(); break;
            case 2: Tab2(); break;
            case 3: Tab3(); break;
            case 4: Tab4(); break;
            case 5: Tab5(); break;
        }
        ImGui::EndChild();
        ImGui::End();
    }

} // namespace zx
