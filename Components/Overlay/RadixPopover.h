#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Forward declarations
    class CRadixPopover;

    // Popover 정렬 위치
    enum class PopoverSide
    {
        Top,
        Right,
        Bottom,
        Left
    };

    enum class PopoverAlign
    {
        Start,
        Center,
        End
    };

    // Popover Anchor - 팝오버 기준점
    class CRadixPopoverAnchor : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPopoverAnchor)

    public:
        CRadixPopoverAnchor();
        virtual ~CRadixPopoverAnchor() = default;

        void SetPopover(CRadixPopover* pPopover) { m_pPopover = pPopover; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        CRadixPopover* m_pPopover;
    };

    // Popover Trigger - 팝오버 트리거 버튼
    class CRadixPopoverTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPopoverTrigger)

    public:
        CRadixPopoverTrigger();
        virtual ~CRadixPopoverTrigger() = default;

        void SetPopover(CRadixPopover* pPopover) { m_pPopover = pPopover; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixPopover* m_pPopover;
    };

    // Popover Content - 팝오버 내용
    class CRadixPopoverContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPopoverContent)

    public:
        CRadixPopoverContent();
        virtual ~CRadixPopoverContent();

        void SetPopover(CRadixPopover* pPopover) { m_pPopover = pPopover; }

        PopoverSide GetSide() const { return m_side; }
        void SetSide(PopoverSide side) { m_side = side; }

        PopoverAlign GetAlign() const { return m_align; }
        void SetAlign(PopoverAlign align) { m_align = align; }

        int GetSideOffset() const { return m_sideOffset; }
        void SetSideOffset(int offset) { m_sideOffset = offset; }

        int GetAlignOffset() const { return m_alignOffset; }
        void SetAlignOffset(int offset) { m_alignOffset = offset; }

        void Show(CRect anchorRect, CWnd* pParent);
        void Hide();

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnKillFocus(CWnd* pNewWnd);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixPopover* m_pPopover;
        PopoverSide m_side;
        PopoverAlign m_align;
        int m_sideOffset;
        int m_alignOffset;

        CPoint CalculatePosition(CRect anchorRect, D2D1_SIZE_F contentSize);
    };

    // Popover Close - 닫기 버튼
    class CRadixPopoverClose : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPopoverClose)

    public:
        CRadixPopoverClose();
        virtual ~CRadixPopoverClose() = default;

        void SetPopover(CRadixPopover* pPopover) { m_pPopover = pPopover; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixPopover* m_pPopover;

        void DrawCloseIcon(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect);
    };

    // Popover Arrow - 화살표
    class CRadixPopoverArrow : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPopoverArrow)

    public:
        CRadixPopoverArrow();
        virtual ~CRadixPopoverArrow() = default;

        void SetSide(PopoverSide side) { m_side = side; }

        float GetWidth() const { return m_width; }
        void SetWidth(float width) { m_width = width; }

        float GetHeight() const { return m_height; }
        void SetHeight(float height) { m_height = height; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        PopoverSide m_side;
        float m_width;
        float m_height;
    };

    // Popover 컴포넌트 - 플로팅 패널
    // https://www.radix-ui.com/primitives/docs/components/popover
    class CRadixPopover : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPopover)

    public:
        CRadixPopover();
        virtual ~CRadixPopover();

        // 열림/닫힘
        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();
        void Toggle();

        // 모달 여부
        bool IsModal() const { return m_bModal; }
        void SetModal(bool modal) { m_bModal = modal; }

        // 하위 컴포넌트 설정
        void SetTrigger(CRadixPopoverTrigger* pTrigger);
        void SetContent(CRadixPopoverContent* pContent);
        void SetAnchor(CRadixPopoverAnchor* pAnchor);
        void SetCloseButton(CRadixPopoverClose* pClose);
        void SetArrow(CRadixPopoverArrow* pArrow);

        CRadixPopoverTrigger* GetTrigger() const { return m_pTrigger; }
        CRadixPopoverContent* GetContent() const { return m_pContent; }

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
        bool m_bModal;

        CRadixPopoverTrigger* m_pTrigger;
        CRadixPopoverContent* m_pContent;
        CRadixPopoverAnchor* m_pAnchor;
        CRadixPopoverClose* m_pCloseButton;
        CRadixPopoverArrow* m_pArrow;

        EventHandler<ValueChangedEventArgs<bool>> m_onOpenChangeHandler;

        void UpdateContentPosition();
    };

} // namespace Radix
