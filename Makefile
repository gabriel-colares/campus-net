PRESET ?= release
DIR ?= build/$(PRESET)
DADOS ?= dados
EXECUTAVEL := campus-net

.NOTPARALLEL:
.PHONY: all build run test benchmark clean configurar
all: build

build: configurar
	cmake --build $(DIR) --target $(EXECUTAVEL) gerador

run:
	@test -x "$(DIR)/$(EXECUTAVEL)" || $(MAKE) build
	"$(DIR)/$(EXECUTAVEL)" "$(DADOS)"

test: configurar
	cmake --build $(DIR)
	ctest --test-dir $(DIR) --output-on-failure

benchmark:
	$(MAKE) PRESET=release DIR=build/release build
	./build/release/$(EXECUTAVEL) --benchmark build/release/benchmark.csv

clean: configurar
	cmake --build $(DIR) --target clean

configurar:
	cmake --preset $(PRESET)
