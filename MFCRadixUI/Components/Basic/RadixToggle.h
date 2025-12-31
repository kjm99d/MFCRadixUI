#pragma once

#include "../../Core/Base/RadixControl.h"

namespace Radix
{
    // Toggle 컴포넌트 - 눌린 상태를 유지하는 버튼
    // https://www.radix-ui.com/primitives/docs/components/toggle
    class CRadixToggle : public CRadixToggleable
    {
        DECLARE_DYNAMIC(CRadixToggle)

    public:
        CRadixToggle();
        virtual ~CRadixToggle() = default;

        // 텍스트
        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        ComPtr<IDWriteTextFormat> m_pToggleTextFormat;

        Color GetBackgroundColor() const;
        Color GetTextColor() const;
        float GetHeight() const;
    };

} // namespace Radix
