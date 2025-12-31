#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Separator 컴포넌트 - 구분선
    // https://www.radix-ui.com/primitives/docs/components/separator
    class CRadixSeparator : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSeparator)

    public:
        CRadixSeparator();
        virtual ~CRadixSeparator() = default;

        // 방향
        Orientation GetOrientation() const { return m_orientation; }
        void SetOrientation(Orientation orientation);

        // 장식용 여부 (접근성)
        bool IsDecorative() const { return m_bDecorative; }
        void SetDecorative(bool decorative);

        // 스타일
        float GetThickness() const { return m_thickness; }
        void SetThickness(float thickness);

        Color GetColor() const { return m_color; }
        void SetColor(const Color& color);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        Orientation m_orientation;
        bool m_bDecorative;
        float m_thickness;
        Color m_color;
        bool m_bUseCustomColor;
    };

} // namespace Radix
