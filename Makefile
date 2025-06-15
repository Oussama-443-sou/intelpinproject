CC = gcc
CFLAGS = -Wall -Wextra -O2

SRC = main.c \
      utils/logger.c \
      techniques/code_cache.c \
      techniques/instr_ptr_region.c \
      techniques/self_mod_code.c \
      techniques/mem_perm.c \
      techniques/proc_hierarchy.c \
      techniques/bad_emulation.c \
      techniques/hook_detection.c \
      techniques/mem_pages.c \
      techniques/perf_degradation.c \
      techniques/timing_discrepancy.c \
      techniques/tls_delay.c \
      techniques/shared_lib_injection.c \
      techniques/fd_scan.c \
      techniques/thread_count.c \
      techniques/env_var_scan.c

OBJ = $(SRC:.c=.o)
EXEC = pin_detector

all: $(EXEC)

$(EXEC): $(SRC)
	$(CC) $(CFLAGS) -o $(EXEC) $(SRC)

clean:
	rm -f $(EXEC) $(OBJ)
