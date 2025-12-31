#pragma once

#include "../../Core/Base/RadixComponent.h"
#include <queue>

namespace Radix
{
    // Forward declarations
    class CRadixToast;
    class CRadixToastViewport;

    // Toast 타입
    enum class ToastType
    {
        Default,
        Success,
        Error,
        Warning,
        Info
    };

    // Toast 위치
    enum class ToastPosition
    {
        TopLeft,
        TopCenter,
        TopRight,
        BottomLeft,
        BottomCenter,
        BottomRight
    };

    // Toast Swipe 방향
    enum class ToastSwipeDirection
    {
        Up,
        Down,
        Left,
        Right
    };

    // Toast 데이터
    struct ToastData
    {
        std::wstring Title;
        std::wstring Description;
        ToastType Type = ToastType::Default;
        int Duration = 5000; // ms, 0 = 무한
        bool Closable = true;
    };

    // Toast Title
    class CRadixToastTitle : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToastTitle)

    public:
        CRadixToastTitle();
        virtual ~CRadixToastTitle() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Toast Description
    class CRadixToastDescription : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToastDescription)

    public:
        CRadixToastDescription();
        virtual ~CRadixToastDescription() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Toast Action - 액션 버튼
    class CRadixToastAction : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToastAction)

    public:
        CRadixToastAction();
        virtual ~CRadixToastAction() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        void SetToast(CRadixToast* pToast) { m_pToast = pToast; }

        void SetOnAction(EventHandler<EventArgs> handler) { m_onActionHandler = handler; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        CRadixToast* m_pToast;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<EventArgs> m_onActionHandler;
    };

    // Toast Close - 닫기 버튼
    class CRadixToastClose : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToastClose)

    public:
        CRadixToastClose();
        virtual ~CRadixToastClose() = default;

        void SetToast(CRadixToast* pToast) { m_pToast = pToast; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixToast* m_pToast;

        void DrawCloseIcon(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect);
    };

    // Toast 컴포넌트 - 알림 메시지
    class CRadixToast : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToast)

    public:
        CRadixToast();
        virtual ~CRadixToast();

        // 상태
        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();

        // 속성
        ToastType GetType() const { return m_type; }
        void SetType(ToastType type);

        int GetDuration() const { return m_duration; }
        void SetDuration(int ms) { m_duration = ms; }

        // 하위 컴포넌트
        void SetTitle(CRadixToastTitle* pTitle);
        void SetDescription(CRadixToastDescription* pDescription);
        void SetAction(CRadixToastAction* pAction);
        void SetCloseButton(CRadixToastClose* pClose);

        // Viewport 설정
        void SetViewport(CRadixToastViewport* pViewport) { m_pViewport = pViewport; }

        // 이벤트
        void SetOnOpenChange(EventHandler<ValueChangedEventArgs<bool>> handler)
        {
            m_onOpenChangeHandler = handler;
        }

        void SetOnClose(EventHandler<EventArgs> handler)
        {
            m_onCloseHandler = handler;
        }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        afx_msg void OnTimer(UINT_PTR nIDEvent);

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bOpen;
        ToastType m_type;
        int m_duration;

        CRadixToastTitle* m_pTitle;
        CRadixToastDescription* m_pDescription;
        CRadixToastAction* m_pAction;
        CRadixToastClose* m_pCloseButton;
        CRadixToastViewport* m_pViewport;

        EventHandler<ValueChangedEventArgs<bool>> m_onOpenChangeHandler;
        EventHandler<EventArgs> m_onCloseHandler;

        static const UINT_PTR TIMER_AUTO_CLOSE = 1;

        Color GetTypeColor() const;
        void StartAutoCloseTimer();
        void StopAutoCloseTimer();
    };

    // Toast Viewport - Toast들을 표시하는 영역
    // https://www.radix-ui.com/primitives/docs/components/toast
    class CRadixToastViewport : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToastViewport)

    public:
        CRadixToastViewport();
        virtual ~CRadixToastViewport();

        // 위치
        ToastPosition GetPosition() const { return m_position; }
        void SetPosition(ToastPosition position);

        // Toast 관리
        void AddToast(CRadixToast* pToast);
        void RemoveToast(CRadixToast* pToast);

        // 간편 API
        CRadixToast* ShowToast(const ToastData& data);

        // Hot key (일반적으로 F8)
        void SetHotkey(UINT vk) { m_hotkey = vk; }

        // 스택 순서 (최신이 위/아래)
        bool GetNewestOnTop() const { return m_bNewestOnTop; }
        void SetNewestOnTop(bool newestOnTop) { m_bNewestOnTop = newestOnTop; }

        // 최대 표시 개수
        int GetMaxToasts() const { return m_maxToasts; }
        void SetMaxToasts(int max) { m_maxToasts = max; }

        // Gap between toasts
        float GetGap() const { return m_gap; }
        void SetGap(float gap) { m_gap = gap; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        ToastPosition m_position;
        std::vector<CRadixToast*> m_toasts;
        UINT m_hotkey;
        bool m_bNewestOnTop;
        int m_maxToasts;
        float m_gap;

        void UpdateLayout();
    };

    // Toast Provider - 전역 Toast 관리자
    class CRadixToastProvider
    {
    public:
        static CRadixToastProvider& GetInstance();

        void SetViewport(CRadixToastViewport* pViewport);
        CRadixToastViewport* GetViewport() const { return m_pViewport; }

        // 간편 API
        CRadixToast* Toast(const std::wstring& title, const std::wstring& description = L"");
        CRadixToast* Success(const std::wstring& title, const std::wstring& description = L"");
        CRadixToast* Error(const std::wstring& title, const std::wstring& description = L"");
        CRadixToast* Warning(const std::wstring& title, const std::wstring& description = L"");
        CRadixToast* Info(const std::wstring& title, const std::wstring& description = L"");

    private:
        CRadixToastProvider() : m_pViewport(nullptr) {}
        CRadixToastViewport* m_pViewport;

        CRadixToast* ShowToast(ToastType type, const std::wstring& title, const std::wstring& description);
    };

} // namespace Radix
