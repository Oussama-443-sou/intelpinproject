#include <stdio.h>
#include "utils/logger.h"
#include <unistd.h>
#include "techniques/techniques.h"

int main() {
    log_result("Code Cache Fingerprint", test_code_cache());
    log_result("Instruction Pointer Check", test_instr_ptr_region());
    log_result("Self-Modifying Code", test_self_mod_code());
    log_result("Memory Region Permissions", test_mem_perm());
    log_result("Process Hierarchy", test_proc_hierarchy());
    log_result("Bad Instruction Emulation", test_bad_emulation());
    log_result("System Library Hooks", test_hook_detection());
    log_result("Excessive Memory Pages", test_mem_pages());
    log_result("Performance Degradation", test_perf_degradation());
    log_result("Timing Discrepancy in Threads", test_timing_discrepancy());
    log_result("TLS Access Delay", test_tls_delay());
    log_result("Shared Library Injection", test_shared_lib_injection());
    log_result("Suspicious File Descriptors", test_suspicious_fds());
    log_result("Thread Count Anomaly", test_thread_count_anomaly());
    log_result("Environment Variable Anomaly", test_env_var_anomaly());




    printf("PID: %d — press Enter to exit...\n", getpid());
    getchar();

    return 0;
}
