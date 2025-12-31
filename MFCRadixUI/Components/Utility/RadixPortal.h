#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Portal 컴포넌트 - 컨텐츠를 다른 부모에 렌더링
    // https://www.radix-ui.com/primitives/docs/utilities/portal
    //
    // MFC에서는 팝업 윈도우를 통해 포탈 기능을 구현합니다.
    // 컨텐츠를 지정된 컨테이너 또는 document body에 해당하는
    // 최상위 윈도우에 렌더링합니다.
    class CRadixPortal : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixPortal)

    public:
        CRadixPortal();
        virtual ~CRadixPortal();

        // 포탈 컨테이너 설정
        CWnd* GetContainer() const { return m_pContainer; }
        void SetContainer(CWnd* pContainer);

        // 자식 컨텐츠 설정
        void SetContent(CRadixComponent* pContent);
        CRadixComponent* GetContent() const { return m_pContent; }

        // 포탈 열기/닫기
        void Open();
        void Close();
        bool IsOpen() const { return m_bOpen; }

        // 포탈 위치 설정
        void SetPosition(int x, int y);
        void SetPosition(CPoint pt) { SetPosition(pt.x, pt.y); }

        // 크기 설정
        void SetPortalSize(int width, int height);
        void SetPortalSize(CSize size) { SetPortalSize(size.cx, size.cy); }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        afx_msg void OnDestroy();

        DECLARE_MESSAGE_MAP()

    private:
        CWnd* m_pContainer;
        CRadixComponent* m_pContent;
        bool m_bOpen;
        CPoint m_position;
        CSize m_size;

        // 포탈 윈도우
        CWnd* m_pPortalWindow;

        void CreatePortalWindow();
        void DestroyPortalWindow();
        void UpdatePortalWindow();
    };

    // PortalHost - 포탈 컨텐츠를 호스팅하는 윈도우
    class CRadixPortalHost : public CWnd
    {
        DECLARE_DYNAMIC(CRadixPortalHost)

    public:
        CRadixPortalHost();
        virtual ~CRadixPortalHost();

        void SetContent(CRadixComponent* pContent);

    protected:
        afx_msg void OnPaint();
        afx_msg void OnSize(UINT nType, int cx, int cy);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixComponent* m_pContent;
    };

} // namespace Radix
