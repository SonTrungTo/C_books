# Shortcuts for the K&R 2nd-reading exercises (one folder per exercise).
# Run make in this folder, or from ch1/ as: make -C .. ex_1_17
.PHONY: help install lint test staged run clean

# tools/check.sh does the compiling, so skip make's built-in C rules
MAKEFLAGS += --no-builtin-rules

PRE_COMMIT := pre-commit==4.7.0
DIR = $(if $(EX),$(wildcard ch*/$(EX)/))
BIN = $(DIR)$(EX).out

# Exercise folders with staged changes that still exist, e.g. ch1/ex_1_17/
STAGED = $(wildcard $(addsuffix /,$(shell git diff --cached --name-only \
    --relative | sed -nE 's|^(ch[0-9]+/ex_[^/]+)/.*|\1|p' | sort -u)))

help:
	@echo "Usage:"
	@echo "  make install  - Install the git hook (once per clone)"
	@echo "  make lint     - Fix formatting in all exercises (CI checks this)"
	@echo "  make test     - Build and test every exercise, like CI"
	@echo "  make ex_1_17  - Build and test one exercise"
	@echo "  make staged   - Build and test staged exercises (the git hook)"
	@echo "  make run EX=ex_1_17 IN=01_basic - Run it on tests/01_basic.in"
	@echo "  make run EX=ex_1_17 - Run it on what you type (Ctrl-D ends)"
	@echo "  make clean    - Delete the built *.out programs"

# Install pre-commit, then the git hook and the clang-format it runs
install:
	@echo "Installing $(PRE_COMMIT) and its git hook..."
	uv tool install '$(PRE_COMMIT)'
	pre-commit install --install-hooks

# Run every hook on every exercise file except the tests (CI's exercise
# jobs run those in the gcc container). CI's lint job runs this target.
lint:
	@echo "Checking formatting..."
	SKIP=exercise-tests uvx --from '$(PRE_COMMIT)' \
	    pre-commit run --all-files --show-diff-on-failure

# Build and test every exercise folder
test:
	@echo "Testing all exercises..."
	bash tools/check.sh

# Build and test one exercise folder, e.g. make ex_1_17
ex_%:
	@echo "Testing $@..."
	bash tools/check.sh ch*/$@/

# Build and test only the exercise folders you staged (the git hook)
staged:
	$(if $(STAGED),bash tools/check.sh $(STAGED),@echo "No exercises staged")

# Build one exercise with CI's flags, then run it the way crun did
run:
	$(if $(DIR),,$(error Usage: make run EX=ex_1_17 [IN=01_basic]))
	BUILD_ONLY=1 bash tools/check.sh $(DIR)
	$(BIN) $(if $(IN),< $(DIR)tests/$(IN).in)

# Delete the built programs (git ignores them anyway)
clean:
	@echo "Removing built programs..."
	rm -f ch*/ex_*/*.out
