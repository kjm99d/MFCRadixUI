#pragma once

#include "../RadixTypes.h"
#include "../D2D/RadixD2DFactory.h"
#include "../Theme/RadixTheme.h"
#include "IRadixComponent.h"
#include <vector>

namespace Radix
{
    // 모든 Radix 컴포넌트의 기본 클래스
    // OCP 원칙 - 확장에 열려있고 수정에 닫혀있음
    class CRadixComponent : public CWnd,
                            public IRenderable,
                            public IInteractive,
                            public ILayoutable,
                            public IThemeable,
                            public IAccessible
    {
        DECLARE_DYNAMIC(CRadixComponent)

    public:
        CRadixComponent();
        virtual ~CRadixComponent();

        // 생성
        virtual BOOL Create(CWnd* pParentWnd, const CRect& rect, UINT nID = 0);

        // IRenderable 구현
        void Render(ID2D1RenderTarget* pRenderTarget) override;
        void RenderBackground(ID2D1RenderTarget* pRenderTarget) { OnRenderBackground(pRenderTarget); }
        void InvalidateVisual() override;

        // IInteractive 구현
        bool IsEnabled() const override { return m_bEnabled; }
        void SetEnabled(bool enabled) override;
        bool IsFocusable() const override { return m_bFocusable; }
        void SetFocusable(bool focusable) override { m_bFocusable = focusable; }
        bool HasFocus() const override { return m_bFocused; }
        void SetFocus() override;
        void KillFocus() override;
        void SetFocused(bool focused) { m_bFocused = focused; InvalidateVisual(); }

        // ILayoutable 구현
        D2D1_SIZE_F GetDesiredSize() const override { return m_desiredSize; }
        void Measure(D2D1_SIZE_F availableSize) override;
        void Arrange(D2D1_RECT_F finalRect) override;
        D2D1_RECT_F GetBounds() const override;

        // IThemeable 구현
        void SetTheme(ITheme* pTheme) override;
        ITheme* GetTheme() const override { return m_pTheme; }
        void OnThemeChanged() override;

        // IAccessible 구현
        std::wstring GetAccessibleName() const override { return m_accessibleName; }
        void SetAccessibleName(const std::wstring& name) override { m_accessibleName = name; }
        std::wstring GetAccessibleDescription() const override { return m_accessibleDescription; }
        void SetAccessibleDescription(const std::wstring& description) override { m_accessibleDescription = description; }
        std::wstring GetAccessibleRole() const override { return m_accessibleRole; }
        void SetAccessibleRole(const std::wstring& role) { m_accessibleRole = role; }

        // 가시성
        bool IsVisible() const { return m_bVisible; }
        void SetVisible(bool visible);

        // 자식 컴포넌트 관리
        void AddChild(CRadixComponent* pChild);
        void RemoveChild(CRadixComponent* pChild);
        const std::vector<CRadixComponent*>& GetChildren() const { return m_children; }

        // 상태 접근
        ComponentState GetState() const { return m_state; }
        bool IsHovered() const { return m_bHovered; }
        bool IsPressed() const { return m_bPressed; }

        // 스타일
        void SetPadding(const Thickness& padding) { m_padding = padding; InvalidateVisual(); }
        Thickness GetPadding() const { return m_padding; }
        void SetMargin(const Thickness& margin) { m_margin = margin; InvalidateVisual(); }
        Thickness GetMargin() const { return m_margin; }
        void SetCornerRadius(const CornerRadius& radius) { m_cornerRadius = radius; InvalidateVisual(); }
        CornerRadius GetCornerRadius() const { return m_cornerRadius; }

        // 옵저버 등록
        void AddObserver(IComponentObserver* pObserver);
        void RemoveObserver(IComponentObserver* pObserver);

    protected:
        // 오버라이드 가능한 렌더링 메서드 (템플릿 메서드 패턴)
        virtual void OnRender(ID2D1RenderTarget* pRenderTarget) = 0;
        virtual void OnRenderBackground(ID2D1RenderTarget* pRenderTarget);
        virtual void OnRenderBorder(ID2D1RenderTarget* pRenderTarget);
        virtual void OnRenderForeground(ID2D1RenderTarget* pRenderTarget) {}
        virtual void OnRenderOverlay(ID2D1RenderTarget* pRenderTarget) {}

        // 상태 변경 이벤트
        virtual void OnStateChanged(ComponentState oldState, ComponentState newState);
        virtual void OnEnabledChanged(bool enabled) {}
        virtual void OnFocusChanged(bool focused) {}
        virtual void OnHoverChanged(bool hovered) {}
        virtual void OnPressedChanged(bool pressed) {}

        // 크기 계산
        virtual D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize);
        virtual void ArrangeOverride(D2D1_RECT_F finalRect);

        // Direct2D 리소스 관리
        virtual HRESULT CreateDeviceResources();
        virtual void DiscardDeviceResources();

        // 유틸리티
        D2D1_RECT_F GetContentRect() const;
        void UpdateState();
        void NotifyObservers(ComponentState newState);

        // 브러시 캐싱 헬퍼
        ID2D1SolidColorBrush* GetCachedBrush(const Color& color);

    protected:
        // Direct2D 리소스
        ComPtr<ID2D1HwndRenderTarget> m_pRenderTarget;
        std::map<UINT32, ComPtr<ID2D1SolidColorBrush>> m_brushCache;
        ComPtr<IDWriteTextFormat> m_pTextFormat;

        // 상태
        ComponentState m_state;
        bool m_bEnabled;
        bool m_bFocused;
        bool m_bHovered;
        bool m_bPressed;
        bool m_bFocusable;
        bool m_bVisible;

        // 자식 컴포넌트
        std::vector<CRadixComponent*> m_children;

        // 레이아웃
        D2D1_SIZE_F m_desiredSize;
        Thickness m_padding;
        Thickness m_margin;
        CornerRadius m_cornerRadius;

        // 테마
        ITheme* m_pTheme;

        // 접근성
        std::wstring m_accessibleName;
        std::wstring m_accessibleDescription;
        std::wstring m_accessibleRole;

        // 옵저버
        std::vector<IComponentObserver*> m_observers;

        // 메시지 핸들러
        afx_msg void OnPaint();
        afx_msg void OnSize(UINT nType, int cx, int cy);
        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg void OnMouseLeave();
        afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
        afx_msg void OnSetFocus(CWnd* pOldWnd);
        afx_msg void OnKillFocus(CWnd* pNewWnd);
        afx_msg BOOL OnEraseBkgnd(CDC* pDC);
        afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
        afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
        afx_msg LRESULT OnMouseLeaveMessage(WPARAM wParam, LPARAM lParam);
        afx_msg void OnTimer(UINT_PTR nIDEvent);
        afx_msg void OnDestroy();

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bMouseTracking;
        bool m_bDeviceResourcesValid;
    };

} // namespace Radix
