CC = gcc
CFLAGS = -Wall -Wextra -Wno-unused-function -std=c99
SRCDIR = .
TESTDIR = test
BINDIR = bin

.PHONY: clean
clean:
	rm -rf $(BINDIR)/*

$(BINDIR)/arraylist: $(SRCDIR)/arraylist.c $(SRCDIR)/arraylist.h
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) -o $(BINDIR)/arraylist $(SRCDIR)/arraylist.c

$(BINDIR)/test_int: $(TESTDIR)/arraylist/test_int.c $(SRCDIR)/arraylist.h
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) -I$(SRCDIR) -o $(BINDIR)/test_int $(TESTDIR)/arraylist/test_int.c

$(BINDIR)/test_person: $(TESTDIR)/arraylist/test_person.c $(SRCDIR)/arraylist.h
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) -I$(SRCDIR) -o $(BINDIR)/test_person $(TESTDIR)/arraylist/test_person.c

arraylist: clean $(BINDIR)/arraylist
	./$(BINDIR)/arraylist

al-test: clean $(BINDIR)/test_int $(BINDIR)/test_person
	valgrind ./$(BINDIR)/test_int 2> /dev/null
	valgrind ./$(BINDIR)/test_person 2> /dev/null
