CXX= /usr/local/bin/g++-15.2.0
CXXFLAGS = -std=c++20 -g -MMD -lX11
EXEC = turtle
OBJECTS = main.o turtle.o window.o
DEPENDS = ${OBJECTS:.o=.d}

${EXEC}: ${OBJECTS}
	${CXX} ${OBJECTS} -o ${EXEC} ${CXXFLAGS}

-include ${DEPENDS}

.PHONY: clean

clean:
	rm ${OBJECTS} ${DEPENDS} ${EXEC}
