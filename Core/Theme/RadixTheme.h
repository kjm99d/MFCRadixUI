#pragma once

#include "../RadixTypes.h"
#include "RadixColors.h"
#include "RadixTokens.h"

namespace Radix
{
    // 테마 모드
    enum class ThemeMode
    {
        Light,
        Dark,
        System  // 시스템 설정 따름
    };

    // 컴포넌트별 스타일 정의를 위한 인터페이스 (ISP 원칙)
    class IComponentStyle
    {
    public:
        virtual ~IComponentStyle() = default;
        virtual Color GetBackgroundColor(ComponentState state) const = 0;
        virtual Color GetForegroundColor(ComponentState state) const = 0;
        virtual Color GetBorderColor(ComponentState state) const = 0;
    };

    // 테마 인터페이스 (DIP 원칙)
    class ITheme
    {
    public:
        virtual ~ITheme() = default;

        virtual ThemeMode GetMode() const = 0;
        virtual void SetMode(ThemeMode mode) = 0;

        // 색상
        virtual Color GetPrimaryColor() const = 0;
        virtual Color GetSecondaryColor() const = 0;
        virtual Color GetBackgroundColor() const = 0;
        virtual Color GetSurfaceColor() const = 0;
        virtual Color GetTextColor() const = 0;
        virtual Color GetTextSecondaryColor() const = 0;
        virtual Color GetBorderColor() const = 0;
        virtual Color GetAccentColor() const = 0;
        virtual Color GetSuccessColor() const = 0;
        virtual Color GetWarningColor() const = 0;
        virtual Color GetDangerColor() const = 0;

        // 글꼴
        virtual std::wstring GetFontFamily() const = 0;
        virtual float GetFontSize(Size size) const = 0;
    };

    // 기본 테마 구현
    class CRadixTheme : public ITheme
    {
    public:
        CRadixTheme();
        virtual ~CRadixTheme() = default;

        // ITheme 구현
        ThemeMode GetMode() const override { return m_mode; }
        void SetMode(ThemeMode mode) override;

        Color GetPrimaryColor() const override;
        Color GetSecondaryColor() const override;
        Color GetBackgroundColor() const override;
        Color GetSurfaceColor() const override;
        Color GetTextColor() const override;
        Color GetTextSecondaryColor() const override;
        Color GetBorderColor() const override;
        Color GetAccentColor() const override;
        Color GetSuccessColor() const override;
        Color GetWarningColor() const override;
        Color GetDangerColor() const override;

        std::wstring GetFontFamily() const override { return m_fontFamily; }
        float GetFontSize(Size size) const override;

        // 싱글톤 접근 (편의상)
        static CRadixTheme& GetDefault();

        // 커스터마이징
        void SetFontFamily(const std::wstring& fontFamily) { m_fontFamily = fontFamily; }
        void SetAccentColor(const Color& color) { m_accentColor = color; }

    private:
        ThemeMode m_mode;
        std::wstring m_fontFamily;
        Color m_accentColor;

        bool IsDarkMode() const;
    };

} // namespace Radix
