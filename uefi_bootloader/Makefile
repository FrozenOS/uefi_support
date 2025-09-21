# Arch Options: x86_64, aarch64, riscv64
ARCH := x86_64

# Toolchain Options: gcc, clang, edk2
TOOLCHAIN := gcc

C_SRC := main.c

OBJS := $(C_SRC:.c=.o)

CFLAGS := -ffreestanding -fshort-wchar -MMD -std=c23 -Wall -Wextra -Wpedantic -I../uefi_headers

ifeq ($(TOOLCHAIN), gcc)
CC := $(ARCH)-mingw32-gcc
CFLAGS += 
LD := $(ARCH)-mingw32-gcc
LDFLAGS := -nostdlib -Wl,-e,efi_main -Wl,--subsystem,10
else ifeq ($(TOOLCHAIN), clang)
CC := clang-21
CFLAGS += -target $(ARCH)-unknown-windows
LD := lld-21
LDFLAGS := -flavor link -subsystem:efi_application -entry:efi_main
else ifeq ($(TOOLCHAIN), edk2)
CC := $(ARCH)-elf-gcc
CFLAGS += -fpie
LD := $(ARCH)-elf-gcc
LDFLAGS := -nostdlib -Wl,-e,efi_main -Wl,--defsym=PECOFF_HEADER_SIZE=0x228,--script=$(EDK2_TOOLS_PATH)/Scripts/GccBase.lds
endif

ifeq ($(ARCH), x86_64)
CFLAGS += -mcmodel=small -mabi=ms -mno-red-zone -DFROZENOS_ARCH_X86_64
else ifeq ($(ARCH), aarch64)
CFLAGS += -mcmodel=small -mgeneral-regs-only -DFROZENOS_ARCH_AARCH64
else ifeq ($(ARCH), riscv64)
CFLAGS += -mcmodel=medany -mabi=lp64 -DFROZENOS_ARCH_RISCV64
endif

ifeq ($(CONFIG), RELEASE)
CFLAGS += -O2
else
CFLAGS += -Og -gdwarf-5
endif

ifeq ($(TOOLCHAIN), gcc)

cryo_boot_$(ARCH).efi: $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

else ifeq ($(TOOLCHAIN), clang)

cryo_boot_$(ARCH).efi: $(OBJS)
	$(LD) $(LDFLAGS) -out:$@ $^

else ifeq ($(TOOLCHAIN), edk2)

cryo_boot_$(ARCH).efi: cryo_boot_$(ARCH).elf
	GenFw -e APPLICATION -o $@ $^

cryo_boot_$(ARCH).elf: $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

endif

.PHONY: clean
clean:
	rm -rf *.o *.d *.elf *.efi *.txt

-include $(C_SRC:.c=.d)
