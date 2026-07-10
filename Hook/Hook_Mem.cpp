#include "Hook_Mem.h"
#include "Function.h"
#include "../Hook_d3dx11/kiero/minhook/include/MinHook.h"
#include "../World to screen/World_To_Screen.h"

Vector3 post;
__int64 Adress_View_Matrix_12;

uintptr_t Engine = (uintptr_t)GetModuleHandleA("Engine.dll");
uintptr_t Project = (uintptr_t)GetModuleHandleA("Project.dll");

typedef __int64(__fastcall* View_Matrix)(__int64 a1);
View_Matrix original_View_Matrix = nullptr;

__int64 __fastcall Hook_View_Matrix(__int64 a1)
{
	//std::cout << "Address: 0x" << std::hex << a1 << std::endl; // + 0xf0
    
    Adress_View_Matrix_12 = (a1 + 0xF0);
	return original_View_Matrix(a1);
}

typedef __int64(__fastcall* Health_t)(int* a1);
Health_t original_Health = nullptr;

typedef __int64(__fastcall* GetObject_t)(int* a1, uint64_t a2);

__int64 __fastcall Hook_Health(int* a1)
{
    GetObject_t GetObject = *(GetObject_t*)(*(uint64_t*)a1 + 376);

    uint64_t v2 = GetObject(a1, *(uint64_t*)(*(uint64_t*)a1 + 384));

    if (!v2)
        return original_Health(a1);

    uint64_t v3 = *(uint64_t*)(v2 + 160);

    if (!v3)
        return original_Health(a1);

    uint32_t v4 = a1[13];

    uintptr_t Address = v3 + (v4 * 8) + 0x20;

    ////std::cout << "v2      = 0x" << std::hex << v2 << std::endl;
    //std::cout << "v3      = 0x" << std::hex << v3 << std::endl;
    ////std::cout << "v4      = " << std::dec << v4 << std::endl;
    //std::cout << "Address = 0x" << std::hex << Address << std::endl;
    //std::cout << "Value   = " << std::dec << *(uint32_t*)Address << std::endl;

    post.x = *reinterpret_cast<float*>(v3 + 0x80);
    post.y = *reinterpret_cast<float*>(v3 + 0x84);
    post.z = *reinterpret_cast<float*>(v3 + 0x88);
    Screen_h(post, Adress_View_Matrix_12);
    return original_Health(a1);
}

void Console_Init()
{
	FILE* fp;
	AllocConsole();
	freopen_s(&fp, "CONOUT$", "w", stdout);
}

void Function_Hook()
{
	Console_Init();
	if (MH_Initialize() != MH_OK)
		return;

	MH_CreateHook(reinterpret_cast<LPVOID*>(Engine + 0x312890), &Hook_View_Matrix, reinterpret_cast<void**>(&original_View_Matrix));
	MH_CreateHook(reinterpret_cast<LPVOID*>(Project + 0x6DDFA0), &Hook_Health, reinterpret_cast<void**>(&original_Health));
	MH_EnableHook(MH_ALL_HOOKS);
}