#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Forward declarations
    class CRadixHoverCard;

    // HoverCard 위치
    enum class HoverCardSide
    {
        Top,
        Right,
        Bottom,
        Left
    };

    enum class HoverCardAlign
    {
        Start,
        Center,
        End
    };

    // Forward declaration
    class CRadixHoverCardContent;

    // HoverCard Trigger - 호버 카드를 표시할 대상
    class CRadixHoverCardTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixHoverCardTrigger)

        friend class CRadixHoverCardContent;  // CRadixHoverCardContent가 StopCloseTimer 접근 허용

    public:
        CRadixHoverCardTrigger();
        virtual ~CRadixHoverCardTrigger() = default;

        void SetHoverCard(CRadixHoverCard* pHoverCard) { m_pHoverCard = pHoverCard; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg void OnMouseLeave();
        afx_msg void OnTimer(UINT_PTR nIDEvent);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixHoverCard* m_pHoverCard;
        bool m_bMouseTracking;

        static const UINT_PTR TIMER_OPEN_DELAY = 1;
        static const UINT_PTR TIMER_CLOSE_DELAY = 2;

        void StartOpenTimer();
        void StopOpenTimer();
        void StartCloseTimer();
        void StopCloseTimer();
    };

    // HoverCard Content - 호버 카드 내용
    class CRadixHoverCardContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixHoverCardContent)

    public:
        CRadixHoverCardContent();
        virtual ~CRadixHoverCardContent();

        void SetHoverCard(CRadixHoverCard* pHoverCard) { m_pHoverCard = pHoverCard; }

        HoverCardSide GetSide() const { return m_side; }
        void SetSide(HoverCardSide side) { m_side = side; }

        HoverCardAlign GetAlign() const { return m_align; }
        void SetAlign(HoverCardAlign align) { m_align = align; }

        int GetSideOffset() const { return m_sideOffset; }
        void SetSideOffset(int offset) { m_sideOffset = offset; }

        void Show(CRect anchorRect, CWnd* pParent);
        void Hide();

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg void OnMouseLeave();
        afx_msg void OnTimer(UINT_PTR nIDEvent);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixHoverCard* m_pHoverCard;
        HoverCardSide m_side;
        HoverCardAlign m_align;
        int m_sideOffset;
        bool m_bMouseTracking;

        static const UINT_PTR TIMER_CLOSE_DELAY = 1;

        CPoint CalculatePosition(CRect anchorRect, D2D1_SIZE_F contentSize);
        void StartCloseTimer();
        void StopCloseTimer();
    };

    // HoverCard Arrow - 화살표
    class CRadixHoverCardArrow : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixHoverCardArrow)

    public:
        CRadixHoverCardArrow();
        virtual ~CRadixHoverCardArrow() = default;

        void SetSide(HoverCardSide side) { m_side = side; }

        float GetWidth() const { return m_width; }
        void SetWidth(float width) { m_width = width; }

        float GetHeight() const { return m_height; }
        void SetHeight(float height) { m_height = height; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        HoverCardSide m_side;
        float m_width;
        float m_height;
    };

    // HoverCard 컴포넌트 - 호버 시 표시되는 카드
    // https://www.radix-ui.com/primitives/docs/components/hover-card
    class CRadixHoverCard : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixHoverCard)

    public:
        CRadixHoverCard();
        virtual ~CRadixHoverCard();

        // 열림/닫힘
        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();

        // 딜레이 설정
        int GetOpenDelay() const { return m_openDelay; }
        void SetOpenDelay(int ms) { m_openDelay = ms; }

        int GetCloseDelay() const { return m_closeDelay; }
        void SetCloseDelay(int ms) { m_closeDelay = ms; }

        // 하위 컴포넌트 설정
        void SetTrigger(CRadixHoverCardTrigger* pTrigger);
        void SetContent(CRadixHoverCardContent* pContent);
        void SetArrow(CRadixHoverCardArrow* pArrow);

        CRadixHoverCardTrigger* GetTrigger() const { return m_pTrigger; }
        CRadixHoverCardContent* GetContent() const { return m_pContent; }

        // 이벤트
        void SetOnOpenChange(EventHandler<ValueChangedEventArgs<bool>> handler)
        {
            m_onOpenChangeHandler = handler;
        }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bOpen;
        int m_openDelay;
        int m_closeDelay;

        CRadixHoverCardTrigger* m_pTrigger;
        CRadixHoverCardContent* m_pContent;
        CRadixHoverCardArrow* m_pArrow;

        EventHandler<ValueChangedEventArgs<bool>> m_onOpenChangeHandler;

        void UpdateContentPosition();

        friend class CRadixHoverCardTrigger;
        friend class CRadixHoverCardContent;
    };

} // namespace Radix
