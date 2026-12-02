#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
#include <utility>

namespace game {
constexpr int Width = 800, Height = 600;
constexpr float PlayerSize = 28.0f, EnemySize = 30.0f;
constexpr float PlayerSpeed = 230.0f;

enum class GameState { Playing, Paused, Defeat, Victory };
enum class SoundEvent { None, Shoot, Hit, PickupKey, DoorOpen, Victory, Defeat };

struct Vec2 { float x = 0, y = 0; };
struct Rect { float x, y, w, h; };
inline Vec2 center(Rect r) { return {r.x + r.w / 2, r.y + r.h / 2}; }
inline float distance(Vec2 a, Vec2 b) { float x=a.x-b.x,y=a.y-b.y; return std::sqrt(x*x+y*y); }
inline Vec2 direction(Vec2 from, Vec2 to) {
    float d=distance(from,to);
    return d>0.001f ? Vec2{(to.x-from.x)/d,(to.y-from.y)/d} : Vec2{1,0};
}
inline bool overlaps(Rect a, Rect b) {
    return a.x<b.x+b.w && a.x+a.w>b.x && a.y<b.y+b.h && a.y+a.h>b.y;
}

// Segment/rectangle test: used to avoid shooting through solid walls.
inline bool segmentIntersects(Rect r, Vec2 a, Vec2 b) {
    float tmin=0, tmax=1;
    auto axis=[&](float start,float delta,float low,float high) {
        if(std::abs(delta)<0.0001f) return start>=low && start<=high;
        float t1=(low-start)/delta,t2=(high-start)/delta;
        if(t1>t2) std::swap(t1,t2);
        tmin=std::max(tmin,t1); tmax=std::min(tmax,t2);
        return tmin<=tmax;
    };
    return axis(a.x,b.x-a.x,r.x,r.x+r.w) && axis(a.y,b.y-a.y,r.y,r.y+r.h);
}

struct Input {
    bool up=false, down=false, left=false, right=false, firePressed=false;
    bool pausePressed=false, restartPressed=false;
    Vec2 mouse{180,104};
    void clearKeys(){ up=down=left=right=firePressed=pausePressed=restartPressed=false; }
};

struct Player {
    Vec2 position{80,120}, aim{1,0};
    int health=100, maxHealth=100;
    int keys=0;
    Rect bounds() const { return {position.x,position.y,PlayerSize,PlayerSize}; }
    void setHealth(int value){ health=std::clamp(value,0,maxHealth); }
};

struct Enemy {
    Vec2 position{}, facing{1,0};
    enum class Kind { Slime, Swift } kind=Kind::Slime;
    int health=3, maxHealth=3, points=100;
    float speed=72, attackInterval=1.4f, projectileSpeed=225;
    float shootTimer=0.9f, hitFlash=0;
    bool alive=true;
    Rect bounds() const { return {position.x,position.y,EnemySize,EnemySize}; }
};

struct Projectile {
    Vec2 position{}, velocity{};
    float life=2.2f;
    bool hostile=false, active=true;
    int damage=1;
    Rect bounds() const { return {position.x-4,position.y-4,8,8}; }
};

struct KeyItem {
    Vec2 position{};
    bool collected=false;
    Rect bounds() const { return {position.x,position.y,20.0f,20.0f}; }
};

struct Door {
    Rect bounds{};
    int requiredKeys=1;
    bool isFinalExit=false;
    bool open=false;
};

struct Room {
    Rect playable{32,72,736,492};
    std::vector<Rect> obstacles{{225,148,60,210},{460,105,66,170},{350,425,150,44},{610,325,90,55}};
    Door exitDoor{{752,272,16,56}, 1, false, false};

    static Room create(int index) {
        Room r;
        if(index==1) {
            r.obstacles={{170,130,100,65},{365,135,50,230},{540,205,125,48},{180,410,145,55},{560,415,75,95}};
            r.exitDoor={{752,272,16,56}, 2, true, false};
        }
        return r;
    }
    bool canOccupy(Rect r) const {
        if(r.x<playable.x || r.y<playable.y || r.x+r.w>playable.x+playable.w || r.y+r.h>playable.y+playable.h) return false;
        for(const Rect& o:obstacles) if(overlaps(r,o)) return false;
        return true;
    }
    bool clearShot(Vec2 from,Vec2 to) const {
        for(const Rect& o:obstacles) if(segmentIntersects(o,from,to)) return false;
        return true;
    }
};

class Game {
public:
    Player player;
    Room room;
    Input input;
    GameState state=GameState::Playing;
    int roomIndex=0;
    int totalKeysRequired=2;
    std::array<std::vector<Enemy>,2> roomEnemies;
    std::array<std::vector<KeyItem>,2> roomKeys;
    std::vector<Projectile> projectiles;
    std::vector<SoundEvent> events;
    int score=0;

