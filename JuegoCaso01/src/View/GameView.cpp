#include "GameView.hpp"
#include <algorithm>
#include <string>

namespace {
constexpr Color shell{13,19,30,255}, floorColor{29,44,53,255};
constexpr Color mint{74,210,174,255}, gold{255,210,102,255};
constexpr Color crimson{224,82,99,255};

Texture2D loadSprite(const char* path) {
    Image image = LoadImage(path);
    if (!IsImageValid(image)) return {};
    ImageAlphaCrop(&image, 0.10f);
    Texture2D texture = LoadTextureFromImage(image);
    UnloadImage(image);
    if (texture.id) SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    return texture;
}

void drawSprite(Texture2D texture, Rectangle destination, Color tint) {
    if (texture.id) {
        DrawTexturePro(texture, {0,0,float(texture.width),float(texture.height)},
                       destination, {0,0}, 0, tint);
    } else {
        DrawRectangleRec(destination, tint);
    }
}

void drawDoor(const game::Door& door) {
    Color doorColor = door.open ? mint : crimson;
    DrawRectangle(int(door.bounds.x - 4), int(door.bounds.y - 4), int(door.bounds.w + 8), int(door.bounds.h + 8), {13,19,30,220});
    DrawRectangleRec({door.bounds.x, door.bounds.y, door.bounds.w, door.bounds.h}, doorColor);
    if (!door.open) {
        for (int offset = 8; offset < int(door.bounds.h); offset += 14) {
            DrawLine(int(door.bounds.x), int(door.bounds.y) + offset, int(door.bounds.x + door.bounds.w), int(door.bounds.y) + offset, {35,14,20,255});
        }
        DrawText("CERRADA", int(door.bounds.x - 62), int(door.bounds.y - 18), 11, crimson);
    } else {
        DrawText(door.isFinalExit ? "SALIDA" : "ABIERTA", int(door.bounds.x - 56), int(door.bounds.y - 18), 11, mint);
    }
}

void drawRoom(const game::Game& model) {
    ClearBackground(shell);
    DrawRectangle(24,66,752,486,{8,14,22,255});
    DrawRectangleRec({32,72,736,492},floorColor);
    for (int x=32;x<=768;x+=32) DrawLine(x,72,x,564,{35,52,60,255});
    for (int y=72;y<=564;y+=32) DrawLine(32,y,768,y,{35,52,60,255});
    DrawRectangle(32,72,736,3,{65,91,98,255});

    if (model.roomIndex == 1) {
        DrawRectangle(32,270,8,88,mint);
        DrawRectangle(40,282,12,64,{44,112,105,255});
    }
    drawDoor(model.room.exitDoor);

    for (const game::Rect& wall : model.room.obstacles) {
        DrawRectangle(int(wall.x+4),int(wall.y+5),int(wall.w),int(wall.h),{13,27,34,255});
        DrawRectangle(int(wall.x),int(wall.y),int(wall.w),int(wall.h),{84,106,113,255});
        DrawRectangle(int(wall.x),int(wall.y),int(wall.w),5,{126,149,153,255});
        DrawRectangle(int(wall.x),int(wall.y+wall.h-5),int(wall.w),5,{52,72,81,255});
    }

    if (model.roomIndex == 0 && model.player.keys == 0) {
        DrawRectangle(44, 532, 420, 22, {13,19,30,190});
        DrawText("OBJETIVO: RECOGE LA LLAVE Y CRUZA LA PUERTA DERECHA", 52, 537, 11, {210,230,235,255});
    }
}

void drawActors(const game::Game& model, Texture2D explorer, Texture2D slime) {
    BeginScissorMode(32,72,736,492);
    for (const game::KeyItem& key : model.keys()) {
        if (key.collected) continue;
        game::Vec2 kc = game::center(key.bounds());
        DrawCircleV({kc.x, kc.y}, 15.0f, Fade(gold, 0.22f));
        DrawCircleLines(int(kc.x - 3), int(kc.y), 5.0f, gold);
        DrawRectangle(int(kc.x + 2), int(kc.y - 2), 9, 4, gold);
        DrawRectangle(int(kc.x + 7), int(kc.y + 2), 3, 4, gold);
        DrawText("LLAVE", int(key.position.x - 6), int(key.position.y - 14), 10, gold);
    }

    for (const game::Enemy& enemy : model.enemies()) {
        if (!enemy.alive) continue;
        game::Vec2 c=game::center(enemy.bounds());
        DrawEllipse(int(c.x),int(c.y+17),27,8,{7,22,24,160});
        DrawLineEx({c.x,c.y},{c.x+enemy.facing.x*23,c.y+enemy.facing.y*23},2,{176,215,91,150});
        Color tint=enemy.kind==game::Enemy::Kind::Swift ? Color{170,220,255,255} : Color{220,255,220,255};
        drawSprite(slime,{enemy.position.x-10,enemy.position.y-10,50,45},enemy.hitFlash>0 ? WHITE : tint);
        DrawRectangle(int(enemy.position.x),int(enemy.position.y-9),30,3,{48,66,53,255});
        DrawRectangle(int(enemy.position.x),int(enemy.position.y-9),30*enemy.health/enemy.maxHealth,3,{188,228,73,255});
    }
    for (const game::Projectile& shot : model.projectiles) {
        Color color=shot.hostile ? Color{221,124,255,255} : gold;
        DrawCircleV({shot.position.x,shot.position.y},shot.hostile ? 6.0f : 5.0f,Fade(color,0.22f));
        DrawCircleV({shot.position.x,shot.position.y},shot.hostile ? 3.0f : 2.5f,color);
    }
    const game::Player& p=model.player;
    game::Vec2 c=game::center(p.bounds());
    DrawEllipse(int(c.x),int(c.y+17),20,7,{7,22,24,180});
    drawSprite(explorer,{p.position.x-17,p.position.y-24,62,64},WHITE);
    DrawLineEx({c.x,c.y},{c.x+p.aim.x*33,c.y+p.aim.y*33},3,gold);
    EndScissorMode();
}

void drawStateOverlay(const game::Game& model) {
    if (model.state == game::GameState::Paused) {
        DrawRectangle(0, 0, game::Width, game::Height, {8,14,22,180});
        DrawRectangle(220, 210, 360, 170, {16,25,38,245});
        DrawRectangleLines(220, 210, 360, 170, mint);
        DrawText("PARTIDA EN PAUSA", 282, 240, 22, WHITE);
        DrawText("Presiona P o ESC para reanudar", 268, 285, 15, {180,205,212,255});
        DrawText(TextFormat("Puntaje actual: %d", model.score), 315, 320, 15, gold);
    } else if (model.state == game::GameState::Defeat) {
        DrawRectangle(0, 0, game::Width, game::Height, {25,8,12,190});
        DrawRectangle(200, 195, 400, 195, {24,14,20,248});
        DrawRectangleLines(200, 195, 400, 195, crimson);
        DrawText("DERROTA", 336, 225, 28, crimson);
        DrawText("La vida del explorador llego a cero", 256, 270, 15, WHITE);
        DrawText(TextFormat("Puntaje obtenido: %d", model.score), 305, 302, 16, gold);
        DrawText("Presiona R o ENTER para reiniciar nivel", 238, 342, 15, mint);
    } else if (model.state == game::GameState::Victory) {
        DrawRectangle(0, 0, game::Width, game::Height, {8,22,20,190});
        DrawRectangle(200, 195, 400, 195, {14,28,32,248});
        DrawRectangleLines(200, 195, 400, 195, mint);
        DrawText("VICTORIA", 330, 225, 28, mint);
        DrawText("Has reunido las llaves y cruzado la salida", 232, 270, 15, WHITE);
        DrawText(TextFormat("Puntaje final: %d", model.score), 315, 302, 16, gold);
        DrawText("Presiona R o ENTER para jugar de nuevo", 235, 342, 15, {210,230,235,255});
    }
}

void drawHud(const game::Game& model, bool focused, float p95LatencyMs, unsigned samples) {
    DrawText("CASO 01 / EXPLORACION",32,18,17,{245,247,250,255});
    DrawText(model.roomIndex==0 ? "SALA 01/02" : "SALA 02/02",278,20,15,{138,166,175,255});
    DrawText(TextFormat("LLAVES %d/%d", model.player.keys, model.totalKeysRequired), 392, 19, 16, gold);
    DrawText(TextFormat("PUNTOS %d", model.score), 515, 20, 15, {220,205,132,255});
    DrawText(TextFormat("VIDA %d/%d",model.player.health,model.player.maxHealth),640,19,16,{245,247,250,255});
    DrawRectangle(640,47,128,5,{59,76,81,255});
    DrawRectangle(640,47,128*model.player.health/model.player.maxHealth,5,mint);

    int alive=0; for (const auto& e : model.enemies()) if (e.alive) ++alive;
    DrawText(TextFormat("ENEMIGOS ACTIVOS: %d",alive),32,43,13,{155,187,179,255});
    DrawText("WASD MOVER | CLIC DISPARAR | P PAUSA | R REINICIAR | F8 RESOLUCION",32,575,12,{161,187,193,255});
    DrawText(samples ? TextFormat("P95 %.0fMS",p95LatencyMs) : "P95 --",695,575,12,{161,187,193,255});

    game::Vec2 mouse=model.input.mouse;
    DrawLine(int(mouse.x)-8,int(mouse.y),int(mouse.x)-3,int(mouse.y),gold);
    DrawLine(int(mouse.x)+3,int(mouse.y),int(mouse.x)+8,int(mouse.y),gold);
    DrawLine(int(mouse.x),int(mouse.y)-8,int(mouse.x),int(mouse.y)-3,gold);
    DrawLine(int(mouse.x),int(mouse.y)+3,int(mouse.x),int(mouse.y)+8,gold);

    drawStateOverlay(model);

    if (!focused) {
        DrawRectangle(190,277,420,48,{13,19,30,235});
        DrawText("HAZ CLIC PARA CONTINUAR",222,292,19,WHITE);
    }
}
}

