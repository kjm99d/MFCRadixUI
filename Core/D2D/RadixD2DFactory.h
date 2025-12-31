#pragma once

#include "../RadixTypes.h"

namespace Radix
{
    // Direct2D 팩토리 싱글톤 관리자
    class CD2DFactory
    {
    private:
        CD2DFactory();
        ~CD2DFactory();
        CD2DFactory(const CD2DFactory&) = delete;
        CD2DFactory& operator=(const CD2DFactory&) = delete;

    public:
        static CD2DFactory& GetInstance();

        // 초기화/해제
        HRESULT Initialize();
        void Uninitialize();

        // 팩토리 접근
        ID2D1Factory1* GetD2DFactory() const { return m_pD2DFactory.Get(); }
        IDWriteFactory* GetDWriteFactory() const { return m_pDWriteFactory.Get(); }
        IWICImagingFactory* GetWICFactory() const { return m_pWICFactory.Get(); }

        // 리소스 생성 헬퍼
        HRESULT CreateHwndRenderTarget(HWND hWnd, ID2D1HwndRenderTarget** ppRenderTarget);
        HRESULT CreateSolidColorBrush(ID2D1RenderTarget* pRT, const Color& color, ID2D1SolidColorBrush** ppBrush);
        HRESULT CreateTextFormat(
            const std::wstring& fontFamily,
            float fontSize,
            DWRITE_FONT_WEIGHT weight,
            DWRITE_FONT_STYLE style,
            IDWriteTextFormat** ppTextFormat);

        // 도형 생성
        HRESULT CreateRoundedRectangleGeometry(
            const D2D1_RECT_F& rect,
            float radiusX,
            float radiusY,
            ID2D1RoundedRectangleGeometry** ppGeometry);

        HRESULT CreatePathGeometry(ID2D1PathGeometry** ppGeometry);

    private:
        ComPtr<ID2D1Factory1> m_pD2DFactory;
        ComPtr<IDWriteFactory> m_pDWriteFactory;
        ComPtr<IWICImagingFactory> m_pWICFactory;
        bool m_bInitialized;
    };

} // namespace Radix