    Game(){ reset(); }
    std::vector<Enemy>& enemies(){ return roomEnemies[roomIndex]; }
    const std::vector<Enemy>& enemies() const { return roomEnemies[roomIndex]; }
    std::vector<KeyItem>& keys(){ return roomKeys[roomIndex]; }
    const std::vector<KeyItem>& keys() const { return roomKeys[roomIndex]; }

    void reset(){
        player=Player{};
        roomIndex=0;
        room=Room::create(0);
        input=Input{};
        state=GameState::Playing;
        score=0;
        spawnEnemies();
        spawnKeys();
        updateDoorState();
        projectiles.clear();
        events.clear();
    }

    void togglePause(){
        if(state==GameState::Playing) state=GameState::Paused;
        else if(state==GameState::Paused) state=GameState::Playing;
    }

    void enterRoom(int index){
        roomIndex=index;
        room=Room::create(index);
        player.position=index==0 ? Vec2{Width-84.0f,286.0f} : Vec2{48.0f,286.0f};
        updateDoorState();
        projectiles.clear();
    }

    void firePlayer(){
        Vec2 origin=center(player.bounds());
        projectiles.push_back({{origin.x+player.aim.x*20,origin.y+player.aim.y*20},
                              {player.aim.x*440,player.aim.y*440},2.0f,false,true,1});
        events.push_back(SoundEvent::Shoot);
    }

    void update(float dt){
        if(input.pausePressed){
            togglePause();
            input.pausePressed=false;
        }
        if((state==GameState::Defeat || state==GameState::Victory) && input.restartPressed){
            reset();
            return;
        }
        input.restartPressed=false;

        if(state!=GameState::Playing){
            input.firePressed=false;
            return;
        }

        dt=std::clamp(dt,0.0f,0.05f);
        player.aim=direction(center(player.bounds()),input.mouse);
        movePlayer(dt);
        checkKeyPickup();
        updateDoorState();
        checkDoorTransition();

        if(input.firePressed) firePlayer();
        input.firePressed=false;

        updateEnemies(dt);
        updateProjectiles(dt);

        if(player.health<=0 && state==GameState::Playing){
            state=GameState::Defeat;
            input.clearKeys();
            events.push_back(SoundEvent::Defeat);
        }
    }

private:
    static Enemy makeEnemy(Vec2 position, Enemy::Kind kind){
        Enemy e; e.position=position; e.kind=kind;
        if(kind==Enemy::Kind::Swift){ e.health=e.maxHealth=2; e.points=150; e.speed=105; e.attackInterval=1.0f; e.projectileSpeed=265; }
        return e;
    }

    void spawnEnemies(){
        const std::vector<std::pair<Vec2,Enemy::Kind>> layouts[2]={
            {{Vec2{350,160},Enemy::Kind::Slime},{Vec2{570,390},Enemy::Kind::Swift},{Vec2{620,180},Enemy::Kind::Slime}},
            {{Vec2{310,260},Enemy::Kind::Swift},{Vec2{690,390},Enemy::Kind::Slime},{Vec2{490,485},Enemy::Kind::Swift}}
        };
        for(int index=0;index<2;++index){
            roomEnemies[index].clear(); Room spawnRoom=Room::create(index);
            for(const auto& [position,kind]:layouts[index]){
                Enemy e=makeEnemy(position,kind);
                bool valid=spawnRoom.canOccupy(e.bounds()) && !(index==0 && overlaps(e.bounds(),player.bounds()));
                for(const Enemy& other:roomEnemies[index]) if(overlaps(e.bounds(),other.bounds())) valid=false;
                if(valid) roomEnemies[index].push_back(e);
            }
        }
    }

    void spawnKeys(){
        roomKeys[0]={{Vec2{680,120},false}};
        roomKeys[1]={{Vec2{680,490},false}};
    }

    void updateDoorState(){
        bool wasOpen=room.exitDoor.open;
        room.exitDoor.open=(player.keys>=room.exitDoor.requiredKeys);
        if(!wasOpen && room.exitDoor.open) events.push_back(SoundEvent::DoorOpen);
    }

