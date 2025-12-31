#include "pch.h"
#include "RadixOTPField.h"

namespace Radix
{
    // ==================== CRadixOTPInput ====================
    IMPLEMENT_DYNAMIC(CRadixOTPInput, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixOTPInput, CRadixComponent)
        ON_WM_SETFOCUS()
        ON_WM_KILLFOCUS()
        ON_WM_CHAR()
        ON_WM_KEYDOWN()
    END_MESSAGE_MAP()

    CRadixOTPInput::CRadixOTPInput()
        : m_char(L'\0')
        , m_index(0)
        , m_pOTPField(nullptr)
    {
        m_bFocusable = true;
    }

    void CRadixOTPInput::SetChar(wchar_t ch)
    {
        if (m_char != ch)
        {
            m_char = ch;
            InvalidateVisual();
        }
    }

    Color CRadixOTPInput::GetBorderColor() const
    {
        if (m_bFocused)
        {
            return m_pTheme ? m_pTheme->GetAccentColor() : Colors::Blue::Blue8;
        }
        if (m_char != L'\0')
        {
            return Colors::Gray::Gray8;
        }
        if (m_bHovered)
        {
            return Colors::Gray::Gray7;
        }
        return Colors::Gray::Gray6;
    }

    HRESULT CRadixOTPInput::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (FAILED(hr)) return hr;

