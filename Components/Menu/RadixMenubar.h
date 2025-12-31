#pragma once

#include "RadixMenuBase.h"
#include <vector>

namespace Radix
{
    // Forward declarations
    class CRadixMenubar;
    class CRadixMenubarMenu;

    // Menubar Trigger - 메뉴바 아이템 (File, Edit 등)
    class CRadixMenubarTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixMenubarTrigger)

    public:
        CRadixMenubarTrigger();
        virtual ~CRadixMenubarTrigger() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        void SetMenubarMenu(CRadixMenubarMenu* pMenu) { m_pMenu = pMenu; }
        void SetMenubar(CRadixMenubar* pMenubar) { m_pMenubar = pMenubar; }

        bool IsActive() const { return m_bActive; }
        void SetActive(bool active);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
        afx_msg void OnMouseMove(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        CRadixMenubarMenu* m_pMenu;
        CRadixMenubar* m_pMenubar;
        bool m_bActive;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Menubar Content - 메뉴바 드롭다운 컨텐츠
    class CRadixMenubarContent : public CRadixMenuContent
    {
        DECLARE_DYNAMIC(CRadixMenubarContent)

    public:
        CRadixMenubarContent();
        virtual ~CRadixMenubarContent() = default;

        void SetMenubar(CRadixMenubar* pMenubar) { m_pMenubar = pMenubar; }
        void SetMenubarMenu(CRadixMenubarMenu* pMenu) { m_pMenu = pMenu; }

        void CloseMenu() override;

    protected:
        DECLARE_MESSAGE_MAP()

    private:
        CRadixMenubar* m_pMenubar;
        CRadixMenubarMenu* m_pMenu;
    };

    // Menubar Menu - 개별 메뉴 (트리거 + 컨텐츠)
    class CRadixMenubarMenu : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixMenubarMenu)

    public:
        CRadixMenubarMenu();
        virtual ~CRadixMenubarMenu();

        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();

        void SetTrigger(CRadixMenubarTrigger* pTrigger);
        void SetContent(CRadixMenubarContent* pContent);
        void SetMenubar(CRadixMenubar* pMenubar);

        CRadixMenubarTrigger* GetTrigger() const { return m_pTrigger; }
        CRadixMenubarContent* GetContent() const { return m_pContent; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bOpen;
        CRadixMenubarTrigger* m_pTrigger;
        CRadixMenubarContent* m_pContent;
        CRadixMenubar* m_pMenubar;

        void UpdateContentPosition();
    };

    // Menubar 컴포넌트 - 수평 메뉴바
    // https://www.radix-ui.com/primitives/docs/components/menubar
    class CRadixMenubar : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixMenubar)

    public:
        CRadixMenubar();
        virtual ~CRadixMenubar();

        // 메뉴 관리
        void AddMenu(CRadixMenubarMenu* pMenu);
        void RemoveMenu(CRadixMenubarMenu* pMenu);

        // 현재 열린 메뉴
        CRadixMenubarMenu* GetActiveMenu() const { return m_pActiveMenu; }
        void SetActiveMenu(CRadixMenubarMenu* pMenu);

        // 메뉴 네비게이션 활성화 여부
        bool IsNavigating() const { return m_bNavigating; }
        void SetNavigating(bool navigating);

        // 메뉴바 순환 (Alt 키 처리용)
        void ActivateFirstMenu();
        void DeactivateAll();

        // 다음/이전 메뉴로 이동
        void NavigateNext();
        void NavigatePrev();

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

        DECLARE_MESSAGE_MAP()

    private:
        std::vector<CRadixMenubarMenu*> m_menus;
        CRadixMenubarMenu* m_pActiveMenu;
        bool m_bNavigating;

        int GetMenuIndex(CRadixMenubarMenu* pMenu) const;
    };

} // namespace Radix
