#include <Windows.h>
#include "Player.h"

int main()
{
    Player player;

    // =====================
    // 初期化
    // =====================
    player.Init();


    // =====================
    // ゲームループ
    // =====================
    bool gameLoop = true;

    while (gameLoop)
    {
        // 更新
        player.Update();



        // 仮：終了条件
        // ESCキーなどでfalseにする
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
        {
            gameLoop = false;
        }
    }


    // Playerがスコープを抜けると
    // デストラクタが呼ばれる

    return 0;
}