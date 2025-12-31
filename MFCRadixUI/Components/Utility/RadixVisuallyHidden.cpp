#include "pch.h"
#include "RadixVisuallyHidden.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixVisuallyHidden, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixVisuallyHidden, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixVisuallyHidden::CRadixVisuallyHidden()
        : m_pContent(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"presentation";
    }

    void CRadixVisuallyHidden::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            // 접근성을 위해 텍스트 설정
            m_accessibleName = text;
        }
    }

    void CRadixVisuallyHidden::SetContent(CRadixComponent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            // 컨텐츠의 접근성 정보 유지
            m_accessibleName = m_pContent->GetAccessibleName();
        }
    }

    void CRadixVisuallyHidden::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 시각적으로 렌더링하지 않음
        // CSS의 clip: rect(0 0 0 0)과 동일한 효과

        // 접근성을 위한 히든 텍스트는 스크린 리더가 읽을 수 있도록
        // MSAA/UIA를 통해 접근 가능하게 유지됨
    }

    D2D1_SIZE_F CRadixVisuallyHidden::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        // 레이아웃에서 공간을 차지하지 않음
        // 하지만 접근성 트리에는 포함됨
        return D2D1::SizeF(0, 0);
    }

    void CRadixVisuallyHidden::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        // 1x1 픽셀 크기로 화면 밖에 배치 (접근성 유지)
        if (m_pContent)
        {
            // 컨텐츠를 화면 밖의 작은 영역에 배치
            m_pContent->Arrange(D2D1::RectF(-10000, -10000, -9999, -9999));
        }
    }

} // namespace Radix
