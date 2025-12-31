#pragma once

#include "RadixMenuBase.h"

namespace Radix
{
    // Forward declaration
    class CRadixContextMenu;

    // ContextMenu Trigger - 우클릭 영역
    class CRadixContextMenuTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixContextMenuTrigger)

    public:
        CRadixContextMenuTrigger();
        virtual ~CRadixContextMenuTrigger() = default;

        void SetContextMenu(CRadixContextMenu* pMenu) { m_pMenu = pMenu; }

        // 비활성화 시 우클릭 무시
        bool IsContextMenuDisabled() const { return m_bContextMenuDisabled; }
        void SetContextMenuDisabled(bool disabled) { m_bContextMenuDisabled = disabled; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
        afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixContextMenu* m_pMenu;
        bool m_bContextMenuDisabled;
        CPoint m_lastContextPoint;
    };

    // ContextMenu Content - 메뉴 컨텐츠
    class CRadixContextMenuContent : public CRadixMenuContent
    {
        DECLARE_DYNAMIC(CRadixContextMenuContent)

    public:
        CRadixContextMenuContent();
        virtual ~CRadixContextMenuContent() = default;

        void SetContextMenu(CRadixContextMenu* pMenu) { m_pMenu = pMenu; }

        // 포인트 위치에 표시
        void ShowAt(CPoint point, CWnd* pParent);

        void CloseMenu() override;

    protected:
        DECLARE_MESSAGE_MAP()

    private:
        CRadixContextMenu* m_pMenu;
    };

    // ContextMenu 컴포넌트 - 우클릭 컨텍스트 메뉴
    // https://www.radix-ui.com/primitives/docs/components/context-menu
    class CRadixContextMenu : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixContextMenu)

    public:
        CRadixContextMenu();
        virtual ~CRadixContextMenu();

        // 열림/닫힘
        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Close();

        // 특정 위치에 표시
        void ShowAt(CPoint point);

        // 하위 컴포넌트
        void SetTrigger(CRadixContextMenuTrigger* pTrigger);
        void SetContent(CRadixContextMenuContent* pContent);

        CRadixContextMenuTrigger* GetTrigger() const { return m_pTrigger; }
        CRadixContextMenuContent* GetContent() const { return m_pContent; }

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

        CRadixContextMenuTrigger* m_pTrigger;
        CRadixContextMenuContent* m_pContent;

        EventHandler<ValueChangedEventArgs<bool>> m_onOpenChangeHandler;
    };

} // namespace Radix
