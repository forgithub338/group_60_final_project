#include "AudioManager.h"
#include <allegro5/allegro_acodec.h>
#include <cstdio>

std::map<std::string, ALLEGRO_SAMPLE*> AudioManager::samples;
ALLEGRO_AUDIO_STREAM* AudioManager::bgm = nullptr;
std::string AudioManager::bgmName;
float AudioManager::sfxVolume = 1.0f;
float AudioManager::bgmVolume = 0.5f;   // BGM 預設小聲一點，才不會蓋過音效

static const char* SFX_NAMES[] = {
    "ui_click", "ui_confirm",
    "attack_swing", "hit", "player_hurt", "monster_die", "slime_jump", "wolf_growl",
    "gather_herb", "gather_mine", "gather_wood", "pickup",
    "craft_done", "pill_eat", "portal", "npc_talk", "quest_complete",
    "breakthrough_success", "breakthrough_fail",
};

void AudioManager::loadAll() {
    if (!al_is_audio_installed()) return;
    for (const char* name : SFX_NAMES) {
        std::string path = std::string("assets/audio/sfx/") + name + ".wav";
        ALLEGRO_SAMPLE* s = al_load_sample(path.c_str());
        if (!s) { std::fprintf(stderr, "load sfx failed: %s\n", path.c_str()); continue; }
        samples[name] = s;
    }
}

void AudioManager::unloadAll() {
    stopBgm();
    for (auto& kv : samples) al_destroy_sample(kv.second);
    samples.clear();
}

void AudioManager::play(const std::string& name, float gain, float speed) {
    auto it = samples.find(name);
    if (it == samples.end()) return;

    // pan 0.0 = 左右聲道平均；最後的 nullptr 表示「我不需要之後控制這個聲音」
    // 如果同時播放的聲音超過 al_reserve_samples 的數量，這次就不會出聲（不會當機）
    al_play_sample(it->second, gain * sfxVolume, 0.0f, speed, ALLEGRO_PLAYMODE_ONCE, nullptr);
}

void AudioManager::playBgm(const std::string& name, bool loop) {
    if (!al_is_audio_installed()) return;
    if (bgm && name == bgmName) return;
    stopBgm();

    std::string path = "assets/audio/bgm/" + name + ".wav";
    bgm = al_load_audio_stream(path.c_str(), 4, 2048);
    if (!bgm) { std::fprintf(stderr, "load bgm failed: %s\n", path.c_str()); return; }
    
    al_set_audio_stream_playmode(bgm, loop ? ALLEGRO_PLAYMODE_LOOP : ALLEGRO_PLAYMODE_LOOP_ONCE);
    al_set_audio_stream_gain(bgm, bgmVolume);
    al_attach_audio_stream_to_mixer(bgm, al_get_default_mixer());
    bgmName = name;
}

void AudioManager::stopBgm() {
    if (!bgm) return;
    al_destroy_audio_stream(bgm);
    bgm = nullptr;
    bgmName.clear();
}

void AudioManager::setBgmVolume(float v) {
    bgmVolume = v;
    if (bgm) al_set_audio_stream_gain(bgm, bgmVolume);
}
