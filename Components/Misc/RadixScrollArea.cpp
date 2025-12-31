#include "pch.h"
#include "RadixScrollArea.h"

namespace Radix
{
    // CRadixScrollAreaScrollbar
    IMPLEMENT_DYNAMIC(CRadixScrollAreaScrollbar, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixScrollAreaScrollbar, CRadixComponent)
        ON_WM_LBUTTONDOWN()
        ON_WM_LBUTTONUP()
        ON_WM_MOUSEMOVE()
    END_MESSAGE_MAP()

    CRadixScrollAreaScrollbar::CRadixScrollAreaScrollbar()
        : m_orientation(ScrollbarOrientation::Vertical)
        , m_pScrollArea(nullptr)
        , m_scrollPosition(0.0f)
        , m_viewportRatio(1.0f)
        , m_bDragging(false)
        , m_dragStartPosition(0.0f)
        , m_dragStartScroll(0.0f)
    {
        m_bFocusable = false;
        m_accessibleRole = L"scrollbar";
    }

    void CRadixScrollAreaScrollbar::SetOrientation(ScrollbarOrientation orientation)
    {
        if (m_orientation != orientation)
        {
            m_orientation = orientation;
            InvalidateVisual();
        }
    }

    void CRadixScrollAreaScrollbar::SetScrollPosition(float position)
    {
        position = max(0.0f, min(1.0f, position));
        if (m_scrollPosition != position)
        {
            m_scrollPosition = position;
            InvalidateVisual();
        }
    }

    void CRadixScrollAreaScrollbar::SetViewportRatio(float ratio)
    {
        ratio = max(0.0f, min(1.0f, ratio));
        if (m_viewportRatio != ratio)
        {
            m_viewportRatio = ratio;
            InvalidateVisual();
        }
    }

    D2D1_RECT_F CRadixScrollAreaScrollbar::GetThumbRect() const
    {
        D2D1_RECT_F bounds = GetBounds();
        float thumbSize;
        float trackSize;
        float thumbPosition;

        if (m_orientation == ScrollbarOrientation::Vertical)
        {
            trackSize = bounds.bottom - bounds.top;
            thumbSize = trackSize * m_viewportRatio;
            thumbSize = max(thumbSize, 20.0f);  // 최소 크기
            thumbPosition = (trackSize - thumbSize) * m_scrollPosition;

            return D2D1::RectF(
                bounds.left + 2.0f,
                bounds.top + thumbPosition,
                bounds.right - 2.0f,
                bounds.top + thumbPosition + thumbSize);
        }
        else
        {
            trackSize = bounds.right - bounds.left;
            thumbSize = trackSize * m_viewportRatio;
            thumbSize = max(thumbSize, 20.0f);
            thumbPosition = (trackSize - thumbSize) * m_scrollPosition;

            return D2D1::RectF(
                bounds.left + thumbPosition,
                bounds.top + 2.0f,
                bounds.left + thumbPosition + thumbSize,
                bounds.bottom - 2.0f);
        }
    }

