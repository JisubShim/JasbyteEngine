#pragma once
// DLL export되지 않은 멤버 타입 경고 비활성화 (엔진과 클라이언트는 같은 컴파일러/런타임으로 빌드할 것) -> 원천적인 해결 방안 x
#pragma warning(disable : 4251)

#define DLL_EXPORT __declspec(dllexport)
#define DLL_IMPORT __declspec(dllimport)

#if defined(ENGINE_BUILD_DLL)
#define JASBYTE_API DLL_EXPORT
#else
#define JASBYTE_API DLL_IMPORT
#endif