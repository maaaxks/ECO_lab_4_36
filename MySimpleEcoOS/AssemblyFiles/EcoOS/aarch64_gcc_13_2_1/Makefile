.DEFAULT_GOAL := all
include ../../../../Toolchain.mk

FRAME_COMPONENTS := Eco.Core1 Eco.InterfaceBus1 Eco.MemoryManager1 Eco.Timer1 \
                    Eco.InterruptController1 Eco.IPCC.Mailbox1 Eco.VFB1
SCHED := ../../../../Eco.TaskScheduler1MUF
SCHED_ASSEMBLY := $(SCHED)/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
SCHED_LIB := $(SCHED)/BuildFiles/EcoOS/arm64-v8a/StaticRelease/lib7FA49C82710D4D62BACD8BB4058392F6.a
SCHED_SRC := $(wildcard $(SCHED)/SourceFiles/*.c $(SCHED)/HeaderFiles/*.h $(SCHED)/SharedFiles/*.h)
FRAME_DIR := BuildFiles/EcoOS/arm64-v8a/StaticRelease
FRAME_LIBS := Eco.InterfaceBus1/$(FRAME_DIR)/lib00000000000000000000000042757331.a \
              Eco.MemoryManager1/$(FRAME_DIR)/lib0000000000000000000000004D656D31.a \
              Eco.IPCC.Mailbox1/$(FRAME_DIR)/libF10BC39A4F2143CF8A1E104650A2C302.a \
              Eco.VFB1/$(FRAME_DIR)/lib939B1DCDB6404F7D9C072291AF252188.a \
              Eco.Timer1/$(FRAME_DIR)/lib8DB93F3DF5B947D4A67F7C100B569723.a

empty :=
space := $(empty) $(empty)
FRAME_PREREQUISITES := $(addprefix $(subst $(space),\ ,$(ECO_FRAMEWORK))/,$(FRAME_LIBS))

CPPFLAGS += $(foreach component,$(FRAME_COMPONENTS),-I"$(ECO_FRAMEWORK)/$(component)/SharedFiles") \
            -I$(SCHED)/SharedFiles -I../../../UnitTestFiles
OBJ := entry.o MySimpleEcoOS.o EcoMUFUnitTest.o

.PHONY: all Pi3-64 clean
all: Pi3-64
Pi3-64: kernel8.img

$(SCHED_LIB): $(SCHED_SRC) $(SCHED_ASSEMBLY)/Makefile ../../../../Toolchain.mk
	$(MAKE) -C $(SCHED_ASSEMBLY)

entry.o: ../../../SourceFiles/entry.S ../../../../Toolchain.mk Makefile
	$(CC) $(CPPFLAGS) -mcpu=cortex-a53 -g -c $< -o $@

MySimpleEcoOS.o: ../../../SourceFiles/MySimpleEcoOS.c ../../../../Toolchain.mk Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

EcoMUFUnitTest.o: ../../../UnitTestFiles/EcoMUFUnitTest.c ../../../../Toolchain.mk Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

kernel.elf: $(OBJ) startup.ld $(SCHED_LIB) $(FRAME_PREREQUISITES)
	$(CC) -nostdlib -static -Wl,-T,startup.ld,-Map,kernel.map -o $@ $(OBJ) \
	    -Wl,--start-group $(foreach lib,$(FRAME_LIBS),"$(ECO_FRAMEWORK)/$(lib)") $(SCHED_LIB) -Wl,--end-group

kernel8.img: kernel.elf
	$(OBJCOPY) -O binary $< $@

clean:
	$(MAKE) -C $(SCHED_ASSEMBLY) clean
ifeq ($(OS),Windows_NT)
	-del /Q *.o *.d kernel.elf kernel8.img kernel.map
else
	rm -f $(OBJ) $(OBJ:.o=.d) kernel.elf kernel8.img kernel.map
endif

-include $(OBJ:.o=.d)
