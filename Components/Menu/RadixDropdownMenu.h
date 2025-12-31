#pragma once

#include "RadixMenuBase.h"

namespace Radix
{
    // Forward declaration
    class CRadixDropdownMenu;

    // DropdownMenu Trigger - 메뉴를 여는 버튼
    class CRadixDropdownMenuTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixDropdownMenuTrigger)

    public:
        CRadixDropdownMenuTrigger();
        virtual ~CRadixDropdownMenuTrigger() = default;

        void SetDropdownMenu(CRadixDropdownMenu* pMenu) { m_pMenu = pMenu; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixDropdownMenu* m_pMenu;
    };

    // DropdownMenu Content - 메뉴 컨텐츠
    class CRadixDropdownMenuContent : public CRadixMenuContent
    {
        DECLARE_DYNAMIC(CRadixDropdownMenuContent)

    public:
        CRadixDropdownMenuContent();
        virtual ~CRadixDropdownMenuContent() = default;

        void SetDropdownMenu(CRadixDropdownMenu* pMenu) { m_pMenu = pMenu; }

        void CloseMenu() override;

    protected:
        DECLARE_MESSAGE_MAP()

    private:
        CRadixDropdownMenu* m_pMenu;
    };

    // DropdownMenu 컴포넌트
    // https://www.radix-ui.com/primitives/docs/components/dropdown-menu
    class CRadixDropdownMenu : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixDropdownMenu)

    public:
        CRadixDropdownMenu();
        virtual ~CRadixDropdownMenu();

        // 열림/닫힘
        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();
        void Toggle();

        // 모달 여부
        bool IsModal() const { return m_bModal; }
        void SetModal(bool modal) { m_bModal = modal; }

        // 하위 컴포넌트
        void SetTrigger(CRadixDropdownMenuTrigger* pTrigger);
        void SetContent(CRadixDropdownMenuContent* pContent);

        CRadixDropdownMenuTrigger* GetTrigger() const { return m_pTrigger; }
        CRadixDropdownMenuContent* GetContent() const { return m_pContent; }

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

        CRadixDropdownMenuTrigger* m_pTrigger;
        CRadixDropdownMenuContent* m_pContent;

        EventHandler<ValueChangedEventArgs<bool>> m_onOpenChangeHandler;

        void UpdateContentPosition();
    };

} // namespace Radix
