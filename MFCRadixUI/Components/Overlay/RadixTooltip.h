#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Tooltip 위치
    enum class TooltipSide
    {
        Top,
        Right,
        Bottom,
        Left
    };

    // Tooltip Content
    class CRadixTooltipContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixTooltipContent)

    public:
        CRadixTooltipContent();
        virtual ~CRadixTooltipContent();

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        TooltipSide GetSide() const { return m_side; }
        void SetSide(TooltipSide side) { m_side = side; }

        int GetSideOffset() const { return m_sideOffset; }
        void SetSideOffset(int offset) { m_sideOffset = offset; }

        void Show(CPoint anchorPoint, CWnd* pParent);
        void Hide();

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnTimer(UINT_PTR nIDEvent);
        afx_msg void OnKillFocus(CWnd* pNewWnd);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        TooltipSide m_side;
        int m_sideOffset;
        ComPtr<IDWriteTextFormat> m_pTextFormat;

        static const UINT_PTR TIMER_HIDE = 1;
    };

    // Tooltip Trigger - 툴팁을 표시할 대상
    class CRadixTooltipTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixTooltipTrigger)

    public:
        CRadixTooltipTrigger();
        virtual ~CRadixTooltipTrigger() = default;

        void SetContent(CRadixTooltipContent* pContent) { m_pContent = pContent; }
        CRadixTooltipContent* GetContent() const { return m_pContent; }

        int GetDelayDuration() const { return m_delayDuration; }
        void SetDelayDuration(int ms) { m_delayDuration = ms; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg void OnMouseLeave();
        afx_msg void OnTimer(UINT_PTR nIDEvent);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixTooltipContent* m_pContent;
        int m_delayDuration;
        bool m_bMouseTracking;

        static const UINT_PTR TIMER_SHOW = 1;

        void ShowTooltip();
        void HideTooltip();
    };

    // Tooltip Provider - 전체 컨테이너
    // https://www.radix-ui.com/primitives/docs/components/tooltip
    class CRadixTooltip : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixTooltip)

    public:
        CRadixTooltip();
        virtual ~CRadixTooltip() = default;

        void SetTrigger(CRadixTooltipTrigger* pTrigger);
        void SetContent(CRadixTooltipContent* pContent);

        int GetDelayDuration() const { return m_delayDuration; }
        void SetDelayDuration(int ms);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        CRadixTooltipTrigger* m_pTrigger;
        CRadixTooltipContent* m_pContent;
        int m_delayDuration;
    };

} // namespace Radix