    void CRadixScrollAreaScrollbar::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_viewportRatio >= 1.0f)
            return;  // 스크롤 불필요

        D2D1_RECT_F thumbRect = GetThumbRect();
        Color thumbColor = m_bDragging ? Colors::Gray::Gray8 :
                          (m_bHovered ? Colors::Gray::Gray7 : Colors::Gray::Gray6);

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(thumbColor);
        if (pBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                thumbRect,
                Tokens::Radius::Full,
                Tokens::Radius::Full);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
        }
    }

    D2D1_SIZE_F CRadixScrollAreaScrollbar::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float scrollbarWidth = 8.0f;
        if (m_orientation == ScrollbarOrientation::Vertical)
        {
            return D2D1::SizeF(scrollbarWidth, availableSize.height);
        }
        else
        {
            return D2D1::SizeF(availableSize.width, scrollbarWidth);
        }
    }

    void CRadixScrollAreaScrollbar::OnLButtonDown(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonDown(nFlags, point);

        D2D1_RECT_F thumbRect = GetThumbRect();
        D2D1_POINT_2F pt = D2D1::Point2F(static_cast<float>(point.x), static_cast<float>(point.y));

        // 썸 영역 클릭 확인
        if (pt.x >= thumbRect.left && pt.x <= thumbRect.right &&
            pt.y >= thumbRect.top && pt.y <= thumbRect.bottom)
        {
            m_bDragging = true;
            m_dragStartPosition = (m_orientation == ScrollbarOrientation::Vertical) ? pt.y : pt.x;
            m_dragStartScroll = m_scrollPosition;
            SetCapture();
            InvalidateVisual();
        }
        else
        {
            // 트랙 영역 클릭 - 해당 위치로 점프
            D2D1_RECT_F bounds = GetBounds();
            float newPosition;

            if (m_orientation == ScrollbarOrientation::Vertical)
            {
                float trackSize = bounds.bottom - bounds.top;
                float thumbSize = trackSize * m_viewportRatio;
                thumbSize = max(thumbSize, 20.0f);
                newPosition = (pt.y - bounds.top - thumbSize / 2) / (trackSize - thumbSize);
            }
            else
            {
                float trackSize = bounds.right - bounds.left;
                float thumbSize = trackSize * m_viewportRatio;
                thumbSize = max(thumbSize, 20.0f);
                newPosition = (pt.x - bounds.left - thumbSize / 2) / (trackSize - thumbSize);
            }

            SetScrollPosition(newPosition);

            if (m_pScrollArea)
            {
                if (m_orientation == ScrollbarOrientation::Vertical)
                    m_pScrollArea->ScrollToY(m_scrollPosition);
                else
                    m_pScrollArea->ScrollToX(m_scrollPosition);
            }
        }
    }

    void CRadixScrollAreaScrollbar::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_bDragging)
        {
            m_bDragging = false;
            ReleaseCapture();
            InvalidateVisual();
        }
    }

    void CRadixScrollAreaScrollbar::OnMouseMove(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnMouseMove(nFlags, point);

        if (m_bDragging)
        {
            D2D1_RECT_F bounds = GetBounds();
            D2D1_POINT_2F pt = D2D1::Point2F(static_cast<float>(point.x), static_cast<float>(point.y));

            float delta;
            float trackSize;
            float thumbSize;

            if (m_orientation == ScrollbarOrientation::Vertical)
            {
                trackSize = bounds.bottom - bounds.top;
                thumbSize = trackSize * m_viewportRatio;
                thumbSize = max(thumbSize, 20.0f);
                delta = pt.y - m_dragStartPosition;
            }
            else
            {
                trackSize = bounds.right - bounds.left;
                thumbSize = trackSize * m_viewportRatio;
                thumbSize = max(thumbSize, 20.0f);
                delta = pt.x - m_dragStartPosition;
            }

            float scrollDelta = delta / (trackSize - thumbSize);
            float newPosition = m_dragStartScroll + scrollDelta;
            SetScrollPosition(newPosition);

            if (m_pScrollArea)
            {
                if (m_orientation == ScrollbarOrientation::Vertical)
                    m_pScrollArea->ScrollToY(m_scrollPosition);
                else
                    m_pScrollArea->ScrollToX(m_scrollPosition);
            }
        }
    }

    // CRadixScrollAreaThumb
    IMPLEMENT_DYNAMIC(CRadixScrollAreaThumb, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixScrollAreaThumb, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixScrollAreaThumb::CRadixScrollAreaThumb()
    {
        m_bFocusable = false;
    }

    void CRadixScrollAreaThumb::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 스크롤바에서 직접 렌더링
    }

    D2D1_SIZE_F CRadixScrollAreaThumb::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return availableSize;
    }

    // CRadixScrollAreaViewport
    IMPLEMENT_DYNAMIC(CRadixScrollAreaViewport, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixScrollAreaViewport, CRadixComponent)
        ON_WM_MOUSEWHEEL()
    END_MESSAGE_MAP()

    CRadixScrollAreaViewport::CRadixScrollAreaViewport()
        : m_pScrollArea(nullptr)
        , m_scrollOffsetX(0.0f)
        , m_scrollOffsetY(0.0f)
        , m_contentSize(D2D1::SizeF(0, 0))
    {
        m_bFocusable = false;
    }

    void CRadixScrollAreaViewport::SetScrollOffsetX(float offset)
    {
        if (m_scrollOffsetX != offset)
        {
            m_scrollOffsetX = offset;
            InvalidateVisual();
        }
    }

    void CRadixScrollAreaViewport::SetScrollOffsetY(float offset)
    {
        if (m_scrollOffsetY != offset)
        {
            m_scrollOffsetY = offset;
            InvalidateVisual();
        }
    }

    void CRadixScrollAreaViewport::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 클리핑 영역 설정
        D2D1_RECT_F bounds = GetBounds();
        pRenderTarget->PushAxisAlignedClip(bounds, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        // 자식 컴포넌트 렌더링은 ArrangeOverride에서 오프셋 적용됨

        pRenderTarget->PopAxisAlignedClip();
    }

    D2D1_SIZE_F CRadixScrollAreaViewport::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        // 컨텐츠 크기 계산
        float maxWidth = 0;
        float maxHeight = 0;

        for (auto* pChild : m_children)
        {
            pChild->Measure(D2D1::SizeF(FLT_MAX, FLT_MAX));
            D2D1_SIZE_F childSize = pChild->GetDesiredSize();
            maxWidth = max(maxWidth, childSize.width);
            maxHeight = max(maxHeight, childSize.height);
        }

        m_contentSize = D2D1::SizeF(maxWidth, maxHeight);

        return availableSize;
    }

    void CRadixScrollAreaViewport::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        // 스크롤 오프셋 적용하여 자식 배치
        for (auto* pChild : m_children)
        {
            D2D1_SIZE_F childSize = pChild->GetDesiredSize();
            D2D1_RECT_F childRect = D2D1::RectF(
                finalRect.left - m_scrollOffsetX,
                finalRect.top - m_scrollOffsetY,
                finalRect.left - m_scrollOffsetX + childSize.width,
                finalRect.top - m_scrollOffsetY + childSize.height);
            pChild->Arrange(childRect);
        }
    }

    BOOL CRadixScrollAreaViewport::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
    {
        if (m_pScrollArea)
        {
            // 스크롤 델타 계산 (한 노치당 120)
            float scrollAmount = -static_cast<float>(zDelta) / 120.0f * 40.0f;  // 40px per notch

            D2D1_RECT_F bounds = GetBounds();
            float viewportHeight = bounds.bottom - bounds.top;
            float maxScrollY = max(0.0f, m_contentSize.height - viewportHeight);

            if (maxScrollY > 0)
            {
                float newOffsetY = m_scrollOffsetY + scrollAmount;
                newOffsetY = max(0.0f, min(maxScrollY, newOffsetY));

                float scrollPosition = newOffsetY / maxScrollY;
                m_pScrollArea->ScrollToY(scrollPosition);
            }
        }

        return TRUE;
    }

    // CRadixScrollAreaCorner
    IMPLEMENT_DYNAMIC(CRadixScrollAreaCorner, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixScrollAreaCorner, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixScrollAreaCorner::CRadixScrollAreaCorner()
    {
        m_bFocusable = false;
    }

    void CRadixScrollAreaCorner::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 코너 영역은 비어있음
    }

    D2D1_SIZE_F CRadixScrollAreaCorner::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float scrollbarSize = 8.0f;
        return D2D1::SizeF(scrollbarSize, scrollbarSize);
    }

    // CRadixScrollArea
    IMPLEMENT_DYNAMIC(CRadixScrollArea, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixScrollArea, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixScrollArea::CRadixScrollArea()
        : m_scrollbarVisibility(ScrollbarVisibility::Auto)
        , m_scrollbarSize(8.0f)
        , m_pViewport(nullptr)
        , m_pVerticalScrollbar(nullptr)
        , m_pHorizontalScrollbar(nullptr)
        , m_pCorner(nullptr)
    {
        m_bFocusable = true;
        m_accessibleRole = L"scrollarea";
    }

    CRadixScrollArea::~CRadixScrollArea()
    {
    }

    void CRadixScrollArea::SetScrollbarVisibility(ScrollbarVisibility visibility)
    {
        if (m_scrollbarVisibility != visibility)
        {
            m_scrollbarVisibility = visibility;
            InvalidateVisual();
        }
    }

    void CRadixScrollArea::SetScrollbarSize(float size)
    {
        if (m_scrollbarSize != size)
        {
            m_scrollbarSize = size;
            InvalidateVisual();
        }
    }

    void CRadixScrollArea::SetViewport(CRadixScrollAreaViewport* pViewport)
    {
        m_pViewport = pViewport;
        if (m_pViewport)
        {
            m_pViewport->SetScrollArea(this);
        }
    }

    void CRadixScrollArea::SetVerticalScrollbar(CRadixScrollAreaScrollbar* pScrollbar)
    {
        m_pVerticalScrollbar = pScrollbar;
        if (m_pVerticalScrollbar)
        {
            m_pVerticalScrollbar->SetScrollArea(this);
            m_pVerticalScrollbar->SetOrientation(ScrollbarOrientation::Vertical);
        }
    }

    void CRadixScrollArea::SetHorizontalScrollbar(CRadixScrollAreaScrollbar* pScrollbar)
    {
        m_pHorizontalScrollbar = pScrollbar;
        if (m_pHorizontalScrollbar)
        {
            m_pHorizontalScrollbar->SetScrollArea(this);
            m_pHorizontalScrollbar->SetOrientation(ScrollbarOrientation::Horizontal);
        }
    }

    void CRadixScrollArea::SetCorner(CRadixScrollAreaCorner* pCorner)
    {
        m_pCorner = pCorner;
    }

    void CRadixScrollArea::ScrollToX(float position)
    {
        position = max(0.0f, min(1.0f, position));

        if (m_pHorizontalScrollbar)
        {
            m_pHorizontalScrollbar->SetScrollPosition(position);
        }

        if (m_pViewport)
        {
            D2D1_SIZE_F contentSize = m_pViewport->GetContentSize();
            D2D1_RECT_F bounds = GetBounds();
            float viewportWidth = bounds.right - bounds.left - m_scrollbarSize;
            float maxScrollX = max(0.0f, contentSize.width - viewportWidth);
            m_pViewport->SetScrollOffsetX(maxScrollX * position);
        }
    }

    void CRadixScrollArea::ScrollToY(float position)
    {
        position = max(0.0f, min(1.0f, position));

        if (m_pVerticalScrollbar)
        {
            m_pVerticalScrollbar->SetScrollPosition(position);
        }

        if (m_pViewport)
        {
            D2D1_SIZE_F contentSize = m_pViewport->GetContentSize();
            D2D1_RECT_F bounds = GetBounds();
            float viewportHeight = bounds.bottom - bounds.top - m_scrollbarSize;
            float maxScrollY = max(0.0f, contentSize.height - viewportHeight);
            m_pViewport->SetScrollOffsetY(maxScrollY * position);
        }
    }

    void CRadixScrollArea::UpdateScrollbars()
    {
        if (!m_pViewport)
            return;

        D2D1_RECT_F bounds = GetBounds();
        D2D1_SIZE_F contentSize = m_pViewport->GetContentSize();
        float viewportWidth = bounds.right - bounds.left - m_scrollbarSize;
        float viewportHeight = bounds.bottom - bounds.top - m_scrollbarSize;

        // 수직 스크롤바 업데이트
        if (m_pVerticalScrollbar)
        {
            float ratioY = viewportHeight / contentSize.height;
            m_pVerticalScrollbar->SetViewportRatio(min(1.0f, ratioY));
        }

        // 수평 스크롤바 업데이트
        if (m_pHorizontalScrollbar)
        {
            float ratioX = viewportWidth / contentSize.width;
            m_pHorizontalScrollbar->SetViewportRatio(min(1.0f, ratioX));
        }
    }

    void CRadixScrollArea::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        UpdateScrollbars();
    }

    D2D1_SIZE_F CRadixScrollArea::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return availableSize;
    }

    void CRadixScrollArea::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float scrollbarWidth = m_scrollbarSize;
        bool needsVertical = false;
        bool needsHorizontal = false;

        // 스크롤바 필요 여부 판단
        if (m_pViewport)
        {
            D2D1_SIZE_F contentSize = m_pViewport->GetContentSize();
            float viewportWidth = finalRect.right - finalRect.left;
            float viewportHeight = finalRect.bottom - finalRect.top;

            needsVertical = contentSize.height > viewportHeight;
            needsHorizontal = contentSize.width > viewportWidth;
        }

        // 가시성에 따른 스크롤바 표시
        bool showVertical = false;
        bool showHorizontal = false;

        switch (m_scrollbarVisibility)
        {
        case ScrollbarVisibility::Auto:
            showVertical = needsVertical;
            showHorizontal = needsHorizontal;
            break;
        case ScrollbarVisibility::Always:
            showVertical = true;
            showHorizontal = true;
            break;
        case ScrollbarVisibility::Hover:
            showVertical = needsVertical && m_bHovered;
            showHorizontal = needsHorizontal && m_bHovered;
            break;
        case ScrollbarVisibility::Never:
            showVertical = false;
            showHorizontal = false;
            break;
        }

        // 뷰포트 영역 계산
        float viewportRight = showVertical ? (finalRect.right - scrollbarWidth) : finalRect.right;
        float viewportBottom = showHorizontal ? (finalRect.bottom - scrollbarWidth) : finalRect.bottom;

        // 뷰포트 배치
        if (m_pViewport)
        {
            m_pViewport->Arrange(D2D1::RectF(
                finalRect.left, finalRect.top,
                viewportRight, viewportBottom));
        }

        // 수직 스크롤바 배치
        if (m_pVerticalScrollbar && showVertical)
        {
            m_pVerticalScrollbar->Arrange(D2D1::RectF(
                viewportRight, finalRect.top,
                finalRect.right, viewportBottom));
            m_pVerticalScrollbar->SetVisible(true);
        }
        else if (m_pVerticalScrollbar)
        {
            m_pVerticalScrollbar->SetVisible(false);
        }

        // 수평 스크롤바 배치
        if (m_pHorizontalScrollbar && showHorizontal)
        {
            m_pHorizontalScrollbar->Arrange(D2D1::RectF(
                finalRect.left, viewportBottom,
                viewportRight, finalRect.bottom));
            m_pHorizontalScrollbar->SetVisible(true);
        }
        else if (m_pHorizontalScrollbar)
        {
            m_pHorizontalScrollbar->SetVisible(false);
        }

        // 코너 배치
        if (m_pCorner && showVertical && showHorizontal)
        {
            m_pCorner->Arrange(D2D1::RectF(
                viewportRight, viewportBottom,
                finalRect.right, finalRect.bottom));
            m_pCorner->SetVisible(true);
        }
        else if (m_pCorner)
        {
            m_pCorner->SetVisible(false);
        }

        UpdateScrollbars();
    }

} // namespace Radix
