#pragma once

#include <d2d1.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <functional>
#include <string>
#include <vector>
#include <memory>
#include <map>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "windowscodecs.lib")

using Microsoft::WRL::ComPtr;

namespace Radix
{
    // 방향
    enum class Orientation
    {
        Horizontal,
        Vertical
    };

    // 정렬
    enum class Alignment
    {
        Start,
        Center,
        End,
        Stretch
    };

    // 컴포넌트 상태
    enum class ComponentState
    {
        Normal,
        Hovered,
        Pressed,
        Focused,
        Disabled
    };

    // 크기
    enum class Size
    {
        Small,
        Medium,
        Large
    };

    // 색상 변형
    enum class Variant
    {
        Default,
        Primary,
        Secondary,
        Success,
        Warning,
        Danger
    };

    // 여백/패딩
    struct Thickness
    {
        float Left;
        float Top;
        float Right;
        float Bottom;

        Thickness() : Left(0), Top(0), Right(0), Bottom(0) {}
        Thickness(float all) : Left(all), Top(all), Right(all), Bottom(all) {}
        Thickness(float horizontal, float vertical)
            : Left(horizontal), Top(vertical), Right(horizontal), Bottom(vertical) {}
        Thickness(float left, float top, float right, float bottom)
            : Left(left), Top(top), Right(right), Bottom(bottom) {}
    };

    // 모서리 반경
    struct CornerRadius
    {
        float TopLeft;
        float TopRight;
        float BottomRight;
        float BottomLeft;

        CornerRadius() : TopLeft(0), TopRight(0), BottomRight(0), BottomLeft(0) {}
        CornerRadius(float all) : TopLeft(all), TopRight(all), BottomRight(all), BottomLeft(all) {}
        CornerRadius(float topLeft, float topRight, float bottomRight, float bottomLeft)
            : TopLeft(topLeft), TopRight(topRight), BottomRight(bottomRight), BottomLeft(bottomLeft) {}
    };

    // 색상 (RGBA)
    struct Color
    {
        float R, G, B, A;

        Color() : R(0), G(0), B(0), A(1.0f) {}
        Color(float r, float g, float b, float a = 1.0f) : R(r), G(g), B(b), A(a) {}

        // 0-255 정수값으로부터 생성
        static Color FromRGB(int r, int g, int b, int a = 255)
        {
            return Color(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
        }

        // HEX 문자열로부터 생성 (#RRGGBB 또는 #RRGGBBAA)
        static Color FromHex(const std::wstring& hex)
        {
            std::wstring h = hex;
            if (h[0] == L'#') h = h.substr(1);

            int r = 0, g = 0, b = 0, a = 255;
            if (h.length() >= 6)
            {
                r = std::stoi(h.substr(0, 2), nullptr, 16);
                g = std::stoi(h.substr(2, 2), nullptr, 16);
                b = std::stoi(h.substr(4, 2), nullptr, 16);
            }
            if (h.length() >= 8)
            {
                a = std::stoi(h.substr(6, 2), nullptr, 16);
            }
            return FromRGB(r, g, b, a);
        }

        D2D1_COLOR_F ToD2DColor() const
        {
            return D2D1::ColorF(R, G, B, A);
        }

        Color WithAlpha(float alpha) const
        {
            return Color(R, G, B, alpha);
        }

        Color Darken(float amount) const
        {
            float factor = 1.0f - amount;
            return Color(R * factor, G * factor, B * factor, A);
        }

        Color Lighten(float amount) const
        {
            return Color(
                R + (1.0f - R) * amount,
                G + (1.0f - G) * amount,
                B + (1.0f - B) * amount,
                A);
        }
    };

    // 이벤트 인자 기본 클래스
    struct EventArgs
    {
        bool Handled = false;
    };

    // 마우스 이벤트 인자
    struct MouseEventArgs : EventArgs
    {
        int X;
        int Y;
        bool LeftButton;
        bool RightButton;
        bool MiddleButton;
    };

    // 키보드 이벤트 인자
    struct KeyEventArgs : EventArgs
    {
        UINT KeyCode;
        bool Shift;
        bool Control;
        bool Alt;
    };

    // 값 변경 이벤트 인자
    template<typename T>
    struct ValueChangedEventArgs : EventArgs
    {
        T OldValue;
        T NewValue;
    };

    // 이벤트 핸들러 타입
    template<typename TArgs>
    using EventHandler = std::function<void(TArgs&)>;

} // namespace Radix
