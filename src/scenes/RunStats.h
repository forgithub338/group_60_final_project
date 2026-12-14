#ifndef RUNSTATS_H
#define RUNSTATS_H
#include <string>

// 這一局的紀錄。由 Game 擁有「一份」，
// PlayScene 邊玩邊寫進去，DeathScene / VictoryScene 拿來顯示。
// （場景之間要傳資料，最簡單的做法就是讓它們都拿到同一份東西的參考 &）
struct RunStats {
    double playTime = 0;          // 玩了幾秒（傳送淡入淡出時不算）
    int kills = 0;                // 打死幾隻怪
    int deaths = 0;               // 死了幾次
    int failedBreakthroughs = 0;  // 突破失敗幾次
    int lastLoss = 0;             // 最近一次死掉掉了多少修為
    std::string realmName;        // 目前境界的中文（例如 "練氣二層"），死掉 / 勝利當下記下來
    std::string realmLabel;       // 同上的英文（例如 "Qi 2"），沒有中文字型時用
};

#endif