        if (!m_pTextFormat)
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                L"Segoe UI", 24.0f,
                DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.ReleaseAndGetAddressOf());

            if (SUCCEEDED(hr) && m_pTextFormat)
            {
                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }

        return hr;
    }

    void CRadixOTPInput::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixOTPInput::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(48.0f, 56.0f);
    }

    void CRadixOTPInput::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float radius = 8.0f;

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
            float strokeWidth = m_bFocused ? 2.0f : 1.0f;
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(bounds, radius, radius);
            pRenderTarget->DrawRoundedRectangle(roundedRect, pBorderBrush, strokeWidth);
        }
    }

    void CRadixOTPInput::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_char == L'\0') return;

        D2D1_RECT_F bounds = GetBounds();
        Color textColor = m_pTheme ? m_pTheme->GetTextColor() : Colors::Gray::Gray12;
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush && m_pTextFormat)
        {
            wchar_t str[2] = { m_char, L'\0' };
            pRenderTarget->DrawText(
                str,
                1,
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    void CRadixOTPInput::OnSetFocus(CWnd* pOldWnd)
    {
        CRadixComponent::OnSetFocus(pOldWnd);
    }

    void CRadixOTPInput::OnKillFocus(CWnd* pNewWnd)
    {
        CRadixComponent::OnKillFocus(pNewWnd);
    }

    void CRadixOTPInput::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        if (!m_pOTPField) return;

        if (nChar == VK_BACK)
        {
            // Backspace - 현재 문자 삭제 후 이전으로 이동
            if (m_char != L'\0')
            {
                SetChar(L'\0');
                m_pOTPField->OnInputValueChange(m_index, L'\0');
            }
            else
            {
                m_pOTPField->FocusPrevInput(m_index);
            }
        }
        else if (nChar >= 32)
        {
            wchar_t ch = static_cast<wchar_t>(nChar);

            // 유효성 검사
            if (m_pOTPField->ValidateChar(ch))
            {
                // 대문자로 변환 (알파벳인 경우)
                if (ch >= L'a' && ch <= L'z')
                {
                    ch = ch - L'a' + L'A';
                }

                SetChar(ch);
                m_pOTPField->OnInputValueChange(m_index, ch);
                m_pOTPField->FocusNextInput(m_index);
            }
        }

        CRadixComponent::OnChar(nChar, nRepCnt, nFlags);
    }

    void CRadixOTPInput::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        if (!m_pOTPField) return;

        switch (nChar)
        {
        case VK_LEFT:
            m_pOTPField->FocusPrevInput(m_index);
            break;
        case VK_RIGHT:
            m_pOTPField->FocusNextInput(m_index);
            break;
        case VK_DELETE:
            SetChar(L'\0');
            m_pOTPField->OnInputValueChange(m_index, L'\0');
            break;
        case VK_HOME:
            m_pOTPField->FocusInput(0);
            break;
        case VK_END:
            m_pOTPField->FocusInput(m_pOTPField->GetInputCount() - 1);
            break;
        }

        CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
    }

    // ==================== CRadixOTPHiddenInput ====================
    IMPLEMENT_DYNAMIC(CRadixOTPHiddenInput, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixOTPHiddenInput, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixOTPHiddenInput::CRadixOTPHiddenInput()
    {
        m_bFocusable = false;
    }

    D2D1_SIZE_F CRadixOTPHiddenInput::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(0, 0); // 숨겨진 입력
    }

    void CRadixOTPHiddenInput::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 렌더링하지 않음
    }

    // ==================== CRadixOTPField ====================
    IMPLEMENT_DYNAMIC(CRadixOTPField, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixOTPField, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixOTPField::CRadixOTPField()
        : m_length(6)
        , m_validationType(OTPValidationType::Numeric)
        , m_bAutoSubmit(false)
        , m_orientation(Orientation::Horizontal)
        , m_pHiddenInput(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"group";
    }

    CRadixOTPField::~CRadixOTPField()
    {
        DestroyInputs();
    }

    void CRadixOTPField::SetValue(const std::wstring& value)
    {
        if (m_value != value)
        {
            m_value = value;

            // 각 입력 필드에 값 분배
            for (int i = 0; i < static_cast<int>(m_inputs.size()); i++)
            {
                if (i < static_cast<int>(value.length()))
                {
                    m_inputs[i]->SetChar(value[i]);
                }
                else
                {
                    m_inputs[i]->SetChar(L'\0');
                }
            }

            if (m_pHiddenInput)
            {
                m_pHiddenInput->SetValue(value);
            }

            InvalidateVisual();
        }
    }

    void CRadixOTPField::SetLength(int length)
    {
        if (length > 0 && m_length != length)
        {
            m_length = length;
            // 입력 필드 재생성은 Create 후에 수행
        }
    }

    CRadixOTPInput* CRadixOTPField::GetInput(int index) const
    {
        if (index >= 0 && index < static_cast<int>(m_inputs.size()))
        {
            return m_inputs[index];
        }
        return nullptr;
    }

    void CRadixOTPField::OnInputValueChange(int index, wchar_t ch)
    {
        UpdateValue();

        if (m_onValueChangeHandler)
        {
            OTPValueChangedEventArgs args;
            args.Value = m_value;
            args.IsComplete = (static_cast<int>(m_value.length()) == m_length);
            m_onValueChangeHandler(args);
        }

        // 완료 시
        if (static_cast<int>(m_value.length()) == m_length)
        {
            if (m_onCompleteHandler)
            {
                OTPValueChangedEventArgs args;
                args.Value = m_value;
                args.IsComplete = true;
                m_onCompleteHandler(args);
            }
        }
    }

    void CRadixOTPField::FocusInput(int index)
    {
        if (index >= 0 && index < static_cast<int>(m_inputs.size()))
        {
            m_inputs[index]->SetFocus();
        }
    }

    void CRadixOTPField::FocusNextInput(int currentIndex)
    {
        if (currentIndex < static_cast<int>(m_inputs.size()) - 1)
        {
            m_inputs[currentIndex + 1]->SetFocus();
        }
    }

    void CRadixOTPField::FocusPrevInput(int currentIndex)
    {
        if (currentIndex > 0)
        {
            m_inputs[currentIndex - 1]->SetFocus();
        }
    }

    bool CRadixOTPField::ValidateChar(wchar_t ch) const
    {
        switch (m_validationType)
        {
        case OTPValidationType::Numeric:
            return ch >= L'0' && ch <= L'9';

        case OTPValidationType::Alphanumeric:
            return (ch >= L'0' && ch <= L'9') ||
                   (ch >= L'A' && ch <= L'Z') ||
                   (ch >= L'a' && ch <= L'z');

        default:
            return true;
        }
    }

    void CRadixOTPField::UpdateValue()
    {
        m_value.clear();
        for (auto* pInput : m_inputs)
        {
            wchar_t ch = pInput->GetChar();
            if (ch != L'\0')
            {
                m_value += ch;
            }
            else
            {
                break; // 빈 칸 이후는 무시
            }
        }

        if (m_pHiddenInput)
        {
            m_pHiddenInput->SetValue(m_value);
        }
    }

    void CRadixOTPField::CreateInputs()
    {
        DestroyInputs();

        for (int i = 0; i < m_length; i++)
        {
            auto* pInput = new CRadixOTPInput();
            pInput->SetIndex(i);
            pInput->SetOTPField(this);
            pInput->SetTheme(m_pTheme);
            m_inputs.push_back(pInput);
        }
    }

    void CRadixOTPField::DestroyInputs()
    {
        for (auto* pInput : m_inputs)
        {
            if (pInput->GetSafeHwnd())
            {
                pInput->DestroyWindow();
            }
            delete pInput;
        }
        m_inputs.clear();
    }

    D2D1_SIZE_F CRadixOTPField::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float inputWidth = 48.0f;
        float inputHeight = 56.0f;
        float gap = 8.0f;

        if (m_orientation == Orientation::Horizontal)
        {
            float totalWidth = m_length * inputWidth + (m_length - 1) * gap;
            return D2D1::SizeF(totalWidth, inputHeight);
        }
        else
        {
            float totalHeight = m_length * inputHeight + (m_length - 1) * gap;
            return D2D1::SizeF(inputWidth, totalHeight);
        }
    }

    void CRadixOTPField::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float inputWidth = 48.0f;
        float inputHeight = 56.0f;
        float gap = 8.0f;

        float x = finalRect.left;
        float y = finalRect.top;

        for (int i = 0; i < static_cast<int>(m_inputs.size()); i++)
        {
            auto* pInput = m_inputs[i];
            if (pInput->GetSafeHwnd())
            {
                pInput->MoveWindow(
                    static_cast<int>(x),
                    static_cast<int>(y),
                    static_cast<int>(inputWidth),
                    static_cast<int>(inputHeight));
            }

            if (m_orientation == Orientation::Horizontal)
            {
                x += inputWidth + gap;
            }
            else
            {
                y += inputHeight + gap;
            }
        }
    }

    void CRadixOTPField::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // OTP 필드 자체는 렌더링하지 않음, 개별 입력 필드가 렌더링
    }

} // namespace Radix
