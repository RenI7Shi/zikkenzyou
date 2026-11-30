#pragma once
#include <string>
#include <vector>

class Inspector
{
private:
    enum class Type { Header, Float, Int, Text };

    struct Field
    {
        Type        type;
        std::string label;
        float* f = nullptr;   // Float用
        int* i = nullptr;   // Int用
        float       step = 0.0f;   // 1回で変わる量
        float       minV = 0.0f;
        float       maxV = 0.0f;
        std::string text;          // Text用
    };

    std::vector<Field> m_Fields;
    int  m_Selected = 0;
    bool m_PrevUp = false;
    bool m_PrevDown = false;

public:
    void Begin();   // 毎フレーム最初に呼ぶ
    void End();     // 入力処理と描画

    void Header(const std::string& label);
    void Float(const std::string& label, float* value, float step, float minV, float maxV);
    void Int(const std::string& label, int* value, int step, int minV, int maxV);
    void Text(const std::string& label, const std::string& text);
};