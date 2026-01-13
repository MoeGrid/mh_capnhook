#include <windows.h>

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "hook/table.h"
#include <MinHook.h>

void hook_table_apply(
        HMODULE target,
        const char *depname,
        const struct hook_symbol *syms,
        size_t nsyms)
{
    assert(target == NULL);

    // 1. 确保 MinHook 已初始化
    static bool mh_initialized = false;
    if (!mh_initialized) 
    {
        if (MH_Initialize() != MH_OK)
            return;
        mh_initialized = true;
    }

    // 获取目标 DLL 句柄
    HMODULE hModule = GetModuleHandleA(depname);
    if (hModule == NULL) 
    {
        // 如果 DLL 没加载，尝试手动加载（根据你之前的需求决定是否自动加载）
        hModule = LoadLibraryA(depname);
        if (hModule == NULL) return;
    }

    // 2. 遍历符号表进行 Hook
    for (size_t i = 0; i < nsyms; i++) 
    {
        const struct hook_symbol *sym = &syms[i];
        void *target_func = NULL;

        // 根据名称或序号获取函数地址
        if (sym->name != NULL) {
            target_func = (void*)GetProcAddress(hModule, sym->name);
        } else if (sym->ordinal != 0) {
            target_func = (void*)GetProcAddress(hModule, (LPCSTR)MAKEINTRESOURCEA(sym->ordinal));
        }

        if (target_func == NULL) 
            continue;

        // 3. 创建 Hook
        // 参数：目标函数地址, 代理函数地址, 接收原始地址的指针
        MH_STATUS status = MH_CreateHook(
            target_func, 
            sym->patch, 
            sym->link
        );

        // if (status == MH_OK) {
        //     MH_EnableHook(target_func);
        // }
    }
}

void hook_table_enable()
{
    MH_EnableHook(MH_ALL_HOOKS);
}