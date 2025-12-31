#include "pch.h"
#include "RadixPasswordField.h"

namespace Radix
{
    // ==================== CRadixPasswordInput ====================
    IMPLEMENT_DYNAMIC(CRadixPasswordInput, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPasswordInput, CRadixComponent)
        ON_WM_SETFOCUS()
        ON_WM_KILLFOCUS()
        ON_WM_CHAR()
        ON_WM_KEYDOWN()
    END_MESSAGE_MAP()

    CRadixPasswordInput::CRadixPasswordInput()
        : m_bVisible(false)
        , m_autoComplete(L"current-password")
        , m_caretPosition(0)
        , m_pPasswordField(nullptr)
    {
        m_bFocusable = true;
    }

    void CRadixPasswordInput::SetValue(const std::wstring& value)
    {
        if (m_value != value)
        {
            std::wstring oldValue = m_value;
            m_value = value;
            m_caretPosition = static_cast<int>(value.length());
            InvalidateVisual();

            if (m_onValueChangeHandler)
            {
                ValueChangedEventArgs<std::wstring> args;
                args.OldValue = oldValue;
                args.NewValue = m_value;
                m_onValueChangeHandler(args);
            }
        }
    }

    void CRadixPasswordInput::SetPlaceholder(const std::wstring& placeholder)
    {
        if (m_placeholder != placeholder)
        {
            m_placeholder = placeholder;
            InvalidateVisual();
        }
    }

    void CRadixPasswordInput::SetVisible(bool visible)
    {
        if (m_bVisible != visible)
        {
            m_bVisible = visible;
            InvalidateVisual();
        }
    }

    Color CRadixPasswordInput::GetBorderColor() const
    {
        if (m_bFocused)
        {
            return m_pTheme ? m_pTheme->GetAccentColor() : Colors::Blue::Blue8;
        }
        if (m_bHovered)
        {
            return Colors::Gray::Gray8;
        }
        return Colors::Gray::Gray6;
    }

    std::wstring CRadixPasswordInput::GetDisplayText() const
    {
        if (m_bVisible)
        {
            return m_value;
        }
        else
        {
            // 비밀번호 마스킹 (bullet)
            return std::wstring(m_value.length(), L'\x2022');
        }
    }

    HRESULT CRadixPasswordInput::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (FAILED(hr)) return hr;

