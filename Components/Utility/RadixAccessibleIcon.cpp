#include "pch.h"
#include "RadixAccessibleIcon.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixAccessibleIcon, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAccessibleIcon, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAccessibleIcon::CRadixAccessibleIcon()
        : m_pIcon(nullptr)
        , m_iconSize(16.0f)
        , m_iconColor(Colors::Gray::Gray11)
    {
        m_bFocusable = false;
        m_accessibleRole = L"img";
    }

    void CRadixAccessibleIcon::SetLabel(const std::wstring& label)
    {
        if (m_label != label)
        {
            m_label = label;
            // 접근 가능한 이름 설정
            m_accessibleName = label;
        }
    }

    void CRadixAccessibleIcon::SetIcon(CRadixComponent* pIcon)
    {
        m_pIcon = pIcon;
        if (m_pIcon)
        {
            // 아이콘 컴포넌트를 장식용으로 표시 (스크린 리더에서 숨김)
            m_pIcon->SetAccessibleRole(L"presentation");
            m_pIcon->SetAccessibleName(L"");
        }
        InvalidateVisual();
    }

    void CRadixAccessibleIcon::SetIconSize(float size)
    {
        if (m_iconSize != size)
        {
            m_iconSize = size;
            InvalidateVisual();
        }
    }

    void CRadixAccessibleIcon::SetIconColor(const Color& color)
    {
        m_iconColor = color;
        InvalidateVisual();
    }

    void CRadixAccessibleIcon::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 아이콘 컴포넌트가 없으면 기본 아이콘 렌더링
        if (!m_pIcon)
        {
            D2D1_RECT_F bounds = GetBounds();
            float centerX = (bounds.left + bounds.right) / 2;
            float centerY = (bounds.top + bounds.bottom) / 2;
            float halfSize = m_iconSize / 2;

            ID2D1SolidColorBrush* pBrush = GetCachedBrush(m_iconColor);
            if (pBrush)
            {
                // 기본 원형 아이콘
                D2D1_ELLIPSE ellipse = D2D1::Ellipse(
                    D2D1::Point2F(centerX, centerY),
                    halfSize, halfSize);
                pRenderTarget->DrawEllipse(ellipse, pBrush, 1.5f);
            }
        }
    }

    D2D1_SIZE_F CRadixAccessibleIcon::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pIcon)
        {
            m_pIcon->Measure(D2D1::SizeF(m_iconSize, m_iconSize));
            return m_pIcon->GetDesiredSize();
        }
        return D2D1::SizeF(m_iconSize, m_iconSize);
    }

    void CRadixAccessibleIcon::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pIcon)
        {
            m_pIcon->Arrange(finalRect);
        }
    }

} // namespace Radix
