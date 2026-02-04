ASM_SRC := $(wildcard asm/*.asm)
ASM_BIN := $(patsubst asm/%.asm,bin/%,$(ASM_SRC))

sim8086::
	mkdir -p bin
	gcc src/main.c -o bin/sim8086

asm: $(ASM_BIN)

bin/%: asm/%.asm | bin
	nasm $< -o $@

bin:
	mkdir -p bin

clean:
	rm -rf bin
