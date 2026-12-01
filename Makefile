# Root Makefile: runs the same target in every exercise folder.
# Usage: make | make test | make sanitize | make clean

EXERCISES := Exercise1_Sorting Exercise2_MaxHeap_Add \
             Exercise3_MaxHeap_Remove Exercise4_Bonus_Sorting

.PHONY: all test sanitize clean

all test sanitize clean:
	@for dir in $(EXERCISES); do $(MAKE) -C $$dir $@ || exit 1; done
