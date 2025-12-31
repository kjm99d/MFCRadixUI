#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Forward declarations
    class CRadixAlertDialog;

    // AlertDialog Overlay - 배경 오버레이
    class CRadixAlertDialogOverlay : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAlertDialogOverlay)

    public:
        CRadixAlertDialogOverlay();
        virtual ~CRadixAlertDialogOverlay() = default;

        void SetDialog(CRadixAlertDialog* pDialog) { m_pDialog = pDialog; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        CRadixAlertDialog* m_pDialog;
    };

    // AlertDialog Content - 다이얼로그 내용
    class CRadixAlertDialogContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAlertDialogContent)

    public:
        CRadixAlertDialogContent();
        virtual ~CRadixAlertDialogContent() = default;

        void SetDialog(CRadixAlertDialog* pDialog) { m_pDialog = pDialog; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixAlertDialog* m_pDialog;
    };

    // AlertDialog Title
    class CRadixAlertDialogTitle : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAlertDialogTitle)

    public:
        CRadixAlertDialogTitle();
        virtual ~CRadixAlertDialogTitle() = default;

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

    // AlertDialog Description
    class CRadixAlertDialogDescription : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAlertDialogDescription)

    public:
        CRadixAlertDialogDescription();
        virtual ~CRadixAlertDialogDescription() = default;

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

    // AlertDialog Cancel Button - 취소 버튼
    class CRadixAlertDialogCancel : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAlertDialogCancel)

    public:
        CRadixAlertDialogCancel();
        virtual ~CRadixAlertDialogCancel() = default;

        void SetDialog(CRadixAlertDialog* pDialog) { m_pDialog = pDialog; }

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        void SetOnCancel(EventHandler<EventArgs> handler) { m_onCancelHandler = handler; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixAlertDialog* m_pDialog;
        std::wstring m_text;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<EventArgs> m_onCancelHandler;
    };

    // AlertDialog Action Button - 확인/액션 버튼
    class CRadixAlertDialogAction : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAlertDialogAction)

    public:
        CRadixAlertDialogAction();
        virtual ~CRadixAlertDialogAction() = default;

        void SetDialog(CRadixAlertDialog* pDialog) { m_pDialog = pDialog; }

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        // 위험한 액션 여부 (빨간색 버튼)
        bool IsDestructive() const { return m_bDestructive; }
        void SetDestructive(bool destructive);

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
        CRadixAlertDialog* m_pDialog;
        std::wstring m_text;
        bool m_bDestructive;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<EventArgs> m_onActionHandler;

        Color GetBackgroundColor() const;
    };

    // AlertDialog Trigger - 다이얼로그를 여는 트리거
    class CRadixAlertDialogTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAlertDialogTrigger)

    public:
        CRadixAlertDialogTrigger();
        virtual ~CRadixAlertDialogTrigger() = default;

        void SetDialog(CRadixAlertDialog* pDialog) { m_pDialog = pDialog; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixAlertDialog* m_pDialog;
    };

    // AlertDialog 컴포넌트 - 확인이 필요한 모달 다이얼로그
    // https://www.radix-ui.com/primitives/docs/components/alert-dialog
    // Dialog와 달리 오버레이 클릭으로 닫히지 않음 (명시적 확인/취소 필요)
    class CRadixAlertDialog : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAlertDialog)

    public:
        CRadixAlertDialog();
        virtual ~CRadixAlertDialog();

        // 열림/닫힘
        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();

        // 하위 컴포넌트
        void SetTrigger(CRadixAlertDialogTrigger* pTrigger);
        void SetOverlay(CRadixAlertDialogOverlay* pOverlay);
        void SetContent(CRadixAlertDialogContent* pContent);
        void SetTitle(CRadixAlertDialogTitle* pTitle);
        void SetDescription(CRadixAlertDialogDescription* pDescription);
        void SetCancelButton(CRadixAlertDialogCancel* pCancel);
        void SetActionButton(CRadixAlertDialogAction* pAction);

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

        CRadixAlertDialogTrigger* m_pTrigger;
        CRadixAlertDialogOverlay* m_pOverlay;
        CRadixAlertDialogContent* m_pContent;
        CRadixAlertDialogTitle* m_pTitle;
        CRadixAlertDialogDescription* m_pDescription;
        CRadixAlertDialogCancel* m_pCancelButton;
        CRadixAlertDialogAction* m_pActionButton;

        EventHandler<ValueChangedEventArgs<bool>> m_onOpenChangeHandler;
        HWND m_hPreviousFocus;

        void UpdateVisibility();
    };

} // namespace Radix
