#include "pch.h"
#include "RadixForm.h"
#include <regex>

namespace Radix
{
    // ==================== CRadixFormMessage ====================
    IMPLEMENT_DYNAMIC(CRadixFormMessage, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixFormMessage, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixFormMessage::CRadixFormMessage()
        : m_match(ValidityMatch::CustomError)
        , m_bForceMatch(false)
    {
        m_bFocusable = false;
    }

    void CRadixFormMessage::SetMessage(const std::wstring& message)
    {
        if (m_message != message)
        {
            m_message = message;
            InvalidateVisual();
        }
    }

    HRESULT CRadixFormMessage::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (FAILED(hr)) return hr;

        if (!m_pTextFormat)
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                L"Segoe UI", 12.0f,
                DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.ReleaseAndGetAddressOf());
        }

        return hr;
    }

    void CRadixFormMessage::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixFormMessage::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, 18.0f);
    }

    void CRadixFormMessage::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_message.empty()) return;

        D2D1_RECT_F bounds = GetBounds();

        // 에러 메시지는 빨간색으로 표시
        Color errorColor = Colors::Red::Red9;
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(errorColor);

        if (pBrush && m_pTextFormat)
        {
            pRenderTarget->DrawText(
                m_message.c_str(),
                static_cast<UINT32>(m_message.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    // ==================== CRadixFormLabel ====================
    IMPLEMENT_DYNAMIC(CRadixFormLabel, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixFormLabel, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixFormLabel::CRadixFormLabel()
        : m_bRequired(false)
    {
        m_bFocusable = false;
    }

    void CRadixFormLabel::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            InvalidateVisual();
        }
    }

    void CRadixFormLabel::SetRequired(bool required)
    {
        if (m_bRequired != required)
        {
            m_bRequired = required;
            InvalidateVisual();
        }
    }

    HRESULT CRadixFormLabel::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (FAILED(hr)) return hr;

        if (!m_pTextFormat)
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                L"Segoe UI", 14.0f,
                DWRITE_FONT_WEIGHT_MEDIUM,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.ReleaseAndGetAddressOf());
        }

        return hr;
    }

    void CRadixFormLabel::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixFormLabel::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, 22.0f);
    }

    void CRadixFormLabel::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty()) return;

        D2D1_RECT_F bounds = GetBounds();
        Color textColor = m_pTheme ? m_pTheme->GetTextColor() : Colors::Gray::Gray12;
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush && m_pTextFormat)
        {
            std::wstring displayText = m_text;
            if (m_bRequired)
            {
                displayText += L" *";
            }

            pRenderTarget->DrawText(
                displayText.c_str(),
                static_cast<UINT32>(displayText.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    // ==================== CRadixFormControl ====================
    IMPLEMENT_DYNAMIC(CRadixFormControl, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixFormControl, CRadixComponent)
        ON_WM_SETFOCUS()
        ON_WM_KILLFOCUS()
        ON_WM_CHAR()
        ON_WM_KEYDOWN()
    END_MESSAGE_MAP()

    CRadixFormControl::CRadixFormControl()
        : m_bRequired(false)
        , m_minLength(0)
        , m_maxLength(0)
        , m_validityState(ValidityState::Valid)
        , m_pField(nullptr)
        , m_caretPosition(0)
    {
        m_bFocusable = true;
    }

    CRadixFormControl::~CRadixFormControl()
    {
    }

    void CRadixFormControl::SetValue(const std::wstring& value)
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

    void CRadixFormControl::SetPlaceholder(const std::wstring& placeholder)
    {
        if (m_placeholder != placeholder)
        {
            m_placeholder = placeholder;
            InvalidateVisual();
        }
    }

    void CRadixFormControl::SetValidityState(ValidityState state)
    {
        if (m_validityState != state)
        {
            m_validityState = state;
            InvalidateVisual();
        }
    }

    Color CRadixFormControl::GetBorderColor() const
    {
        if (m_validityState == ValidityState::Invalid)
        {
            return Colors::Red::Red8;
        }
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

    HRESULT CRadixFormControl::CreateDeviceResources()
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
        }

        return hr;
    }

    void CRadixFormControl::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixFormControl::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, 36.0f);
    }

    void CRadixFormControl::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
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

    void CRadixFormControl::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        D2D1_RECT_F textBounds = D2D1::RectF(
            bounds.left + 10.0f,
            bounds.top,
            bounds.right - 10.0f,
            bounds.bottom);

        if (!m_pTextFormat) return;

        if (m_value.empty() && !m_placeholder.empty() && !m_bFocused)
        {
            // 플레이스홀더 표시
            Color placeholderColor = Colors::Gray::Gray9;
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(placeholderColor);
            if (pBrush)
            {
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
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
            // 값 표시
            Color textColor = m_pTheme ? m_pTheme->GetTextColor() : Colors::Gray::Gray12;
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
            if (pBrush)
            {
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                pRenderTarget->DrawText(
                    m_value.c_str(),
                    static_cast<UINT32>(m_value.length()),
                    m_pTextFormat.Get(),
                    textBounds,
                    pBrush);
            }

            // 캐럿 표시 (포커스 있을 때)
            if (m_bFocused)
            {
                // 간단한 캐럿 표시 (텍스트 끝에)
                // 실제로는 텍스트 레이아웃을 통해 정확한 위치 계산 필요
            }
        }
    }

    void CRadixFormControl::OnSetFocus(CWnd* pOldWnd)
    {
        CRadixComponent::OnSetFocus(pOldWnd);
    }

    void CRadixFormControl::OnKillFocus(CWnd* pNewWnd)
    {
        CRadixComponent::OnKillFocus(pNewWnd);

        // 포커스 해제 시 유효성 검사
        if (m_pField)
        {
            m_pField->Validate();
        }
    }

    void CRadixFormControl::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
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
        else if (nChar >= 32) // 인쇄 가능한 문자
        {
            // maxLength 체크
            if (m_maxLength > 0 && static_cast<int>(m_value.length()) >= m_maxLength)
            {
                return;
            }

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

    void CRadixFormControl::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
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

    // ==================== CRadixFormField ====================
    IMPLEMENT_DYNAMIC(CRadixFormField, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixFormField, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixFormField::CRadixFormField()
        : m_bServerInvalid(false)
        , m_bIsValid(true)
        , m_pLabel(nullptr)
        , m_pControl(nullptr)
        , m_pMessage(nullptr)
        , m_pForm(nullptr)
    {
        m_bFocusable = false;
    }

    void CRadixFormField::SetServerInvalid(bool invalid)
    {
        if (m_bServerInvalid != invalid)
        {
            m_bServerInvalid = invalid;
            if (m_pControl)
            {
                m_pControl->SetValidityState(invalid ? ValidityState::Invalid : ValidityState::Valid);
            }
        }
    }

    void CRadixFormField::SetLabel(CRadixFormLabel* pLabel)
    {
        m_pLabel = pLabel;
    }

    void CRadixFormField::SetControl(CRadixFormControl* pControl)
    {
        m_pControl = pControl;
        if (pControl)
        {
            pControl->SetFormField(this);
        }
    }

    void CRadixFormField::SetMessage(CRadixFormMessage* pMessage)
    {
        m_pMessage = pMessage;
    }

    void CRadixFormField::AddValidator(ValidatorFunc validator)
    {
        m_validators.push_back(validator);
    }

    ValidationResult CRadixFormField::Validate()
    {
        ValidationResult result;
        result.IsValid = true;
        result.Match = ValidityMatch::CustomError;

        if (!m_pControl)
        {
            return result;
        }

        std::wstring value = m_pControl->GetValue();

        // Required 체크
        if (m_pControl->IsRequired() && value.empty())
        {
            result.IsValid = false;
            result.Match = ValidityMatch::ValueMissing;
            result.Message = L"This field is required";
        }
        // MinLength 체크
        else if (m_pControl->GetMinLength() > 0 &&
                 static_cast<int>(value.length()) < m_pControl->GetMinLength())
        {
            result.IsValid = false;
            result.Match = ValidityMatch::TooShort;
            result.Message = L"Value is too short";
        }
        // MaxLength 체크
        else if (m_pControl->GetMaxLength() > 0 &&
                 static_cast<int>(value.length()) > m_pControl->GetMaxLength())
        {
            result.IsValid = false;
            result.Match = ValidityMatch::TooLong;
            result.Message = L"Value is too long";
        }
        // Pattern 체크
        else if (!m_pControl->GetPattern().empty())
        {
            try
            {
                std::wregex pattern(m_pControl->GetPattern());
                if (!std::regex_match(value, pattern))
                {
                    result.IsValid = false;
                    result.Match = ValidityMatch::PatternMismatch;
                    result.Message = L"Value does not match the required pattern";
                }
            }
            catch (...)
            {
                // 잘못된 패턴은 무시
            }
        }

        // 커스텀 검증
        if (result.IsValid)
        {
            for (const auto& validator : m_validators)
            {
                result = validator(value);
                if (!result.IsValid)
                {
                    break;
                }
            }
        }

        // 결과 적용
        m_bIsValid = result.IsValid;
        m_pControl->SetValidityState(result.IsValid ? ValidityState::Valid : ValidityState::Invalid);

        if (m_pMessage)
        {
            m_pMessage->SetMessage(result.IsValid ? L"" : result.Message);
            m_pMessage->SetMatch(result.Match);
        }

        return result;
    }

    D2D1_SIZE_F CRadixFormField::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = 0;
        if (m_pLabel) height += 22.0f + 4.0f;
        if (m_pControl) height += 36.0f;
        if (m_pMessage) height += 4.0f + 18.0f;
        return D2D1::SizeF(availableSize.width, height);
    }

    void CRadixFormField::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top;
        float width = finalRect.right - finalRect.left;

        if (m_pLabel && m_pLabel->GetSafeHwnd())
        {
            m_pLabel->MoveWindow(
                static_cast<int>(finalRect.left),
                static_cast<int>(y),
                static_cast<int>(width),
                22);
            y += 26.0f;
        }

        if (m_pControl && m_pControl->GetSafeHwnd())
        {
            m_pControl->MoveWindow(
                static_cast<int>(finalRect.left),
                static_cast<int>(y),
                static_cast<int>(width),
                36);
            y += 40.0f;
        }

        if (m_pMessage && m_pMessage->GetSafeHwnd())
        {
            m_pMessage->MoveWindow(
                static_cast<int>(finalRect.left),
                static_cast<int>(y),
                static_cast<int>(width),
                18);
        }
    }

    void CRadixFormField::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 필드 자체는 렌더링하지 않음, 자식 컴포넌트가 렌더링
    }

    // ==================== CRadixFormSubmit ====================
    IMPLEMENT_DYNAMIC(CRadixFormSubmit, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixFormSubmit, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixFormSubmit::CRadixFormSubmit()
        : m_text(L"Submit")
        , m_pForm(nullptr)
    {
        m_bFocusable = true;
    }

    void CRadixFormSubmit::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixFormSubmit::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (FAILED(hr)) return hr;

        if (!m_pTextFormat)
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                L"Segoe UI", 14.0f,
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

    void CRadixFormSubmit::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixFormSubmit::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, 40.0f);
    }

    void CRadixFormSubmit::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float radius = 4.0f;

        Color bgColor = m_pTheme ? m_pTheme->GetAccentColor() : Colors::Blue::Blue9;
        if (m_bPressed)
        {
            bgColor = Colors::Blue::Blue10;
        }
        else if (m_bHovered)
        {
            bgColor = Colors::Blue::Blue10;
        }

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
        if (pBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(bounds, radius, radius);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
        }
    }

    void CRadixFormSubmit::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        Color textColor = Colors::White;
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush && m_pTextFormat)
        {
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    void CRadixFormSubmit::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        CRect rc;
        GetClientRect(&rc);
        if (rc.PtInRect(point) && m_pForm)
        {
            m_pForm->Submit();
        }
    }

    // ==================== CRadixForm ====================
    IMPLEMENT_DYNAMIC(CRadixForm, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixForm, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixForm::CRadixForm()
        : m_pSubmit(nullptr)
    {
        m_bFocusable = false;
    }

    CRadixForm::~CRadixForm()
    {
    }

    void CRadixForm::AddField(CRadixFormField* pField)
    {
        if (pField)
        {
            pField->SetForm(this);
            m_fields.push_back(pField);
        }
    }

    void CRadixForm::RemoveField(CRadixFormField* pField)
    {
        auto it = std::find(m_fields.begin(), m_fields.end(), pField);
        if (it != m_fields.end())
        {
            m_fields.erase(it);
        }
    }

    CRadixFormField* CRadixForm::GetField(const std::wstring& name) const
    {
        for (auto* pField : m_fields)
        {
            if (pField->GetName() == name)
            {
                return pField;
            }
        }
        return nullptr;
    }

    void CRadixForm::SetSubmit(CRadixFormSubmit* pSubmit)
    {
        m_pSubmit = pSubmit;
        if (pSubmit)
        {
            pSubmit->SetForm(this);
        }
    }

    bool CRadixForm::ValidateAll()
    {
        bool allValid = true;
        for (auto* pField : m_fields)
        {
            auto result = pField->Validate();
            if (!result.IsValid)
            {
                allValid = false;
            }
        }
        return allValid;
    }

    void CRadixForm::ClearServerErrors()
    {
        for (auto* pField : m_fields)
        {
            pField->SetServerInvalid(false);
        }

        if (m_onClearServerErrorsHandler)
        {
            EventArgs args;
            m_onClearServerErrorsHandler(args);
        }
    }

    std::map<std::wstring, std::wstring> CRadixForm::GetValues() const
    {
        std::map<std::wstring, std::wstring> values;
        for (auto* pField : m_fields)
        {
            if (auto* pControl = pField->GetControl())
            {
                values[pField->GetName()] = pControl->GetValue();
            }
        }
        return values;
    }

    void CRadixForm::Submit()
    {
        ClearServerErrors();

        bool isValid = ValidateAll();

        if (m_onSubmitHandler)
        {
            FormSubmitEventArgs args;
            args.IsValid = isValid;
            args.Values = GetValues();
            m_onSubmitHandler(args);
        }
    }

    D2D1_SIZE_F CRadixForm::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = 0;
        for (auto* pField : m_fields)
        {
            pField->Measure(availableSize);
            auto size = pField->GetDesiredSize();
            height += size.height + 16.0f; // 필드 간 간격
        }
        if (m_pSubmit)
        {
            height += 16.0f + 40.0f; // 제출 버튼
        }
        return D2D1::SizeF(availableSize.width, height);
    }

    void CRadixForm::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top;
        float width = finalRect.right - finalRect.left;

        for (auto* pField : m_fields)
        {
            if (pField->GetSafeHwnd())
            {
                pField->Measure(D2D1::SizeF(width, 0));
                auto size = pField->GetDesiredSize();
                pField->MoveWindow(
                    static_cast<int>(finalRect.left),
                    static_cast<int>(y),
                    static_cast<int>(width),
                    static_cast<int>(size.height));
                pField->Arrange(D2D1::RectF(0, 0, width, size.height));
                y += size.height + 16.0f;
            }
        }

        if (m_pSubmit && m_pSubmit->GetSafeHwnd())
        {
            y += 8.0f;
            m_pSubmit->MoveWindow(
                static_cast<int>(finalRect.left),
                static_cast<int>(y),
                static_cast<int>(width),
                40);
        }
    }

    void CRadixForm::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 폼 자체는 렌더링하지 않음, 자식 컴포넌트가 렌더링
    }

} // namespace Radix
