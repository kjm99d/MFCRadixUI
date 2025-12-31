#include "pch.h"
#include "RadixAspectRatio.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixAspectRatio, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAspectRatio, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAspectRatio::CRadixAspectRatio()
        : m_ratio(1.0f)
        , m_pChild(nullptr)
    {
        m_bFocusable = false;
    }

    void CRadixAspectRatio::SetRatio(float ratio)
    {
        if (ratio > 0 && m_ratio != ratio)
        {
            m_ratio = ratio;
            InvalidateVisual();
        }
    }

    void CRadixAspectRatio::SetChild(CRadixComponent* pChild)
    {
        m_pChild = pChild;
        InvalidateVisual();
    }

    void CRadixAspectRatio::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 컴포넌트가 렌더링
    }

    D2D1_SIZE_F CRadixAspectRatio::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        // 가용 너비를 기준으로 높이 계산
        float width = availableSize.width;
        float height = width / m_ratio;

        // 가용 높이를 초과하면 높이 기준으로 재계산
        if (height > availableSize.height)
        {
            height = availableSize.height;
            width = height * m_ratio;
        }

        if (m_pChild)
        {
            m_pChild->Measure(D2D1::SizeF(width, height));
        }

        return D2D1::SizeF(width, height);
    }

    void CRadixAspectRatio::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pChild)
        {
            m_pChild->Arrange(finalRect);
        }
    }

} // namespace Radix
