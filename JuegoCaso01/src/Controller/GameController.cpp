#include "GameController.hpp"
#include "raylib.h"
#include <algorithm>
#include <fstream>
#define NOMINMAX
#define CloseWindow Win32CloseWindow
#define ShowCursor Win32ShowCursor
#include <windows.h>
#include <psapi.h>
#undef CloseWindow
#undef ShowCursor
#pragma comment(lib, "psapi.lib")

namespace {
constexpr int resolutions[][2]={{800,600},{1280,720},{1920,1080}};
std::size_t workingSetBytes(){
    PROCESS_MEMORY_COUNTERS info{};
    return GetProcessMemoryInfo(GetCurrentProcess(),&info,sizeof(info)) ? info.WorkingSetSize : 0;
}
}

bool GameController::readInput() {
    const auto mouse=view_.screenToWorld(GetMousePosition());
    bool action=IsKeyPressed(KEY_W)||IsKeyPressed(KEY_A)||IsKeyPressed(KEY_S)||IsKeyPressed(KEY_D)
        ||IsKeyPressed(KEY_UP)||IsKeyPressed(KEY_DOWN)||IsKeyPressed(KEY_LEFT)||IsKeyPressed(KEY_RIGHT)
        ||IsMouseButtonPressed(MOUSE_BUTTON_LEFT)||mouse.x!=model_.input.mouse.x||mouse.y!=model_.input.mouse.y;
    model_.input.up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
    model_.input.down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
    model_.input.left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
    model_.input.right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
    model_.input.firePressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    model_.input.pausePressed = IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE);
    model_.input.restartPressed = IsKeyPressed(KEY_R) || IsKeyPressed(KEY_ENTER);
    model_.input.mouse = mouse;
    if (model_.state == game::GameState::Playing && IsKeyPressed(KEY_R)) model_.reset();
    return action;
}

int GameController::run() {
    InitWindow(game::Width, game::Height, "Caso 1 - Exploracion y combate 2D");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    HideCursor();
    view_.load();
    int resolutionIndex=0;
    const auto sessionStart=std::chrono::steady_clock::now();
    auto lastMemorySample=sessionStart;
    std::size_t peakMemory=workingSetBytes(), memoryAt30Minutes=0;
    unsigned long long totalFrames=0, firstFiveFrames=0, pausesOver100ms=0;
    double firstFiveSeconds=0, longestFrameMs=0;
    auto previousFrame=sessionStart;

    while (!WindowShouldClose()) {
        if(IsKeyPressed(KEY_F8)){
            resolutionIndex=(resolutionIndex+1)%3;
            SetWindowSize(resolutions[resolutionIndex][0],resolutions[resolutionIndex][1]);
        }
        const bool focused = IsWindowFocused();
        const auto inputTime=std::chrono::steady_clock::now();
        bool action=false;
        if (focused) {
            action=readInput();
            model_.update(GetFrameTime());
        } else {
            model_.input.clearKeys();
        }
        BeginDrawing();
        view_.draw(model_, focused, p95LatencyMs_, sampleCount_);
        EndDrawing();
        const auto now=std::chrono::steady_clock::now();
        const double frameMs=std::chrono::duration<double,std::milli>(now-previousFrame).count();
        previousFrame=now;
        const double elapsed=std::chrono::duration<double>(now-sessionStart).count();
        ++totalFrames;
        if(elapsed<=300.0){
            ++firstFiveFrames;
            firstFiveSeconds=elapsed;
            if(frameMs>100.0) ++pausesOver100ms;
            longestFrameMs=std::max(longestFrameMs,frameMs);
        }
        if(now-lastMemorySample>=std::chrono::seconds(1)){
            const auto used=workingSetBytes();
            peakMemory=std::max(peakMemory,used);
            if(elapsed>=1800.0 && !memoryAt30Minutes) memoryAt30Minutes=used;
            lastMemorySample=now;
        }
        if(action){
            const auto drawn=std::chrono::steady_clock::now();
            float ms=std::chrono::duration<float,std::milli>(drawn-inputTime).count();
            latencySamples_[sampleCount_%latencySamples_.size()]=ms;
            ++sampleCount_;
            auto ordered=latencySamples_;
            auto n=std::min<std::size_t>(sampleCount_,ordered.size());
            std::sort(ordered.begin(),ordered.begin()+n);
            p95LatencyMs_=ordered[(95*n+99)/100-1];
        }
    }

    const auto elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-sessionStart).count();
    std::ofstream report(std::string(GetApplicationDirectory())+"sprint04_medicion.txt");
    if(report){
        report << "Duracion_s=" << elapsed << "\nFotogramas=" << totalFrames
               << "\nFPS_primeros_5_min=" << (firstFiveSeconds>0 ? firstFiveFrames/firstFiveSeconds : 0)
               << "\nPausas_mayores_100ms=" << pausesOver100ms
               << "\nFotograma_mas_largo_ms=" << longestFrameMs
               << "\nMemoria_pico_MB=" << peakMemory/1048576.0
               << "\nMemoria_a_30_min_MB=" << memoryAt30Minutes/1048576.0 << '\n';
    }
    view_.unload();
    CloseWindow();
    return 0;
}
