#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // ScrollArea 스크롤바 방향
    enum class ScrollbarOrientation
    {
        Vertical,
        Horizontal
    };

    // ScrollArea 스크롤바 가시성
    enum class ScrollbarVisibility
    {
        Auto,       // 필요할 때만 표시
        Always,     // 항상 표시
        Hover,      // 호버 시에만 표시
        Never       // 항상 숨김
    };

    // Forward declarations
    class CRadixScrollArea;

    // ScrollArea Scrollbar - 스크롤바
    class CRadixScrollAreaScrollbar : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixScrollAreaScrollbar)

    public:
        CRadixScrollAreaScrollbar();
        virtual ~CRadixScrollAreaScrollbar() = default;

        ScrollbarOrientation GetOrientation() const { return m_orientation; }
        void SetOrientation(ScrollbarOrientation orientation);

        void SetScrollArea(CRadixScrollArea* pScrollArea) { m_pScrollArea = pScrollArea; }

        // 스크롤 위치 (0.0 ~ 1.0)
        float GetScrollPosition() const { return m_scrollPosition; }
        void SetScrollPosition(float position);

        // 뷰포트 비율 (가시 영역 / 전체 컨텐츠)
        float GetViewportRatio() const { return m_viewportRatio; }
        void SetViewportRatio(float ratio);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
        afx_msg void OnMouseMove(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        ScrollbarOrientation m_orientation;
        CRadixScrollArea* m_pScrollArea;
        float m_scrollPosition;
        float m_viewportRatio;
        bool m_bDragging;
        float m_dragStartPosition;
        float m_dragStartScroll;

        D2D1_RECT_F GetThumbRect() const;
    };

    // ScrollArea Thumb - 스크롤바 썸
    class CRadixScrollAreaThumb : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixScrollAreaThumb)

    public:
        CRadixScrollAreaThumb();
        virtual ~CRadixScrollAreaThumb() = default;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()
    };

    // ScrollArea Viewport - 스크롤 가능 영역
    class CRadixScrollAreaViewport : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixScrollAreaViewport)

    public:
        CRadixScrollAreaViewport();
        virtual ~CRadixScrollAreaViewport() = default;

        void SetScrollArea(CRadixScrollArea* pScrollArea) { m_pScrollArea = pScrollArea; }

        // 스크롤 오프셋
        float GetScrollOffsetX() const { return m_scrollOffsetX; }
        void SetScrollOffsetX(float offset);

        float GetScrollOffsetY() const { return m_scrollOffsetY; }
        void SetScrollOffsetY(float offset);

        // 컨텐츠 크기
        D2D1_SIZE_F GetContentSize() const { return m_contentSize; }
        void SetContentSize(D2D1_SIZE_F size) { m_contentSize = size; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixScrollArea* m_pScrollArea;
        float m_scrollOffsetX;
        float m_scrollOffsetY;
        D2D1_SIZE_F m_contentSize;
    };

    // ScrollArea Corner - 스크롤바 교차 영역
    class CRadixScrollAreaCorner : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixScrollAreaCorner)

    public:
        CRadixScrollAreaCorner();
        virtual ~CRadixScrollAreaCorner() = default;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()
    };

    // ScrollArea 컴포넌트 - 스크롤 영역
    // https://www.radix-ui.com/primitives/docs/components/scroll-area
    class CRadixScrollArea : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixScrollArea)

    public:
        CRadixScrollArea();
        virtual ~CRadixScrollArea();

        // 스크롤바 가시성
        ScrollbarVisibility GetScrollbarVisibility() const { return m_scrollbarVisibility; }
        void SetScrollbarVisibility(ScrollbarVisibility visibility);

        // 스크롤바 크기
        float GetScrollbarSize() const { return m_scrollbarSize; }
        void SetScrollbarSize(float size);

        // 하위 컴포넌트
        void SetViewport(CRadixScrollAreaViewport* pViewport);
        void SetVerticalScrollbar(CRadixScrollAreaScrollbar* pScrollbar);
        void SetHorizontalScrollbar(CRadixScrollAreaScrollbar* pScrollbar);
        void SetCorner(CRadixScrollAreaCorner* pCorner);

        CRadixScrollAreaViewport* GetViewport() const { return m_pViewport; }

        // 스크롤 (0.0 ~ 1.0)
        void ScrollToX(float position);
        void ScrollToY(float position);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        ScrollbarVisibility m_scrollbarVisibility;
        float m_scrollbarSize;

        CRadixScrollAreaViewport* m_pViewport;
        CRadixScrollAreaScrollbar* m_pVerticalScrollbar;
        CRadixScrollAreaScrollbar* m_pHorizontalScrollbar;
        CRadixScrollAreaCorner* m_pCorner;

        void UpdateScrollbars();
    };

} // namespace Radix
