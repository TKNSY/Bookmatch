CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -O2 $(shell sdl2-config --cflags)
LDLIBS  = $(shell sdl2-config --libs) -lSDL2_ttf

CIBLE   = bookmatch
OBJETS  = main.o catalogue.o recommendation.o interface.o arbre.o

all: $(CIBLE)

$(CIBLE): $(OBJETS)
	$(CC) $(OBJETS) -o $(CIBLE) $(LDLIBS)

main.o:           main.c catalogue.h recommendation.h interface.h arbre.h
catalogue.o:      catalogue.c catalogue.h
recommendation.o: recommendation.c recommendation.h catalogue.h
interface.o:      interface.c interface.h catalogue.h recommendation.h arbre.h
arbre.o:          arbre.c arbre.h catalogue.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(CIBLE)
	./$(CIBLE)

clean:
	rm -f $(OBJETS) $(CIBLE)

.PHONY: all run clean