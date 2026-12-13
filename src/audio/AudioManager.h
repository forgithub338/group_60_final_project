#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H
#include <allegro5/allegro_audio.h>
#include <map>
#include <string>

// 整個遊戲共用的音效管理員。全部都是 static，所以任何檔案
// #include "AudioManager.h"
// 之後直接寫 AudioManager::play("hit"); 就好，不用把指標傳來傳去。
//
// 兩種聲音：
//   音效 (SFX)：短、可能同時好幾個 → ALLEGRO_SAMPLE，一次全部讀進記憶體
//   背景音樂 (BGM)：長、同時只有一首 → ALLEGRO_AUDIO_STREAM，邊讀檔邊播，省記憶體
//
// 沒有音效卡（或初始化失敗）時，所有函式都會安靜地什麼也不做，遊戲照跑。
class AudioManager {
public:
    static void loadAll();
    static void unloadAll();


    // name 就是 sfx 資料夾裡的檔名（不含 .wav）
    // gain = 音量倍率（1.0 原音量），speed = 播放速度（1.0 原速，>1 聲音變高）
    static void play(const std::string& name, float gain = 1.0f, float spped = 1.0f);

    static void playBgm(const std::string& name, bool loop = true);
    static void stopBgm();

    static void setSfxVolume(float v) { sfxVolume = v; }
    static void setBgmVolume(float v);
 
private:
    static std::map<std::string, ALLEGRO_SAMPLE*> samples;
    static ALLEGRO_AUDIO_STREAM* bgm;
    static std::string bgmName;
    static float sfxVolume;
    static float bgmVolume;
};

#endif