void GameView::load() {
    canvas_=LoadRenderTexture(game::Width,game::Height);
    if(canvas_.id) SetTextureFilter(canvas_.texture,TEXTURE_FILTER_POINT);
    const std::string assetRoot=std::string(GetApplicationDirectory())+"/assets/";
    explorer_=loadSprite((assetRoot+"explorador.png").c_str());
    slime_=loadSprite((assetRoot+"slime.png").c_str());
}

void GameView::unload() {
    if(canvas_.id) UnloadRenderTexture(canvas_);
    if (explorer_.id) UnloadTexture(explorer_);
    if (slime_.id) UnloadTexture(slime_);
    explorer_={}; slime_={}; canvas_={};
}

Rectangle GameView::viewport() const {
    const float scale=std::min(float(GetScreenWidth())/game::Width,float(GetScreenHeight())/game::Height);
    const float width=game::Width*scale, height=game::Height*scale;
    return {(GetScreenWidth()-width)/2,(GetScreenHeight()-height)/2,width,height};
}

game::Vec2 GameView::screenToWorld(Vector2 screen) const {
    Rectangle vp=viewport();
    return {(screen.x-vp.x)*game::Width/vp.width,(screen.y-vp.y)*game::Height/vp.height};
}

void GameView::draw(const game::Game& model, bool focused, float p95LatencyMs, unsigned samples) const {
    BeginTextureMode(canvas_);
    drawRoom(model);
    drawActors(model,explorer_,slime_);
    drawHud(model,focused,p95LatencyMs,samples);
    EndTextureMode();
    ClearBackground(BLACK);
    Rectangle vp=viewport();
    DrawTexturePro(canvas_.texture,{0,0,float(game::Width),-float(game::Height)},vp,{0,0},0,WHITE);
}
