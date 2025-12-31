#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Forward declarations
    class CRadixDialog;

    // Dialog Overlay - 배경 오버레이
    class CRadixDialogOverlay : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixDialogOverlay)

    public:
        CRadixDialogOverlay();
        virtual ~CRadixDialogOverlay() = default;

        void SetDialog(CRadixDialog* pDialog) { m_pDialog = pDialog; }

        // 오버레이 클릭 시 닫기 여부
        bool GetCloseOnClick() const { return m_bCloseOnClick; }
        void SetCloseOnClick(bool close) { m_bCloseOnClick = close; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixDialog* m_pDialog;
        bool m_bCloseOnClick;
    };

    // Dialog Content - 다이얼로그 내용
    class CRadixDialogContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixDialogContent)

    public:
        CRadixDialogContent();
        virtual ~CRadixDialogContent() = default;

        void SetDialog(CRadixDialog* pDialog) { m_pDialog = pDialog; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixDialog* m_pDialog;
    };

    // Dialog Title
    class CRadixDialogTitle : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixDialogTitle)

    public:
        CRadixDialogTitle();
        virtual ~CRadixDialogTitle() = default;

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

    // Dialog Description
    class CRadixDialogDescription : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixDialogDescription)

    public:
        CRadixDialogDescription();
        virtual ~CRadixDialogDescription() = default;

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

    // Dialog Close Button
    class CRadixDialogClose : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixDialogClose)

    public:
        CRadixDialogClose();
        virtual ~CRadixDialogClose() = default;

        void SetDialog(CRadixDialog* pDialog) { m_pDialog = pDialog; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixDialog* m_pDialog;

        void DrawCloseIcon(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect);
    };

    // Dialog 컴포넌트 - 모달 다이얼로그
    // https://www.radix-ui.com/primitives/docs/components/dialog
    class CRadixDialog : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixDialog)

    public:
        CRadixDialog();
        virtual ~CRadixDialog();

        // 열림/닫힘
        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();

        // 모달 여부
        bool IsModal() const { return m_bModal; }
        void SetModal(bool modal) { m_bModal = modal; }

        // 하위 컴포넌트
        void SetOverlay(CRadixDialogOverlay* pOverlay);
        void SetContent(CRadixDialogContent* pContent);
        void SetTitle(CRadixDialogTitle* pTitle);
        void SetDescription(CRadixDialogDescription* pDescription);
        void SetCloseButton(CRadixDialogClose* pClose);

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

        CRadixDialogOverlay* m_pOverlay;
        CRadixDialogContent* m_pContent;
        CRadixDialogTitle* m_pTitle;
        CRadixDialogDescription* m_pDescription;
        CRadixDialogClose* m_pCloseButton;

        EventHandler<ValueChangedEventArgs<bool>> m_onOpenChangeHandler;
        HWND m_hPreviousFocus;

        void UpdateVisibility();
    };

} // namespace Radix