        if (!m_pTextFormat)
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                L"Segoe UI", 14.0f,
                DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.ReleaseAndGetAddressOf());

            if (SUCCEEDED(hr) && m_pTextFormat)
            {
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }

        return hr;
    }

    void CRadixPasswordInput::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixPasswordInput::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width - 40.0f, 36.0f); // 토글 버튼 공간 제외
    }

    void CRadixPasswordInput::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 왼쪽 모서리만 둥글게 (토글 버튼과 연결)
        float radius = 4.0f;

        // 배경
        Color bgColor = Colors::White;
        ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
        if (pBgBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(bounds, radius, radius);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBgBrush);
        }

        // 테두리
        Color borderColor = GetBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(bounds, radius, radius);
            pRenderTarget->DrawRoundedRectangle(roundedRect, pBorderBrush, 1.0f);
        }
    }

    void CRadixPasswordInput::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        D2D1_RECT_F textBounds = D2D1::RectF(
            bounds.left + 12.0f,
            bounds.top,
            bounds.right - 8.0f,
            bounds.bottom);

        if (!m_pTextFormat) return;

        if (m_value.empty() && !m_placeholder.empty() && !m_bFocused)
        {
            // 플레이스홀더 표시
            Color placeholderColor = Colors::Gray::Gray9;
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(placeholderColor);
            if (pBrush)
            {
                pRenderTarget->DrawText(
                    m_placeholder.c_str(),
                    static_cast<UINT32>(m_placeholder.length()),
                    m_pTextFormat.Get(),
                    textBounds,
                    pBrush);
            }
        }
        else
        {
            // 값 표시 (마스킹 또는 평문)
            std::wstring displayText = GetDisplayText();
            Color textColor = m_pTheme ? m_pTheme->GetTextColor() : Colors::Gray::Gray12;
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
            if (pBrush)
            {
                pRenderTarget->DrawText(
                    displayText.c_str(),
                    static_cast<UINT32>(displayText.length()),
                    m_pTextFormat.Get(),
                    textBounds,
                    pBrush);
            }
        }
    }

    void CRadixPasswordInput::OnSetFocus(CWnd* pOldWnd)
    {
        CRadixComponent::OnSetFocus(pOldWnd);
    }

    void CRadixPasswordInput::OnKillFocus(CWnd* pNewWnd)
    {
        CRadixComponent::OnKillFocus(pNewWnd);
    }

    void CRadixPasswordInput::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        if (nChar == VK_BACK)
        {
            // Backspace
            if (!m_value.empty() && m_caretPosition > 0)
            {
                m_value.erase(m_caretPosition - 1, 1);
                m_caretPosition--;
                InvalidateVisual();

                if (m_onValueChangeHandler)
                {
                    ValueChangedEventArgs<std::wstring> args;
                    args.NewValue = m_value;
                    m_onValueChangeHandler(args);
                }
            }
        }
        else if (nChar >= 32 && nChar != 127) // 인쇄 가능한 문자
        {
            m_value.insert(m_caretPosition, 1, static_cast<wchar_t>(nChar));
            m_caretPosition++;
            InvalidateVisual();

            if (m_onValueChangeHandler)
            {
                ValueChangedEventArgs<std::wstring> args;
                args.NewValue = m_value;
                m_onValueChangeHandler(args);
            }
        }

        CRadixComponent::OnChar(nChar, nRepCnt, nFlags);
    }

    void CRadixPasswordInput::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        switch (nChar)
        {
        case VK_LEFT:
            if (m_caretPosition > 0)
            {
                m_caretPosition--;
                InvalidateVisual();
            }
            break;
        case VK_RIGHT:
            if (m_caretPosition < static_cast<int>(m_value.length()))
            {
                m_caretPosition++;
                InvalidateVisual();
            }
            break;
        case VK_HOME:
            m_caretPosition = 0;
            InvalidateVisual();
            break;
        case VK_END:
            m_caretPosition = static_cast<int>(m_value.length());
            InvalidateVisual();
            break;
        case VK_DELETE:
            if (m_caretPosition < static_cast<int>(m_value.length()))
            {
                m_value.erase(m_caretPosition, 1);
                InvalidateVisual();
            }
            break;
        }

        CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
    }

    // ==================== CRadixPasswordToggle ====================
    IMPLEMENT_DYNAMIC(CRadixPasswordToggle, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPasswordToggle, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixPasswordToggle::CRadixPasswordToggle()
        : m_pPasswordField(nullptr)
    {
        m_bFocusable = true;
    }

    D2D1_SIZE_F CRadixPasswordToggle::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(40.0f, 36.0f);
    }

    void CRadixPasswordToggle::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 배경
        Color bgColor = m_bHovered ? Colors::Gray::Gray3 : Colors::Gray::Gray2;
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
        if (pBrush)
        {
            float radius = 4.0f;
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(bounds, radius, radius);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
        }

        // 테두리
        Color borderColor = Colors::Gray::Gray6;
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            float radius = 4.0f;
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(bounds, radius, radius);
            pRenderTarget->DrawRoundedRectangle(roundedRect, pBorderBrush, 1.0f);
        }
    }

    void CRadixPasswordToggle::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_pPasswordField) return;

        D2D1_RECT_F bounds = GetBounds();
        DrawEyeIcon(pRenderTarget, bounds, m_pPasswordField->IsVisible());
    }

    void CRadixPasswordToggle::DrawEyeIcon(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& bounds, bool visible)
    {
        float cx = (bounds.left + bounds.right) / 2.0f;
        float cy = (bounds.top + bounds.bottom) / 2.0f;
        float eyeWidth = 16.0f;
        float eyeHeight = 10.0f;

        Color iconColor = Colors::Gray::Gray11;
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(iconColor);
        if (!pBrush) return;

        // 눈 모양 (타원)
        D2D1_ELLIPSE eyeEllipse = D2D1::Ellipse(
            D2D1::Point2F(cx, cy),
            eyeWidth / 2.0f,
            eyeHeight / 2.0f);
        pRenderTarget->DrawEllipse(eyeEllipse, pBrush, 1.5f);

        // 동공
        D2D1_ELLIPSE pupilEllipse = D2D1::Ellipse(
            D2D1::Point2F(cx, cy),
            3.0f,
            3.0f);
        pRenderTarget->FillEllipse(pupilEllipse, pBrush);

        // 숨김 상태일 때 사선 그리기
        if (!visible)
        {
            pRenderTarget->DrawLine(
                D2D1::Point2F(cx - 10.0f, cy + 8.0f),
                D2D1::Point2F(cx + 10.0f, cy - 8.0f),
                pBrush,
                2.0f);
        }
    }

    void CRadixPasswordToggle::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        CRect rc;
        GetClientRect(&rc);
        if (rc.PtInRect(point) && m_pPasswordField)
        {
            m_pPasswordField->ToggleVisibility();

            // 포커스를 입력 필드로 반환
            if (auto* pInput = m_pPasswordField->GetInput())
            {
                pInput->SetFocus();
            }
        }
    }

    // ==================== CRadixPasswordIcon ====================
    IMPLEMENT_DYNAMIC(CRadixPasswordIcon, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPasswordIcon, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixPasswordIcon::CRadixPasswordIcon()
        : m_visibleIcon(L"O")
        , m_hiddenIcon(L"X")
        , m_pPasswordField(nullptr)
    {
        m_bFocusable = false;
    }

    HRESULT CRadixPasswordIcon::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (FAILED(hr)) return hr;

        if (!m_pIconFormat)
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                L"Segoe UI Emoji", 16.0f,
                DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL,
                m_pIconFormat.ReleaseAndGetAddressOf());

            if (SUCCEEDED(hr) && m_pIconFormat)
            {
                m_pIconFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                m_pIconFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }

        return hr;
    }

    void CRadixPasswordIcon::DiscardDeviceResources()
    {
        m_pIconFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixPasswordIcon::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(24.0f, 24.0f);
    }

    void CRadixPasswordIcon::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_pPasswordField || !m_pIconFormat) return;

        D2D1_RECT_F bounds = GetBounds();
        const std::wstring& icon = m_pPasswordField->IsVisible() ? m_visibleIcon : m_hiddenIcon;

        Color iconColor = Colors::Gray::Gray11;
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(iconColor);
        if (pBrush)
        {
            pRenderTarget->DrawText(
                icon.c_str(),
                static_cast<UINT32>(icon.length()),
                m_pIconFormat.Get(),
                bounds,
                pBrush);
        }
    }

    // ==================== CRadixPasswordField ====================
    IMPLEMENT_DYNAMIC(CRadixPasswordField, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPasswordField, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixPasswordField::CRadixPasswordField()
        : m_bVisible(false)
        , m_bDefaultVisible(false)
        , m_pInput(nullptr)
        , m_pToggle(nullptr)
        , m_pIcon(nullptr)
    {
        m_bFocusable = false;
    }

    CRadixPasswordField::~CRadixPasswordField()
    {
    }

    void CRadixPasswordField::SetVisible(bool visible)
    {
        if (m_bVisible != visible)
        {
            bool oldValue = m_bVisible;
            m_bVisible = visible;

            if (m_pInput)
            {
                m_pInput->SetVisible(visible);
            }

            if (m_pIcon)
            {
                m_pIcon->InvalidateVisual();
            }

            if (m_pToggle)
            {
                m_pToggle->InvalidateVisual();
            }

            if (m_onVisibilityChangeHandler)
            {
                ValueChangedEventArgs<bool> args;
                args.OldValue = oldValue;
                args.NewValue = visible;
                m_onVisibilityChangeHandler(args);
            }
        }
    }

    std::wstring CRadixPasswordField::GetValue() const
    {
        return m_pInput ? m_pInput->GetValue() : L"";
    }

    void CRadixPasswordField::SetInput(CRadixPasswordInput* pInput)
    {
        m_pInput = pInput;
        if (pInput)
        {
            pInput->SetPasswordField(this);
            pInput->SetVisible(m_bVisible);
        }
    }

    void CRadixPasswordField::SetToggle(CRadixPasswordToggle* pToggle)
    {
        m_pToggle = pToggle;
        if (pToggle)
        {
            pToggle->SetPasswordField(this);
        }
    }

    void CRadixPasswordField::SetIcon(CRadixPasswordIcon* pIcon)
    {
        m_pIcon = pIcon;
        if (pIcon)
        {
            pIcon->SetPasswordField(this);
        }
    }

    void CRadixPasswordField::ToggleVisibility()
    {
        SetVisible(!m_bVisible);
    }

    D2D1_SIZE_F CRadixPasswordField::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, 36.0f);
    }

    void CRadixPasswordField::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float toggleWidth = 40.0f;
        float inputWidth = finalRect.right - finalRect.left - toggleWidth - 4.0f;

        if (m_pInput && m_pInput->GetSafeHwnd())
        {
            m_pInput->MoveWindow(
                static_cast<int>(finalRect.left),
                static_cast<int>(finalRect.top),
                static_cast<int>(inputWidth),
                36);
        }

        if (m_pToggle && m_pToggle->GetSafeHwnd())
        {
            m_pToggle->MoveWindow(
                static_cast<int>(finalRect.left + inputWidth + 4.0f),
                static_cast<int>(finalRect.top),
                static_cast<int>(toggleWidth),
                36);
        }
    }

    void CRadixPasswordField::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 필드 자체는 렌더링하지 않음, 자식 컴포넌트가 렌더링
    }

} // namespace Radix
