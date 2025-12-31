#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // 텍스트 정렬
    enum class TextAlignment
    {
        Left,
        Center,
        Right
    };

    // Label 컴포넌트 - 텍스트 표시용
    // https://www.radix-ui.com/primitives/docs/components/label
    class CRadixLabel : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixLabel)

    public:
        CRadixLabel();
        virtual ~CRadixLabel();

        // 텍스트
        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        // 스타일
        TextAlignment GetTextAlignment() const { return m_textAlignment; }
        void SetTextAlignment(TextAlignment alignment);

        Size GetFontSize() const { return m_fontSize; }
        void SetFontSize(Size size);

        DWRITE_FONT_WEIGHT GetFontWeight() const { return m_fontWeight; }
        void SetFontWeight(DWRITE_FONT_WEIGHT weight);

        Color GetTextColor() const { return m_textColor; }
        void SetTextColor(const Color& color);

        // 연결된 컨트롤 (htmlFor와 유사)
        void SetForControl(HWND hWnd) { m_hForControl = hWnd; }
        HWND GetForControl() const { return m_hForControl; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonDown(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        TextAlignment m_textAlignment;
        Size m_fontSize;
        DWRITE_FONT_WEIGHT m_fontWeight;
        Color m_textColor;
        bool m_bUseCustomColor;
        HWND m_hForControl;

        ComPtr<IDWriteTextFormat> m_pLabelTextFormat;
        ComPtr<IDWriteTextLayout> m_pTextLayout;

        void UpdateTextFormat();
        void UpdateTextLayout();
    };

} // namespace Radix
