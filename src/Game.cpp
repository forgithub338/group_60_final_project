#include "Game.h"
#include "Text.h"
#include "UiText.h"
#include "AudioManager.h"
#include "MenuScene.h"
#include "AboutScene.h"
#include "PlayScene.h"
#include "DeathScene.h"
#include "VictoryScene.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <cstdio>

bool Game::init() {
    if (!al_init()) { std::fprintf(stderr, "al_init failed\n"); return false; }
    al_install_keyboard();
    al_install_mouse();  
    al_init_primitives_addon();
    al_init_font_addon();
    al_init_image_addon();  
    al_init_ttf_addon();  

    // 音效：沒有音效卡也讓程式繼續跑，只是沒聲音（嗶聲改由 PlayScene 自己建立）    if (al_install_audio() && al_init_acodec_addon() && al_reserve_samples(4)) {
    if (!(al_install_audio() && al_init_acodec_addon() && al_reserve_samples(16)))
        std::fprintf(stderr, "audio init failed, continuing without sound\n");
    AudioManager::loadAll();
    
    display = al_create_display(SCREEN_W, SCREEN_H);
    if (!display) { std::fprintf(stderr, "al_create_display failed\n"); return false; }
    al_set_window_title(display, TXT_WINDOW_TITLE);

    timer = al_create_timer(1.0 / FPS);
    queue = al_create_event_queue();
    font = al_create_builtin_font();

    // 「訂閱」事件來源，就像在 Forge 註冊 event listener
    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_mouse_event_source());
    al_register_event_source(queue, al_get_timer_event_source(timer));
    
    switchTo(SceneId::Menu);
    return true;
}

void Game::switchTo(SceneId id) {
    switch (id) {
        case SceneId::Menu:
            pausedPlay.reset();
            scene = std::make_unique<MenuScene>(font);
            AudioManager::playBgm("bgm_menu"); 
            break;
        case SceneId::About: 
            scene = std::make_unique<AboutScene>(font);
            AudioManager::playBgm("bgm_menu");
            break;
        case SceneId::Play:  
            pausedPlay.reset();
            stats = RunStats();
            scene = std::make_unique<PlayScene>(font, SCREEN_W, SCREEN_H, stats); 
            AudioManager::playBgm("bgm_village");
            break;
        case SceneId::Death:
            pausedPlay = std::move(scene);
            scene = std::make_unique<DeathScene>(font, stats);
            AudioManager::playBgm("bgm_death", false);
            break;
        case SceneId::Resume:
            if (pausedPlay) {
                scene = std::move(pausedPlay);
                scene->resume();
                AudioManager::playBgm("bgm_village");
            } else {
                scene = std::make_unique<MenuScene>(font);
            }
            break;
        case SceneId::Victory:
            scene = std::make_unique<VictoryScene>(font, stats);
            AudioManager::playBgm("bgm_victory", false);
            break;
        case SceneId::Quit:  running = false; break;
        case SceneId::None:  break;
    }
}

void Game::run() {
    al_start_timer(timer);
    while (running) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(queue, &ev);  // 沒事件時在這裡睡覺，不吃 CPU

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        } else if (ev.type == ALLEGRO_EVENT_TIMER) {
            scene->update(1.0/FPS);
            needRedraw = true;
        } else {
            scene->handleEvent(ev);
        }

        SceneId next = scene->nextScene();
        if (next != SceneId::None) {
            switchTo(next);
            needRedraw = true;
        }

        // 佇列清空了才畫，避免電腦慢時畫面越積越多
        if (running && needRedraw && al_is_event_queue_empty(queue)) {
            scene->draw();
            al_flip_display();
            needRedraw = false;
        }
    }
}

Game::~Game() {
    // 先刪場景（它可能還握著圖片、音效），再關掉 Allegro 的東西
    scene.reset();
    pausedPlay.reset();
    AudioManager::unloadAll();
    destroyZhFonts();   // UiText 載入的中文字型（選單、按鈕、About 用的）
    if (font) al_destroy_font(font);
    if (timer) al_destroy_timer(timer);
    if (queue) al_destroy_event_queue(queue);
    if (display) al_destroy_display(display);
}