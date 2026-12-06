CFLAGS ?= -Wall -Wextra
.RECIPEPREFIX = :

DESTDIR ?=
PREFIX ?= /usr
BIN ?= bin
STRACE ?= strace
LIB := libunlinkprotected.so

.PHONY: all clean install test
all: move $(LIB)

move: move.c
: $(CC) $(CFLAGS) $< -o $@

$(LIB): unlink_protected.c
: $(CC) $(CFLAGS) -fPIC -shared $< -o $@ -ldl

install: move
: install -D -m 755 move $(DESTDIR)$(PREFIX)/$(BIN)/move

clean:
: rm -f *~ *.o move $(LIB)

define TEST_SETUP
set -eu; \
dir=$$(mktemp -d /tmp/move-test.XXXXXXXX); \
trap 'rm -rf -- "$$dir"' EXIT; \
move="$(CURDIR)/move"; \
lib="$(CURDIR)/$(LIB)"; \
cd "$$dir"; \
head -c 75 /dev/random | base64 -w 0 > reference; \
init() { \
    rm -rf -- infile outfile; \
    cp reference infile; \
}; \
fail() { \
    printf '\033[31m[FAIL]\033[0m %s: %s\n' "$$name" "$$*" >&2; \
    if [ -f stderr.log ]; then cat stderr.log >&2; fi; \
    if [ -f trace.log ]; then cat trace.log >&2; fi; \
    exit 1; \
}; \
run() { \
    name="$$1"; expected="$$2"; in="$$3"; out="$$4"; shift 4; \
    rm -f trace.log; \
    rc=0; "$$@" >stdout.log 2>stderr.log || rc=$$?; \
    [ "$$rc" -eq "$$expected" ] || fail "expected exit $$expected, got $$rc"; \
    for pair in "infile:$$in" "outfile:$$out"; do \
        file=$${pair%:*}; want=$${pair#*:}; actual=0; \
        if [ -e "$$file" ] || [ -L "$$file" ]; then actual=1; fi; \
        [ "$$actual" -eq "$$want" ] || fail "unexpected state of $$file"; \
    done; \
    if [ -f infile ]; then cmp -s infile reference || fail 'infile corrupted'; fi; \
    if [ "$$rc" -eq 0 ] || [ "$$rc" -eq 64 ]; then \
        cmp -s outfile reference || fail 'outfile corrupted'; \
    fi; \
    if [ "$$1" = inject ]; then grep -q '(INJECTED)' trace.log || fail 'no injection recorded'; fi; \
    printf '\033[32m[ OK ]\033[0m %s\n' "$$name"; \
}; \
inject() { \
    $(STRACE) -qq -o trace.log -P "$$dir/infile" -P "$$dir/outfile" \
        "$$@" "$$move" "$$dir/infile" "$$dir/outfile"; \
}; \
run_injection() { \
    run "$$@"; \
};
endef

test: move $(LIB)
: @$(TEST_SETUP) \
    init; run 'Normal move' 0 0 1 "$$move" infile outfile; \
    init; head -c 200 /dev/random > outfile; \
    run 'Overwrite' 0 0 1 "$$move" infile outfile; \
    init; run 'Missing arguments' 1 1 0 "$$move"; \
    init; run 'Extra arguments' 1 1 0 "$$move" infile outfile extra; \
    init; rm infile; run 'Missing infile' 2 0 0 "$$move" infile outfile; \
    init; rm infile; mkdir infile; run 'Input directory' 4 1 0 "$$move" infile outfile; \
    init; rm infile; mkfifo infile; run 'Input FIFO' 4 1 0 "$$move" infile outfile; \
    init; mkdir outfile; run 'Output directory' 10 1 1 "$$move" infile outfile; \
    init; mkfifo outfile; run 'Output FIFO' 10 1 1 "$$move" infile outfile; \
    init; ln -s reference outfile; run 'Output symlink' 10 1 1 "$$move" infile outfile; \
    init; rm infile; ln -s reference infile; run 'Input symlink' 2 1 0 "$$move" infile outfile; \
    init; run 'Same path' 11 1 0 "$$move" infile infile; \
    init; ln infile outfile; run 'Same inode' 11 1 1 "$$move" infile outfile; \
    : > reference; init; run 'Empty file' 0 0 1 "$$move" infile outfile; \
    dd if=/dev/urandom of=reference bs=4096 count=4 status=none; \
    init; run 'Large binary file' 0 0 1 "$$move" infile outfile; \
    head -c 75 /dev/random | base64 -w 0 > reference; \
    command -v $(STRACE) >/dev/null || { echo 'strace is required' >&2; exit 1; }; \
    init; inject; cmp -s outfile reference; \
    open_in=$$(sed -n '/infile.*O_RDONLY/{s/(.*//;p;q;}' trace.log); \
    stat_in=$$(sed -n '/^\(fstat\|newfstatat\|fstat64\)(/{s/(.*//;p;q;}' trace.log); \
    stat_out=$$(sed -n '/^\(lstat\|newfstatat\|lstat64\)(.*outfile/{s/(.*//;p;q;}' trace.log); \
    open_out=$$(sed -n '/outfile.*O_CREAT/{s/(.*//;p;q;}' trace.log); \
    unlink_in=$$(sed -n '/^unlink.*infile/{s/(.*//;p;q;}' trace.log); \
    name='Detect syscall names'; \
    for syscall in "$$open_in" "$$stat_in" "$$stat_out" "$$open_out" "$$unlink_in"; do \
        [ -n "$$syscall" ] || fail 'unable to detect syscall'; \
    done; \
    stat_n=1; if [ "$$stat_in" = "$$stat_out" ]; then stat_n=2; fi; \
    open_n=1; if [ "$$open_in" = "$$open_out" ]; then open_n=2; fi; \
    init; run_injection 'Input open' 2 1 0 inject -e inject=$$open_in:error=EACCES:when=1; \
    init; run_injection 'Input stat' 3 1 0 inject -e inject=$$stat_in:error=EIO:when=1; \
    init; run_injection 'Output stat' 7 1 0 inject -e inject=$$stat_out:error=EIO:when=$$stat_n; \
    init; run_injection 'Output open' 6 1 0 inject -e inject=$$open_out:error=EACCES:when=$$open_n; \
    init; run_injection 'Read' 5 1 0 inject -e inject=read:error=EIO:when=1; \
    init; run_injection 'Write' 8 1 0 inject -e inject=write:error=ENOSPC:when=1; \
    init; run_injection 'Zero write' 9 1 0 inject -e inject=write:retval=0:when=1; \
    init; run_injection 'Input close' 16 1 0 inject -e inject=close:error=EIO:when=1; \
    init; run_injection 'Output close' 32 1 0 inject -e inject=close:error=EIO:when=2; \
    init; run_injection 'Both closes' 48 1 0 inject -e inject=close:error=EIO:when=1+; \
    init; run_injection 'Input unlink' 64 1 1 inject -e inject=$$unlink_in:error=EACCES:when=1; \
    init; run_injection 'Write + output unlink' 136 1 1 inject -e inject=write:error=EIO:when=1 -e inject=$$unlink_in:error=EACCES:when=1; \
    init; run_injection 'Read + input close' 21 1 0 inject -e inject=read:error=EIO:when=1 -e inject=close:error=EIO:when=1; \
    init; run_injection 'Write + output close' 40 1 0 inject -e inject=write:error=EIO:when=1 -e inject=close:error=EIO:when=2; \
    init; run_injection 'Read EINTR recovery' 0 0 1 inject -e inject=read:error=EINTR:when=1; \
    init; run_injection 'Write EINTR recovery' 0 0 1 inject -e inject=write:error=EINTR:when=1; \
    init; run_injection 'Read EINTR exhaustion' 5 1 0 inject -e inject=read:error=EINTR:when=1+; \
    init; run_injection 'Write EINTR exhaustion' 8 1 0 inject -e inject=write:error=EINTR:when=1+; \
    dd if=/dev/urandom of=reference bs=4096 count=4 status=none; \
    init; run_injection 'Read after partial copy' 5 1 0 inject -e inject=read:error=EIO:when=2; \
    init; run_injection 'Write after partial copy' 8 1 0 inject -e inject=write:error=ENOSPC:when=2; \
    head -c 75 /dev/random | base64 -w 0 > reference; \
    init; run 'Normal file with preload' 0 0 1 env LD_PRELOAD="$$lib" "$$move" infile outfile; \
    init; mv infile infile_PROTECT; \
    name='Protected file with preload'; rc=0; \
    LD_PRELOAD="$$lib" "$$move" infile_PROTECT outfile >stdout.log 2>stderr.log || rc=$$?; \
    [ "$$rc" -eq 64 ] || fail "expected exit 64, got $$rc"; \
    cmp -s infile_PROTECT reference || fail 'protected input lost or corrupted'; \
    cmp -s outfile reference || fail 'output corrupted'; \
    printf '\033[32m[ OK ]\033[0m %s\n' "$$name"; \
    rm outfile; name='Protected file without preload'; \
    "$$move" infile_PROTECT outfile || fail 'move failed'; \
    [ ! -e infile_PROTECT ] || fail 'input remains'; \
    cmp -s outfile reference || fail 'output corrupted'; \
    printf '\033[32m[ OK ]\033[0m %s\n' "$$name"; \
    echo 'All tests passed'
