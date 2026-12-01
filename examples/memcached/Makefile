KCC    := $(realpath ../tools/kcc)
KLD    := $(realpath ../tools/src/kld/kld)

KALLSYMS_PATH ?= /proc/kallsyms
KFLAGS       := -K $(realpath ../kcutidt) -K $(realpath ../kcutnmi) -K $(realpath ../kcutef) -K $(realpath ../kcutevac)  -K $(realpath ../kcuttcp) -k kcutidt.ko -k kcutnmi.ko -k kcutef.ko -k kcutevac.ko -k kcuttcp.ko -k /proc/kallsyms
KLDFLAGS     := -t $(PWD)/kotbl.bin
KCUT_CFLAGS  := $(CFLAGS) -D KCUT_TCP -I $(realpath ../kcuttcp) -I $(realpath ../kcuttest) -I $(realpath ../kcutevac)  -I $(realpath ../../Symlib/include) -DDYNLINK

# KCUT_CFLAGS  += -Dmodules=valkey_modules
KCUT_LDFLAGS := -lc  $(realpath ../../Symlib/build/L1/L1.a)  -L $(realpath ../kcuttcp) -L $(realpath ../kcutevac) -L$(realpath .) -lkcuttcp -l kcutevac -lkern 

.PHONY: clean distclean
TARGETS=memcached/memcached-cpcs memcached/memcached-bpcs memcached/memcached-cpbs memcached/memcached-bpbs
TARGETS+=memcached/memcached-cpcs-evac memcached/memcached-bpcs-evac memcached/memcached-cpbs-evac memcached/memcached-bpbs-evac
TARGETS+=memcached/memcached-cpcs-ds memcached/memcached-bpcs-ds memcached/memcached-cpbs-ds memcached/memcached-bpbs-ds
TARGETS+=memcached/memcached-cpcs-evac-ds memcached/memcached-bpcs-evac-ds memcached/memcached-cpbs-evac-ds memcached/memcached-bpbs-evac-ds

KLD_TARGETS=libkern.so kotbl.bin

all: $(TARGETS)

cachedkallsyms:
	cp /proc/kallsyms $@

$(KLD_TARGETS): cachedkallsyms
	${KLD} -S $< ${KFLAGS}

memcached/memcached-cpcs: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS="${KCUT_CFLAGS}" KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-bpcs: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -D BRACKET_PRIV' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-cpbs: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -D BRACKET_STACK' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-bpbs: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -D BRACKET_PRIV -D BRACKET_STACK' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@



memcached/memcached-cpcs-evac: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -D EVACUATE' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-bpcs-evac: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -D BRACKET_PRIV -D EVACUATE' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-cpbs-evac: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -D BRACKET_STACK -D EVACUATE' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-bpbs-evac: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -D BRACKET_PRIV -D BRACKET_STACK -D EVACUATE' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-cpcs-ds: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -DSHORTCUT=1' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-bpcs-ds: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -DSHORTCUT=1 -D BRACKET_PRIV' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-cpbs-ds: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -DSHORTCUT=1 -D BRACKET_STACK' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-bpbs-ds: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -DSHORTCUT=1 -D BRACKET_PRIV -D BRACKET_STACK' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-cpcs-evac-ds: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -DSHORTCUT=1 -D EVACUATE' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-bpcs-evac-ds: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -DSHORTCUT=1 -D BRACKET_PRIV -D EVACUATE' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-cpbs-evac-ds: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -DSHORTCUT=1 -D BRACKET_STACK -D EVACUATE' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@

memcached/memcached-bpbs-evac-ds: memcached/Makefile $(KLD_TARGETS)
	make -C memcached clean
	make -j -C memcached KCUT_CFLAGS='${KCUT_CFLAGS} -DSHORTCUT=1 -D BRACKET_PRIV -D BRACKET_STACK -D EVACUATE' KCUT_LDFLAGS="${KCUT_LDFLAGS}" KLD="${KLD}" KLDFLAGS="${KLDFLAGS}" V=1
	mv memcached/memcached $@


memcached/Makefile:
	git clone git@github.com:memcached/memcached.git
	cd memcached && git checkout -b 1.6.41 1.6.41
	cd memcached && patch -p1 < ../kcut/memcached.patch
	cd memcached && ./autogen.sh
	cd memcached && ./configure

kcut/memcached.patch:memcached/Makefile.am memcached/memcached.c memcached/thread.c
	cd memcached && git diff > ../kcut/memcached.patch


clean:
	make -C memcached clean
	-${RM} -rf $(wildcard $(TARGETS) $(KLD_TARGETS))

distclean: 
	-${RM} -rf $(wildcard memcached)

memcached-vanilla/Makefile:
	git clone git@github.com:memcached/memcached.git memcached-vanilla
	cd memcached-vanilla && git checkout -b 1.6.41 1.6.41
	cd memcached-vanilla && ./autogen.sh
	cd memcached-vanilla && ./configure

memcached-vanilla/memcached: memcached-vanilla/Makefile
	make -C memcached-vanilla memcached
