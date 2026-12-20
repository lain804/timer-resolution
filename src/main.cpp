#include <windows.h>
#include <winternl.h>
#include <cstdio>

// http://undocumented.ntinternals.net/index.html?page=UserMode%2FUndocumented%20Functions%2FTime%2FNtQueryTimerResolution.html
using NtQueryTimerResolution_t = NTSTATUS (NTAPI *) (
	OUT PULONG min_res,
	OUT PULONG max_res,
	OUT PULONG current_res
);

// http://undocumented.ntinternals.net/index.html?page=UserMode%2FUndocumented%20Functions%2FTime%2FNtSetTimerResolution.html
using NtSetTimerResolution_t = NTSTATUS (NTAPI *) (
	IN ULONG target_res,
	IN BOOLEAN set_res,
	OUT PULONG current_res
);

int main() {
	HMODULE ntdll = GetModuleHandleA("ntdll.dll");

    NtQueryTimerResolution_t NtQueryTimerResolution = (NtQueryTimerResolution_t)GetProcAddress(ntdll, "NtQueryTimerResolution");

    NtSetTimerResolution_t NtSetTimerResolution = (NtSetTimerResolution_t)GetProcAddress(ntdll, "NtSetTimerResolution");

    ULONG max_res;

    // new scope for dummy vars so we dont pollute the main scope with unused ones!
    {
        ULONG min_res, current_res;
        NTSTATUS result = NtQueryTimerResolution(&min_res, &max_res, &current_res);
        if (not NT_SUCCESS(result)) {
            return FALSE;
        }
        printf("Current kernel clock resolution is: %.2lf ms\n", static_cast<double>(current_res)/10000UL);
    }

    {
        ULONG new_res;

        NTSTATUS result = NtSetTimerResolution(max_res, TRUE, &new_res);
        if (not NT_SUCCESS(result)) {
            return FALSE;
        }

        printf("Set kernel clock resolution to: %.2lf ms\n", static_cast<double>(new_res)/10000);
    }

    printf("Close program to revert changes\n");

	while (true) {
		Sleep(INFINITE);
	}

}
