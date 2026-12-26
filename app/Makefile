.RECIPEPREFIX := >

TITLE := TurboScale
VERSION := 0.23
TITLE_ID := TURB00001
CONTENT_ID := IV0000-TURB00001_00-TURBOSCALE000001

TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
PROJDIR := turboscale
INTDIR := $(PROJDIR)/x64/Release
CC := clang++
LD := ld.lld
PKGTOOL := $(TOOLCHAIN)/bin/linux/PkgTool.Core

CXXFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -O2 -c -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -isystem $(TOOLCHAIN)/include/c++/v1 -I$(TOOLCHAIN)/samples/_common
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib -lc -lkernel -lc++ -lSceVideoOut -lScePad -lSceUserService $(TOOLCHAIN)/lib/crt1.o

.PHONY: all clean
all: $(CONTENT_ID).pkg

$(INTDIR):
>mkdir -p $(INTDIR)

$(INTDIR)/main.o: $(PROJDIR)/main.cpp | $(INTDIR)
>$(CC) $(CXXFLAGS) -o $@ $<

$(INTDIR)/graphics.o: $(TOOLCHAIN)/samples/_common/graphics.cpp | $(INTDIR)
>$(CC) $(CXXFLAGS) -o $@ $<

eboot.bin: $(INTDIR)/main.o $(INTDIR)/graphics.o
>$(LD) $^ -o $(INTDIR)/main.elf $(LDFLAGS)
>$(TOOLCHAIN)/bin/linux/create-fself -in=$(INTDIR)/main.elf -out=$(INTDIR)/main.oelf --eboot eboot.bin --paid 0x3800000000000011

sce_sys/param.sfo: Makefile
>mkdir -p sce_sys
>$(PKGTOOL) sfo_new $@
>$(PKGTOOL) sfo_setentry $@ APP_TYPE --type Integer --maxsize 4 --value 1
>$(PKGTOOL) sfo_setentry $@ APP_VER --type Utf8 --maxsize 8 --value '$(VERSION)'
>$(PKGTOOL) sfo_setentry $@ ATTRIBUTE --type Integer --maxsize 4 --value 0
>$(PKGTOOL) sfo_setentry $@ CATEGORY --type Utf8 --maxsize 4 --value gd
>$(PKGTOOL) sfo_setentry $@ CONTENT_ID --type Utf8 --maxsize 48 --value '$(CONTENT_ID)'
>$(PKGTOOL) sfo_setentry $@ DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
>$(PKGTOOL) sfo_setentry $@ SYSTEM_VER --type Integer --maxsize 4 --value 0
>$(PKGTOOL) sfo_setentry $@ TITLE --type Utf8 --maxsize 128 --value '$(TITLE)'
>$(PKGTOOL) sfo_setentry $@ TITLE_ID --type Utf8 --maxsize 12 --value '$(TITLE_ID)'
>$(PKGTOOL) sfo_setentry $@ VERSION --type Utf8 --maxsize 8 --value '$(VERSION)'

sce_sys/icon0.png:
>mkdir -p sce_sys
>python3 ../tools/make_icon.py $@

sce_module/libc.prx:
>mkdir -p sce_module
>if [ -f "$(TOOLCHAIN)/bin/data/modules/libc.prx" ]; then cp "$(TOOLCHAIN)/bin/data/modules/libc.prx" $@; elif [ -f "$(TOOLCHAIN)/src/modules/libc.prx" ]; then cp "$(TOOLCHAIN)/src/modules/libc.prx" $@; else echo "libc.prx bulunamadi"; exit 1; fi

sce_module/libSceFios2.prx:
>mkdir -p sce_module
>if [ -f "$(TOOLCHAIN)/bin/data/modules/libSceFios2.prx" ]; then cp "$(TOOLCHAIN)/bin/data/modules/libSceFios2.prx" $@; elif [ -f "$(TOOLCHAIN)/src/modules/libSceFios2.prx" ]; then cp "$(TOOLCHAIN)/src/modules/libSceFios2.prx" $@; else echo "libSceFios2.prx bulunamadi"; exit 1; fi

sce_sys/about/right.sprx:
>mkdir -p sce_sys/about
>cp $(TOOLCHAIN)/samples/piglet/sce_sys/about/right.sprx $@

pkg.gp4: eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_sys/about/right.sprx sce_module/libc.prx sce_module/libSceFios2.prx
>$(TOOLCHAIN)/bin/linux/create-gp4 -out $@ --content-id=$(CONTENT_ID) --files "$^"

$(CONTENT_ID).pkg: pkg.gp4
>$(PKGTOOL) pkg_build $< .

clean:
>rm -rf $(INTDIR) eboot.bin pkg.gp4 $(CONTENT_ID).pkg sce_sys/param.sfo sce_sys/icon0.png sce_module sce_sys/about
