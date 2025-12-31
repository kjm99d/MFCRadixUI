#include "pch.h"
#include "RadixTheme.h"

namespace Radix
{
    CRadixTheme::CRadixTheme()
        : m_mode(ThemeMode::Light)
        , m_fontFamily(L"Segoe UI")
        , m_accentColor(Colors::Blue::Blue9)
    {
    }

    CRadixTheme& CRadixTheme::GetDefault()
    {
        static CRadixTheme defaultTheme;
        return defaultTheme;
    }

    void CRadixTheme::SetMode(ThemeMode mode)
    {
        m_mode = mode;
    }

    bool CRadixTheme::IsDarkMode() const
    {
        if (m_mode == ThemeMode::Dark)
            return true;

        if (m_mode == ThemeMode::System)
        {
            // 시스템 다크 모드 확인 (Windows 10 1809+)
            HKEY hKey;
            if (RegOpenKeyExW(
                HKEY_CURRENT_USER,
                L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                0, KEY_READ, &hKey) == ERROR_SUCCESS)
            {
                DWORD value = 1;
                DWORD size = sizeof(DWORD);
                RegQueryValueExW(hKey, L"AppsUseLightTheme", nullptr, nullptr,
                    reinterpret_cast<LPBYTE>(&value), &size);
                RegCloseKey(hKey);
                return value == 0;
            }
        }

        return false;
    }

    Color CRadixTheme::GetPrimaryColor() const
    {
        return m_accentColor;
    }

    Color CRadixTheme::GetSecondaryColor() const
    {
        return IsDarkMode() ? Colors::GrayDark::Gray9 : Colors::Gray::Gray9;
    }

    Color CRadixTheme::GetBackgroundColor() const
    {
        return IsDarkMode() ? Colors::GrayDark::Gray1 : Colors::White;
    }

    Color CRadixTheme::GetSurfaceColor() const
    {
        return IsDarkMode() ? Colors::GrayDark::Gray2 : Colors::Gray::Gray1;
    }

    Color CRadixTheme::GetTextColor() const
    {
        return IsDarkMode() ? Colors::GrayDark::Gray12 : Colors::Gray::Gray12;
    }

    Color CRadixTheme::GetTextSecondaryColor() const
    {
        return IsDarkMode() ? Colors::GrayDark::Gray11 : Colors::Gray::Gray11;
    }

    Color CRadixTheme::GetBorderColor() const
    {
        return IsDarkMode() ? Colors::GrayDark::Gray6 : Colors::Gray::Gray6;
    }

    Color CRadixTheme::GetAccentColor() const
    {
        return m_accentColor;
    }

    Color CRadixTheme::GetSuccessColor() const
    {
        return Colors::Green::Green9;
    }

    Color CRadixTheme::GetWarningColor() const
    {
        return Colors::Orange::Orange9;
    }

    Color CRadixTheme::GetDangerColor() const
    {
        return Colors::Red::Red9;
    }

    float CRadixTheme::GetFontSize(Size size) const
    {
        switch (size)
        {
        case Size::Small:
            return Tokens::FontSize::SM;
        case Size::Large:
            return Tokens::FontSize::LG;
        case Size::Medium:
        default:
            return Tokens::FontSize::MD;
        }
    }

} // namespace Radix
