#pragma once

#include "../RadixTypes.h"

namespace Radix
{
    // 디자인 토큰 - 일관된 스타일 값 정의
    namespace Tokens
    {
        // 간격 (Spacing)
        namespace Space
        {
            constexpr float None = 0.0f;
            constexpr float XXS = 2.0f;
            constexpr float XS = 4.0f;
            constexpr float SM = 8.0f;
            constexpr float MD = 12.0f;
            constexpr float LG = 16.0f;
            constexpr float XL = 24.0f;
            constexpr float XXL = 32.0f;
            constexpr float XXXL = 48.0f;
        }

        // 글꼴 크기 (Font Size)
        namespace FontSize
        {
            constexpr float XS = 10.0f;
            constexpr float SM = 12.0f;
            constexpr float MD = 14.0f;
            constexpr float LG = 16.0f;
            constexpr float XL = 18.0f;
            constexpr float XXL = 24.0f;
            constexpr float XXXL = 32.0f;
        }

        // 글꼴 두께 (Font Weight) - DirectWrite 값
        namespace FontWeight
        {
            constexpr DWRITE_FONT_WEIGHT Thin = DWRITE_FONT_WEIGHT_THIN;
            constexpr DWRITE_FONT_WEIGHT Light = DWRITE_FONT_WEIGHT_LIGHT;
            constexpr DWRITE_FONT_WEIGHT Normal = DWRITE_FONT_WEIGHT_NORMAL;
            constexpr DWRITE_FONT_WEIGHT Regular = DWRITE_FONT_WEIGHT_REGULAR;
            constexpr DWRITE_FONT_WEIGHT Medium = DWRITE_FONT_WEIGHT_MEDIUM;
            constexpr DWRITE_FONT_WEIGHT SemiBold = DWRITE_FONT_WEIGHT_SEMI_BOLD;
            constexpr DWRITE_FONT_WEIGHT Bold = DWRITE_FONT_WEIGHT_BOLD;
        }

        // 모서리 반경 (Border Radius)
        namespace Radius
        {
            constexpr float None = 0.0f;
            constexpr float SM = 2.0f;
            constexpr float MD = 4.0f;
            constexpr float LG = 6.0f;
            constexpr float XL = 8.0f;
            constexpr float XXL = 12.0f;
            constexpr float Full = 9999.0f;  // 완전 원형
        }

        // 테두리 두께 (Border Width)
        namespace BorderWidth
        {
            constexpr float None = 0.0f;
            constexpr float Thin = 1.0f;
            constexpr float Medium = 2.0f;
            constexpr float Thick = 3.0f;
        }

        // 그림자/블러 (Shadow) - 향후 효과용
        namespace Shadow
        {
            constexpr float None = 0.0f;
            constexpr float SM = 2.0f;
            constexpr float MD = 4.0f;
            constexpr float LG = 8.0f;
            constexpr float XL = 16.0f;
        }

        // 애니메이션 지속 시간 (ms)
        namespace Duration
        {
            constexpr int Instant = 0;
            constexpr int Fast = 100;
            constexpr int Normal = 200;
            constexpr int Slow = 300;
            constexpr int Slower = 500;
        }

        // 투명도
        namespace Opacity
        {
            constexpr float Transparent = 0.0f;
            constexpr float Disabled = 0.5f;
            constexpr float Hover = 0.8f;
            constexpr float Active = 0.9f;
            constexpr float Opaque = 1.0f;
        }

        // 크기 (컴포넌트 높이)
        namespace Height
        {
            constexpr float XS = 24.0f;
            constexpr float SM = 28.0f;
            constexpr float MD = 32.0f;
            constexpr float LG = 40.0f;
            constexpr float XL = 48.0f;
        }

        // 아이콘 크기
        namespace IconSize
        {
            constexpr float XS = 12.0f;
            constexpr float SM = 14.0f;
            constexpr float MD = 16.0f;
            constexpr float LG = 20.0f;
            constexpr float XL = 24.0f;
        }

    } // namespace Tokens

} // namespace Radix
