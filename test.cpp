#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <windows.h>

#define MAX_PAGES_2M 512 // 1GB，足够证明大页 TLB 不溢出
#define PAGE_SIZE_2M (2 * 1024 * 1024)
#define TRIALS 100
#define TOTAL_ACCESS 20000 // 降低总访问次数，减少缺页干扰

volatile char g_sink = 0;

static inline uint64_t rdtsc(void)
{
    return __rdtsc();
}

int enable_lock_memory_privilege()
{
    HANDLE hToken;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
        return 0;
    TOKEN_PRIVILEGES tp;
    tp.PrivilegeCount = 1;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    if (!LookupPrivilegeValue(NULL, SE_LOCK_MEMORY_NAME, &tp.Privileges[0].Luid))
    {
        CloseHandle(hToken);
        return 0;
    }
    BOOL ok = AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(tp), NULL, NULL);
    DWORD err = GetLastError();
    CloseHandle(hToken);
    return ok && (err == ERROR_SUCCESS);
}

int main(void)
{
    SetThreadAffinityMask(GetCurrentThread(), 1);

    if (!enable_lock_memory_privilege())
    {
        printf("启用 SeLockMemoryPrivilege 失败，请确认权限已配置并注销重登。\n");
        return 1;
    }

    SIZE_T largePageSize = GetLargePageMinimum();
    if (largePageSize == 0)
    {
        printf("系统不支持大页。\n");
        return 1;
    }

    SIZE_T total_bytes = (SIZE_T)MAX_PAGES_2M * largePageSize;
    char *buf = (char *)VirtualAlloc(NULL, total_bytes,
                                     MEM_RESERVE | MEM_COMMIT | MEM_LARGE_PAGES,
                                     PAGE_READWRITE);
    if (!buf)
    {
        printf("VirtualAlloc 失败，错误码: %lu\n", GetLastError());
        return 1;
    }
    printf("分配 %.0f MB 大页内存成功。\n\n", total_bytes / (1024.0 * 1024.0));

    // 预热：每页碰第一个字节，建立页表
    for (SIZE_T i = 0; i < total_bytes; i += largePageSize)
        buf[i] = 1;

    printf("Pages(2MB)\tCycles/access\n");
    for (int pages = 1; pages <= MAX_PAGES_2M; pages *= 2)
    {
        // 顺序访问：第 k 次访问第 (k % pages) 页，并且每页读 64 字节
        uint64_t best = UINT64_MAX;
        for (int t = 0; t < TRIALS; t++)
        {
            uint64_t start = rdtsc();
            char sum = 0;
            for (int k = 0; k < TOTAL_ACCESS; k++)
            {
                int p = k % pages;
                char *page = buf + (SIZE_T)p * largePageSize;
                // 读该页的前 64 字节（一个 Cache 行），让数据进 Cache
                for (int b = 0; b < 64; b++)
                    sum += page[b];
            }
            uint64_t elapsed = rdtsc() - start;
            g_sink += sum;
            if (elapsed < best)
                best = elapsed;
        }
        // 每次访问实际读了 64 字节，除以 TOTAL_ACCESS 得到“每次页访问”的周期数
        double cyc = (double)best / TOTAL_ACCESS;
        printf("%5d\t\t%.2f\n", pages, cyc);
    }

    VirtualFree(buf, 0, MEM_RELEASE);
    printf("sink=%d\n", g_sink);
    return 0;
}