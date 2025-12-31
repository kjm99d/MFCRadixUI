// MFCRadixUI.cpp : 정적 라이브러리를 위한 함수를 정의합니다.
//

#include "pch.h"
#include "framework.h"
#include "MFCRadixUI.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// 라이브러리 초기화 함수
namespace Radix
{
    bool InitializeRadixUI()
    {
        // Direct2D 팩토리 초기화
        HRESULT hr = CD2DFactory::GetInstance().Initialize();
        return SUCCEEDED(hr);
    }

    void UninitializeRadixUI()
    {
        // Direct2D 리소스 정리
        CD2DFactory::GetInstance().Uninitialize();
    }
}
