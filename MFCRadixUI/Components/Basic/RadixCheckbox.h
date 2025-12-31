#pragma once

#include "../../Core/Base/RadixControl.h"

namespace Radix
{
    // 체크박스 상태
    enum class CheckState
    {
        Unchecked,
        Checked,
        Indeterminate
    };

    // Checkbox 컴포넌트
    // https://www.radix-ui.com/primitives/docs/components/checkbox
    class CRadixCheckbox : public CRadixControl
    {
        DECLARE_DYNAMIC(CRadixCheckbox)

    public:
        CRadixCheckbox();
        virtual ~CRadixCheckbox() = default;

        // 체크 상태
        CheckState GetCheckState() const { return m_checkState; }
        void SetCheckState(CheckState state);

        bool IsChecked() const { return m_checkState == CheckState::Checked; }
        void SetChecked(bool checked);

        // 레이블
        std::wstring GetLabel() const { return m_label; }
        void SetLabel(const std::wstring& label);

        // 이벤트
        void SetOnCheckStateChanged(EventHandler<ValueChangedEventArgs<CheckState>> handler)
        {
            m_onCheckStateChangedHandler = handler;
        }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;
        void OnClick() override;

        DECLARE_MESSAGE_MAP()

    private:
        CheckState m_checkState;
        std::wstring m_label;
        EventHandler<ValueChangedEventArgs<CheckState>> m_onCheckStateChangedHandler;

        ComPtr<IDWriteTextFormat> m_pCheckboxTextFormat;

        void DrawCheckmark(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& boxRect);
        void DrawIndeterminate(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& boxRect);
        float GetBoxSize() const;
        Color GetBoxBackgroundColor() const;
        Color GetBoxBorderColor() const;
    };

} // namespace Radix
