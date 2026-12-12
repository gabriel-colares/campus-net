PRESET ?= release
DIR ?= build/$(PRESET)
DADOS ?= dados

.NOTPARALLEL:
.PHONY: all build run test clean configurar
all: build

build: configurar
	cmake --build $(DIR) --target CampusNet gerador

run:
	@test -x ./$(DIR)/CampusNet || make build
	./$(DIR)/CampusNet "$(DADOS)"

test: configurar
	cmake --build $(DIR)
	ctest --test-dir $(DIR) --output-on-failure

clean: configurar
	cmake --build $(DIR) --target clean

configurar:
	cmake --preset $(PRESET)
