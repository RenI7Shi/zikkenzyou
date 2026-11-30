#include <Windows.h>
#include "Player.h"
#include "Inspector.h"   // ★追加

int main()
{
    Player player;
    player.Init();

    Inspector inspector;   // ★追加

    bool gameLoop = true;
    while (gameLoop)
    {
        player.Update();

        // ★インスペクター
        inspector.Begin();
        player.DrawInspector(inspector);
        inspector.End();

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
        {
            gameLoop = false;
        }

        Sleep(16);   // ★約60FPS。これがないと一瞬で値が飛ぶ
    }
    return 0;
}