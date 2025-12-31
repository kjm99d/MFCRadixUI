#pragma once

#include "../../Core/Base/RadixControl.h"

namespace Radix
{
    // Switch 컴포넌트 - 온/오프 토글 스위치
    // https://www.radix-ui.com/primitives/docs/components/switch
    class CRadixSwitch : public CRadixToggleable
    {
        DECLARE_DYNAMIC(CRadixSwitch)

    public:
        CRadixSwitch();
        virtual ~CRadixSwitch() = default;

        // 레이블
        std::wstring GetLabel() const { return m_label; }
        void SetLabel(const std::wstring& label);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_label;
        ComPtr<IDWriteTextFormat> m_pSwitchTextFormat;

        float GetTrackWidth() const;
        float GetTrackHeight() const;
        float GetThumbSize() const;
        Color GetTrackColor() const;
        Color GetThumbColor() const;
    };

} // namespace Radix
