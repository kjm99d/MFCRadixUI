#pragma once

#include "../../Core/Base/RadixControl.h"

namespace Radix
{
    // Slider 컴포넌트 - 범위 값 선택
    // https://www.radix-ui.com/primitives/docs/components/slider
    class CRadixSlider : public CRadixValueControl<double>
    {
        DECLARE_DYNAMIC(CRadixSlider)

    public:
        CRadixSlider();
        virtual ~CRadixSlider() = default;

        // 스텝
        double GetStep() const { return m_step; }
        void SetStep(double step) { m_step = step; }

        // 방향
        Orientation GetOrientation() const { return m_orientation; }
        void SetOrientation(Orientation orientation);

        // 반전
        bool IsInverted() const { return m_bInverted; }
        void SetInverted(bool inverted);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) override;

        DECLARE_MESSAGE_MAP()

    private:
        double m_step;
        Orientation m_orientation;
        bool m_bInverted;
        bool m_bDragging;

        float GetTrackThickness() const;
        float GetThumbSize() const;
        D2D1_RECT_F GetTrackRect() const;
        D2D1_RECT_F GetThumbRect() const;
        double PointToValue(CPoint point) const;
        void UpdateValueFromPoint(CPoint point);
        Color GetTrackColor() const;
        Color GetRangeColor() const;
        Color GetThumbColor() const;
    };

} // namespace Radix
