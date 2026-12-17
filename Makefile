# Debug code: un/set USE_ASAN to 'yes' to disable/enable AddressSanitizer (ASan)
# code instrumentation (not compatible with Valgrind). Disabling ASan is also
# helpful when running benchmarks (set USE_ASAN=no).
#
# Historical note: In case of multiple DEADLYSIGNAL messages at runtime when
# using ASan (typically on a 22.04), you may need to:
#
#   sudo sysctl vm.mmap_rnd_bits=28
#
# EDIT: Whether to use ASan:
ifndef USE_ASAN
USE_ASAN=yes
endif
include .Makefile.inc    # Common targets: all, deep-clean, check, etc.

# EDIT: Our own compile/link options must be appended next:
CFLAGS  += -Iinclude
LDFLAGS +=
LDLIBS  += -lm

# EDIT: Modules
BLAS     = src/blas/vec.o src/blas/mat.o src/blas/data_loader.o
MUESLI   = src/muesli/projected_gradient.o
UNITEST  = src/unitest/unitest.o


# ---------------------------------------------------------
# EDIT: Application programs (demos, benchmarks)
# ---------------------------------------------------------
PROGS    = $(APPS_DIR)/main $(APPS_DIR)/bench_matvec

$(APPS_DIR)/main: $(BLAS) $(MUESLI) $(APPS_DIR)/main.o
$(APPS_DIR)/bench_matvec: $(BLAS) $(APPS_DIR)/bench_matvec.o


# ---------------------------------------------------------
# EDIT: Unit tests
# ---------------------------------------------------------

$(TESTS_DIR)/0_vec: $(UNITEST) $(TESTS_DIR)/0_vec.o src/blas/vec.o
$(TESTS_DIR)/1_mat: $(UNITEST) $(TESTS_DIR)/1_mat.o src/blas/vec.o src/blas/mat.o
$(TESTS_DIR)/2_io:  $(UNITEST) $(TESTS_DIR)/2_io.o $(BLAS)


# Do not edit below this line
progs: $(PROGS)

clean:
	@$(RM) $(PROGS) $(TESTS)
	@find . -name "*.o" -delete
