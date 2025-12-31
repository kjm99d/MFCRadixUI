#pragma once

#include "../RadixTypes.h"

namespace Radix
{
    // Radix UI 색상 팔레트 (Radix Colors 기반)
    // https://www.radix-ui.com/colors
    namespace Colors
    {
        // Gray Scale
        namespace Gray
        {
            const Color Gray1 = Color::FromHex(L"#fcfcfc");
            const Color Gray2 = Color::FromHex(L"#f9f9f9");
            const Color Gray3 = Color::FromHex(L"#f0f0f0");
            const Color Gray4 = Color::FromHex(L"#e8e8e8");
            const Color Gray5 = Color::FromHex(L"#e0e0e0");
            const Color Gray6 = Color::FromHex(L"#d9d9d9");
            const Color Gray7 = Color::FromHex(L"#cecece");
            const Color Gray8 = Color::FromHex(L"#bbbbbb");
            const Color Gray9 = Color::FromHex(L"#8d8d8d");
            const Color Gray10 = Color::FromHex(L"#838383");
            const Color Gray11 = Color::FromHex(L"#646464");
            const Color Gray12 = Color::FromHex(L"#202020");
        }

        // Blue
        namespace Blue
        {
            const Color Blue1 = Color::FromHex(L"#fbfdff");
            const Color Blue2 = Color::FromHex(L"#f4faff");
            const Color Blue3 = Color::FromHex(L"#e6f4fe");
            const Color Blue4 = Color::FromHex(L"#d5efff");
            const Color Blue5 = Color::FromHex(L"#c2e5ff");
            const Color Blue6 = Color::FromHex(L"#acd8fc");
            const Color Blue7 = Color::FromHex(L"#8ec8f6");
            const Color Blue8 = Color::FromHex(L"#5eb1ef");
            const Color Blue9 = Color::FromHex(L"#0090ff");
            const Color Blue10 = Color::FromHex(L"#0588f0");
            const Color Blue11 = Color::FromHex(L"#0d74ce");
            const Color Blue12 = Color::FromHex(L"#113264");
        }

        // Green
        namespace Green
        {
            const Color Green1 = Color::FromHex(L"#fbfefc");
            const Color Green2 = Color::FromHex(L"#f4fbf6");
            const Color Green3 = Color::FromHex(L"#e6f6eb");
            const Color Green4 = Color::FromHex(L"#d6f1df");
            const Color Green5 = Color::FromHex(L"#c4e8d1");
            const Color Green6 = Color::FromHex(L"#adddc0");
            const Color Green7 = Color::FromHex(L"#8eceaa");
            const Color Green8 = Color::FromHex(L"#5bb98b");
            const Color Green9 = Color::FromHex(L"#30a46c");
            const Color Green10 = Color::FromHex(L"#2b9a66");
            const Color Green11 = Color::FromHex(L"#218358");
            const Color Green12 = Color::FromHex(L"#193b2d");
        }

        // Red
        namespace Red
        {
            const Color Red1 = Color::FromHex(L"#fffcfc");
            const Color Red2 = Color::FromHex(L"#fff7f7");
            const Color Red3 = Color::FromHex(L"#feebec");
            const Color Red4 = Color::FromHex(L"#ffdbdc");
            const Color Red5 = Color::FromHex(L"#ffcdce");
            const Color Red6 = Color::FromHex(L"#fdbdbe");
            const Color Red7 = Color::FromHex(L"#f4a9aa");
            const Color Red8 = Color::FromHex(L"#eb8e90");
            const Color Red9 = Color::FromHex(L"#e5484d");
            const Color Red10 = Color::FromHex(L"#dc3e42");
            const Color Red11 = Color::FromHex(L"#ce2c31");
            const Color Red12 = Color::FromHex(L"#641723");
        }

        // Yellow
        namespace Yellow
        {
            const Color Yellow1 = Color::FromHex(L"#fdfdf9");
            const Color Yellow2 = Color::FromHex(L"#fefce9");
            const Color Yellow3 = Color::FromHex(L"#fffab8");
            const Color Yellow4 = Color::FromHex(L"#fff394");
            const Color Yellow5 = Color::FromHex(L"#ffe770");
            const Color Yellow6 = Color::FromHex(L"#f3d768");
            const Color Yellow7 = Color::FromHex(L"#e4c767");
            const Color Yellow8 = Color::FromHex(L"#d5ae39");
            const Color Yellow9 = Color::FromHex(L"#ffe629");
            const Color Yellow10 = Color::FromHex(L"#ffdc00");
            const Color Yellow11 = Color::FromHex(L"#9e6c00");
            const Color Yellow12 = Color::FromHex(L"#473b1f");
        }

        // Orange
        namespace Orange
        {
            const Color Orange1 = Color::FromHex(L"#fefcfb");
            const Color Orange2 = Color::FromHex(L"#fff7ed");
            const Color Orange3 = Color::FromHex(L"#ffefd6");
            const Color Orange4 = Color::FromHex(L"#ffdfb5");
            const Color Orange5 = Color::FromHex(L"#ffd19a");
            const Color Orange6 = Color::FromHex(L"#ffc182");
            const Color Orange7 = Color::FromHex(L"#f5ae73");
            const Color Orange8 = Color::FromHex(L"#ec9455");
            const Color Orange9 = Color::FromHex(L"#f76b15");
            const Color Orange10 = Color::FromHex(L"#ef5f00");
            const Color Orange11 = Color::FromHex(L"#cc4e00");
            const Color Orange12 = Color::FromHex(L"#582d1d");
        }

        // Dark Theme Gray
        namespace GrayDark
        {
            const Color Gray1 = Color::FromHex(L"#111111");
            const Color Gray2 = Color::FromHex(L"#191919");
            const Color Gray3 = Color::FromHex(L"#222222");
            const Color Gray4 = Color::FromHex(L"#2a2a2a");
            const Color Gray5 = Color::FromHex(L"#313131");
            const Color Gray6 = Color::FromHex(L"#3a3a3a");
            const Color Gray7 = Color::FromHex(L"#484848");
            const Color Gray8 = Color::FromHex(L"#606060");
            const Color Gray9 = Color::FromHex(L"#6e6e6e");
            const Color Gray10 = Color::FromHex(L"#7b7b7b");
            const Color Gray11 = Color::FromHex(L"#b4b4b4");
            const Color Gray12 = Color::FromHex(L"#eeeeee");
        }

        // 공용 색상
        const Color White = Color::FromHex(L"#ffffff");
        const Color Black = Color::FromHex(L"#000000");
        const Color Transparent = Color(0.0f, 0.0f, 0.0f, 0.0f);

    } // namespace Colors

} // namespace Radix
