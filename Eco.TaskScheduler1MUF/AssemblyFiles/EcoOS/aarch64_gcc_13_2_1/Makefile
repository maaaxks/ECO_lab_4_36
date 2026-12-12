.DEFAULT_GOAL := all
include ../../../../Toolchain.mk

CPPFLAGS += -I../../../HeaderFiles -I../../../SharedFiles \
            -I"$(ECO_FRAMEWORK)/Eco.Core1/SharedFiles" \
            -I"$(ECO_FRAMEWORK)/Eco.MemoryManager1/SharedFiles"

SOURCE := ../../../SourceFiles
LIB_DIR := ../../../BuildFiles/EcoOS/arm64-v8a/StaticRelease
LIB := $(LIB_DIR)/lib7FA49C82710D4D62BACD8BB4058392F6.a
OBJ := CEcoTaskScheduler1MUF.o CEcoTaskScheduler1MUFFactory.o

.PHONY: all clean
all: $(LIB)

%.o: $(SOURCE)/%.c ../../../../Toolchain.mk Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(LIB): $(OBJ)
ifeq ($(OS),Windows_NT)
	@if not exist "$(subst /,\,$(LIB_DIR))" mkdir "$(subst /,\,$(LIB_DIR))"
else
	@mkdir -p "$(LIB_DIR)"
endif
	$(AR) rcs "$@" $(OBJ)

clean:
ifeq ($(OS),Windows_NT)
	-del /Q *.o *.d "$(subst /,\,$(LIB))"
else
	rm -f $(OBJ) $(OBJ:.o=.d) "$(LIB)"
endif

-include $(OBJ:.o=.d)
