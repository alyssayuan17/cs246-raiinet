CXX= /usr/local/bin/g++-15.2.0
#CXXFLAGS = -std=c++20 -g -MMD -Wall -Wextra
CXXFLAGS = -std=c++20 -g -MMD -Wall -Wextra -fsanitize=undefined,address \
		   -I pokemon -I pokemon/headers
EXEC = ps
OBJECTS = main.o route.o \
		  pokemon.o species.o pokdec.o groundmove.o \
		  fire.o water.o grass.o electric.o flying.o \
		  bug.o rock.o ground.o steel.o dragon.o
DEPENDS = ${OBJECTS:.o=.d}
VPATH=pokemon:pokemon/headers

${EXEC}: ${OBJECTS}
	${CXX} ${CXXFLAGS} ${OBJECTS} -o ${EXEC}

-include ${DEPENDS}

.PHONY: clean r

clean:
	rm ${OBJECTS} ${DEPENDS}

r:
	make clean; make
