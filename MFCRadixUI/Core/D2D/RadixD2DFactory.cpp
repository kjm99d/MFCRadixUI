#include "pch.h"
#include "RadixD2DFactory.h"

namespace Radix
{
    CD2DFactory::CD2DFactory()
        : m_bInitialized(false)
    {
    }

    CD2DFactory::~CD2DFactory()
    {
        Uninitialize();
    }

    CD2DFactory& CD2DFactory::GetInstance()
    {
        static CD2DFactory instance;
        return instance;
    }

    HRESULT CD2DFactory::Initialize()
    {
        if (m_bInitialized)
            return S_OK;

        HRESULT hr = S_OK;

        // Direct2D 팩토리 생성
        D2D1_FACTORY_OPTIONS options = {};
#ifdef _DEBUG
        options.debugLevel = D2D1_DEBUG_LEVEL_INFORMATION;
#endif
        hr = D2D1CreateFactory(
            D2D1_FACTORY_TYPE_SINGLE_THREADED,
            __uuidof(ID2D1Factory1),
            &options,
            reinterpret_cast<void**>(m_pD2DFactory.GetAddressOf()));

        if (FAILED(hr))
            return hr;

        // DirectWrite 팩토리 생성
        hr = DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED,
            __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(m_pDWriteFactory.GetAddressOf()));

        if (FAILED(hr))
            return hr;

        // WIC 팩토리 생성
        hr = CoCreateInstance(
            CLSID_WICImagingFactory,
            nullptr,
            CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(m_pWICFactory.GetAddressOf()));

        if (FAILED(hr))
            return hr;

        m_bInitialized = true;
        return S_OK;
    }

    void CD2DFactory::Uninitialize()
    {
        m_pWICFactory.Reset();
        m_pDWriteFactory.Reset();
        m_pD2DFactory.Reset();
        m_bInitialized = false;
    }

    HRESULT CD2DFactory::CreateHwndRenderTarget(HWND hWnd, ID2D1HwndRenderTarget** ppRenderTarget)
    {
        if (!m_pD2DFactory || !ppRenderTarget)
            return E_INVALIDARG;

        RECT rc;
        GetClientRect(hWnd, &rc);

        D2D1_SIZE_U size = D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top);

        D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties();
        rtProps.dpiX = 96.0f;
        rtProps.dpiY = 96.0f;

        D2D1_HWND_RENDER_TARGET_PROPERTIES hwndRTProps = D2D1::HwndRenderTargetProperties(hWnd, size);

        return m_pD2DFactory->CreateHwndRenderTarget(rtProps, hwndRTProps, ppRenderTarget);
    }

    HRESULT CD2DFactory::CreateSolidColorBrush(
        ID2D1RenderTarget* pRT,
        const Color& color,
        ID2D1SolidColorBrush** ppBrush)
    {
        if (!pRT || !ppBrush)
            return E_INVALIDARG;

        return pRT->CreateSolidColorBrush(color.ToD2DColor(), ppBrush);
    }

    HRESULT CD2DFactory::CreateTextFormat(
        const std::wstring& fontFamily,
        float fontSize,
        DWRITE_FONT_WEIGHT weight,
        DWRITE_FONT_STYLE style,
        IDWriteTextFormat** ppTextFormat)
    {
        if (!m_pDWriteFactory || !ppTextFormat)
            return E_INVALIDARG;

        return m_pDWriteFactory->CreateTextFormat(
            fontFamily.c_str(),
            nullptr,
            weight,
            style,
            DWRITE_FONT_STRETCH_NORMAL,
            fontSize,
            L"ko-KR",
            ppTextFormat);
    }

    HRESULT CD2DFactory::CreateRoundedRectangleGeometry(
        const D2D1_RECT_F& rect,
        float radiusX,
        float radiusY,
        ID2D1RoundedRectangleGeometry** ppGeometry)
    {
        if (!m_pD2DFactory || !ppGeometry)
            return E_INVALIDARG;

        D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(rect, radiusX, radiusY);
        return m_pD2DFactory->CreateRoundedRectangleGeometry(roundedRect, ppGeometry);
    }

    HRESULT CD2DFactory::CreatePathGeometry(ID2D1PathGeometry** ppGeometry)
    {
        if (!m_pD2DFactory || !ppGeometry)
            return E_INVALIDARG;

        return m_pD2DFactory->CreatePathGeometry(ppGeometry);
    }

} // namespace Radix
