CXX ?= g++
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra
.DEFAULT_GOAL := run

YEAR ?=
DAY ?=
INPUT ?= $(YEAR)/$(DAY)/input.txt
PROGRAM = build/$(YEAR)/$(DAY)
SOURCE = $(YEAR)/$(DAY)/main.cpp

.PHONY: build run clean check-args

check-args:
	@test -n "$(YEAR)" || (echo "Usage: make run YEAR=25 DAY=1"; exit 1)
	@test -n "$(DAY)" || (echo "Usage: make run YEAR=25 DAY=1"; exit 1)

build: check-args $(PROGRAM)

$(PROGRAM): $(SOURCE)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -o $@

run: build
	./$(PROGRAM) < $(INPUT)

%:
	$(MAKE) run YEAR=$(word 1,$(subst -, ,$@)) DAY=$(patsubst 0%,%,$(word 2,$(subst -, ,$@)))

clean:
	rm -rf build
