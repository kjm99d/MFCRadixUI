#pragma once

#include "../../Core/Base/RadixComponent.h"
#include <vector>
#include <map>
#include <functional>

namespace Radix
{
    // Forward declarations
    class CRadixForm;
    class CRadixFormField;

    // 유효성 검사 상태
    enum class ValidityState
    {
        Valid,
        Invalid,
        Pending
    };

    // 유효성 검사 매치 타입 (HTML5 constraint validation API 기반)
    enum class ValidityMatch
    {
        ValueMissing,       // required 필드가 비어있음
        TypeMismatch,       // email, url 등 타입 불일치
        PatternMismatch,    // pattern 불일치
        TooShort,           // minlength 미만
        TooLong,            // maxlength 초과
        RangeUnderflow,     // min 미만
        RangeOverflow,      // max 초과
        StepMismatch,       // step 불일치
        CustomError         // 커스텀 에러
    };

    // 유효성 검사 결과
    struct ValidationResult
    {
        bool IsValid;
        std::wstring Message;
        ValidityMatch Match;
    };

    // 커스텀 유효성 검사 함수 타입
    using ValidatorFunc = std::function<ValidationResult(const std::wstring& value)>;

    // Form Message - 유효성 검사 메시지 표시
    class CRadixFormMessage : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixFormMessage)

    public:
        CRadixFormMessage();
        virtual ~CRadixFormMessage() = default;

        std::wstring GetMessage() const { return m_message; }
        void SetMessage(const std::wstring& message);

        ValidityMatch GetMatch() const { return m_match; }
        void SetMatch(ValidityMatch match) { m_match = match; }

        bool IsForceMatch() const { return m_bForceMatch; }
        void SetForceMatch(bool force) { m_bForceMatch = force; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_message;
        ValidityMatch m_match;
        bool m_bForceMatch;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Form Label - 필드 레이블
    class CRadixFormLabel : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixFormLabel)

    public:
        CRadixFormLabel();
        virtual ~CRadixFormLabel() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        bool IsRequired() const { return m_bRequired; }
        void SetRequired(bool required);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        bool m_bRequired;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Form Control - 입력 컨트롤 래퍼
    class CRadixFormControl : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixFormControl)

    public:
        CRadixFormControl();
        virtual ~CRadixFormControl();

        // 값
        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value);

        // 플레이스홀더
        std::wstring GetPlaceholder() const { return m_placeholder; }
        void SetPlaceholder(const std::wstring& placeholder);

        // 유효성 검사 속성
        bool IsRequired() const { return m_bRequired; }
        void SetRequired(bool required) { m_bRequired = required; }

        int GetMinLength() const { return m_minLength; }
        void SetMinLength(int length) { m_minLength = length; }

        int GetMaxLength() const { return m_maxLength; }
        void SetMaxLength(int length) { m_maxLength = length; }

        std::wstring GetPattern() const { return m_pattern; }
        void SetPattern(const std::wstring& pattern) { m_pattern = pattern; }

        // 유효성 상태
        ValidityState GetValidityState() const { return m_validityState; }
        void SetValidityState(ValidityState state);

        // 이벤트
        void SetOnValueChange(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangeHandler = handler;
        }

        void SetFormField(CRadixFormField* pField) { m_pField = pField; }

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
        std::wstring m_value;
        std::wstring m_placeholder;
        bool m_bRequired;
        int m_minLength;
        int m_maxLength;
        std::wstring m_pattern;
        ValidityState m_validityState;
        CRadixFormField* m_pField;
        int m_caretPosition;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangeHandler;

        Color GetBorderColor() const;
        void UpdateCaret();
    };

    // Form Field - 개별 필드 래퍼
    class CRadixFormField : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixFormField)

    public:
        CRadixFormField();
        virtual ~CRadixFormField() = default;

        // 필드 이름 (필수)
        std::wstring GetName() const { return m_name; }
        void SetName(const std::wstring& name) { m_name = name; }

        // 서버 측 유효성 오류
        bool IsServerInvalid() const { return m_bServerInvalid; }
        void SetServerInvalid(bool invalid);

        // 하위 컴포넌트
        void SetLabel(CRadixFormLabel* pLabel);
        void SetControl(CRadixFormControl* pControl);
        void SetMessage(CRadixFormMessage* pMessage);

        CRadixFormLabel* GetLabel() const { return m_pLabel; }
        CRadixFormControl* GetControl() const { return m_pControl; }
        CRadixFormMessage* GetMessage() const { return m_pMessage; }

        // 유효성 검사
        void AddValidator(ValidatorFunc validator);
        ValidationResult Validate();
        bool IsValid() const { return m_bIsValid; }

        void SetForm(CRadixForm* pForm) { m_pForm = pForm; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_name;
        bool m_bServerInvalid;
        bool m_bIsValid;

        CRadixFormLabel* m_pLabel;
        CRadixFormControl* m_pControl;
        CRadixFormMessage* m_pMessage;
        CRadixForm* m_pForm;

        std::vector<ValidatorFunc> m_validators;
    };

    // Form Submit - 제출 버튼
    class CRadixFormSubmit : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixFormSubmit)

    public:
        CRadixFormSubmit();
        virtual ~CRadixFormSubmit() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        void SetForm(CRadixForm* pForm) { m_pForm = pForm; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        CRadixForm* m_pForm;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Form Submit 이벤트 인자
    struct FormSubmitEventArgs : EventArgs
    {
        std::map<std::wstring, std::wstring> Values;
        bool IsValid;
    };

    // Form 컴포넌트 - 폼 컨테이너
    // https://www.radix-ui.com/primitives/docs/components/form
    class CRadixForm : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixForm)

    public:
        CRadixForm();
        virtual ~CRadixForm();

        // 필드 관리
        void AddField(CRadixFormField* pField);
        void RemoveField(CRadixFormField* pField);
        CRadixFormField* GetField(const std::wstring& name) const;
        size_t GetFieldCount() const { return m_fields.size(); }

        // 제출 버튼
        void SetSubmit(CRadixFormSubmit* pSubmit);
        CRadixFormSubmit* GetSubmit() const { return m_pSubmit; }

        // 유효성 검사
        bool ValidateAll();
        void ClearServerErrors();

        // 값 가져오기
        std::map<std::wstring, std::wstring> GetValues() const;

        // 이벤트
        void SetOnSubmit(EventHandler<FormSubmitEventArgs> handler)
        {
            m_onSubmitHandler = handler;
        }

        void SetOnClearServerErrors(EventHandler<EventArgs> handler)
        {
            m_onClearServerErrorsHandler = handler;
        }

        // 내부 사용
        void Submit();

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::vector<CRadixFormField*> m_fields;
        CRadixFormSubmit* m_pSubmit;

        EventHandler<FormSubmitEventArgs> m_onSubmitHandler;
        EventHandler<EventArgs> m_onClearServerErrorsHandler;
    };

} // namespace Radix
