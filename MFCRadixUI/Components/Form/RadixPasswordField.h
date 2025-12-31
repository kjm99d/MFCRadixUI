#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Forward declarations
    class CRadixPasswordField;

    // Password Input - 비밀번호 입력 필드
    class CRadixPasswordInput : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPasswordInput)

    public:
        CRadixPasswordInput();
        virtual ~CRadixPasswordInput() = default;

        // 값
        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value);

        // 플레이스홀더
        std::wstring GetPlaceholder() const { return m_placeholder; }
        void SetPlaceholder(const std::wstring& placeholder);

        // 표시 상태
        bool IsVisible() const { return m_bVisible; }
        void SetVisible(bool visible);

        // AutoComplete
        std::wstring GetAutoComplete() const { return m_autoComplete; }
        void SetAutoComplete(const std::wstring& value) { m_autoComplete = value; }

        // 부모 필드
        void SetPasswordField(CRadixPasswordField* pField) { m_pPasswordField = pField; }

        // 이벤트
        void SetOnValueChange(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangeHandler = handler;
        }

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
        bool m_bVisible;
        std::wstring m_autoComplete;
        int m_caretPosition;
        CRadixPasswordField* m_pPasswordField;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangeHandler;

        Color GetBorderColor() const;
        std::wstring GetDisplayText() const;
    };

    // Password Toggle - 비밀번호 표시/숨김 토글 버튼
    class CRadixPasswordToggle : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPasswordToggle)

    public:
        CRadixPasswordToggle();
        virtual ~CRadixPasswordToggle() = default;

        void SetPasswordField(CRadixPasswordField* pField) { m_pPasswordField = pField; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixPasswordField* m_pPasswordField;

        void DrawEyeIcon(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& bounds, bool visible);
    };

    // Password Icon - 상태에 따른 아이콘 표시
    class CRadixPasswordIcon : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPasswordIcon)

    public:
        CRadixPasswordIcon();
        virtual ~CRadixPasswordIcon() = default;

        // 표시/숨김 상태 아이콘
        void SetVisibleIcon(const std::wstring& icon) { m_visibleIcon = icon; }
        void SetHiddenIcon(const std::wstring& icon) { m_hiddenIcon = icon; }

        void SetPasswordField(CRadixPasswordField* pField) { m_pPasswordField = pField; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_visibleIcon;
        std::wstring m_hiddenIcon;
        CRadixPasswordField* m_pPasswordField;
        ComPtr<IDWriteTextFormat> m_pIconFormat;
    };

    // PasswordToggleField 컴포넌트 - 비밀번호 표시/숨김 토글 필드
    // https://www.radix-ui.com/primitives/docs/components/password-toggle-field
    class CRadixPasswordField : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPasswordField)

    public:
        CRadixPasswordField();
        virtual ~CRadixPasswordField();

        // ID
        std::wstring GetId() const { return m_id; }
        void SetId(const std::wstring& id) { m_id = id; }

        // 표시 상태
        bool IsVisible() const { return m_bVisible; }
        void SetVisible(bool visible);

        bool GetDefaultVisible() const { return m_bDefaultVisible; }
        void SetDefaultVisible(bool visible) { m_bDefaultVisible = visible; }

        // 값
        std::wstring GetValue() const;

        // 하위 컴포넌트
        void SetInput(CRadixPasswordInput* pInput);
        void SetToggle(CRadixPasswordToggle* pToggle);
        void SetIcon(CRadixPasswordIcon* pIcon);

        CRadixPasswordInput* GetInput() const { return m_pInput; }
        CRadixPasswordToggle* GetToggle() const { return m_pToggle; }
        CRadixPasswordIcon* GetIcon() const { return m_pIcon; }

        // 이벤트
        void SetOnVisibilityChange(EventHandler<ValueChangedEventArgs<bool>> handler)
        {
            m_onVisibilityChangeHandler = handler;
        }

        // 내부 사용
        void ToggleVisibility();

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_id;
        bool m_bVisible;
        bool m_bDefaultVisible;

        CRadixPasswordInput* m_pInput;
        CRadixPasswordToggle* m_pToggle;
        CRadixPasswordIcon* m_pIcon;

        EventHandler<ValueChangedEventArgs<bool>> m_onVisibilityChangeHandler;
    };

} // namespace Radix