    void checkKeyPickup(){
        for(KeyItem& k:keys()){
            if(!k.collected && overlaps(player.bounds(),k.bounds())){
                k.collected=true;
                player.keys+=1;
                events.push_back(SoundEvent::PickupKey);
            }
        }
    }

    void checkDoorTransition(){
        if(room.exitDoor.open && overlaps(player.bounds(),room.exitDoor.bounds)){
            if(room.exitDoor.isFinalExit){
                state=GameState::Victory;
                input.clearKeys();
                events.push_back(SoundEvent::Victory);
            } else if(roomIndex==0){
                enterRoom(1);
            }
        }
    }

    void movePlayer(float dt){
        float dx=float(input.right)-float(input.left),dy=float(input.down)-float(input.up);
        if(dx!=0 && dy!=0) dy=0;
        float remaining=PlayerSpeed*dt;
        while(remaining>0){
            float step=std::min(remaining,2.0f); remaining-=step;
            if(dx!=0){
                Rect candidate=player.bounds(); candidate.x+=dx*step;
                if(room.canOccupy(candidate)) player.position.x=candidate.x;
                else if(roomIndex==1 && dx<0 && candidate.x<room.playable.x && player.position.y>=270 && player.position.y<=330){
                    enterRoom(0);
                }
            }
            if(dy!=0){ Rect candidate=player.bounds(); candidate.y+=dy*step; if(room.canOccupy(candidate)) player.position.y=candidate.y; }
        }
    }

    void updateEnemies(float dt){
        for(Enemy& enemy:enemies()){
            if(!enemy.alive) continue;
            enemy.hitFlash=std::max(0.0f,enemy.hitFlash-dt);
            Vec2 target=center(player.bounds()),from=center(enemy.bounds());
            enemy.facing=direction(from,target);
            float gap=distance(from,target);
            if(gap>72 && gap<360){
                float step=enemy.speed*dt;
                Rect candidate=enemy.bounds(); candidate.x+=enemy.facing.x*step;
                if(room.canOccupy(candidate) && !overlaps(candidate,player.bounds())) enemy.position.x=candidate.x;
                candidate=enemy.bounds(); candidate.y+=enemy.facing.y*step;
                if(room.canOccupy(candidate) && !overlaps(candidate,player.bounds())) enemy.position.y=candidate.y;
            }
            enemy.shootTimer-=dt;
            from=center(enemy.bounds());
            if(enemy.shootTimer<=0 && gap<410 && room.clearShot(from,target)){
                enemy.facing=direction(from,target);
                projectiles.push_back({{from.x+enemy.facing.x*22,from.y+enemy.facing.y*22},
                    {enemy.facing.x*enemy.projectileSpeed,enemy.facing.y*enemy.projectileSpeed},2.5f,true,true,10});
                enemy.shootTimer=enemy.attackInterval;
            }
        }
    }

    void updateProjectiles(float dt){
        for(Projectile& shot:projectiles){
            shot.life-=dt;
            if(shot.life<=0){ shot.active=false; continue; }
            float travel=distance({0,0},{shot.velocity.x*dt,shot.velocity.y*dt});
            int steps=std::max(1,int(std::ceil(travel/3.0f)));
            for(int i=0;i<steps && shot.active;++i){
                shot.position.x+=shot.velocity.x*dt/steps;
                shot.position.y+=shot.velocity.y*dt/steps;
                Rect b=shot.bounds();
                if(!room.canOccupy(b)){ shot.active=false; break; }
                if(shot.hostile){
                    if(overlaps(b,player.bounds())){
                        player.setHealth(player.health-shot.damage);
                        shot.active=false;
                        events.push_back(SoundEvent::Hit);
                        break;
                    }
                } else {
                    for(Enemy& enemy:enemies()){
                        if(enemy.alive && overlaps(b,enemy.bounds())){
                            enemy.health-=shot.damage;
                            enemy.hitFlash=0.14f;
                            shot.active=false;
                            events.push_back(SoundEvent::Hit);
                            if(enemy.health<=0){
                                enemy.alive=false;
                                score+=enemy.points;
                            }
                            break;
                        }
                    }
                }
            }
        }
        projectiles.erase(std::remove_if(projectiles.begin(),projectiles.end(),[](const Projectile& p){ return !p.active; }),projectiles.end());
    }
};
}
