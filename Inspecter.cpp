#include "Inspector.h"
#include <Windows.h>
#include <cstdio>
#include <algorithm>

void Inspector::Begin()
{
    m_Fields.clear();   // 毎フレーム作り直す
}

void Inspector::Header(const std::string& label)
{
    Field f;
    f.type = Type::Header;
    f.label = label;
    m_Fields.push_back(f);
}

void Inspector::Float(const std::string& label, float* value, float step, float minV, float maxV)
{
    Field f;
    f.type = Type::Float;
    f.label = label;
    f.f = value;
    f.step = step;
    f.minV = minV;
    f.maxV = maxV;
    m_Fields.push_back(f);
}

void Inspector::Int(const std::string& label, int* value, int step, int minV, int maxV)
{
    Field f;
    f.type = Type::Int;
    f.label = label;
    f.i = value;
    f.step = (float)step;
    f.minV = (float)minV;
    f.maxV = (float)maxV;
    m_Fields.push_back(f);
}

void Inspector::Text(const std::string& label, const std::string& text)
{
    Field f;
    f.type = Type::Text;
    f.label = label;
    f.text = text;
    m_Fields.push_back(f);
}

void Inspector::End()
{
    // ===== 編集できる項目(Float/Int)の番号を集める =====
    std::vector<int> editable;
    for (int n = 0; n < (int)m_Fields.size(); n++)
    {
        if (m_Fields[n].type == Type::Float || m_Fields[n].type == Type::Int)
        {
            editable.push_back(n);
        }
    }

    // ===== 入力 =====
    bool up = (GetAsyncKeyState('W') & 0x8000) != 0;
    bool down = (GetAsyncKeyState('S') & 0x8000) != 0;

    int selectedIndex = -1;

    if (!editable.empty())
    {
        // 押した瞬間だけ選択を移動
        if (up && !m_PrevUp)     m_Selected--;
        if (down && !m_PrevDown) m_Selected++;
        m_Selected = std::clamp(m_Selected, 0, (int)editable.size() - 1);

        selectedIndex = editable[m_Selected];
        Field& f = m_Fields[selectedIndex];

        // 押している間は値を変え続ける
        int dir = 0;
        if (GetAsyncKeyState('D') & 0x8000) dir = 1;
        if (GetAsyncKeyState('A') & 0x8000) dir = -1;

        if (dir != 0)
        {
            if (f.type == Type::Float)
            {
                *f.f = std::clamp(*f.f + f.step * dir, f.minV, f.maxV);
            }
            else
            {
                *f.i = std::clamp(*f.i + (int)f.step * dir, (int)f.minV, (int)f.maxV);
            }
        }
    }

    m_PrevUp = up;
    m_PrevDown = down;

    // ===== 描画 =====
    // 画面を消さずに左上から上書きする（system("cls")だとチカチカする）
    COORD top = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), top);

    printf("===== Inspector =====  [W/S]Select [A/D]Change\n");

    for (int n = 0; n < (int)m_Fields.size(); n++)
    {
        const Field& f = m_Fields[n];
        const char* mark = (n == selectedIndex) ? ">" : " ";

        switch (f.type)
        {
        case Type::Header:
            printf("[%s]%-30s\n", f.label.c_str(), "");
            break;
        case Type::Float:
            printf("%s  %-14s: %8.2f%-10s\n", mark, f.label.c_str(), *f.f, "");
            break;
        case Type::Int:
            printf("%s  %-14s: %8d%-10s\n", mark, f.label.c_str(), *f.i, "");
            break;
        case Type::Text:
            printf("   %-14s: %-20s\n", f.label.c_str(), f.text.c_str());
            break;
        }
    }
}