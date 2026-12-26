TITLE       := TurboScale
VERSION     := 0.20
TITLE_ID    := TSC000001
CONTENT_ID  := IV0000-TSC000001_00-TURBOSCALE000001

TOOLCHAIN   := $(OO_PS4_TOOLCHAIN)
PROJDIR     := turboscale
INTDIR      := $(PROJDIR)/x64/Release

CC          := clang++
LD          := ld.lld
PKGTOOL     := $(TOOLCHAIN)/bin/linux/PkgTool.Core

CXXFLAGS    := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -O2 -c -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -isystem $(TOOLCHAIN)/include/c++/v1
LDFLAGS     := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib -lc -lkernel -lc++ $(TOOLCHAIN)/lib/crt1.o

all: eboot.bin

$(INTDIR):
mkdir -p $(INTDIR)

$(INTDIR)/main.o: $(PROJDIR)/main.cpp | $(INTDIR)
$(CC) $(CXXFLAGS) -o $@ $<

eboot.bin: $(INTDIR)/main.o
$(LD) $< -o $(INTDIR)/main.elf $(LDFLAGS)
$(TOOLCHAIN)/bin/linux/create-fself -in=$(INTDIR)/main.elf -out=$(INTDIR)/main.oelf --eboot eboot.bin --paid 0x3800000000000011

clean:
rm -rf $(INTDIR) eboot.bin
