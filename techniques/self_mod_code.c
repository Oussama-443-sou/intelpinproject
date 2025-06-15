#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>

static int return_one() {
    return 1;
}

int test_self_mod_code() {
    // Step 1: Find page size and align function to page
    size_t pagesize = getpagesize();
    uintptr_t addr = (uintptr_t)return_one;
    uintptr_t page_start = addr & ~(pagesize - 1);

    // Step 2: Make page writable
    if (mprotect((void *)page_start, pagesize, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        return -1;
    }

    // Step 3: Overwrite the function code (x86-64: mov eax, 0; ret)
    unsigned char patch[] = { 0xB8, 0x00, 0x00, 0x00, 0x00, 0xC3 }; // mov eax,0; ret
    memcpy((void *)addr, patch, sizeof(patch));

    // Step 4: Flush instruction cache (may be necessary on some CPUs)
    __builtin___clear_cache((char *)addr, (char *)(addr + sizeof(patch)));

    // Step 5: Call the modified function
    int result = return_one();

    // Step 6: If PIN ignores the change, it returns 1 (old version); else 0 (patched)
    return (result == 1) ? 1 : 0;  // If still returns 1 => DBI present
}
