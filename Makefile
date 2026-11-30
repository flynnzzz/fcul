CC = gcc
CFLAGS = -Wall -Wextra -Wno-unused-function -std=c99
SRCDIR = .
TESTDIR = test
BINDIR = bin

.PHONY: clean
clean:
	rm -rf $(BINDIR)/main $(BINDIR)/*

$(BINDIR)/main: $(SRCDIR)/main.c $(SRCDIR)/arraylist.h
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) -o $(BINDIR)/main $(SRCDIR)/main.c

$(BINDIR)/test_int: $(TESTDIR)/arraylist/test_int.c $(SRCDIR)/arraylist.h
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) -I$(SRCDIR) -o $(BINDIR)/test_int $(TESTDIR)/arraylist/test_int.c

# Clean, compile and run main
main: clean $(BINDIR)/main
	./$(BINDIR)/main

# Clean, compile and run test with valgrind
al-test: clean $(BINDIR)/test_int
	valgrind ./$(BINDIR)/test_int 2> /dev/null
