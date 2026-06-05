CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2 -I.

TESTS := test_vector_math      \
         test_core_utils        \
         test_dependency_graph  \
         test_entity_classification \
         test_bit_operations    \
         test_config_defaults

.PHONY: all clean run

all: $(TESTS)

$(TESTS): %: %.cpp test_framework.h
	$(CXX) $(CXXFLAGS) -o $@ $<

run: all
	@failed=0; \
	for t in $(TESTS); do \
		echo ""; \
		echo "===== $$t ====="; \
		./$$t || failed=1; \
	done; \
	echo ""; \
	if [ $$failed -eq 0 ]; then \
		echo "All test suites passed."; \
	else \
		echo "Some test suites FAILED."; \
		exit 1; \
	fi

clean:
	rm -f $(TESTS)
