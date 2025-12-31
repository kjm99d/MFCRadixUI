#pragma once

#include "../../Core/Base/RadixComponent.h"
#include <vector>

namespace Radix
{
    // Forward declarations
    class CRadixOTPField;

    // 유효성 검사 타입
    enum class OTPValidationType
    {
        Numeric,        // 숫자만
        Alphanumeric    // 영숫자
    };

    // OTP Input - 개별 문자 입력 필드
    class CRadixOTPInput : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixOTPInput)

    public:
        CRadixOTPInput();
        virtual ~CRadixOTPInput() = default;

        // 값 (단일 문자)
        wchar_t GetChar() const { return m_char; }
        void SetChar(wchar_t ch);

        // 인덱스
        int GetIndex() const { return m_index; }
        void SetIndex(int index) { m_index = index; }

        // 부모 OTP 필드
        void SetOTPField(CRadixOTPField* pField) { m_pOTPField = pField; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnSetFocus(CWnd* pOldWnd);
        afx_msg void OnKillFocus(CWnd* pNewWnd);
        afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
        afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

        DECLARE_MESSAGE_MAP()

    private:
        wchar_t m_char;
        int m_index;
        CRadixOTPField* m_pOTPField;
        ComPtr<IDWriteTextFormat> m_pTextFormat;

        Color GetBorderColor() const;
    };

    // OTP HiddenInput - 전체 값을 담는 숨겨진 입력
    class CRadixOTPHiddenInput : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixOTPHiddenInput)

    public:
        CRadixOTPHiddenInput();
        virtual ~CRadixOTPHiddenInput() = default;

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value) { m_value = value; }

        std::wstring GetName() const { return m_name; }
        void SetName(const std::wstring& name) { m_name = name; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        std::wstring m_name;
    };

    // OTP 값 변경 이벤트
    struct OTPValueChangedEventArgs : EventArgs
    {
        std::wstring Value;
        bool IsComplete;
    };

    // OneTimePasswordField 컴포넌트 - OTP 입력 필드
    // https://www.radix-ui.com/primitives/docs/components/one-time-password-field
    class CRadixOTPField : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixOTPField)

    public:
        CRadixOTPField();
        virtual ~CRadixOTPField();

        // 값
        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value);

        std::wstring GetDefaultValue() const { return m_defaultValue; }
        void SetDefaultValue(const std::wstring& value) { m_defaultValue = value; }

        // 자릿수
        int GetLength() const { return m_length; }
        void SetLength(int length);

        // 유효성 검사 타입
        OTPValidationType GetValidationType() const { return m_validationType; }
        void SetValidationType(OTPValidationType type) { m_validationType = type; }

        // 자동 제출
        bool IsAutoSubmit() const { return m_bAutoSubmit; }
        void SetAutoSubmit(bool autoSubmit) { m_bAutoSubmit = autoSubmit; }

        // 방향 (키보드 네비게이션)
        Orientation GetOrientation() const { return m_orientation; }
        void SetOrientation(Orientation orientation) { m_orientation = orientation; }

        // 입력 필드 접근
        CRadixOTPInput* GetInput(int index) const;
        int GetInputCount() const { return static_cast<int>(m_inputs.size()); }

        // 숨겨진 입력
        CRadixOTPHiddenInput* GetHiddenInput() const { return m_pHiddenInput; }
        void SetHiddenInput(CRadixOTPHiddenInput* pInput) { m_pHiddenInput = pInput; }

        // 이벤트
        void SetOnValueChange(EventHandler<OTPValueChangedEventArgs> handler)
        {
            m_onValueChangeHandler = handler;
        }

        void SetOnComplete(EventHandler<OTPValueChangedEventArgs> handler)
        {
            m_onCompleteHandler = handler;
        }

        // 내부 사용
        void OnInputValueChange(int index, wchar_t ch);
        void FocusInput(int index);
        void FocusNextInput(int currentIndex);
        void FocusPrevInput(int currentIndex);
        bool ValidateChar(wchar_t ch) const;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        std::wstring m_defaultValue;
        int m_length;
        OTPValidationType m_validationType;
        bool m_bAutoSubmit;
        Orientation m_orientation;

        std::vector<CRadixOTPInput*> m_inputs;
        CRadixOTPHiddenInput* m_pHiddenInput;

        EventHandler<OTPValueChangedEventArgs> m_onValueChangeHandler;
        EventHandler<OTPValueChangedEventArgs> m_onCompleteHandler;

        void UpdateValue();
        void CreateInputs();
        void DestroyInputs();
    };

} // namespace Radix
