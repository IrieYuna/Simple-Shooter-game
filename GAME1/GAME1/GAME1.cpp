#include <iostream>
#include <algorithm>
#include <Windows.h>
#include <vector>
#include "Level.h"
#include <conio.h>
#include "SingleProjectile.h"
#include "Player.h"
#include "FireBall.h"
#include "WeaponPickupTile.h"
#include "MultiFireBall.h"
#include "MultiShot.h"
#include "Enemy.h"

using namespace std;

#define dl double
#define FOR(i,k,n) for(i=k;i<n;i++)


int BinarySearch(int* a, int low, int high, int find) {

    if (find > a[high] || find < a[low]) return -1;

    int mid = (low + high) / 2;

    if (a[low] == find) return low; if (a[high] == find) return high;
    if (low >= high && (a[low] != find || a[high] != find)) return -1;
    
    if (a[mid] == find) return mid;

    if (find < a[mid]) return BinarySearch(a, low, mid, find);
    else if (find>a[mid]) return BinarySearch(a, mid, high, find);

    return -2;
}

namespace SHOOT {

    class BasicTile :public ITile {
    private:
        char character;
        bool canEnter;
    public:
        BasicTile(char ch, bool canEnter) : character(ch), canEnter(canEnter) {}
        virtual char GetCharacter() const { return character; };
        virtual bool CanEnter(IENTITY& entity) { return canEnter; };
        virtual void Enter(IENTITY& entity) {}
    };

    class BasicEntity :public IENTITY {
    private: 
        char ch;
        Position pos;
    public:
        BasicEntity(char c) : ch(c), pos(0, 0) {}

        virtual char GetCharacter() const { return ch; }
        virtual const Position& GetPosition() const { return pos; };
        virtual void SetPosition(const Position& posi) { pos = posi; };
        virtual void Collide(IENTITY& entity) {};
        virtual void Update() {}
    };
}

using namespace SHOOT;

int main() {
    
    Level l(50, 20);
    BasicTile empty(' ', true);
    BasicTile wall('#', false);
    WeaponPickupTile weapon1('%', new MultiFireBall(l, 20, '~'));
    WeaponPickupTile wp2('^', new MultiShot(l, 20, '*'));
    Enemy* e1 = new Enemy('Z', l, 50);
    Enemy* e2 = new Enemy('X', l, 50);

    l.SetTiles(empty, Position(0,0), Position(49,19));
   
    l.SetTiles(wall, Position(0, 0), Position(0, 19));
    l.SetTiles(wall, Position(0, 0), Position(49, 0));
    l.SetTiles(wall, Position(0, 19), Position(49, 19));
    l.SetTiles(wall, Position(49, 0), Position(49, 19));
    l.SetTiles(wall, Position(7, 7), Position(9, 9));
    l.SetTile(weapon1, Position(12, 12));
    l.SetTile(wp2, Position(17, 17));



    Player* player = new Player('A', l, 100);
    player->SetWeapon(new FireBall(l, 10, '*'));

    l.SetEntity(player, Position(5, 5));
    l.SetEntity(e1, Position(30, 10));
    l.SetEntity(e2, Position(20, 15));
    
    l.RenderAll();
    
    char input = '\0';

    auto lastTime = timeGetTime();

    bool str = false;

    while (input != 27) {

        if (l.HasLevelEnded()) {
            cout << "o7" << endl;
            return 0;
        }

        auto Elapsed = timeGetTime() - lastTime;

        if (Elapsed > 33.3) {
            lastTime = timeGetTime();
            l.Update();
        }

        if (_kbhit())
        {
            input = _getch();

            const Position& pos = player->GetPosition();

            if (input == 'w') {
                player->Move(Position::North); str = true;
            }
            else if (input == 'a') {
                player->Move(Position::West); str = true;
            }
            else if (input == 's') {
                player->Move(Position::South); str = true;
            }
            else if (input == 'd') {
                player->Move(Position::East); str = true;
            }
            else if (input == ' ' && str == true)
                player->FireProjectile();
            else if (input == 'x') return 0;

        }

    }
    
    cin.get();
    return 0;
}
