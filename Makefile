ASSEMBLY := MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1

.PHONY: all clean
all:
	$(MAKE) -C $(ASSEMBLY) Pi3-64

clean:
	$(MAKE) -C $(ASSEMBLY) clean
